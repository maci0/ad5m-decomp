# AD5M Stock Firmware Decompilation & Byte-Identical Rebuild

Clean-room decompilation, reverse engineering, and byte-identical from-source reconstruction of the **FlashForge Adventurer 5M / 5M Pro** (Allwinner T113-S3 / R528 / `sun8iw20`) stock firmware and OS image — separate from the [ReForge OS](https://github.com/maci0/reforge) replacement OS.

> - **Status Tracker & Toolchains:** [`docs/board-notes/full-firmware-rebuild-tracker.md`](docs/board-notes/full-firmware-rebuild-tracker.md)
> - **Rebuild Guide (7.8 GiB stock eMMC):** [`docs/REBUILDING-FROM-SOURCE.md`](docs/REBUILDING-FROM-SOURCE.md)
> - **Flashing & Recovery (USB/FEL/MCU/UART/SWD):** [`docs/FLASHING-AND-RECOVERY.md`](docs/FLASHING-AND-RECOVERY.md)

## Rebrew Projects

| Project | Scope | Target | Toolchain | Metrics | Status |
|---|---|---|---|---|---|
| [`lab/dsp-rebrew/`](lab/dsp-rebrew/README.md) | HiFi4 DSP coprocessor firmware (FreeRTOS audio/aux core in `p5`) | `dsp0.elf` (261,240 B) + `dsp0.part` (1 MiB) | Cadence Xtensa XCC 14.04 (`RI-2020.4`, `aw_axi_cfg0`) | **261,240/261,240 B (100%)**, 31/31 sections, 58/58 kernel C funcs, 12/12 checks | ✅ **100% byte-identical** |
| [`lab/optee-rebrew/`](lab/optee-rebrew/README.md) | ARM TrustZone Secure World OS (`optee.bin` + SRAM `standby.bin` in TOC1; secure boot, crypto/keybox, power standby) | `optee.bin` (300,248 B) + `standby.bin` (8,400 B) | Linaro GCC 5.3.1 (`arm-linux-gnueabi`, Thumb-2 / ARM) | **300,248/300,248 B (100.00%, 0 diffs)**, **1,229/1,229** `.ARM.exidx`, **7/7 sections 100%**, `0` warnings (`7ccd7a54…`) | ✅ **100% byte-identical** |
| [`lab/firmwareexe-rebrew/`](lab/firmwareexe-rebrew/README.md) | Touchscreen UI & printer app (Qt 4.8.6 GUI, cloud/Wi-Fi/camera/OTA, Klipper host bridge in `p6 /opt/PROGRAM/firmwareExe`) | `firmwareExe` (9.95 MB, unstripped `.symtab`) | Linaro GCC 4.9.4 (`4.9-2017.01`) + Qt 4.8.6 (`eglibc 2.19`) | **13,344 / 23,553 (56.66%)** (`3,275 EXACT + 10,069 RELOC`, `1,166,814 B` / `29.02%` `.text`, 100% Qt 4 `qt_static_metacall`, `4,832` TUs linked 1:1) | 🔄 **Active (56.66% matched)** |
| [`lab/tools-rebrew/`](lab/tools-rebrew/README.md) | First-party userspace ELFs: buzzer (`play`), UART diag (`serial-test`), Mainboard ISP (`NationsCommand`), Eboard IAP (`IAPCommand`), Go supervisor (`ffstartup-arm`) | `play`, `serial-test`, `NationsCommand`, `IAPCommand`, `ffstartup-arm` | Linaro GCC 4.9.4 (`4.9-2017.01`) + Go `1.10.4` (`GOARM=5`) | **268 / 271 funcs (98.89%)**: `play` **106/106**, `serial-test` **24/24**, `NationsCommand` **78/78** (**100% 0-diff**), `IAPCommand` **25/26 EXACT**, `ffstartup-arm` **35/37 EXACT insns** (`qemu-arm` PASS) | 🔄 **98.9% (3/5 100% 0-diff)** |
| [`lab/mcu-rebrew/`](lab/mcu-rebrew/README.md) | External N32G455 MCUs: unified `#ifdef` Klipper v0.11 Mainboard & Extruder Board (`ttyS5`/`ttyS1`) + clean-room GCC 64-KiB Eboard IAP drop-in ([`build-stock-mcu.py`](lab/mcu-rebrew/build-stock-mcu.py)) | `Mainboard-20230831.bin` (`38,812 B`) + `Eboard-20231012.hex` (`33,608 B`) + `eboard_iap_64k.bin` | `gcc-arm-none-eabi` `10.3-2021.10` (`-O2 -fno-shrink-wrap -ffixed-r10`, Thumb-2) + Klipper v0.11.0 + N32G45x SDK | **Mainboard: 38,812/38,812 B (100.00% SHA-256 `8b5d42a7…`, 334/334)** · **Eboard: 33,608/33,608 B (100.00% SHA-256 `fd56bf0b…`, 300/300)** · **Clean-room IAP** (`1,180 B` → `64 KiB`) | ✅ **100% byte-identical MCUs + GCC drop-in** |
| [`lab/eboard-iap-rebrew/`](lab/eboard-iap-rebrew/README.md) | Factory AD5M Pro Eboard 64-KiB IAP bootloader (`0x08000000`, XMODEM-1K over `USART1` DMA + `BKP_DAT1 == 0x1234` warm-reset bypass) | `ad5mpro_eboard_bootloader.elf` (`9,356 B` active / `64 KiB` SWD dump) | Keil MDK 5.29 ARMCC 5.06u6 (`build 750`, `--cpu=Cortex-M4.fp -O0 --c99 -D__MICROLIB`) via Wine + N32G45x SDK | **9,356/9,356 B (100.00%, 0 diffs) · 1:1 SHA-256 `8b28b92a…`** (**63/63 C + 16/16 RT**, `SP = 0x20002908`, `Reset = 0x080001ad`) | ✅ **100% byte-identical (ARMCC 5.06u6)** |

## Quickstart: Rebuilding from Source

Full walkthrough (toolchain URLs, checksums, source pins, verification inputs, L0→L4 commands): **[`docs/REBUILDING-FROM-SOURCE.md`](docs/REBUILDING-FROM-SOURCE.md)**.

Four-stage rebuild of a verified 7.8 GiB stock-layout eMMC image:

```bash
# 0. Init pinned shallow third_party/ submodules, stage Qt 4.8.6 headers, check/fetch toolchains
make setup
make setup-toolchains          # optional: download & checksum-verify all L0-L4 cross-toolchains

# 1. L0/L1/p1/p2/p3 (DTBs/env, boot0, 2023 & 2025 U-Boot, OP-TEE, TOC1s, reserved-gpt, boot-resource)
tools/build/build-stock-bootchain.sh --boot0-commit-label 5224261 --stock-layout -o build/stock-os/bootchain

# 2. L2 BSP Linux 5.4.61 uImage + 8821cu.ko, p4 Android boot.img, p5 HiFi4 DSP0
STOCK_UIMAGE=/path/to/stock-uImage tools/build/build-bsp-kernel-stock.sh \
  downloads/longan-t113-linux-5.4.tar.gz downloads/8821cu-20210118.tar.gz \
  /path/to/stock-Image /path/to/stock-8821cu.ko build/stock-os/kernel
python3 lab/dsp-rebrew/rebuild-dsp.py build/oc-freertos-dsp-xt build/stock-os/dsp0

# 3. L3 stock-ABI Buildroot rootfs (p6) + factory UDISK skeleton (p7)
tools/build/build-stock-rootfs.sh --model ad5m-pro --generate-splashes --with-udisk -o build/stock-os/rootfs

# 4. Assemble and verify 7,818,182,656 B sparse eMMC image + Backup GPT
python3 tools/build/build-stock-disk-image.py \
  --reserved-gpt build/stock-os/bootchain/reserved-gpt.bin \
  --boot-resource build/stock-os/bootchain/boot-resource.part \
  --env build/stock-os/bootchain/env.bin \
  --env-redund build/stock-os/bootchain/env-redund.bin \
  --boot-part build/stock-os/boot.part \
  --dsp0 build/stock-os/dsp0/dsp0.part \
  --rootfs build/stock-os/rootfs/rootfs.ext4 \
  --udisk build/stock-os/rootfs/udisk.ext4 \
  -o build/stock-os/ad5m-stock.img
python3 tools/build/build-stock-disk-image.py --verify build/stock-os/ad5m-stock.img
```

*(Pass `--dry-run` to `build-stock-bootchain.sh` or `build-stock-rootfs.sh` to preview stages without toolchains.)*

## Stack Architecture & Reconstruction Progress

![AD5M Stock Firmware Stack & Reconstruction Progress](docs/assets/stack-architecture.svg)

*(Stock AD5M MCUs run Klipper **v0.11**; ReForge's source-built Klipper 13 is a separate replacement-OS upgrade. Diagrams are deterministically generated by [`tools/docs/render-diagrams.py`](tools/docs/render-diagrams.py).)*

## Firmware & Storage Layout (eMMC + External MCUs)

![7.8 GiB eMMC & External N32G455 MCU Firmware Layout](docs/assets/emmc-partition-map.svg)

## System Memory & MMIO Address Space

![Allwinner T113-S3 & Nationstech N32G455 Memory and MMIO Map](docs/assets/memory-mmio-map.svg)

## Hardware & Tuning Notes

- **Forge-X Overclocking & Extra RAM:** [`docs/board-notes/forge-x-overclock-and-ram-mods.md`](docs/board-notes/forge-x-overclock-and-ram-mods.md) — CPU `1008 → 1392 MHz` (`sunxi-pwm-regulator`), eMMC `25 → 150 MHz` (`6×`), `+7,232 kB` software Extra RAM (reclaims DSP0 + unused OP-TEE SHM/TA; retains 1 MiB `TEE_RAM`).
- **256 MB RAM SoC Swap:** [`docs/board-notes/t113-s4-256mb-ram-upgrade.md`](docs/board-notes/t113-s4-256mb-ram-upgrade.md) — Pin-compatible T113-S3 (128 MB) → T113-S4 (`T113M4020DC0`, 256 MB) upgrade, FEL wiring, 256 MB `boot0`.

## Repository Layout

- [`lab/`](lab/README.md) — Rebrew projects (`dsp-rebrew/`, `optee-rebrew/`, `firmwareexe-rebrew/`, `mcu-rebrew/`, `eboard-iap-rebrew/`) and stock image/UI analysis helpers.
- [`third_party/`](third_party/README.md) — Pinned shallow Git submodules (`qt` v4.8.6, `aliyun-oss-cpp-sdk`, `paho.mqtt.c` v1.3.13, `paho.mqtt.cpp` v1.2.0, `zlib` v1.2.11, `libqrencode` v4.0.2, `rtmpdump`, `klipper` v0.11.0, `n32g45x-sdk`).
- [`vendor/`](vendor/README.md) — Clean-room OP-TEE standby/carrier sources & patches (`vendor/optee/`), kernel stock patches (`vendor/kernels/`), GCC runtime sources (`vendor/runtime/`).
- [`tools/`](tools/README.md) — Reproducible build/packing scripts in `tools/build/` (`boot0`, 2023/2025 U-Boot, OP-TEE, TOC1, BSP Linux 5.4.61 + `rtl8821cu.ko`, `boot-resource.part`, `env`, `boot.img`, `rootfs.ext4`, `udisk.ext4`, `reserved-gpt.bin`, whole-disk eMMC).
- [`br-external/board/ad5m/stock/`](br-external/board/ad5m/stock/README.md) — Stock DTBs (`kernel.dts`, `toc.dts`, `toc-backup.dts`, `u-boot-control.dts`), U-Boot env, stock-ABI Buildroot defconfig, rootfs overlay.
- [`docs/`](docs/README.md) — [Rebuilding from Source](docs/REBUILDING-FROM-SOURCE.md), [Board Notes](docs/board-notes/README.md), [Reverse Engineering](docs/reverse-engineering/README.md), [Full Firmware Rebuild Tracker](docs/board-notes/full-firmware-rebuild-tracker.md), [7-phase Full Stock OS Rebuild Plan](docs/plans/2026-12-11-full-stock-os-rebuild-plan.md).
- [`tests/`](tests/README.md) — `pytest` verification suites and QEMU guest fixtures in `tests/release/`.

## Related Repositories

- **ReForge OS** (replacement OS): [`maci0/reforge`](https://github.com/maci0/reforge)
- **Stock Firmware Archive** (29 official OTA releases through 5.2.0): [`maci0/ff5adm-fw-archive`](https://github.com/maci0/ff5adm-fw-archive)
- **Rebrew** (matching decompilation toolkit): [`maci0/rebrew`](https://github.com/maci0/rebrew)
