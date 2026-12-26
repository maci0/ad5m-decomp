# Full AD5M firmware and OS rebuild tracker

This page tracks every component needed to rebuild the complete FlashForge Adventurer 5M / 5M Pro stock firmware and OS image from source, including the ongoing Rebrew decompilation of `firmwareExe` in `lab/firmwareexe-rebrew/`.

Status: "Done" means byte-identical to stock or built from source (the notes say which), "In progress" means partly rebuilt, and "Open" means not yet rebuilt from source.

---

## Stack and completion overview

![AD5M stock firmware stack and reconstruction progress](../assets/stack-architecture.svg)

---

## 1. Early boot and SoC firmware

| Component | Target size | Toolchain | Status | Notes and proof |
|---|---:|---|:---:|---|
| `boot0` (primary & backup SPL) | 49,152 B | Linaro GCC 7.2.1 (`arm-linux-gnueabi`) + Linaro GCC 4.6.3 (`boot0` lib) | Done | Byte-identical (`f9397c28…`) with opt-in `BOOT0_COMMIT_LABEL=5224261`; the default archive-only build (`dcc60dce…`) is preserved ([`build-stock-boot0.sh`](../../tools/build/build-stock-boot0.sh)) |
| Primary U-Boot (2023) | 966,656 B | Linaro GCC 7.2.1 (`arm-linux-gnueabi`) | Done | Byte-identical (`31aaa8a0…`) ([`build-stock-uboot.sh`](../../tools/build/build-stock-uboot.sh)) |
| Backup U-Boot (April 2025) | 966,656 B | Linaro GCC 7.2.1 (`arm-linux-gnueabi`) | Done | Byte-identical (`b3194065…`) ([`stock-uboot-2025-backup.patch`](../../tools/build/patches/stock-uboot-2025-backup.patch)) |
| DTBs (kernel, primary TOC, backup TOC, U-Boot control) | 59,392 B (TOC) | `dtc` (Device Tree Compiler) | Done | All 4 DTBs byte-identical (`2629b7fc…`, `9cc6dbe9…`, etc.) |
| OP-TEE SRAM standby (`standby.bin` & 16-KiB wrapper) | 8,400 B / 16,384 B | Linaro GCC 5.3.1 (`arm-linux-gnueabi`, `-marm -O2`) | Done | Byte-identical (`4b3d43d3…`, 0 diffs in `0x4000..0x7fff`) |
| OP-TEE secure OS carrier (`optee.bin`) | 300,248 B | Linaro GCC 5.3.1 (`arm-linux-gnueabi`, Thumb-2) | Done | Byte-identical (`0` diffs / 300,248 B, SHA-256 `7ccd7a54…`), 0 warnings, 1,229 / 1,229 `.ARM.exidx`, 7 / 7 sections; verified with two clean builds that do not use the stock reference ([`lab/optee-rebrew/`](../../lab/optee-rebrew/README.md)) |
| Primary & backup TOC1 (`sunxi-package*.bin`) | 1,343,488 B ×2 | Python [`pack-stock-toc1.py`](../../tools/build/pack-stock-toc1.py) | Done | Byte-identical (`0` diffs / 1,343,488 B) from fully source-built U-Boot, OP-TEE and DTBs (`9345c28b…`, `8f6d7336…`) |
| DSP0 FreeRTOS ELF (`dsp0.elf`) | 261,240 B | Cadence Xtensa XCC 14.04 (`RI-2020.4`, `aw_axi_cfg0`) via Rebrew + `dsp_pack.c` | Done | Byte-identical (`61ed4f19…`, 31/31 sections) ([`lab/dsp-rebrew/`](../../lab/dsp-rebrew/README.md)) |
| DSP0 1-MiB flash partition (`dsp0.part`) | 1,048,576 B | Python [`rebuild-dsp.py`](../../lab/dsp-rebrew/rebuild-dsp.py) (64-KiB chunked / 512-B sector writer) | Done | Byte-identical (`3ce7c4ff…`, including 392-B 64-KiB-buffer tail) |

---

## 2. Linux kernel and modules

| Component | Target size | Toolchain | Status | Notes and proof |
|---|---:|---|:---:|---|
| BSP Linux 5.4.61 (`Image` / `zImage` / `uImage`) | 5,195,072 B | Linaro GCC 5.3.1 (`arm-linux-gnueabi`) + GNU `ld 2.25` (`--build-id=0x…`) + `mkimage` + host `gzip` | Done | Byte-identical (`Image` `902f44fe…`, `zImage` `dd7fbcca…`, `uImage` `13c17296…`, 0 diffs) via link-time `--build-id=0x07002ca8…`, with no post-build patching ([`build-bsp-kernel-stock.sh`](../../tools/build/build-bsp-kernel-stock.sh)) |
| Out-of-tree Wi-Fi driver (`rtl8821cu.ko`) | 2,441,368 B | Linaro GCC 5.3.1 (`arm-linux-gnueabi`) | Done | Byte-identical (`7c0a0367…`, natural build ID) |
| Natural unpatched `vmlinux` SHA-1 provenance (G08) | 20 B (`NT_GNU_BUILD_ID`) | GNU `ld 2.25` SHA-1 over 138.8 MB (128.2 MB stripped DWARF) | Open | All 10.6 MB of loaded bytes have 0 diffs. The natural SHA-1 requires the original NDA-gated `T113-Linux-Auto-v1.1` DWARF/source tree ([`stock-kernel-build-id-provenance.md`](../reverse-engineering/stock-kernel-build-id-provenance.md)) |

