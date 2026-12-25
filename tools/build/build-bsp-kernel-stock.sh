#!/usr/bin/env bash
# Reconstruct the original kernel and modules from pinned source; never flash.
set -euo pipefail
if (( $# < 4 || $# > 5 )); then
    echo "usage: STOCK_UIMAGE=/original/uImage $0 KERNEL_SOURCE_TAR WIFI_SOURCE_TAR STOCK_IMAGE STOCK_WIFI_MODULE [OUTPUT_DIR]" >&2
    exit 2
fi
repo=$(cd "$(dirname "$0")/../.." && pwd)
# Portable realpath (GNU realpath -m absent on macOS/BusyBox); handles new OUTPUT_DIR.
abs_path() {
    python3 -c 'import os,sys; print(os.path.realpath(sys.argv[1]))' "$1"
}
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
kernel_archive=$(abs_path "$1")
wifi_archive=$(abs_path "$2")
reference=$(abs_path "$3")
wifi_reference=$(abs_path "$4")
out_raw="${5:-${OUT:-$repo/build/bsp-kernel-rebuild-stock}}"
die() { echo "build-bsp-kernel-stock: $*" >&2; exit 1; }
[[ ! -e "$out_raw" && ! -L "$out_raw" ]] || die "Output directory must be new: $out_raw"
out=$(abs_path "$out_raw")
[[ ! -e "$out" && ! -L "$out" ]] || die "Output directory must be new: $out"
build_id_mode="${KERNEL_BUILD_ID_MODE:-link}"
kernel_build_id="${KERNEL_BUILD_ID:-07002ca89d308edcf17b1bdca56d38bc46972263}"
case "$build_id_mode" in
    link|natural|patch) ;;
    *) die "KERNEL_BUILD_ID_MODE must be one of: link, natural, patch (got: $build_id_mode)" ;;
esac
if [[ "$build_id_mode" == "link" ]]; then
    [[ "$kernel_build_id" =~ ^[0-9a-fA-F]{40}$ ]] || die "KERNEL_BUILD_ID must be 40 hex characters (got: $kernel_build_id)"
    # ${var,,} is bash 4+; tr keeps this working on macOS bash 3.2.
    kernel_build_id="$(printf '%s' "$kernel_build_id" | tr '[:upper:]' '[:lower:]')"
fi
[[ -n "${STOCK_UIMAGE:-}" ]] || die 'STOCK_UIMAGE must name the original uImage reference'
stock_uimage=$(abs_path "$STOCK_UIMAGE")
python3 - "$stock_uimage" <<'PYUREF'
import hashlib
from pathlib import Path
import sys
if hashlib.sha256(Path(sys.argv[1]).read_bytes()).hexdigest() != '13c17296c9ed34cff1c355dc717ab76803410bd872a495bdefaca07cdaf89c79':
    raise SystemExit('STOCK_UIMAGE SHA-256 does not match the original board reference')
PYUREF
command -v bwrap >/dev/null || die 'bubblewrap is required for the original virtual build paths'
python3 -c 'import elftools' || die 'pyelftools is required for module verification'
cross="${CROSS_COMPILE:-$repo/vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-}"
# Fall back to build/toolchains/ and primary worktree checkout; honor PATH-relative CROSS_COMPILE.
_cross_ok=0
if [[ -n "${CROSS_COMPILE:-}" ]] && { [[ -x "${cross}gcc" ]] || command -v "${cross}gcc" >/dev/null 2>&1; }; then _cross_ok=1; fi
if [[ "$_cross_ok" != "1" ]]; then
    _tc_suffix="gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-"
    _found=""
    for _cand in "$repo/build/toolchains/$_tc_suffix" "$repo/vendor/toolchains/$_tc_suffix"; do
        if [[ -x "${_cand}gcc" ]]; then _found="$_cand"; break; fi
    done
    if [[ -z "$_found" ]]; then
        _common_dir="$(git -C "$repo" rev-parse --git-common-dir 2>/dev/null || true)"
        if [[ -n "$_common_dir" ]]; then
            # Primary root is parent of <primary>/.git.
            if [[ "$_common_dir" == /* ]]; then _primary_root="$(dirname "$_common_dir")"; else _primary_root="$(dirname "$(cd "$repo" && cd "$_common_dir" && pwd)")"; fi
            for _cand in "$_primary_root/vendor/toolchains/$_tc_suffix" "$_primary_root/build/toolchains/$_tc_suffix"; do
                if [[ -x "${_cand}gcc" ]]; then _found="$_cand"; break; fi
            done
        fi
    fi
    if [[ -n "$_found" ]]; then cross="$_found"; fi
    unset _tc_suffix _found _cand _common_dir _primary_root
fi
unset _cross_ok
[[ -x "${cross}gcc" || -n "$(command -v "${cross}gcc" 2>/dev/null)" ]] || die 'install the pinned Linaro 5.3.1 toolchain first'
# Resolve bare/relative CROSS_COMPILE to absolute path for bwrap --ro-bind and sha256sum.
if [[ "$cross" != */* ]]; then
    _cross_gcc="$(command -v "${cross}gcc")"
    cross="$(dirname "$_cross_gcc")/$cross"
    unset _cross_gcc
