#!/usr/bin/env bash
# tools/setup.sh: Reproducible workspace setup for maci0/ad5m-decomp.
#
# Subcommands:
#   all                  Initialize shallow submodules, stage Qt 4.8.6 headers, and check environment (default)
#   submodules           Sync & shallow-checkout all pinned third_party/ Git submodules
#   qt                   Generate build/upstream-libs/qt-4.8.6/include from third_party/qt via syncqt + qconfig.h
#   toolchains [GROUP]   Download, checksum-verify, and extract cross-toolchains
#                        GROUP: all (default), labs (mcu+firmwareexe+optee), mcu, firmwareexe, optee, bootchain
#   tools                Install missing Python tools (rebrew/pytest) into .venv/
#   check                Print environment, submodule, header, and toolchain readiness summary

set -euo pipefail

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$REPO_ROOT"

FORCE="${FORCE:-0}"
KEEP_TARBALLS="${KEEP_TARBALLS:-0}"

# In a git worktree, .venv/build/toolchains live in the primary checkout.
PRIMARY_ROOT=""
if _common_dir="$(git -C "$REPO_ROOT" rev-parse --git-common-dir 2>/dev/null)"; then
  PRIMARY_ROOT="$(dirname "$(cd "$REPO_ROOT" && cd "$_common_dir" 2>/dev/null && pwd)")"
fi
[ -n "$PRIMARY_ROOT" ] && [ "$PRIMARY_ROOT" = "$REPO_ROOT" ] && PRIMARY_ROOT=""

primary_venv_bin() {
  if [ -n "$PRIMARY_ROOT" ] && [ -x "$PRIMARY_ROOT/.venv/bin/$1" ]; then
    printf '%s\n' "$PRIMARY_ROOT/.venv/bin/$1"
  elif [ -x "$REPO_ROOT/../rebrew/.venv/bin/$1" ]; then
    printf '%s\n' "$REPO_ROOT/../rebrew/.venv/bin/$1"
  else
    return 1
  fi
}

log()  { printf '\033[1;34m[setup]\033[0m %s\n' "$*"; }
ok()   { printf '  \033[1;32m[OK]\033[0m   %s\n' "$*"; }
warn() { printf '  \033[1;33m[MISS]\033[0m %s\n' "$*"; }
die()  { printf '\033[1;31m[ERR]\033[0m  %s\n' "$*" >&2; exit 1; }

setup_submodules() {
  log "Syncing and initializing pinned shallow submodules in third_party/..."
  git submodule sync --recursive
  if ! git submodule update --init --depth 1; then
    warn "Shallow submodule update hit a non-tip commit on one or more remotes; retrying without --depth 1..."
    git submodule update --init
  fi
  ok "Submodules initialized ($(git submodule status | wc -l) entries)."
}

setup_qt() {
  local qt_src="$REPO_ROOT/third_party/qt"
  local qt_out="$REPO_ROOT/build/upstream-libs/qt-4.8.6"
  local qconfig_inc="$qt_out/include/QtCore/qconfig.h"

  if [ ! -x "$qt_src/bin/syncqt" ]; then
    die "third_party/qt submodule is not initialized. Run '$0 submodules' first."
  fi
  command -v perl >/dev/null 2>&1 || die "perl is required to run third_party/qt/bin/syncqt."

  if [ "$FORCE" != "1" ] && [ -f "$qt_out/include/QtCore/QString" ] && [ -f "$qconfig_inc" ]; then
    ok "Qt 4.8.6 headers already staged at build/upstream-libs/qt-4.8.6/include (pass FORCE=1 to regenerate)."
    return 0
  fi

  log "Staging Qt 4.8.6 headers into build/upstream-libs/qt-4.8.6/include via syncqt..."
  mkdir -p "$qt_out"
  QTDIR="$qt_src" perl "$qt_src/bin/syncqt" -outdir "$qt_out" -quiet

  # Write stock AD5M ARMv7 Qt/Embedded (QWS) configuration header.
  # Kept in build/ so the third_party/qt submodule working tree stays completely clean.
  mkdir -p "$qt_out/include/QtCore"
  cat <<'EOF' > "$qconfig_inc"
#ifndef QT_ARCH_ARM
#define QT_ARCH_ARM
#endif
#ifndef Q_WS_QWS
#define Q_WS_QWS
#endif
#ifndef QT_NO_DEBUG
#define QT_NO_DEBUG
#endif
#define QT_BUILD_KEY "arm linux g++-4 full-config"
#define QT_EDITION QT_EDITION_OPENSOURCE
#define QT_POINTER_SIZE 4
#define Q_BYTE_ORDER Q_LITTLE_ENDIAN
#define QT_LARGEFILE_SUPPORT 64
#define QT_VISIBILITY_AVAILABLE
#define QT_SHARED
EOF

  if [ -d "$qt_out/src/corelib/global" ]; then
    cp "$qconfig_inc" "$qt_out/src/corelib/global/qconfig.h"
  fi
  ok "Qt 4.8.6 headers and qconfig.h staged at build/upstream-libs/qt-4.8.6/include."
}