---

## 3. Partitions, filesystems and whole-disk image

| Component | Target size | Toolchain | Status | Notes and proof |
|---|---:|---|:---:|---|
| 36-MiB reserved + GPT prefix (`reserved-gpt.bin`) | 37,748,736 B | Python [`build-stock-reserved-gpt.py`](../../tools/build/build-stock-reserved-gpt.py) | Done | Byte-identical (`e5ac1cab…`, MBR + GPT + `sdmmc_arg` + boot copies + 20-MiB mirror) |
| `boot-resource.part` (p1, FAT16) | 35,264,512 B | Python [`build-stock-boot-resource.py`](../../tools/build/build-stock-boot-resource.py) (`fsbuild`-compatible FAT16) | Done | 0 diffs across BPB, FAT1/FAT2, active root entries, subdirectories and all 26 active file payloads. The remaining 1.17 MB is confirmed as unrecoverable slack from deleted files and live U-Boot DRAM |
| `env` & `env-redund` (p2 / p3) | 1,048,576 B ×2 | `mkenvimage` / Python [`build-stock-board-data.py`](../../tools/build/build-stock-board-data.py) | Done | Byte-identical (`6c8985dc…`) |
| Inactive Android `boot.img` (p4) | 36,044,800 B (36.0 MB) | Python [`build-stock-boot-img.py`](../../tools/build/build-stock-boot-img.py) | Done | Deterministic Android bootimg v0 (`ANDROID!`, stock `sun8i_arm` addresses, AOSP SHA-1 `id`, pure-Python `cpio.gz` rescue initramfs, `--pad-partition` to `36,044,800 B`) and `--boot-part` verified in the whole-disk assembler (`test_stock_boot_img.py`: 4/4 passed) |
| Stock-ABI OS rootfs (`p6`, ext4) | 1,342,177,280 B | Buildroot `2026.08.2` + Linaro GCC 5.3.1 (`arm-linux-gnueabi`, soft-float `/lib/ld-linux.so.3`) + `mke2fs` | Done | Full `rootfs.tar` (52 MB) and `rootfs.ext4` (1,342,177,280 B, `e2fsck -fn` PASS) built from source, including BusyBox, `ad5m-tools`, `ad5m-klipper` v0.11 (`c_helper.so`), `python-greenlet`, `eudev`, `e2fsprogs`, OpenSSL, `tinyalsa`, `uboot-tools`, `wireless_tools`, `zip` ([`build-stock-rootfs.sh`](../../tools/build/build-stock-rootfs.sh)) |
| `UDISK` user data partition (`p7`, ext4) | 6,363,784,704 B | Python [`build-stock-ext4-parts.py`](../../tools/build/build-stock-ext4-parts.py) (`mke2fs -t ext4 -d`, Linux 5.4 flags) | Done | Deterministic rootless builder with the factory `/data/` skeleton, verified with `e2fsck -fn` (`test_stock_disk_image.py`) |
| Whole-disk image assembler + Backup GPT | 7,818,182,656 B | Python [`build-stock-disk-image.py`](../../tools/build/build-stock-disk-image.py) | Done | Sparse 15,269,888-sector eMMC assembler with 33-sector Backup GPT and `--verify` (`test_stock_disk_image.py`: 5/5 passed) |

---

## 4. Userspace and MCU firmware

