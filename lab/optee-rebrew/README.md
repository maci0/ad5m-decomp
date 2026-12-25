# Stock T113 OP-TEE reconstruction with Rebrew

Rebrew workspace for Allwinner T113 (`sun8iw20p1`) stock `optee.bin` (`300,248 B`, SHA-256 `7ccd7a54ae2142f68d6bac60e3e2b36ccbfa2ec677aa6ce84342cc6f1b821c99`), wrapped at `0x41b00000` as ARM32 Thumb-2 ELF (`arch = "arm32-thumb"`).

Catalogs 54 vendor functions across 10 TUs via thin `#include` wrappers in `src/optee/` pointing directly at `../../vendor/optee/` (no code duplication):
- 49 from `vendor/optee/vendor-ce-sid/` (SID/efuse, CE/SS hardware AES, keybox, hash, TA preprocess, SMC/DRM, CAN driver/SMC)
- 5 from `vendor/optee/vendor-ta-core/sunxi_utils.c` (`sunxi_utils.ta` pseudo-TA)

> **Dependencies:** [`DEPENDENCIES.md`](DEPENDENCIES.md) covers OP-TEE OS `3.7.0`, `libmpa`, `libtomcrypt`, `libutils`/`ldelf`, vendor services, and SRAM `standby.bin`.

## Reconstruction Metrics

| Metric | Value | Notes |
|---|---|---|
| **Whole-binary byte match (`optee.bin`)** | **300,248 / 300,248 B (100.00%)** | **`0` differing bytes** — SHA-256 `7ccd7a54ae2142f68d6bac60e3e2b36ccbfa2ec677aa6ce84342cc6f1b821c99` |
| **100% byte-identical sections** | **7 / 7 sections (0 diffs)** | `header`, `standby`, `.text`, `.rodata`, `.ARM.exidx`, `.ARM.extab`, `.data` — all **0 diffs** |
| **`.ARM.exidx` functions matched** | **1,229 / 1,229 (100.00%)** | Both size-matched AND exact-VA matched (`0` differing bytes / 9,832 B) |
| **`.text` byte match** | **180,224 / 180,224 B (100.00%)** | **`0` differing bytes** |
| **`.rodata` byte match** | **73,968 / 73,968 B (100.00%)** | **`0` differing bytes** |
| **Source-only TOC1 (`sunxi-package*.bin`)** | **1,343,488 / 1,343,488 B (100.00%)** | **`0` differing bytes** (`9345c28b…` & `8f6d7336…`) |
| **Rebrew cataloged vendor functions** | **54 functions (7,268 B, 10 TUs)** | `rebrew test --all --no-promote`: **54 / 54 clean** |
| **Dual-build determinism** | **Pass (`0` warnings under `WARNS=3`)** | Reference-free dual clean builds `cmp -s` exit 0 (`7ccd7a54…`) |
| **Toolchain** | **Linaro GCC 5.3.1 (`2016.05`)** | `arm-linux-gnueabi`, Thumb-2 carrier / ARM standby |

## Setup

Run from repository root:

### 1. Host Prerequisites & `rebrew` (`>= 6.147.0`)
Requires `arch = "arm32-thumb"`, POSIX rooted `-I`, `-isystem`/`-include` rewriting (`maci0/rebrew` PR #99), and Python packages (`pyelftools`, `cryptography`, `pycryptodome`):

```bash
sudo apt-get update && sudo apt-get install -y \
  python3 python3-pyelftools python3-cryptography python3-pycryptodome make patch curl tar xz-utils git
pipx install "git+https://github.com/maci0/rebrew.git"
rebrew --version   # expect >= 6.147.0
```

### 2. Linaro GCC 5.3.1 (`2016.05`)
[`rebrew-project.toml`](rebrew-project.toml) and [`tools/build/build-stock-optee.sh`](../../tools/build/build-stock-optee.sh) default to gitignored `vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/`:

```bash
mkdir -p vendor/toolchains
curl -fSL -o vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz \
  https://releases.linaro.org/components/toolchain/binaries/5.3-2016.05/arm-linux-gnueabi/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz
echo "77cccd433d680251c8b9bfa01890cb6921548513a39fac35c1f4b9f0a47e5aa4  vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz" | sha256sum -c -
tar -xf vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz -C vendor/toolchains/

# Absolute host_path required by rebrew
TOOLCHAIN_BIN="$PWD/vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin"
sed -i "s|^host_path = .*|host_path = \"$TOOLCHAIN_BIN\"|" lab/optee-rebrew/toolchains/linaro-arm-5.3.1.toml
```

### 3. Upstream `optee_os` `3.7.0` & Full Carrier Build
[`build-stock-optee.sh`](../../tools/build/build-stock-optee.sh) verifies commit tarball `a2fa5018cb595a9cd9ab62e82c7485ca57a62084` (tag `3.7.0`, archive root `optee_os-a2fa5018cb595a9cd9ab62e82c7485ca57a62084/`), applies `vendor/optee/stock-patches/` + vendor sources (never flashing), and generates headers in `build/optee-carrier/stage4-a/build/include/generated/conf.h` needed by Rebrew:

```bash
mkdir -p build/optee-carrier
curl -fSL -o build/optee-carrier/optee_os-3.7.0.tar.gz \
  https://codeload.github.com/OP-TEE/optee_os/tar.gz/a2fa5018cb595a9cd9ab62e82c7485ca57a62084
echo "1662d74cd682ebfe1d52b3ced8a61c2d490a12a011b9c4255a73bd6b460e1b58  build/optee-carrier/optee_os-3.7.0.tar.gz" | sha256sum -c -

# Set OPTEE_STOCK_METADATA=1 for 0-diff byte-identical stock output; append optional [/path/to/optee.bin] to compare
OPTEE_STOCK_METADATA=1 ./tools/build/build-stock-optee.sh \
  build/optee-carrier/optee_os-3.7.0.tar.gz \
  build/optee-carrier/stage4-a
```

### 4. Obtain & Wrap Stock `optee.bin` (Verification Only)
Never commit stock `optee.bin` (`300,248 B`, SHA-256 `7ccd7a54ae2142f68d6bac60e3e2b36ccbfa2ec677aa6ce84342cc6f1b821c99`) or `standby.bin` (`8,400 B`, SHA-256 `4b3d43d353d9419e107d556a2e4ded905ad658a59816ae0c18097b8b67decdca`). Obtain from `maci0/reforge-dsp-inputs`, stock eMMC/`golden.img.gz` (`python3 tools/recovery/extract-stock-boot.py tools/recovery/golden.img.gz build/stock-boot-reference`), or [`maci0/ff5adm-fw-archive`](https://github.com/maci0/ff5adm-fw-archive), then verify and wrap into `original/optee-rebrew/stock-optee.elf` (`.text` @ `0x41b00000`):

```bash
echo "7ccd7a54ae2142f68d6bac60e3e2b36ccbfa2ec677aa6ce84342cc6f1b821c99  /path/to/optee.bin" | sha256sum -c -
python3 lab/optee-rebrew/wrap-stock-optee.py /path/to/optee.bin
```

### 5. Verify with Rebrew & 0-Diff Carrier Check
From `lab/optee-rebrew/`:

```bash
export REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains"
rebrew toolchain status linaro-arm-5.3.1 --json
rebrew doctor --json
rebrew test --all --no-promote

# Individual disassembly / diff (bit 0 selects Thumb)
rebrew binary asm show 0x41b2d8c7 --size 20
rebrew test src/optee/sunxi_can_drv.c --no-promote
rebrew test src/optee/sunxi_utils.c --no-promote
rebrew diff src/optee/sunxi_utils.c

# 0-diff full carrier verification (never flashes)
OPTEE_STOCK_METADATA=1 ../../tools/build/build-stock-optee.sh \
  ../../build/optee-carrier/optee_os-3.7.0.tar.gz \
  ../../build/optee-carrier/stage4-verify \
  /path/to/optee.bin
cmp -s ../../build/optee-carrier/stage4-verify/artifacts/optee.bin /path/to/optee.bin && echo "0-diff byte-identical!"
```

Omit `--no-promote` to write verified statuses and digests back to `rebrew-functions.toml`.