verify_checksum() {
  # Portable checksum: GNU coreutils (sha256sum/md5sum) on Linux,
  # Perl shasum / md5 on macOS (no GNU *sum binaries by default).
  local type="$1" expected="$2" file="$3"
  if [ "$type" = "sha256" ]; then
    if command -v sha256sum >/dev/null 2>&1; then
      echo "$expected  $file" | sha256sum -c - >/dev/null
    elif command -v shasum >/dev/null 2>&1; then
      echo "$expected  $file" | shasum -a 256 -c - >/dev/null
    else
      die "sha256sum or shasum is required to verify $file"
    fi
  else
    if command -v md5sum >/dev/null 2>&1; then
      echo "$expected  $file" | md5sum -c - >/dev/null
    elif command -v md5 >/dev/null 2>&1; then
      [ "$expected" = "$(md5 -q "$file")" ]
    else
      # No MD5 tool (macOS always ships md5): refuse rather than skip.
      die "md5sum or md5 is required to verify $file"
    fi
  fi
}

link_primary_vendor_toolchains() {
  # Worktree: vendor/toolchains (gitignored) is not linked by
  # tools/link-worktree-build.py (only build/, original/, .venv), yet
  # lab/*/toolchains/*.toml host_path is relative to the worktree, so
  # rebrew cannot find the primary checkout's Linaro toolchains.
  if [ -n "$PRIMARY_ROOT" ] && [ ! -e "$REPO_ROOT/vendor/toolchains" ] && [ ! -L "$REPO_ROOT/vendor/toolchains" ] && [ -d "$PRIMARY_ROOT/vendor/toolchains" ]; then
    ln -s "$PRIMARY_ROOT/vendor/toolchains" "$REPO_ROOT/vendor/toolchains" || true
  fi
}

install_tarball_toolchain() {
  local name="$1"
  local dest_parent="$2"
  local dest_dir="$3"
  local probe_bin="$4"
  local url="$5"
  local checksum_type="$6"
  local checksum_val="$7"
  local archive_name
  archive_name="$(basename "$url")"
  local archive_path="$dest_parent/$archive_name"

  if [ "$FORCE" != "1" ] && [ -x "$dest_dir/$probe_bin" ]; then
    ok "$name already installed at ${dest_dir#"$REPO_ROOT/"}"
    return 0
  fi

  # In a worktree, vendor/toolchains is not symlinked from the primary
  # checkout (unlike build/, see tools/link-worktree-build.py), but
  # check_env and the release tests already resolve the primary copy.
  # Reuse it instead of downloading a second multi-GB toolchain per lane.
  if [ "$FORCE" != "1" ] && [ -n "$PRIMARY_ROOT" ]; then
    local primary_dest="$PRIMARY_ROOT${dest_dir#"$REPO_ROOT"}"
    if [ -x "$primary_dest/$probe_bin" ]; then
      ok "$name already installed at ${primary_dest#"$PRIMARY_ROOT/"} (primary checkout, shared with worktree)"
      return 0
    fi
  fi

  command -v curl >/dev/null 2>&1 || die "curl is required to download toolchains."
  mkdir -p "$dest_parent"

  log "Downloading $name..."
  curl -fSL -o "$archive_path" "$url"

  case "$checksum_type" in
    sha256)
      verify_checksum sha256 "$checksum_val" "$archive_path" \
        || die "SHA-256 mismatch for $archive_name"
      ;;
    md5)
      verify_checksum md5 "$checksum_val" "$archive_path" \
        || die "MD5 mismatch for $archive_name"
      ;;
    none)
      ;;
    *)
      die "Unsupported checksum type: $checksum_type"
      ;;
  esac

  log "Extracting $archive_name into ${dest_parent#"$REPO_ROOT/"}..."
  case "$archive_name" in
    *.tar.xz)  tar -xJf "$archive_path" -C "$dest_parent" ;;
    *.tar.bz2) tar -xjf "$archive_path" -C "$dest_parent" ;;
    *.tar.gz)  tar -xzf "$archive_path" -C "$dest_parent" ;;
    *)         die "Unsupported archive format: $archive_name" ;;
  esac

  if [ "$KEEP_TARBALLS" != "1" ]; then
    rm -f "$archive_path"
  fi

  [ -x "$dest_dir/$probe_bin" ] || die "Expected binary not found after extraction: $dest_dir/$probe_bin"
  ok "$name installed at ${dest_dir#"$REPO_ROOT/"}"
}