| Component | Target | Toolchain | Status | Notes and proof |
|---|---|---|:---:|---|
| FlashForge `firmwareExe` UI binary | 9.95 MB, unstripped `.symtab`, 18,989 funcs | Linaro GCC 4.9.4 (`4.9-2017.01`) + GNU AS 2.24.0 + `eglibc 2.19` + `GLIBCXX_3.4.20` (`-march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mthumb -O2 -std=gnu++11`) + Qt 4.8.6 `qmake` | In progress | 18,668 / 18,989 functions (98.31%) and 2,834,266 / 3,559,576 B of `.text` (79.62%) matched; `906 / 906` TUs compile (`6,971` linked funcs, `1,732,570 B` spliced into a copy of the stock file; stock operands are kept where ours differ, so SHA-256 `7cb00b58…` equals stock by construction). The matches are `4,130` EXACT and `14,538` RELOC ([addresses not compared](../../lab/firmwareexe-rebrew/README.md#what-reloc-does-not-check)); `321` functions remain unmatched. 29/29 `DT_NEEDED` satisfied ([`lab/firmwareexe-rebrew/`](../../lab/firmwareexe-rebrew/README.md), [`DEPENDENCIES.md`](../../lab/firmwareexe-rebrew/DEPENDENCIES.md)) |
| Stock first-party ELF tools (`play`, `serial-test`, `NationsCommand`, `IAPCommand`, `ffstartup-arm`) | 5 standalone OTA ELFs (`18 KB–2.78 MB`) | Linaro GCC 4.9.4 (`4.9-2017.01`) + Go `1.10.4` (`GOARM=5`) | Done | 271 / 271 functions, all EXACT: `play` 106/106, `serial-test` 24/24, `NationsCommand` 78/78, `ffstartup-arm` 37/37, `IAPCommand` 26/26 ([`lab/tools-rebrew/`](../../lab/tools-rebrew/README.md)) |
| Stock `/opt/` runtime libraries & OTA tools (`Qt 4.8.6 QWS`, `tslib 1.12`, `OpenSSL 1.0.2d`, `cURL 7.55.1`, `Boost 1.58.0`, `socket.io-client-cpp 1.6.1`, `x264` API 148, `FFmpeg 4.0.2`, `mencoder 1.2.1`, `ntpclient`, `mjpg-streamer`, `nim-stubs`, `zip 3.0`, `iwlist`, `hostapd 2.7`) | 15 upstream packages / 33 ELF artifacts | Linaro GCC 4.9.4 (`4.9-2017.01`) (`-march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16 -mthumb`) | Done | 33 / 33 ELF artifacts built and ABI-verified (`0x5000202`, `/lib/ld-linux.so.3`, 29/29 `firmwareExe` `DT_NEEDED` satisfied, `mencoder` `qemu-arm` PASS) via [`build-stock-opt-libs.sh`](../../tools/build/build-stock-opt-libs.sh) ([`README-stock-opt-libs.md`](../../tools/build/README-stock-opt-libs.md)) |
| Stock-ABI open-source rootfs stack (`ad5m-tools`, `ad5m-klipper` v0.11, `BR2_EXTERNAL`, overlay, `select-stock-model.py`, `build-stock-rootfs.sh`, `build-stock-bootchain.sh`, splashes) | `p6` rootfs | Buildroot `2026.08.2` + Linaro GCC 5.3.1 (`arm-linux-gnueabi`, soft-float) | Done | Full `rootfs.tar` and `rootfs.ext4` built and ABI-verified (`0x5000202`, `/lib/ld-linux.so.3`, `e2fsck -fn` PASS); 35/35 pytest tests pass |
| Factory N32G455 MCU apps, stock Klipper v0.11 (`Mainboard-20230831.bin`, `Eboard-20231012.hex`) | N32G455 (`38,812 B` / `33,608 B`, unified `#ifdef` tree) | `gcc-arm-none-eabi` `10.3-2021.10` (`-O2 -fno-shrink-wrap -ffixed-r10`, Thumb-2, `newlib-nano`, `-mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=softfp`) + Klipper v0.11.0 + Nationstech N32G45x StdPeriph SDK | Done | Byte-identical (same SHA-256) from clean-room source via [`build-stock-mcu.py`](../../lab/mcu-rebrew/build-stock-mcu.py): Mainboard `38,812/38,812 B` (0 diffs, `8b5d42a7…`, 334/334 functions), Eboard `33,608/33,608 B` (0 diffs, `fd56bf0b…`, 300/300 functions, valid `Eboard.hex`) ([`lab/mcu-rebrew/`](../../lab/mcu-rebrew/README.md)). ReForge's Klipper 13 is a separate replacement upgrade, not stock |
| Factory Eboard 64-KiB IAP bootloader (`0x08000000..0x0800ffff`) | N32G455 (`9,356 B` active / `64 KiB` SWD dump) | Keil MDK 5.29 ARMCC 5.06u6 (`build 750`, `--cpu=Cortex-M4.fp -O0 --c99 -D__MICROLIB`) + GCC drop-in (`1,260 B`) | Done | Byte-identical (`9,356/9,356 B`, 0 diffs, SHA-256 `8b28b92a…`) via [`lab/eboard-iap-rebrew/`](../../lab/eboard-iap-rebrew/README.md) (`make test-eboard-iap`, 63/63 C + 16/16 microlib RT), plus a clean-room GCC drop-in ([`eboard_iap.c`](../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c)) |
| Flashing and boot verification on a real printer (G12) | Device | Hardware eMMC / FEL | Open | Not yet tested on physical hardware |
