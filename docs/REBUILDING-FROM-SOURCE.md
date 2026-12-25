# Rebuilding the Official AD5M Firmware from Source

This guide walks from a fresh `ad5m-decomp` checkout to a complete, verified **7.8 GiB (`7,818,182,656` B / `15,269,888` sectors) sparse eMMC whole-disk image** for the FlashForge Adventurer 5M / 5M Pro (Allwinner T113-S3 / R528 / `sun8iw20`), plus verification of all four Rebrew decompilation labs.

> [!CAUTION]
> All build scripts in this repository are **host-only reconstruction recipes** and never write to flash or attached hardware. For USB/partition/FEL/MCU flashing procedures, hardware debug pinouts (UART/FEL/SWD), and unbrick recovery playbooks, see [`docs/FLASHING-AND-RECOVERY.md`](FLASHING-AND-RECOVERY.md). Physical flashing and on-hardware boot verification remain tracked in [`docs/board-notes/full-firmware-rebuild-tracker.md`](board-notes/full-firmware-rebuild-tracker.md).

![7.8 GiB eMMC & External N32G455 MCU Firmware Layout](assets/emmc-partition-map.svg)

---

## 1. Prerequisites & Toolchains

### 1.1 Host OS Packages (Ubuntu / Debian x86_64)

```bash
sudo apt-get update && sudo apt-get install -y \
  build-essential bc bison flex cpio curl file git patch rsync \
  tar bzip2 xz-utils unzip libssl-dev \
  device-tree-compiler u-boot-tools e2fsprogs bubblewrap \
  python3 python3-pip python3-venv python3-pyelftools python3-crypto \
  pipx docker.io
```

Install **Rebrew (`>= 6.147.0`)** (required for `lab/dsp-rebrew`, `lab/optee-rebrew`, `lab/firmwareexe-rebrew`, and `lab/mcu-rebrew`):

```bash
pipx install "git+https://github.com/maci0/rebrew.git"
rebrew --version   # expect >= 6.147.0
```

### 1.2 Cross-Compilation Toolchains

Toolchains are **never committed** to git. Stage them under the gitignored `vendor/toolchains/` or `build/toolchains/` directories shown below:

| Toolchain | Used By | Download URL | Checksum | Default Staging Path |
|---|---|---|---|---|
| **Linaro GCC 4.6.3** (`2012.02`) | `boot0` legacy chip-ID unit (`L0`) | [`gcc-linaro-arm-linux-gnueabi-2012.02-20120222_linux.tar.bz2`](https://releases.linaro.org/archive/12.02/components/toolchain/binaries/gcc-linaro-arm-linux-gnueabi-2012.02-20120222_linux.tar.bz2) | `arm-linux-gnueabi-gcc` SHA-256: `2a1337ee0a2b1151ec87a0ca974748c975c73342e68d598e5235c3fac3c5d9a8` *(verified automatically by `build-stock-boot0.sh`)* | `vendor/toolchains/gcc-linaro-arm-linux-gnueabi-2012.02-20120222_linux/` |
| **Linaro GCC 4.9.4** (`4.9-2017.01`) | `lab/firmwareexe-rebrew/` (`L4`) | [`gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz`](https://mirror.twds.com.tw/armbian-dl/_toolchain/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz) | Tarball MD5: `7d409a976ac5bb68fe52b9c1dc503734` | `build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi/` |
| **Linaro GCC 5.3.1** (`5.3-2016.05`) | OP-TEE (`L1`), Linux 5.4.61 + `rtl8821cu.ko` (`L2`), stock-ABI Buildroot rootfs (`L3`), `lab/optee-rebrew/` | [`gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz`](https://releases.linaro.org/components/toolchain/binaries/5.3-2016.05/arm-linux-gnueabi/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz) | Tarball SHA-256: `77cccd433d680251c8b9bfa01890cb6921548513a39fac35c1f4b9f0a47e5aa4` | `vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/` |
| **Linaro GCC 7.2.1** (`7.2-2017.11`) | `boot0` (`L0`), Primary 2023 & Backup 2025 U-Boot (`L1`) | [`gcc-linaro-7.2.1-2017.11-x86_64_arm-linux-gnueabi.tar.xz`](https://releases.linaro.org/components/toolchain/binaries/7.2-2017.11/arm-linux-gnueabi/gcc-linaro-7.2.1-2017.11-x86_64_arm-linux-gnueabi.tar.xz) | `arm-linux-gnueabi-gcc` SHA-256: `20280aed3a14ae280aa206c06aa888e1d9eac3c8023f493e529c9a66ffdcb0e0` *(verified automatically by `build-stock-boot0.sh`)* | `vendor/toolchains/gcc-linaro-7.2.1-2017.11-x86_64_arm-linux-gnueabi/` |
| **GNU Arm Embedded `10.3-2021.10`** (`gcc-arm-none-eabi`) | `lab/mcu-rebrew/` (`L4`, N32G455 Mainboard & Eboard) | [`gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2`](https://developer.arm.com/-/media/Files/downloads/gnu-rm/10.3-2021.10/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2) | Tarball SHA-256: `97dbb4f019ad1650b732faffcc881689cedc14e2b7ee863d390e0a41ef16c9a3` | `build/toolchains/gcc-arm-none-eabi-10.3-2021.10/` |
| **Cadence Xtensa XCC 14.04** (`RI-2020.4`, `aw_axi_cfg0`) | `p5` `dsp0.elf` / `dsp0.part` (`L2`) & `lab/dsp-rebrew/` | [`maci0/reforge-dsp-inputs` release `xtensa-xcc-14.04-aw_axi_cfg0`](https://github.com/maci0/reforge-dsp-inputs/releases/tag/xtensa-xcc-14.04-aw_axi_cfg0) | Docker image ID: `sha256:3764bd12e1d4d26147146decdc18ef744486e3550b13e9bb9bc006e953faa0d9` | Docker tag `reforge/xtensa-xcc:14.04-ri2020.4-aw_axi_cfg0` |
| **Keil MDK 5.29 ARMCC 5.06u6** (`build 750`, MDK-Lite via Wine) | `lab/eboard-iap-rebrew/` (`L4`, Factory 64-KiB Eboard IAP) | [`MDK529.EXE`](https://armkeil.blob.core.windows.net/eval/MDK529.EXE) *(pre-extracted Cortex-M subset in `ad5m-decomp-deps`)* | Subset tarball in `ad5m-decomp-deps/SHA256SUMS` | `build/toolchains/armcc-5.06u6/` |

Quick fetch & unpack example (from the repository root):

```bash
mkdir -p vendor/toolchains build/toolchains downloads

# Linaro 5.3.1 (OP-TEE, kernel, Wi-Fi module, rootfs)
curl -fSL -o downloads/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz \
  https://releases.linaro.org/components/toolchain/binaries/5.3-2016.05/arm-linux-gnueabi/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz
echo "77cccd433d680251c8b9bfa01890cb6921548513a39fac35c1f4b9f0a47e5aa4  downloads/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz" | sha256sum -c -
tar -xf downloads/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz -C vendor/toolchains/

# Linaro 7.2.1 (boot0 + U-Boot)
curl -fSL -o downloads/gcc-linaro-7.2.1-2017.11-x86_64_arm-linux-gnueabi.tar.xz \
  https://releases.linaro.org/components/toolchain/binaries/7.2-2017.11/arm-linux-gnueabi/gcc-linaro-7.2.1-2017.11-x86_64_arm-linux-gnueabi.tar.xz
tar -xf downloads/gcc-linaro-7.2.1-2017.11-x86_64_arm-linux-gnueabi.tar.xz -C vendor/toolchains/

# Linaro 4.6.3 (boot0 legacy chip-ID unit)
curl -fSL -o downloads/gcc-linaro-arm-linux-gnueabi-2012.02-20120222_linux.tar.bz2 \
  https://releases.linaro.org/archive/12.02/components/toolchain/binaries/gcc-linaro-arm-linux-gnueabi-2012.02-20120222_linux.tar.bz2
tar -xjf downloads/gcc-linaro-arm-linux-gnueabi-2012.02-20120222_linux.tar.bz2 -C vendor/toolchains/

# Linaro 4.9.4 (firmwareExe Rebrew lab)
curl -fSL -o downloads/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz \
  https://mirror.twds.com.tw/armbian-dl/_toolchain/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz
echo "7d409a976ac5bb68fe52b9c1dc503734  downloads/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz" | md5sum -c -
tar -xf downloads/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz -C build/toolchains/

# GNU Arm Embedded 10.3-2021.10 (MCU Rebrew lab)
curl -fSL -o downloads/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2 \
  https://developer.arm.com/-/media/Files/downloads/gnu-rm/10.3-2021.10/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2
echo "97dbb4f019ad1650b732faffcc881689cedc14e2b7ee863d390e0a41ef16c9a3  downloads/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2" | sha256sum -c -
tar -xjf downloads/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2 -C build/toolchains/

# Xtensa XCC 14.04 container (DSP0 build & Rebrew lab; requires access to maci0/reforge-dsp-inputs)
gh release download xtensa-xcc-14.04-aw_axi_cfg0 -R maci0/reforge-dsp-inputs -D build/toolchains
docker load -i build/toolchains/xtensa-xcc-14.04-aw_axi_cfg0.tar.gz
```

### 1.3 Pinned Upstream Source Archives

Every build script verifies the exact SHA-256 of its upstream source archive before extracting:

| Component | Upstream URL | Expected Archive SHA-256 | Suggested Local Path |
|---|---|---|---|
| `boot0` SPL base (`szemzoa/sun8iw20_spl`) | `https://codeload.github.com/szemzoa/sun8iw20_spl/tar.gz/aedc18e734ecc71262fb64f962f485a12e56981c` | `2cb993eb5218ec53c9f35f8aa2435cc9e3fbee5873203149b2159509e9ef775b` | `downloads/boot0-src.tar.gz` |
| U-Boot 2018.05 base (`CamelShoko/longan-t113-u-boot-2018`) | `https://codeload.github.com/CamelShoko/longan-t113-u-boot-2018/zip/fc662c13f3fde9d8bda1a2ad3fc53ff827f92576` | `d4233e9c0f3695b5adf2ec8bb385b9f0f8e4b2e87748704a22367511ecd8b0ec` | `downloads/uboot-src.zip` |
| OP-TEE OS `3.7.0` (`OP-TEE/optee_os`) | `https://codeload.github.com/OP-TEE/optee_os/tar.gz/a2fa5018cb595a9cd9ab62e82c7485ca57a62084` | `1662d74cd682ebfe1d52b3ced8a61c2d490a12a011b9c4255a73bd6b460e1b58` | `downloads/optee-src.tar.gz` |
| BSP Linux 5.4.61 base (`guanglun/longan-t113-linux-5.4`) | `https://codeload.github.com/guanglun/longan-t113-linux-5.4/tar.gz/d51ad00c047eccd5c88e807aedf56a5a25d9a155` | `2b85f5e3832c3ca2b6a00f179f7bccedeebdb6c6daf8ec087ac1dfeb22781b22` | `downloads/longan-t113-linux-5.4.tar.gz` |
| RTL8821CU Wi-Fi driver (`rugameuser/8821cu-20210118`) | `https://codeload.github.com/rugameuser/8821cu-20210118/tar.gz/b6ad883ea547cbd5d144e6218cc122bb4de4ffc4` | `583ff0e2436d221a76a43680d5fcec03e2d3316cc3019d070f62af7cacd948d3` | `downloads/8821cu-20210118.tar.gz` |
| Tina BSP Kernel (`iLotusK9/linux_kernel_aw_t113`, commit `349a0b9fe63a…`) | `https://github.com/iLotusK9/linux_kernel_aw_t113.git` | Commit `349a0b9fe63a03ea21198d104e5e9e01e7c068a6` | `vendor/kernels/tina-bsp-kernel/` |
| FreeRTOS DSP0 base (`pdscomp/oc-freertos-dsp-xt`) | `https://github.com/pdscomp/oc-freertos-dsp-xt.git` | Default branch checkout | `build/oc-freertos-dsp-xt/` |
| Buildroot `2026.08.2` | `https://gitlab.com/buildroot.org/buildroot.git` (tag `2026.08.2`) | Commit `cd8011d7c9965e1bcfc9c18d4272943f9c333b68` | `vendor/buildroot/` |

---

## 2. Obtaining Optional Verification Inputs

Stock binaries are **never committed** to `ad5m-decomp` and are **not** required to compile or assemble the source-built artifacts below. They are used only for **post-build `sha256sum`/`cmp` verification** or as the target ELF/BIN inputs for the Rebrew decompilation labs:

| Source Repository | Purpose | Required for Source Build? |
|---|---|---|
| [`maci0/ff5adm-fw-archive`](https://github.com/maci0/ff5adm-fw-archive) | Official FlashForge OTA releases (`blobs/stock/Adventurer5MPro-5.2.0.tgz`, etc.) used to extract stock `firmwareExe`, `Mainboard-20230831.bin`, `Eboard-20231012.hex`, `uImage`, `8821cu.ko`, and reference boot partitions for post-build verification | **No** for L0/L1/p1/p2/p3/p4/p5/p6/p7 builds; **Yes** for `build-bsp-kernel-stock.sh` reference comparison and Rebrew lab target extraction |
| [`maci0/reforge-dsp-inputs`](https://github.com/maci0/reforge-dsp-inputs) *(private)* | Distributes the Cadence Xtensa XCC 14.04 Docker container image (`xtensa-xcc-14.04-aw_axi_cfg0`) and stock `dsp0.elf`/`dsp0.part` verification references | **Yes** for Xtensa XCC compiler container (needed to compile `dsp0.elf`); reference `stock.elf`/`dsp0.part` are verification-only |

---

## 3. Step-by-Step Build Instructions (L0 → L4)

All commands below assume your working directory is the root of `ad5m-decomp`.

> [!TIP]
> **One-shot L0/L1/p1/p2/p3 orchestrator:** You can run `tools/build/build-stock-bootchain.sh --boot0-commit-label 5224261 --stock-layout -o build/stock-os/bootchain` (or add `--dry-run` first to inspect every command) to run steps 3.1 through 3.3 automatically. The individual commands are expanded below so every flag and output path is transparent.

### 3.1 Layer 0 & Layer 1 — Board Data, `boot0`, U-Boot (2023 & 2025), OP-TEE, TOC1, and `reserved-gpt.bin`

Export the cross-compiler prefixes once:

```bash
export GCC72_PREFIX="$PWD/vendor/toolchains/gcc-linaro-7.2.1-2017.11-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-"
export GCC46_PREFIX="$PWD/vendor/toolchains/gcc-linaro-arm-linux-gnueabi-2012.02-20120222_linux/bin/arm-linux-gnueabi-"
export GCC53_PREFIX="$PWD/vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-"
```

#### Step 1 — Compile Stock DTBs & U-Boot Environment (`p2`/`p3`)

```bash
python3 tools/build/build-stock-board-data.py build/stock-os/board-data

# Also compile the 59,392-byte backup TOC DTB (PWM7)
dtc -I dts -O dtb -o build/stock-os/board-data/toc-backup.dtb \
  br-external/board/ad5m/stock/toc-backup.dts
python3 -c "
from pathlib import Path
raw = Path('build/stock-os/board-data/toc-backup.dtb').read_bytes()
assert len(raw) <= 59392
Path('build/stock-os/board-data/toc-backup-padded.dtb').write_bytes(raw + b'\x00' * (59392 - len(raw)))
"
```

Outputs in `build/stock-os/board-data/`:
- `sunxi.dtb` (kernel DTB, `55,093 B`)
- `toc-padded.dtb` (primary TOC DTB, `59,392 B`, SHA-256 `2629b7fc…`)
- `toc-backup-padded.dtb` (backup TOC DTB, `59,392 B`, SHA-256 `9cc6dbe9…`)
- `u-boot-control.dtb` (`17,784 B`)
- `env.bin` & `env-redund.bin` (`1,048,576 B` each, SHA-256 `6c8985dc…`)

#### Step 2 — Build `boot0` SPL (`L0`, 49,152 B)

```bash
# Byte-identical packaging with explicit build-version label (SHA-256 f9397c28...)
# Omit --commit-label for natural archive-only mode (SHA-256 dcc60dce...)
tools/build/build-stock-boot0.sh \
  --commit-label 5224261 \
  downloads/boot0-src.tar.gz \
  "$GCC72_PREFIX" \
  "$GCC46_PREFIX" \
  build/stock-os/boot0
```

Output: `build/stock-os/boot0/boot0.bin` (`49,152 B`). Optionally pass a stock `boot0.bin` as the 4th positional argument before the output dir for automatic post-build byte verification.

#### Step 3 — Build Primary 2023 & Backup 2025 U-Boot (`L1`, 966,656 B each)

```bash
# Primary 2023 U-Boot (SHA-256 31aaa8a0...)
tools/build/build-stock-uboot.sh --profile 2023-primary \
  downloads/uboot-src.zip "$GCC72_PREFIX" build/stock-os/uboot-primary

# Backup April 2025 U-Boot (SHA-256 b3194065...)
tools/build/build-stock-uboot.sh --profile 2025-backup \
  downloads/uboot-src.zip "$GCC72_PREFIX" build/stock-os/uboot-backup
```

Outputs: `build/stock-os/uboot-primary/u-boot.bin` and `build/stock-os/uboot-backup/u-boot.bin`.

#### Step 4 — Build OP-TEE SRAM Standby & Secure World Carrier (`L1`)

```bash
# Standalone SRAM standby image (8,400 B, SHA-256 4b3d43d3...)
CROSS_COMPILE="$GCC53_PREFIX" tools/build/build-stock-optee-standby.sh \
  build/stock-os/optee-standby

# Full OP-TEE secure OS carrier (300,248 B, SHA-256 7ccd7a54... — embeds standby)
CROSS_COMPILE="$GCC53_PREFIX" tools/build/build-stock-optee.sh \
  downloads/optee-src.tar.gz build/stock-os/optee
```

Output: `build/stock-os/optee/optee.bin` (`300,248 B`, 100% byte-identical).

#### Step 5 — Pack Primary & Backup TOC1 Packages (`L1`, 1,343,488 B each)

```bash
mkdir -p build/stock-os/toc1

# Primary TOC1 (SHA-256 9345c28b...)
python3 tools/build/pack-stock-toc1.py \
  build/stock-os/uboot-primary/u-boot.bin \
  build/stock-os/optee/optee.bin \
  build/stock-os/board-data/toc-padded.dtb \
  build/stock-os/toc1/sunxi-package.bin

# Backup TOC1 (SHA-256 8f6d7336...)
python3 tools/build/pack-stock-toc1.py \
  build/stock-os/uboot-backup/u-boot.bin \
  build/stock-os/optee/optee.bin \
  build/stock-os/board-data/toc-backup-padded.dtb \
  build/stock-os/toc1/sunxi-package-backup.bin
```

#### Step 6 — Assemble the 36-MiB `reserved-gpt.bin` Prefix (`L0`, 37,748,736 B)

```bash
python3 tools/build/build-stock-reserved-gpt.py \
  --boot0 build/stock-os/boot0/boot0.bin \
  --toc1-primary build/stock-os/toc1/sunxi-package.bin \
  --toc1-backup build/stock-os/toc1/sunxi-package-backup.bin \
  -o build/stock-os/reserved-gpt.bin
```

Output: `build/stock-os/reserved-gpt.bin` (`37,748,736 B`, SHA-256 `e5ac1cab…`). Pass `--verify /path/to/ref-reserved-gpt.bin` to verify byte-for-byte against a golden capture.

---

### 3.2 Layer 2 — BSP Linux 5.4.61 Kernel + `8821cu.ko`, `p1` FAT16, `p2`/`p3` `env`, `p4` `boot.img`, and `p5` DSP0

#### Step 1 — Build BSP Linux 5.4.61 (`Image` / `zImage` / `uImage`) & `rtl8821cu.ko`

`build-bsp-kernel-stock.sh` runs inside `bubblewrap` (`bwrap`) to reproduce the original vendor build paths and uses link-time `--build-id=0x07002ca8…` (`KERNEL_BUILD_ID_MODE=link`, the default) with zero post-build patching:

```bash
STOCK_UIMAGE=/path/to/stock-uImage \
CROSS_COMPILE="$GCC53_PREFIX" \
PINS_LOCK=/path/to/pins.lock \
  tools/build/build-bsp-kernel-stock.sh \
    downloads/longan-t113-linux-5.4.tar.gz \
    downloads/8821cu-20210118.tar.gz \
    /path/to/stock-Image \
    /path/to/stock-8821cu.ko \
    build/stock-os/kernel
```

Outputs under `build/stock-os/kernel/`:
- `uImage` (`5,195,072 B`, SHA-256 `13c17296…`), `zImage` (`dd7fbcca…`), `Image` (`902f44fe…`)
- `8821cu.ko` (`2,441,368 B`, SHA-256 `7c0a0367…`)

#### Step 2 — Build `p1` `boot-resource.part` (FAT16, 35,264,512 B)

Stage the 26 boot-resource payload files (including `uImage`, `sunxi.dtb`, and splash `.bmp` assets generated by `tools/build/generate-stock-splashes.py`) into `build/stock-os/boot-resource-input/`, then pack `p1`:

```bash
python3 tools/build/build-stock-boot-resource.py \
  --input-dir build/stock-os/boot-resource-input \
  --stock-layout \
  -o build/stock-os/boot-resource.part
```

*(Omit `--stock-layout` for clean sequential cluster allocation; pass `--audit /path/to/ref-boot-resource.part` for a region-by-region diff audit.)*

#### Step 3 — `p2` & `p3` U-Boot Environments (`env` / `env-redund`)

Already built in §3.1 Step 1 by `build-stock-board-data.py`:
- `build/stock-os/board-data/env.bin` (`1,048,576 B`)
- `build/stock-os/board-data/env-redund.bin` (`1,048,576 B`)

#### Step 4 — Build `p4` Android `boot.img` (`boot.part`, 36,044,800 B)

```bash
python3 tools/build/build-stock-boot-img.py \
  --kernel build/stock-os/kernel/zImage \
  --dtb build/stock-os/board-data/sunxi.dtb \
  --no-ramdisk \
  --pad-partition \
  -o build/stock-os/boot.part
```

*(Replace `--no-ramdisk` with `--busybox /path/to/busybox` or `--initramfs-dir DIR` to embed a deterministic pure-Python `cpio.gz` rescue initramfs.)*

#### Step 5 — Build `p5` HiFi4 DSP0 (`dsp0.elf` & `dsp0.part`, 1,048,576 B)

Clone `oc-freertos-dsp-xt` if not already present, then run `rebuild-dsp.py` (uses the loaded `reforge/xtensa-xcc:14.04-ri2020.4-aw_axi_cfg0` container):

```bash
git clone https://github.com/pdscomp/oc-freertos-dsp-xt.git build/oc-freertos-dsp-xt

python3 lab/dsp-rebrew/rebuild-dsp.py \
  build/oc-freertos-dsp-xt \
  build/stock-os/dsp0
```

Outputs:
- `build/stock-os/dsp0/dsp0.elf` (`261,240 B`, SHA-256 `61ed4f19…`)
- `build/stock-os/dsp0/dsp0.part` (`1,048,576 B`, SHA-256 `3ce7c4ff…`)

*(Pass `--reference /path/to/stock.elf --reference-part /path/to/dsp0.part` to verify both outputs byte-for-byte.)*

---

### 3.3 Layer 3 — `p6` Stock-ABI Rootfs, `p7` `UDISK`, and Whole-Disk 7.8 GiB Sparse eMMC Image

#### Step 1 — Build `p6` `rootfs.ext4` (1,342,177,280 B) & `p7` `udisk.ext4` (6,363,784,704 B)

`build-stock-rootfs.sh` runs `generate-stock-splashes.py`, `select-stock-model.py` (`ad5m` or `ad5m-pro`), Buildroot (`ad5m_stock_abi_defconfig` with Linaro GCC 5.3.1 soft-float), and `build-stock-ext4-parts.py`:

```bash
tools/build/build-stock-rootfs.sh \
  --model ad5m-pro \
  --buildroot-dir "$PWD/vendor/buildroot" \
  --toolchain-path "$PWD/vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi" \
  --generate-splashes \
  --with-udisk \
  -o build/stock-os/rootfs
```

To stage a model-specific overlay or build `p7` `udisk.ext4` standalone:

```bash
# Standalone model overlay staging
python3 tools/build/select-stock-model.py \
  --model ad5m-pro \
  -o build/stock-os/overlay-ad5m-pro

# Standalone deterministic p7 UDISK ext4 image with factory /data/ skeleton
python3 tools/build/build-stock-ext4-parts.py \
  --udisk-out build/stock-os/rootfs/udisk.ext4
```

Both `rootfs.ext4` and `udisk.ext4` are built rootlessly with Linux 5.4.61-safe ext4 flags (`^metadata_csum_seed,^orphan_file`) and automatically verified with `e2fsck -fn`.

#### Step 2 — Assemble & Verify the Complete 7.8 GiB eMMC Image + Backup GPT

```bash
python3 tools/build/build-stock-disk-image.py \
  --reserved-gpt build/stock-os/reserved-gpt.bin \
  --boot-resource build/stock-os/boot-resource.part \
  --env build/stock-os/board-data/env.bin \
  --env-redund build/stock-os/board-data/env-redund.bin \
  --boot-part build/stock-os/boot.part \
  --dsp0 build/stock-os/dsp0/dsp0.part \
  --rootfs build/stock-os/rootfs/rootfs.ext4 \
  --udisk build/stock-os/rootfs/udisk.ext4 \
  -o build/stock-os/ad5m-stock.img

# Standalone full-image geometry, GPT CRC32, and partition verification
python3 tools/build/build-stock-disk-image.py --verify build/stock-os/ad5m-stock.img
```

Result: `build/stock-os/ad5m-stock.img` — exact `7,818,182,656` bytes (`15,269,888` × 512-byte sectors), stored sparsely on disk with valid Primary & Backup GPT headers/entries.

---

### 3.4 Layer 4 — Verifying All Four Rebrew Decompilation Labs

Each lab has a detailed `README.md` and `DEPENDENCIES.md`. Once the toolchains (§1.2) and optional target binaries (§2) are staged, verify all four labs with:

#### 1. `lab/dsp-rebrew/` (HiFi4 DSP Coprocessor — 100% byte-identical)
```bash
cd lab/dsp-rebrew
export REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains"
rebrew toolchain status xtensa-xcc --json
rebrew test --all --no-promote
```

#### 2. `lab/optee-rebrew/` (ARM TrustZone Secure World OS — 100% byte-identical)
```bash
cd lab/optee-rebrew
export REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains"
rebrew toolchain status linaro-arm-5.3.1 --json
rebrew test --all --no-promote
```

#### 3. `lab/firmwareexe-rebrew/` (Main Qt 4.8.6 Touchscreen UI — 18,637 / 18,989 matched functions, 98.15%)
```bash
# Stage stock firmwareExe from Adventurer5MPro-5.2.0.tgz
./lab/firmwareexe-rebrew/extract-firmwareexe.py /path/to/Adventurer5MPro-5.2.0.tgz

cd lab/firmwareexe-rebrew
export REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains"
rebrew toolchain status linaro-arm-4.9.4-g++ --json
rebrew test --all --no-promote
```

#### 4. `lab/mcu-rebrew/` (External N32G455 Mainboard & Extruder Board MCUs — unified `#ifdef` tree)
```bash
# Stage and ELF-wrap both Mainboard-20230831.bin and Eboard-20231012.hex
./lab/mcu-rebrew/extract-mcu.py /path/to/Adventurer5MPro-5.2.0.tgz

cd lab/mcu-rebrew
export REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains"
rebrew toolchain status arm-none-eabi-10.3.1 --json
rebrew test --target mainboard --all --no-promote
rebrew test --target eboard --all --no-promote
```

#### 5. `lab/eboard-iap-rebrew/` (Factory AD5M Pro Eboard 64-KiB IAP Bootloader — Keil MDK 5.29 ARMCC 5.06u6)
```bash
# Requires wine + wine32:i386 and build/toolchains/armcc-5.06u6/ (via ad5m-decomp-deps/install.sh)
make test-eboard-iap
# Produces 9,356/9,356 B (100.00% 1:1 SHA-256 8b28b92a…) in build/eboard-iap-rebrew/out/eboard_iap_factory.bin
```

---

## 4. Automated Test Suite

Run the host-side release verification suite (does not require hardware or external firmware blobs for unit/packing tests):

```bash
pytest -q tests/release/test_stock_boot_img.py \
          tests/release/test_stock_disk_image.py \
          tests/release/test_stock_kernel_build_id.py \
          tests/release/test_stock_boot0_packer.py \
          tests/release/test_stock_toc1_packer.py \
          tests/release/test_stock_board_data.py
```

See [`tests/README.md`](../tests/README.md) for the full list of verification suites.