setup_toolchains() {
  local group="${1:-all}"
  case "$group" in
    all|labs|mcu|firmwareexe|optee|bootchain) ;;
    *) die "Unknown toolchain group '$group' (expected: all, labs, mcu, firmwareexe, optee, bootchain)" ;;
  esac

  if [ "$group" = "all" ] || [ "$group" = "labs" ] || [ "$group" = "mcu" ]; then
    install_tarball_toolchain \
      "GNU Arm Embedded 10.3-2021.10 (MCU)" \
      "$REPO_ROOT/build/toolchains" \
      "$REPO_ROOT/build/toolchains/gcc-arm-none-eabi-10.3-2021.10" \
      "bin/arm-none-eabi-gcc" \
      "https://developer.arm.com/-/media/Files/downloads/gnu-rm/10.3-2021.10/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2" \
      "sha256" \
      "97dbb4f019ad1650b732faffcc881689cedc14e2b7ee863d390e0a41ef16c9a3"
  fi

  if [ "$group" = "all" ] || [ "$group" = "labs" ] || [ "$group" = "firmwareexe" ]; then
    install_tarball_toolchain \
      "Linaro GCC 4.9.4 (firmwareExe)" \
      "$REPO_ROOT/build/toolchains" \
      "$REPO_ROOT/build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi" \
      "bin/arm-linux-gnueabi-g++" \
      "https://mirror.twds.com.tw/armbian-dl/_toolchain/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz" \
      "md5" \
      "7d409a976ac5bb68fe52b9c1dc503734"
  fi

  if [ "$group" = "all" ] || [ "$group" = "labs" ] || [ "$group" = "optee" ] || [ "$group" = "bootchain" ]; then
    install_tarball_toolchain \
      "Linaro GCC 5.3.1 (OP-TEE / Kernel / Rootfs)" \
      "$REPO_ROOT/vendor/toolchains" \
      "$REPO_ROOT/vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi" \
      "bin/arm-linux-gnueabi-gcc" \
      "https://releases.linaro.org/components/toolchain/binaries/5.3-2016.05/arm-linux-gnueabi/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz" \
      "sha256" \
      "77cccd433d680251c8b9bfa01890cb6921548513a39fac35c1f4b9f0a47e5aa4"
  fi

  if [ "$group" = "all" ] || [ "$group" = "bootchain" ]; then
    install_tarball_toolchain \
      "Linaro GCC 7.2.1 (boot0 / U-Boot)" \
      "$REPO_ROOT/vendor/toolchains" \
      "$REPO_ROOT/vendor/toolchains/gcc-linaro-7.2.1-2017.11-x86_64_arm-linux-gnueabi" \
      "bin/arm-linux-gnueabi-gcc" \
      "https://releases.linaro.org/components/toolchain/binaries/7.2-2017.11/arm-linux-gnueabi/gcc-linaro-7.2.1-2017.11-x86_64_arm-linux-gnueabi.tar.xz" \
      "none" \
      ""
    install_tarball_toolchain \
      "Linaro GCC 4.6.3 (boot0 chip-ID unit)" \
      "$REPO_ROOT/vendor/toolchains" \
      "$REPO_ROOT/vendor/toolchains/gcc-linaro-arm-linux-gnueabi-2012.02-20120222_linux" \
      "bin/arm-linux-gnueabi-gcc" \
      "https://releases.linaro.org/archive/12.02/components/toolchain/binaries/gcc-linaro-arm-linux-gnueabi-2012.02-20120222_linux.tar.bz2" \
      "none" \
      ""
  fi
}

