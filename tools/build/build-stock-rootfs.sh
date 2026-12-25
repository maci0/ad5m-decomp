#!/usr/bin/env bash
# Reproducible rootfs builder for the AD5M / 5M Pro stock-ABI OS (Profile A).
#
# Pipeline:
#   1. (optional) generate-stock-splashes.py -> deterministic BMP + BGRA32 splashes
#   2. select-stock-model.py                 -> model-specific rootfs overlay (ad5m or ad5m-pro)
#   3. Buildroot ad5m_stock_abi_defconfig    -> cross-compiled arm-linux-gnueabi soft-float target/ & rootfs.tar
#   4. build-stock-ext4-parts.py             -> deterministic Linux-5.4-safe p6 rootfs.ext4 (+ optional p7 udisk.ext4)
#   5. SHA256SUMS                            -> manifest of generated rootfs artifacts
#
# Supports --dry-run for CI/testing without requiring Buildroot or toolchains.

set -euo pipefail

# Portable path/checksum helpers (no GNU realpath/sha256sum required).
abs_path() {
    python3 -c 'import os,sys,re; p=os.path.normpath(sys.argv[1] if os.path.isabs(sys.argv[1]) else os.path.join(os.getcwd(), sys.argv[1])); print(re.sub(r"^/{2,}", "/", p))' "$1"
}
sha256_files() {
    if command -v sha256sum >/dev/null 2>&1; then
        LC_ALL=C sha256sum "$@"
    elif command -v shasum >/dev/null 2>&1; then
        LC_ALL=C shasum -a 256 "$@"
    else
        echo "sha256sum or shasum is required" >&2
        return 1
    fi
}