elif [[ "$cross" != /* ]]; then
    cross="$repo/$cross"
fi
pins_lock="${PINS_LOCK:-$repo/pins.lock}"
tina_bsp_kernel="${TINA_BSP_KERNEL:-$repo/vendor/kernels/tina-bsp-kernel}"
# Factory paths exist only inside bwrap (embedded in stock __FILE__ strings); caller supplies via env.
stock_src="${STOCK_SRC_DIR:?set STOCK_SRC_DIR to the factory kernel source path}"
stock_out="${STOCK_OUT_DIR:?set STOCK_OUT_DIR to the factory kernel output path}"
wifi_src="${WIFI_SRC_DIR:?set WIFI_SRC_DIR to the earlier-checkout kernel source path}"
wifi_out="${WIFI_OUT_DIR:?set WIFI_OUT_DIR to the earlier-checkout kernel output path}"
# shortcut: use the vendor SDK toolchain layout until factory build metadata establishes its exact path.
stock_toolchain="${STOCK_TOOLCHAIN_DIR:?set STOCK_TOOLCHAIN_DIR to the factory toolchain path}"
patchdir="$repo/vendor/kernels/stock-patches"
mkdir -p "$(dirname "$out")"
python3 - "$pins_lock" "$tina_bsp_kernel" "$kernel_archive" "$wifi_archive" "$reference" "$wifi_reference" "$out" "$build_id_mode" "$stock_out" "$stock_toolchain" <<'PY'
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import tarfile
pins_lock, tina_bsp, kernel, wifi, reference, wifi_reference, out = map(Path, sys.argv[1:8])
build_id_mode, stock_out, stock_toolchain = sys.argv[8:11]
pins = {}
for line in pins_lock.read_text().splitlines():
    if line.strip() and not line.lstrip().startswith('#'):
        fields = line.split()
        if fields[0] in ('stock-kernel', 'stock-rtl8821cu', 'tina-bsp-kernel'):
            pins[fields[0]] = {'ref': fields[2], 'sha': fields[3], 'url': fields[4]}
def digest(path):
    # hashlib.file_digest is Python 3.11+; chunked read works on older python3.
    _h = hashlib.sha256()
    with path.open('rb') as stream:
        for _chunk in iter(lambda: stream.read(1 << 20), b''):
            _h.update(_chunk)
    return _h.hexdigest()
for name, path in (('stock-kernel', kernel), ('stock-rtl8821cu', wifi)):
    if digest(path) != pins[name]['sha']:
        raise SystemExit(f'{name}: source archive SHA-256 mismatch')
for path, expected in ((reference, '902f44fe517aedd9424fa14adbf4f7c6212f372cfed10b19d479044a53111fa6'),
                       (wifi_reference, '7c0a036726227752359556f8e109683d5ce836bb65ec64afd46bfb754d6afa69')):
    if digest(path) != expected:
        raise SystemExit(f'{path}: original reference SHA-256 mismatch')
def extract(archive, destination, expected_root):
    with tarfile.open(archive) as source:
        members = source.getmembers()
        if not members or any(m.name != expected_root and not m.name.startswith(expected_root + '/')
                              for m in members):
            raise ValueError('source archive root does not match its pinned revision')
        if any(m.isfile() and Path(m.name).suffix in {'.o', '.a', '.ko', '.bin', '.elf'}
               for m in members):
            raise ValueError('prebuilt target member in source archive')
        # Reject links/devices so older Python without tarfile filter='data' cannot escape destination.
        if any(m.issym() or m.islnk() or m.isdev() for m in members):
            raise ValueError('link/device member in source archive')
        try:
            source.extractall(destination, filter='data')
        except TypeError:
            source.extractall(destination)
    return destination / expected_root
out.mkdir()
src = extract(kernel, out, 'longan-t113-linux-5.4-' + pins['stock-kernel']['ref'])
src.rename(out / 'source-tree')
src = out / 'source-tree'
staging = src / 'drivers/staging'
driver = extract(wifi, staging, '8821cu-20210118-' + pins['stock-rtl8821cu']['ref'])
driver.rename(staging / 'rtl8821cu')
# These original driver revisions are present in the held, pinned BSP source.
backports = ['drivers/net/can/sunxi_can.c',
             'drivers/i2c/busses/i2c-sunxi.c', 'drivers/pwm/pwm-sunxi-group.c',
             'drivers/pwm/pwm-sunxi-group.h']
backport_hashes = {}
for name in backports:
    data = subprocess.check_output(['git', '-C', str(tina_bsp),
                                    'show', pins['tina-bsp-kernel']['sha'] + ':' + name], timeout=30)
    (src / name).write_bytes(data)
    backport_hashes[name] = hashlib.sha256(data).hexdigest()
(out / 'inputs.json').write_text(json.dumps({
    'source_pins': pins, 'source_backports': backport_hashes,
    'kernel_reference_sha256': digest(reference),
    'wifi_reference_sha256': digest(wifi_reference),
    'kernel_build_id_mode': build_id_mode,
    'target_objects_imported': False,
    'inferred_module_preprocessing': {'CONFIG_TCP_MD5SIG': 'y'},
    'inferred_output_directory': stock_out,
    'inferred_toolchain_directory': stock_toolchain,
}, indent=2) + '\n')
PY
src="$out/source-tree"
obj="$out/kernel"
mkdir "$obj" "$out/artifacts"
patch --batch --forward --fuzz=0 -s -p1 -d "$src/drivers/staging/rtl8821cu" < "$patchdir/rtl8821cu.patch"
patches=("$patchdir/0001-source-integration.patch" "$patchdir/0002-stock-display.patch"
         "$patchdir/0003-stock-gmac-spi.patch" "$patchdir/0004-stock-goodix-mmc.patch"
         "$patchdir/0005-stock-tail.patch" "$patchdir/0006-stock-can.patch")
for source_patch in "${patches[@]}"; do
    patch --batch --forward --fuzz=0 -s -p1 -d "$src" < "$source_patch"
done
sha256_files "$patchdir/rtl8821cu.patch" "${patches[@]}" > "$out/source-patches.sha256"
{
    "${cross}gcc" --version
    "${cross}ld" --version
    sha256_files "${cross}gcc" "${cross}ld" "$("${cross}gcc" -print-prog-name=cc1)"
} > "$out/toolchain.txt"
: > "$src/.scmversion"
printf '51\n' > "$obj/.version"
gzip -dc "$repo/docs/board-notes/stock-kernel-config-5.4.61.txt.gz" > "$obj/.config"
cp "$obj/.config" "$obj/.config.captured"
# The source, output and compiler paths exist only inside this private namespace.
namespace=(bwrap --ro-bind / / --dev /dev --proc /proc --bind /tmp /tmp
           --tmpfs /home --ro-bind "$HOME" "$HOME"
           --dir "$(dirname "$stock_src")" --bind "$src" "$stock_src"
           --dir "$(dirname "$stock_out")" --bind "$obj" "$stock_out"
           --dir "$(dirname "$wifi_src")" --bind "$src" "$wifi_src"
           --dir "$(dirname "$wifi_out")" --bind "$obj" "$wifi_out"
           --dir "$(dirname "$stock_toolchain")" --ro-bind "${cross%/bin/arm-linux-gnueabi-}" "$stock_toolchain"
           --bind "$out" "$out" --die-with-parent)
export SOURCE_DATE_EPOCH=1692776013
export KBUILD_BUILD_TIMESTAMP='Wed Aug 23 15:33:33 CST 2023'
export KBUILD_BUILD_USER=root KBUILD_BUILD_HOST=linux-virtual-machine KBUILD_BUILD_VERSION=52
cross="$stock_toolchain/bin/arm-linux-gnueabi-"
common=(HOSTCXX=/bin/false ARCH=arm "CROSS_COMPILE=$cross")
if [[ "$build_id_mode" == "link" ]]; then
    # Patch top-level Makefile only so arch/arm and decompressor LDFLAGS_vmlinux stay untouched.
    python3 - "$src/Makefile" "$kernel_build_id" <<'PYMK'
from pathlib import Path
import sys
makefile = Path(sys.argv[1])
bid = sys.argv[2]
text = makefile.read_text()
old = 'LDFLAGS_vmlinux += --build-id\n'
new = f'LDFLAGS_vmlinux += --build-id=0x{bid}\n'
if text.count(old) != 1:
    raise SystemExit('unexpected LDFLAGS_vmlinux += --build-id stanza in kernel Makefile')
makefile.write_text(text.replace(old, new, 1))
PYMK
fi
"${namespace[@]}" make -C "$stock_src" "O=$stock_out" "${common[@]}" olddefconfig > "$out/configure.log" 2>&1
cmp -s "$obj/.config.captured" "$obj/.config" || die "configuration differs from stock; inspect $obj/.config"
if ! "${namespace[@]}" make -C "$stock_src" "O=$stock_out" "${common[@]}" -j"${BUILD_JOBS:-8}" Image > "$out/kernel.log" 2>&1; then
    tail -40 "$out/kernel.log" >&2
    exit 1
fi
cp "$obj/arch/arm/boot/Image" "$out/artifacts/Image.source"
cp "$obj/vmlinux" "$obj/System.map" "$out/artifacts/"
cp "$obj/.config" "$out/artifacts/kernel.config"
python3 "$repo/tools/build/compare-stock-kernel.py" "$reference" "$out/artifacts/Image.source" "$out/kernel-source-comparison.json"
if [[ "$build_id_mode" == "patch" ]]; then
    # Legacy post-build metadata patch mode: preserve natural compiler/linker output.
    python3 "$repo/tools/build/patch-stock-kernel-build-id.py" "$out/artifacts/Image.source" "$out/artifacts/Image" > "$out/kernel-build-id-patch.json"
    cp "$out/artifacts/Image" "$obj/arch/arm/boot/Image"
else
    cp "$out/artifacts/Image.source" "$out/artifacts/Image"
    python3 - "$build_id_mode" "$kernel_build_id" "$out/artifacts/Image" "$out/kernel-build-id-patch.json" <<'PYMETA'
import hashlib, json, sys
from pathlib import Path
mode, bid, img_path, out_path = sys.argv[1:5]
data = Path(img_path).read_bytes()
op = ('link-time GNU build-ID (--build-id=0x...)' if mode == 'link'
      else 'natural GNU ld SHA-1 build-ID (--build-id)')
out_path = Path(out_path)
out_path.write_text(json.dumps({
    'operation': op,
    'mode': mode,
    'requested_build_id': bid if mode == 'link' else None,
    'post_build_patched_bytes': 0,
    'output_sha256': hashlib.sha256(data).hexdigest(),
    'output_bytes': len(data),
}, indent=2) + '\n')
PYMETA
fi
if ! "${namespace[@]}" make -C "$stock_src" "O=$stock_out" "${common[@]}" -j"${BUILD_JOBS:-8}" zImage > "$out/wrappers.log" 2>&1; then
    tail -40 "$out/wrappers.log" >&2
    exit 1
fi
cmp -s "$out/artifacts/Image" "$obj/arch/arm/boot/Image" || die 'zImage build regenerated the delivery Image'
cp "$obj/arch/arm/boot/zImage" "$out/artifacts/zImage"
cp "$obj/arch/arm/boot/compressed/vmlinux" "$out/artifacts/decompressor-vmlinux"
# The legacy header is non-executable metadata; its original timestamp is fixed here.
{
    gzip --version
    sha256_files "$repo/tools/build/stock-kernel-wrappers.py" "$repo/tools/build/patch-stock-kernel-build-id.py"
} > "$out/wrapper-tools.txt"
python3 "$repo/tools/build/stock-kernel-wrappers.py" pack "$out/artifacts/zImage" "$out/artifacts/uImage"
if [[ "$build_id_mode" == "natural" ]]; then
    python3 "$repo/tools/build/stock-kernel-wrappers.py" compare "$stock_uimage" "$out/artifacts/uImage" "$out/wrapper-comparison.json" || true
else
    python3 "$repo/tools/build/stock-kernel-wrappers.py" compare "$stock_uimage" "$out/artifacts/uImage" "$out/wrapper-comparison.json"
fi
# The earlier Wi-Fi build has a distinct, inferred header-declaration profile.
cp "$obj/.config.captured" "$obj/.config.module-expected"
"$src/scripts/config" --file "$obj/.config.module-expected" --enable TCP_MD5SIG
cp "$obj/.config.module-expected" "$obj/.config"
"${namespace[@]}" make -C "$wifi_src" "O=$wifi_out" "${common[@]}" olddefconfig > "$out/module-configure.log" 2>&1
cmp -s "$obj/.config.module-expected" "$obj/.config" || die 'unexpected module configuration changes'
# Wi-Fi's original module used this path/tuning and its own recovered build date.
if ! "${namespace[@]}" make -C "$wifi_src" "O=$wifi_out" "${common[@]}" \
    KCFLAGS=-mtune=cortex-a9 CONFIG_RTL8821CU=m CONFIG_PLATFORM_I386_PC=n \
    USER_EXTRA_CFLAGS='-DCONFIG_LITTLE_ENDIAN -DCONFIG_IOCTL_CFG80211 -DRTW_USE_CFG80211_STA_EVENT' \
    -j"${BUILD_JOBS:-8}" modules > "$out/modules.log" 2>&1; then
    tail -40 "$out/modules.log" >&2
    exit 1
fi
cp "$obj/.config" "$out/artifacts/module.config"
cp "$obj/drivers/staging/rtl8821cu/8821cu.ko" "$out/artifacts/8821cu.ko"
python3 "$repo/tools/build/compare-stock-module.py" "$wifi_reference" "$out/artifacts/8821cu.ko" "$out/wifi-comparison.json"
python3 "$repo/tools/build/compare-stock-kernel.py" "$reference" "$out/artifacts/Image" "$out/comparison.json"
python3 - "$out" "$build_id_mode" <<'PYREPORT'
import json
from pathlib import Path
import sys
out = Path(sys.argv[1])
mode = sys.argv[2]
kernel = json.loads((out / 'comparison.json').read_text())
wifi = json.loads((out / 'wifi-comparison.json').read_text())
source = json.loads((out / 'kernel-source-comparison.json').read_text())
patch = json.loads((out / 'kernel-build-id-patch.json').read_text())
wrappers = json.loads((out / 'wrapper-comparison.json').read_text())
print(json.dumps({'kernel_build_id_mode': mode,
                  'kernel_payload_equal': kernel['payload_equal'],
                  'kernel_full_file_equal': kernel['full_file_equal'],
                  'source_kernel_full_file_equal': source['full_file_equal'],
                  'natural_kernel_full_file_equal': source['full_file_equal'] if mode != 'link' else None,
                  'metadata_patch': patch,
                  'wrappers_full_file_equal': wrappers['full_file_equal'],
                  'wifi_static_equivalent': wifi['runtime_equivalent'],
                  'wifi_full_file_equal': wifi['full_file_equal'],
                  'artifacts': str(out / 'artifacts')}))
PYREPORT