setup_python_tools() {
  local venv_dir="$REPO_ROOT/.venv"
  # In a worktree link primary .venv when missing locally so Makefile
  # (local .venv or PATH only) finds pytest/rebrew without setup-tools.
  if [ ! -e "$venv_dir" ] && [ -n "$PRIMARY_ROOT" ] && [ -d "$PRIMARY_ROOT/.venv" ]; then
    ln -s "$PRIMARY_ROOT/.venv" "$venv_dir" || true
  fi
  local need_rebrew=0
  local need_pytest=0

  if command -v rebrew >/dev/null 2>&1 || \
     [ -x "$venv_dir/bin/rebrew" ] || \
     primary_venv_bin rebrew >/dev/null 2>&1; then
    ok "rebrew CLI already available"
  else
    need_rebrew=1
  fi

  if command -v pytest >/dev/null 2>&1 || \
     [ -x "$venv_dir/bin/pytest" ] || \
     primary_venv_bin pytest >/dev/null 2>&1 || \
     python3 -m pytest --version >/dev/null 2>&1; then
    ok "pytest already available"
  else
    need_pytest=1
  fi

  if [ "$need_rebrew" -eq 0 ] && [ "$need_pytest" -eq 0 ]; then
    return 0
  fi

  local pkgs=()
  [ "$need_rebrew" -eq 1 ] && pkgs+=("rebrew")
  [ "$need_pytest" -eq 1 ] && pkgs+=("pytest")

  log "Installing missing Python tools (${pkgs[*]}) into .venv/..."
  if command -v uv >/dev/null 2>&1; then
    [ -d "$venv_dir" ] || uv venv "$venv_dir"
    uv pip install --python "$venv_dir/bin/python" "${pkgs[@]}"
  else
    [ -d "$venv_dir" ] || python3 -m venv "$venv_dir"
    "$venv_dir/bin/pip" install --upgrade "${pkgs[@]}"
  fi
  ok "Installed ${pkgs[*]} into .venv/"
}