SCRIPT_PATH="$0"
if [[ "$SCRIPT_PATH" != */* ]]; then
    SCRIPT_PATH="$(command -v -- "$SCRIPT_PATH" || true)"
    [[ -n "$SCRIPT_PATH" ]] || { echo "ERROR: cannot locate script '$0' on PATH" >&2; exit 2; }
fi
# Resolve symlinks so REPO_ROOT points to the actual checkout.
SCRIPT_PATH="$(python3 -c 'import os,sys; print(os.path.realpath(sys.argv[1]))' "$SCRIPT_PATH")"
REPO_ROOT="$(abs_path "${SCRIPT_PATH%/*}/../..")"
TOOLS_DIR="$REPO_ROOT/tools/build"
BR_EXTERNAL_DIR="$REPO_ROOT/br-external"

MODEL="ad5m"
OUT_DIR="$REPO_ROOT/build/stock-os/rootfs"
BR_OUT_DIR="$REPO_ROOT/build/stock-rootfs-br"
BUILDROOT_DIR="${BUILDROOT_DIR:-$REPO_ROOT/vendor/buildroot}"
TOOLCHAIN_PATH="${BR2_TOOLCHAIN_EXTERNAL_PATH:-$REPO_ROOT/vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi}"
SPLASHES_DIR=""
# Distinguish '--splashes-dir=' (explicit empty, must fail) from unset.
SPLASHES_DIR_SET=0
ROOTFS_TAR_SET=0
BR_TARGETS_SET=0
GENERATE_SPLASHES=0
BR_TARGETS=""
SKIP_BUILDROOT=0
ROOTFS_TAR=""
FAKE_TIME="${SOURCE_DATE_EPOCH:-1700000000}"
WITH_UDISK=0
WITH_STOCK_OPT=0
STOCK_OPT_DIR="$REPO_ROOT/build/stock-opt-libs/rootfs"
WITH_REBREW_TOOLS=0
REBREW_TOOLS_DIR="$REPO_ROOT/build/tools-rebrew"
WITH_FIRMWAREEXE=0
FIRMWAREEXE_BIN="$REPO_ROOT/build/firmwareexe-rebrew/out/firmwareExe"
DRY_RUN=0

usage() {
    cat >&2 <<EOF
usage: $0 [OPTIONS]

Build the AD5M / 5M Pro stock-ABI Buildroot rootfs (p6 rootfs.ext4) reproducibly.

Options:
  --model MODEL             Target printer model: ad5m or ad5m-pro (default: ad5m)
  -o, --output-dir DIR      Output directory for images and manifest (default: build/stock-os/rootfs)
  --buildroot-dir DIR       Path to Buildroot source tree (default: \$BUILDROOT_DIR or vendor/buildroot)
  --br-out-dir DIR          Buildroot O= output directory (default: build/stock-rootfs-br)
  --toolchain-path DIR      External Linaro GCC 5.3.1 soft-float toolchain path
  --splashes-dir DIR        Directory of pre-generated splashes (.bmp/.img) to stage
  --generate-splashes       Generate open-source splashes via generate-stock-splashes.py
  --targets "T1 T2 ..."     Optional Buildroot make targets (default: full build / rootfs.tar)
  --skip-buildroot          Skip Buildroot build and pack from --rootfs-tar or staged overlay
  --rootfs-tar PATH         Prebuilt Buildroot rootfs.tar to unpack before ext4 packing
  --fake-time EPOCH         Deterministic E2FSPROGS_FAKE_TIME (default: SOURCE_DATE_EPOCH or 1700000000)
  --with-udisk              Also build p7 udisk.ext4 with factory /data/ skeleton
  --with-stock-opt          Overlay staged 1:1 /opt/ runtime libs & OTA tools (from build-stock-opt-libs.sh)
  --stock-opt-dir DIR       Custom staged /opt/ tree dir (default: build/stock-opt-libs/rootfs)
  --with-rebrew-tools       Stage all 5 decompiled first-party ELF tools & stock ffstartup.cfg/env.cfg
  --rebrew-tools-dir DIR    Custom built tools-rebrew dir (default: build/tools-rebrew)
  --with-firmwareexe        Stage built firmwareExe into /opt/PROGRAM/software/5.2.0/firmwareExe
  --firmwareexe-bin PATH    Custom firmwareExe binary path (default: build/firmwareexe-rebrew/out/firmwareExe)
  --dry-run                 Print planned stages and commands without executing
  -h, --help                Show this help message
EOF
}

while (( $# > 0 )); do
    case "$1" in
        --model)
            (( $# >= 2 )) || { usage; exit 2; }
            MODEL="$2"
            shift 2
            ;;
        --model=*)
            MODEL="${1#*=}"
            shift
            ;;
        -o|--output-dir)
            (( $# >= 2 )) || { usage; exit 2; }
            OUT_DIR="$2"
            shift 2
            ;;
        --output-dir=*)
            OUT_DIR="${1#*=}"
            shift
            ;;
        --buildroot-dir)
            (( $# >= 2 )) || { usage; exit 2; }
            BUILDROOT_DIR="$2"
            shift 2
            ;;
        --buildroot-dir=*)
            BUILDROOT_DIR="${1#*=}"
            shift
            ;;
        --br-out-dir)
            (( $# >= 2 )) || { usage; exit 2; }
            BR_OUT_DIR="$2"
            shift 2
            ;;
        --br-out-dir=*)
            BR_OUT_DIR="${1#*=}"
            shift
            ;;
        --toolchain-path)
            (( $# >= 2 )) || { usage; exit 2; }
            TOOLCHAIN_PATH="$2"
            shift 2
            ;;
        --toolchain-path=*)
            TOOLCHAIN_PATH="${1#*=}"
            shift
            ;;
        --splashes-dir)
            (( $# >= 2 )) || { usage; exit 2; }
            SPLASHES_DIR="$2"; SPLASHES_DIR_SET=1
            shift 2
            ;;
        --splashes-dir=*)
            SPLASHES_DIR="${1#*=}"; SPLASHES_DIR_SET=1
            shift
            ;;
        --generate-splashes)
            GENERATE_SPLASHES=1
            shift
            ;;
        --targets)
            (( $# >= 2 )) || { usage; exit 2; }
            BR_TARGETS="$2"; BR_TARGETS_SET=1
            shift 2
            ;;
        --targets=*)
            BR_TARGETS="${1#*=}"; BR_TARGETS_SET=1
            shift
            ;;
        --skip-buildroot)
            SKIP_BUILDROOT=1
            shift
            ;;
        --rootfs-tar)
            (( $# >= 2 )) || { usage; exit 2; }
            ROOTFS_TAR="$2"; ROOTFS_TAR_SET=1
            shift 2
            ;;
        --rootfs-tar=*)
            ROOTFS_TAR="${1#*=}"; ROOTFS_TAR_SET=1
            shift
            ;;
        --fake-time)
            (( $# >= 2 )) || { usage; exit 2; }
            FAKE_TIME="$2"
            shift 2
            ;;
        --fake-time=*)
            FAKE_TIME="${1#*=}"
            shift
            ;;
        --with-udisk)
            WITH_UDISK=1
            shift
            ;;
        --with-stock-opt)
            WITH_STOCK_OPT=1
            shift
            ;;
        --stock-opt-dir)
            (( $# >= 2 )) || { usage; exit 2; }
            STOCK_OPT_DIR="$2"; WITH_STOCK_OPT=1
            shift 2
            ;;
        --stock-opt-dir=*)
            STOCK_OPT_DIR="${1#*=}"; WITH_STOCK_OPT=1
            shift
            ;;
        --with-rebrew-tools)
            WITH_REBREW_TOOLS=1
            shift
            ;;
        --rebrew-tools-dir)
            (( $# >= 2 )) || { usage; exit 2; }
            REBREW_TOOLS_DIR="$2"; WITH_REBREW_TOOLS=1
            shift 2
            ;;
        --rebrew-tools-dir=*)
            REBREW_TOOLS_DIR="${1#*=}"; WITH_REBREW_TOOLS=1
            shift
            ;;
        --with-firmwareexe)
            WITH_FIRMWAREEXE=1
            shift
            ;;
        --firmwareexe-bin)
            (( $# >= 2 )) || { usage; exit 2; }
            FIRMWAREEXE_BIN="$2"; WITH_FIRMWAREEXE=1
            shift 2
            ;;
        --firmwareexe-bin=*)
            FIRMWAREEXE_BIN="${1#*=}"; WITH_FIRMWAREEXE=1
            shift
            ;;
        --dry-run)
            DRY_RUN=1
            shift
            ;;
        -h|--help)
            usage
            exit 0
            ;;
        *)
            echo "unknown option: $1" >&2
            usage
            exit 2
            ;;
    esac
done

case "$MODEL" in
    ad5m|ad5m-pro) ;;
    *)
        echo "ERROR: unsupported --model '$MODEL' (expected 'ad5m' or 'ad5m-pro')" >&2
        exit 2
        ;;
esac

if ! [[ "$FAKE_TIME" =~ ^[0-9]+$ ]]; then
    echo "ERROR: --fake-time must be a non-negative integer epoch, got '$FAKE_TIME'" >&2
    exit 2
fi

# Reject empty path options (abs_path would resolve them to cwd; explicit empty must fail).
for _opt_name in OUT_DIR BR_OUT_DIR BUILDROOT_DIR TOOLCHAIN_PATH; do
    if [[ -z "${!_opt_name}" ]]; then
        echo "ERROR: empty value for ${_opt_name}" >&2
        exit 2
    fi
done
unset _opt_name
if (( SPLASHES_DIR_SET )) && [[ -z "$SPLASHES_DIR" ]]; then
    echo "ERROR: empty value for --splashes-dir option" >&2
    exit 2
fi
if (( ROOTFS_TAR_SET )) && [[ -z "$ROOTFS_TAR" ]]; then
    echo "ERROR: empty value for --rootfs-tar option" >&2
    exit 2
fi
# Explicit empty/whitespace --targets must fail, not silently build defaults.
if (( BR_TARGETS_SET )) && [[ "$BR_TARGETS" =~ ^[[:space:]]*$ ]]; then
    echo "ERROR: empty value for --targets option" >&2
    exit 2
fi
run_stage() {
    local stage="$1"
    shift
    echo "[stage:${stage}] $*"
    if (( DRY_RUN == 0 )); then
        "$@"
    fi
}

OUT_DIR="$(abs_path "$OUT_DIR")"
BR_OUT_DIR="$(abs_path "$BR_OUT_DIR")"
# Reject paths normalizing to '/' (e.g. '//', '/tmp/..') to protect rm -rf and make -C.
for _opt_name in OUT_DIR BR_OUT_DIR BUILDROOT_DIR TOOLCHAIN_PATH; do
    if [[ "${!_opt_name}" == "/" ]]; then
        echo "ERROR: ${_opt_name} must not be '/'" >&2
        exit 2
    fi
done
unset _opt_name
MODEL_OVERLAY_DIR="$OUT_DIR/model-overlay-${MODEL}"
STAGED_ROOTFS_DIR="$OUT_DIR/staged-rootfs-${MODEL}"
ROOTFS_EXT4_OUT="$OUT_DIR/rootfs.ext4"
UDISK_EXT4_OUT="$OUT_DIR/udisk.ext4"
MANIFEST_OUT="$(abs_path "$OUT_DIR/SHA256SUMS")"
BUILDROOT_DIR="$(abs_path "$BUILDROOT_DIR")"
TOOLCHAIN_PATH="$(abs_path "$TOOLCHAIN_PATH")"
if [[ -n "$SPLASHES_DIR" ]]; then
    SPLASHES_DIR="$(abs_path "$SPLASHES_DIR")"
fi
if [[ -n "$ROOTFS_TAR" ]]; then
    ROOTFS_TAR="$(abs_path "$ROOTFS_TAR")"
fi
# Re-check normalized paths against '/'.
for _opt_name in BUILDROOT_DIR TOOLCHAIN_PATH SPLASHES_DIR ROOTFS_TAR; do
    if [[ "${!_opt_name}" == "/" ]]; then
        echo "ERROR: ${_opt_name} must not be '/'" >&2
        exit 2
    fi
done
unset _opt_name

if (( GENERATE_SPLASHES == 1 )) && [[ -z "$SPLASHES_DIR" ]]; then
    SPLASHES_DIR="$OUT_DIR/splashes"
fi

if (( DRY_RUN == 0 )); then
    mkdir -p "$OUT_DIR"
fi

# Stage 1 (optional): Generate deterministic open-source splashes
if (( GENERATE_SPLASHES == 1 )); then
    run_stage "splashes" \
        python3 "$TOOLS_DIR/generate-stock-splashes.py" \
            --out-dir "$SPLASHES_DIR" \
            --manifest
fi

# Stage 2: Stage model-specific rootfs overlay (ad5m or ad5m-pro)
select_cmd=(
    python3 "$TOOLS_DIR/select-stock-model.py"
    --model "$MODEL"
    --out-dir "$MODEL_OVERLAY_DIR"
)
if [[ -n "$SPLASHES_DIR" ]]; then
    select_cmd+=(--splashes-dir "$SPLASHES_DIR")
fi
run_stage "select-model" "${select_cmd[@]}"

# Stage 3: Configure and build Buildroot ad5m_stock_abi_defconfig
if (( SKIP_BUILDROOT == 0 )); then
    run_stage "buildroot-defconfig" \
        make -C "$BUILDROOT_DIR" \
            "O=$BR_OUT_DIR" \
            "BR2_EXTERNAL=$BR_EXTERNAL_DIR" \
            ad5m_stock_abi_defconfig

    br_make_cmd=(
        make -C "$BR_OUT_DIR"
        "BR2_TOOLCHAIN_EXTERNAL_PATH=$TOOLCHAIN_PATH"
        "BR2_ROOTFS_OVERLAY=$MODEL_OVERLAY_DIR"
    )
    if [[ -n "$BR_TARGETS" ]]; then
        read -r -a br_extra <<< "$BR_TARGETS"
        br_make_cmd+=("${br_extra[@]}")
    fi
    run_stage "buildroot-build" "${br_make_cmd[@]}"
fi

# Stage 4: Prepare staged rootfs tree for deterministic ext4 packing
effective_tar="${ROOTFS_TAR:-$BR_OUT_DIR/images/rootfs.tar}"

stage_rootfs_tree() {
    rm -rf "$STAGED_ROOTFS_DIR"
    mkdir -p "$STAGED_ROOTFS_DIR"
    if [[ -f "$effective_tar" ]]; then
        tar -xf "$effective_tar" -C "$STAGED_ROOTFS_DIR"
    elif [[ -d "$BR_OUT_DIR/target" && "$SKIP_BUILDROOT" -eq 0 ]]; then
        cp -a "$BR_OUT_DIR/target/." "$STAGED_ROOTFS_DIR/"
    else
        cp -a "$MODEL_OVERLAY_DIR/." "$STAGED_ROOTFS_DIR/"
    fi
    # Re-apply model overlay to guarantee selected printer.cfg/JSON/splashes are present
    cp -a "$MODEL_OVERLAY_DIR/." "$STAGED_ROOTFS_DIR/"

    # Optional: overlay 1:1 cross-built stock /opt/ runtime libraries & OTA binaries
    if (( WITH_STOCK_OPT == 1 )); then
        [[ -d "$STOCK_OPT_DIR" ]] || { echo "ERROR: --stock-opt-dir not found: $STOCK_OPT_DIR" >&2; exit 1; }
        echo "[stage:stock-opt] overlaying $STOCK_OPT_DIR -> $STAGED_ROOTFS_DIR"
        cp -a "$STOCK_OPT_DIR/." "$STAGED_ROOTFS_DIR/"
    fi

    # Optional: stage all 5 decompiled first-party ELF tools + verbatim stock ffstartup.cfg/env.cfg
    if (( WITH_REBREW_TOOLS == 1 )); then
        [[ -d "$REBREW_TOOLS_DIR" ]] || { echo "ERROR: --rebrew-tools-dir not found: $REBREW_TOOLS_DIR" >&2; exit 1; }
        echo "[stage:rebrew-tools] staging 5 first-party ELF tools from $REBREW_TOOLS_DIR"
        mkdir -p \
            "$STAGED_ROOTFS_DIR/usr/bin" \
            "$STAGED_ROOTFS_DIR/opt/PROGRAM/control/2.2.3" \
            "$STAGED_ROOTFS_DIR/opt/PROGRAM/library/2.5.0" \
            "$STAGED_ROOTFS_DIR/opt/PROGRAM/software/5.2.0"
        install -m 0755 "$REBREW_TOOLS_DIR/play/play" "$STAGED_ROOTFS_DIR/usr/bin/play"
        install -m 0755 "$REBREW_TOOLS_DIR/ffstartup-arm/ffstartup-arm" "$STAGED_ROOTFS_DIR/opt/PROGRAM/ffstartup-arm"
        install -m 0755 "$REBREW_TOOLS_DIR/nationscommand/NationsCommand" "$STAGED_ROOTFS_DIR/opt/PROGRAM/control/2.2.3/NationsCommand"
        install -m 0755 "$REBREW_TOOLS_DIR/iapcommand/IAPCommand" "$STAGED_ROOTFS_DIR/opt/PROGRAM/control/2.2.3/IAPCommand"
        install -m 0755 "$REBREW_TOOLS_DIR/serial-test/serial-test" "$STAGED_ROOTFS_DIR/opt/PROGRAM/software/5.2.0/serial-test"
        install -m 0644 "$BR_EXTERNAL_DIR/board/ad5m/stock/stock-program-configs/ffstartup.cfg" "$STAGED_ROOTFS_DIR/opt/PROGRAM/ffstartup.cfg"
        install -m 0644 "$BR_EXTERNAL_DIR/board/ad5m/stock/stock-program-configs/env.cfg" "$STAGED_ROOTFS_DIR/opt/PROGRAM/library/2.5.0/env.cfg"
    fi

    # Optional: stage built firmwareExe into stock software/5.2.0 path
    if (( WITH_FIRMWAREEXE == 1 )); then
        [[ -f "$FIRMWAREEXE_BIN" ]] || { echo "ERROR: --firmwareexe-bin not found: $FIRMWAREEXE_BIN" >&2; exit 1; }
        echo "[stage:firmwareexe] staging $FIRMWAREEXE_BIN -> /opt/PROGRAM/software/5.2.0/firmwareExe"
        mkdir -p "$STAGED_ROOTFS_DIR/opt/PROGRAM/software/5.2.0"
        install -m 0755 "$FIRMWAREEXE_BIN" "$STAGED_ROOTFS_DIR/opt/PROGRAM/software/5.2.0/firmwareExe"
    fi
}

run_stage "stage-rootfs" stage_rootfs_tree

# Stage 5: Pack deterministic Linux-5.4-safe ext4 partition image(s)
ext4_cmd=(
    python3 "$TOOLS_DIR/build-stock-ext4-parts.py"
    --rootfs-dir "$STAGED_ROOTFS_DIR"
    --rootfs-out "$ROOTFS_EXT4_OUT"
    --fake-time "$FAKE_TIME"
)
if (( WITH_UDISK == 1 )); then
    ext4_cmd+=(--udisk-out "$UDISK_EXT4_OUT")
fi
run_stage "ext4-parts" "${ext4_cmd[@]}"

# Stage 6: Emit SHA256SUMS manifest
ARTIFACTS=("rootfs.ext4")
if (( WITH_UDISK == 1 )); then
    ARTIFACTS+=("udisk.ext4")
fi

if (( DRY_RUN == 1 )); then
    echo "[stage:manifest] sha256sum (${#ARTIFACTS[@]} artifacts) > $MANIFEST_OUT"
    exit 0
fi

echo "[stage:manifest] writing $MANIFEST_OUT"
(
    cd "$OUT_DIR"
    sha256_files "${ARTIFACTS[@]}" > "$MANIFEST_OUT"
)
echo "Stock rootfs build complete (${MODEL}): $MANIFEST_OUT"
