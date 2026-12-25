#!/usr/bin/env bash
# Phase 0 top-level orchestrator for the AD5M / 5M Pro stock boot chain.
#
# Invokes the verified source-rebuild stages in deterministic order:
#   1. build-stock-board-data.py   -> sunxi.dtb, toc-padded.dtb, u-boot-control.dtb, env.bin, env-redund.bin
#   2. toc-backup-padded.dtb       -> compiled from br-external/board/ad5m/stock/toc-backup.dts (59,392 B)
#   3. build-stock-boot0.sh        -> boot0.bin (49,152 B)
#   4. build-stock-uboot.sh        -> u-boot-primary (2023-primary) & u-boot-backup (2025-backup)
#   5. build-stock-optee.sh        -> optee.bin (300,248 B)
#   6. pack-stock-toc1.py          -> sunxi-package.bin (primary) & sunxi-package-backup.bin (backup)
#   7. build-stock-reserved-gpt.py -> reserved-gpt.bin (37,748,736 B)
#   8. build-stock-boot-resource.py -> boot-resource.part (35,264,512 B)
#   9. SHA256SUMS                  -> unified manifest of all bootchain artifacts
#
# Supports --dry-run for CI/testing without requiring external source archives or toolchains.

set -euo pipefail

# Resolve bare PATH or symlinked $0 so REPO_ROOT points at the real checkout.
SCRIPT_PATH="$0"
if [[ "$SCRIPT_PATH" != */* ]]; then
    SCRIPT_PATH="$(command -v -- "$SCRIPT_PATH" || true)"
    [[ -n "$SCRIPT_PATH" ]] || { echo "error: cannot locate script '$0' on PATH" >&2; exit 2; }
fi
SCRIPT_PATH="$(python3 -c 'import os,sys; print(os.path.realpath(sys.argv[1]))' "$SCRIPT_PATH")"
# Portable SHA-256 (sha256sum on Linux, shasum -a 256 on macOS).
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
REPO_ROOT="$(cd "${SCRIPT_PATH%/*}/../.." && pwd -P)"
TOOLS_DIR="$REPO_ROOT/tools/build"
BOARD_STOCK_DIR="$REPO_ROOT/br-external/board/ad5m/stock"

OUT_DIR="$REPO_ROOT/build/stock-os/bootchain"
BOOT0_SRC="${BOOT0_SRC:-$REPO_ROOT/downloads/boot0-src.tar.gz}"
UBOOT_SRC="${UBOOT_SRC:-$REPO_ROOT/downloads/uboot-src.zip}"
OPTEE_SRC="${OPTEE_SRC:-$REPO_ROOT/downloads/optee-src.tar.gz}"
BOOT_RESOURCE_DIR="${BOOT_RESOURCE_DIR:-$REPO_ROOT/build/stock-os/boot-resource-input}"

# Probe vendor/toolchains/, build/toolchains/, then primary worktree checkout.
_default_toolchain_prefix() {
    local _name="$1" _cand
    for _cand in "$REPO_ROOT/vendor/toolchains/${_name}" \
                 "$REPO_ROOT/build/toolchains/${_name}"; do
        [[ -x "${_cand}gcc" ]] && { printf '%s' "$_cand"; return 0; }
    done
    local _common _primary
    _common="$(git -C "$REPO_ROOT" rev-parse --git-common-dir 2>/dev/null || true)"
    if [[ -n "$_common" ]]; then
        _primary="$(cd "$REPO_ROOT" && cd "$_common" 2>/dev/null && pwd -P || true)"
        _primary="${_primary%/*}"
        if [[ -n "$_primary" && "$_primary" != "$REPO_ROOT" ]]; then
            for _cand in "$_primary/vendor/toolchains/${_name}" \
                         "$_primary/build/toolchains/${_name}"; do
                [[ -x "${_cand}gcc" ]] && { printf '%s' "$_cand"; return 0; }
            done
        fi
    fi
    printf '%s' "$REPO_ROOT/vendor/toolchains/${_name}"
}
GCC72_PREFIX="${GCC72_PREFIX:-$(_default_toolchain_prefix 'gcc-linaro-7.2.1-2017.11-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-')}"
GCC46_PREFIX="${GCC46_PREFIX:-$(_default_toolchain_prefix 'gcc-linaro-arm-linux-gnueabi-2012.02-20120222_linux/bin/arm-linux-gnueabi-')}"
GCC53_PREFIX="${GCC53_PREFIX:-$(_default_toolchain_prefix 'gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-')}"
unset -f _default_toolchain_prefix
BOOT0_COMMIT_LABEL="${BOOT0_COMMIT_LABEL:-}"

STOCK_LAYOUT=0
DRY_RUN=0

usage() {
    cat >&2 <<EOF
usage: $0 [OPTIONS]

Build all Phase 0 AD5M stock bootchain artifacts and emit a unified SHA256SUMS manifest.

Options:
  -o, --output-dir DIR        Output directory (default: build/stock-os/bootchain)
  --boot0-src PATH            Pinned boot0 source archive (.tar.gz)
  --uboot-src PATH            Pinned U-Boot source archive (.zip)
  --optee-src PATH            Pinned OP-TEE source archive (.tar.gz)
  --boot-resource-dir DIR     Input payload directory for boot-resource.part
  --gcc72-prefix PREFIX       Linaro GCC 7.2.1 cross prefix for boot0
  --gcc46-prefix PREFIX       GCC 4.6 cross prefix for boot0
  --gcc53-prefix PREFIX       Linaro GCC 5.3.1 cross prefix for U-Boot & OP-TEE
  --boot0-commit-label LABEL  Optional ASCII commit label for boot0 header
  --stock-layout              Pass --stock-layout to build-stock-boot-resource.py
  --dry-run                   Print planned stages and commands without executing
  -h, --help                  Show this help message
EOF
}

while (( $# > 0 )); do
    case "$1" in
        -o|--output-dir)
            (( $# >= 2 )) || { usage; exit 2; }
            case "$2" in
                -*) echo "error: $1 requires a value, not $2" >&2; usage; exit 2 ;;
            esac
            OUT_DIR="$2"
            shift 2
            ;;
        --output-dir=*)
            case "${1#*=}" in
                -*) echo "error: $1 requires a value, not ${1#*=}" >&2; usage; exit 2 ;;
            esac
            OUT_DIR="${1#*=}"
            shift
            ;;
        --boot0-src)
            (( $# >= 2 )) || { usage; exit 2; }
            case "$2" in
                -*) echo "error: $1 requires a value, not $2" >&2; usage; exit 2 ;;
            esac
            BOOT0_SRC="$2"
            shift 2
            ;;
        --boot0-src=*)
            case "${1#*=}" in
                -*) echo "error: $1 requires a value, not ${1#*=}" >&2; usage; exit 2 ;;
            esac
            BOOT0_SRC="${1#*=}"
            shift
            ;;
        --uboot-src)
            (( $# >= 2 )) || { usage; exit 2; }
            case "$2" in
                -*) echo "error: $1 requires a value, not $2" >&2; usage; exit 2 ;;
            esac
            UBOOT_SRC="$2"
            shift 2
            ;;
        --uboot-src=*)
            case "${1#*=}" in
                -*) echo "error: $1 requires a value, not ${1#*=}" >&2; usage; exit 2 ;;
            esac
            UBOOT_SRC="${1#*=}"
            shift
            ;;
        --optee-src)
            (( $# >= 2 )) || { usage; exit 2; }
            case "$2" in
                -*) echo "error: $1 requires a value, not $2" >&2; usage; exit 2 ;;
            esac
            OPTEE_SRC="$2"
            shift 2
            ;;
        --optee-src=*)
            case "${1#*=}" in
                -*) echo "error: $1 requires a value, not ${1#*=}" >&2; usage; exit 2 ;;
            esac
            OPTEE_SRC="${1#*=}"
            shift
            ;;
        --boot-resource-dir)
            (( $# >= 2 )) || { usage; exit 2; }
            case "$2" in
                -*) echo "error: $1 requires a value, not $2" >&2; usage; exit 2 ;;
            esac
            BOOT_RESOURCE_DIR="$2"
            shift 2
            ;;
        --boot-resource-dir=*)
            case "${1#*=}" in
                -*) echo "error: $1 requires a value, not ${1#*=}" >&2; usage; exit 2 ;;
            esac
            BOOT_RESOURCE_DIR="${1#*=}"
            shift
            ;;
        --gcc72-prefix)
            (( $# >= 2 )) || { usage; exit 2; }
            case "$2" in
                -*) echo "error: $1 requires a value, not $2" >&2; usage; exit 2 ;;
            esac
            GCC72_PREFIX="$2"
            shift 2
            ;;
        --gcc72-prefix=*)
            case "${1#*=}" in
                -*) echo "error: $1 requires a value, not ${1#*=}" >&2; usage; exit 2 ;;
            esac
            GCC72_PREFIX="${1#*=}"
            shift
            ;;
        --gcc46-prefix)
            (( $# >= 2 )) || { usage; exit 2; }
            case "$2" in
                -*) echo "error: $1 requires a value, not $2" >&2; usage; exit 2 ;;
            esac
            GCC46_PREFIX="$2"
            shift 2
            ;;
        --gcc46-prefix=*)
            case "${1#*=}" in
                -*) echo "error: $1 requires a value, not ${1#*=}" >&2; usage; exit 2 ;;
            esac
            GCC46_PREFIX="${1#*=}"
            shift
            ;;
        --gcc53-prefix)
            (( $# >= 2 )) || { usage; exit 2; }
            case "$2" in
                -*) echo "error: $1 requires a value, not $2" >&2; usage; exit 2 ;;
            esac
            GCC53_PREFIX="$2"
            shift 2
            ;;
        --gcc53-prefix=*)
            case "${1#*=}" in
                -*) echo "error: $1 requires a value, not ${1#*=}" >&2; usage; exit 2 ;;
            esac
            GCC53_PREFIX="${1#*=}"
            shift
            ;;
        --boot0-commit-label)
            (( $# >= 2 )) || { usage; exit 2; }
            case "$2" in
                -*) echo "error: $1 requires a value, not $2" >&2; usage; exit 2 ;;
            esac
            BOOT0_COMMIT_LABEL="$2"
            shift 2
            ;;
        --boot0-commit-label=*)
            case "${1#*=}" in
                -*) echo "error: $1 requires a value, not ${1#*=}" >&2; usage; exit 2 ;;
            esac
            BOOT0_COMMIT_LABEL="${1#*=}"
            shift
            ;;
        --stock-layout)
            STOCK_LAYOUT=1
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

for _var in OUT_DIR BOOT0_SRC UBOOT_SRC OPTEE_SRC BOOT_RESOURCE_DIR GCC72_PREFIX GCC46_PREFIX GCC53_PREFIX; do
    if [[ -z "${!_var}" ]]; then
        echo "error: $_var must not be empty" >&2
        usage
        exit 2
    fi
done
unset _var

run_stage() {
    local stage="$1"
    shift
    echo "[stage:${stage}] $*"
    if (( DRY_RUN == 0 )); then
        "$@"
    fi
}

BOARD_DATA_DIR="$OUT_DIR/board-data"
BOOT0_DIR="$OUT_DIR/boot0"
UBOOT_PRIMARY_DIR="$OUT_DIR/uboot-primary"
UBOOT_BACKUP_DIR="$OUT_DIR/uboot-backup"
OPTEE_DIR="$OUT_DIR/optee"

TOC1_PRIMARY_OUT="$OUT_DIR/sunxi-package.bin"
TOC1_BACKUP_OUT="$OUT_DIR/sunxi-package-backup.bin"
RESERVED_GPT_OUT="$OUT_DIR/reserved-gpt.bin"
BOOT_RESOURCE_OUT="$OUT_DIR/boot-resource.part"
MANIFEST_OUT="$OUT_DIR/SHA256SUMS"

if (( DRY_RUN == 0 )); then
    mkdir -p "$OUT_DIR"
fi

# Stage 1: Board data (DTBs + redundant U-Boot env.bin / env-redund.bin)
run_stage "board-data" \
    python3 "$TOOLS_DIR/build-stock-board-data.py" "$BOARD_DATA_DIR"

build_toc_backup_dtb() {
    local src="$1" raw_out="$2" pad_out="$3"
    python3 -c 'import subprocess, sys; from pathlib import Path; src, raw_out, pad_out = map(Path, sys.argv[1:4]); subprocess.run(["dtc", "-I", "dts", "-O", "dtb", "-o", str(raw_out), str(src)], check=True); data = raw_out.read_bytes(); assert len(data) <= 59392, "toc-backup.dtb exceeds 59,392 bytes"; pad_out.write_bytes(data.ljust(59392, b"\0"))' \
        "$src" "$raw_out" "$pad_out"
}

# Stage 2: Backup TOC DTB (padded to 59,392 bytes matching stock allocation)
run_stage "toc-backup-dtb" \
    build_toc_backup_dtb \
        "$BOARD_STOCK_DIR/toc-backup.dts" \
        "$BOARD_DATA_DIR/toc-backup.dtb" \
        "$BOARD_DATA_DIR/toc-backup-padded.dtb"

# Stage 3: boot0 SPL
boot0_cmd=("$TOOLS_DIR/build-stock-boot0.sh")
if [[ -n "$BOOT0_COMMIT_LABEL" ]]; then
    boot0_cmd+=(--commit-label "$BOOT0_COMMIT_LABEL")
fi
boot0_cmd+=("$BOOT0_SRC" "$GCC72_PREFIX" "$GCC46_PREFIX" "$BOOT0_DIR")
run_stage "boot0" "${boot0_cmd[@]}"

# Stage 4: U-Boot (2023 primary + 2025 backup)
run_stage "uboot-primary" \
    "$TOOLS_DIR/build-stock-uboot.sh" --profile 2023-primary "$UBOOT_SRC" "$GCC53_PREFIX" "$UBOOT_PRIMARY_DIR"

run_stage "uboot-backup" \
    "$TOOLS_DIR/build-stock-uboot.sh" --profile 2025-backup "$UBOOT_SRC" "$GCC53_PREFIX" "$UBOOT_BACKUP_DIR"

# Stage 5: OP-TEE secure monitor
run_stage "optee" \
    env "CROSS_COMPILE=$GCC53_PREFIX" "$TOOLS_DIR/build-stock-optee.sh" "$OPTEE_SRC" "$OPTEE_DIR"

# Stage 6: TOC1 sunxi-package containers (primary + backup)
run_stage "toc1-primary" \
    python3 "$TOOLS_DIR/pack-stock-toc1.py" \
        "$UBOOT_PRIMARY_DIR/u-boot.bin" \
        "$OPTEE_DIR/optee.bin" \
        "$BOARD_DATA_DIR/toc-padded.dtb" \
        "$TOC1_PRIMARY_OUT"

run_stage "toc1-backup" \
    python3 "$TOOLS_DIR/pack-stock-toc1.py" \
        "$UBOOT_BACKUP_DIR/u-boot.bin" \
        "$OPTEE_DIR/optee.bin" \
        "$BOARD_DATA_DIR/toc-backup-padded.dtb" \
        "$TOC1_BACKUP_OUT"

# Stage 7: 36-MiB reserved-gpt.bin (MBR + GPT + boot0 + sdmmc_arg + TOC1s + 20-MiB mirror)
run_stage "reserved-gpt" \
    python3 "$TOOLS_DIR/build-stock-reserved-gpt.py" \
        --boot0 "$BOOT0_DIR/boot0.bin" \
        --toc1-primary "$TOC1_PRIMARY_OUT" \
        --toc1-backup "$TOC1_BACKUP_OUT" \
        -o "$RESERVED_GPT_OUT"

# Stage 8: FAT16 p1 boot-resource.part
boot_res_cmd=(
    python3 "$TOOLS_DIR/build-stock-boot-resource.py"
    --input-dir "$BOOT_RESOURCE_DIR"
    -o "$BOOT_RESOURCE_OUT"
)
if (( STOCK_LAYOUT == 1 )); then
    boot_res_cmd+=(--stock-layout)
fi
run_stage "boot-resource" "${boot_res_cmd[@]}"

# Stage 9: Unified SHA256SUMS manifest
ARTIFACTS=(
    "board-data/sunxi.dtb"
    "board-data/toc-padded.dtb"
    "board-data/toc-backup-padded.dtb"
    "board-data/u-boot-control.dtb"
    "board-data/env.bin"
    "board-data/env-redund.bin"
    "boot0/boot0.bin"
    "uboot-primary/u-boot.bin"
    "uboot-backup/u-boot.bin"
    "optee/optee.bin"
    "sunxi-package.bin"
    "sunxi-package-backup.bin"
    "reserved-gpt.bin"
    "boot-resource.part"
)

if (( DRY_RUN == 1 )); then
    echo "[stage:manifest] sha256sum (${#ARTIFACTS[@]} artifacts) > $MANIFEST_OUT"
    exit 0
fi

echo "[stage:manifest] writing $MANIFEST_OUT"
(
    cd "$OUT_DIR"
    sha256_files "${ARTIFACTS[@]}" > "$MANIFEST_OUT"
)
echo "Bootchain build complete: $MANIFEST_OUT"