check_env() {
  # Read-only: must not create vendor/toolchains symlink (setup does).
  # Toolchain probe below already falls back to PRIMARY_ROOT copy.
  log "Checking workspace readiness..."
  local missing_tc=0

  for tool in git python3 perl curl tar; do
    if command -v "$tool" >/dev/null 2>&1; then
      ok "host tool: $tool"
    else
      warn "host tool missing: $tool"
    fi
  done

  if command -v pytest >/dev/null 2>&1 || [ -x "$REPO_ROOT/.venv/bin/pytest" ] || primary_venv_bin pytest >/dev/null 2>&1 || python3 -m pytest --version >/dev/null 2>&1; then
    ok "host tool: pytest"
  else
    warn "host tool missing: pytest (run: make setup-tools)"
  fi

  if command -v qemu-arm >/dev/null 2>&1; then
    ok "host tool: qemu-arm"
  else
    warn "host tool missing: qemu-arm (OP-TEE guest tests will skip)"
  fi

  if command -v rebrew >/dev/null 2>&1; then
    ok "rebrew CLI: $(command -v rebrew)"
  elif [ -x "$REPO_ROOT/.venv/bin/rebrew" ]; then
    ok "rebrew CLI (local venv): $REPO_ROOT/.venv/bin/rebrew"
  elif _pvb="$(primary_venv_bin rebrew 2>/dev/null)" && [ -n "$_pvb" ]; then
    ok "rebrew CLI (venv): $_pvb"
  else
    warn "rebrew CLI not installed (run: make setup-tools)"
  fi

  local uninit drifted
  uninit="$(git submodule status | grep -c '^-' || true)"
  drifted="$(git submodule status | grep '^+' || true)"
  if [ "$uninit" -eq 0 ] && [ -z "$drifted" ]; then
    ok "third_party/ submodules: all $(git submodule status | wc -l) initialized at pinned commits"
  elif [ "$uninit" -ne 0 ]; then
    warn "third_party/ submodules: $uninit uninitialized (run: make setup-submodules)"
  else
    warn "third_party/ submodules drifted from pinned gitlinks (run: make setup-submodules):"
    printf '%s\n' "$drifted" | sed 's/^/    /'
  fi

  if [ -f "$REPO_ROOT/build/upstream-libs/qt-4.8.6/include/QtCore/QString" ] && \
     [ -f "$REPO_ROOT/build/upstream-libs/qt-4.8.6/include/QtCore/qconfig.h" ]; then
    ok "Qt 4.8.6 headers staged: build/upstream-libs/qt-4.8.6/include"
  elif [ -n "$PRIMARY_ROOT" ] && [ -f "$PRIMARY_ROOT/build/upstream-libs/qt-4.8.6/include/QtCore/QString" ] && \
     [ -f "$PRIMARY_ROOT/build/upstream-libs/qt-4.8.6/include/QtCore/qconfig.h" ]; then
    ok "Qt 4.8.6 headers staged: build/upstream-libs/qt-4.8.6/include (primary checkout)"
  else
    warn "Qt 4.8.6 headers not staged (run: make setup-qt)"
  fi

  local tc_checks=(
    "build/toolchains/gcc-arm-none-eabi-10.3-2021.10/bin/arm-none-eabi-gcc|MCU (arm-none-eabi 10.3.1)|labs"
    "build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-g++|firmwareExe (Linaro 4.9.4)|labs"
    "vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-gcc|OP-TEE / Kernel / Rootfs (Linaro 5.3.1)|labs"
    "vendor/toolchains/gcc-linaro-7.2.1-2017.11-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-gcc|boot0 / U-Boot (Linaro 7.2.1)|bootchain"
    "vendor/toolchains/gcc-linaro-arm-linux-gnueabi-2012.02-20120222_linux/bin/arm-linux-gnueabi-gcc|boot0 chip-ID (Linaro 4.6.3)|bootchain"
  )
  local missing_labs="" missing_bootchain=""
  for entry in "${tc_checks[@]}"; do
    local rel="${entry%%|*}"
    local rest="${entry#*|}"
    local label="${rest%%|*}"
    local group="${rest#*|}"
    if [ -x "$REPO_ROOT/$rel" ] || { [ -n "$PRIMARY_ROOT" ] && [ -x "$PRIMARY_ROOT/$rel" ]; }; then
      ok "toolchain: $label"
    else
      warn "toolchain missing: $label"
      missing_tc=$((missing_tc + 1))
      if [ "$group" = "bootchain" ]; then
        missing_bootchain=1
      else
        missing_labs=1
      fi
    fi
  done

  if [ -n "$missing_labs" ]; then
    log "Tip: run 'make setup-toolchains-labs' to fetch the missing lab toolchains (MCU / firmwareExe / OP-TEE)."
  fi
  if [ -n "$missing_bootchain" ]; then
    log "Tip: run 'make setup-toolchains' to also fetch boot0/U-Boot toolchains (Linaro 7.2.1 & 4.6.3)."
  fi
}

cmd="${1:-all}"
shift || true

case "$cmd" in
  all)
    link_primary_vendor_toolchains
    setup_submodules
    setup_qt
    setup_toolchains "${TOOLCHAINS:-labs}"
    setup_python_tools
    check_env
    ;;
  submodules)
    setup_submodules
    ;;
  qt)
    setup_qt
    ;;
  toolchains)
    link_primary_vendor_toolchains
    setup_toolchains "${1:-all}"
    ;;
  tools)
    setup_python_tools
    ;;
  check)
    check_env
    ;;
  -h|--help|help)
    sed -n '2,11p' "$REPO_ROOT/tools/setup.sh"
    ;;
  *)
    die "Unknown command '$cmd'. Use: all, submodules, qt, toolchains [GROUP], tools, check"
    ;;
esac
