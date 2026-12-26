<p align="center">
  <a href="https://maci0.github.io/ad5m-decomp/"><img src="docs/assets/hero.svg" width="100%" alt="Rebuilding the AD5M firmware, byte for byte. The printer's main application drawn as a chip: colored cells are matched (same instructions, addresses not compared), hatched cells are not matched yet."></a>
</p>

# AD5M stock firmware decompilation

This project rewrites the firmware of the FlashForge Adventurer 5M and 5M Pro 3D printers as source code. The goal is a build that equals the original files byte for byte. The bootloaders, kernel, secure OS and microcontroller firmware already meet that goal; in the touchscreen application, 98.17% of the functions are matched so far.

## [Explore the firmware atlas](https://maci0.github.io/ad5m-decomp/)

The atlas is an interactive map of the firmware. It draws every function of the touchscreen application as a cell on a chip, has state machines you can run, and shows the storage and memory layout.

The work is clean-room and covers the stock firmware and OS image for the printer's Allwinner T113-S3 processor (R528, `sun8iw20`). [ReForge OS](https://github.com/maci0/reforge), a replacement OS, is a separate project.

## Progress

| Part | What it does | Rebuilt | State |
|---|---|---:|---|
| [`firmwareExe`](lab/firmwareexe-rebrew/README.md) | Touchscreen UI, cloud, Wi-Fi, camera, updates, Klipper host bridge | 18,686 / 18,989 functions (98.40%) | In progress, 303 to match |
| [First-party tools](lab/tools-rebrew/README.md) | Buzzer, UART diagnostics, MCU flashing, supervisor | 271 / 271 functions | Complete |
| [OP-TEE](lab/optee-rebrew/README.md) | Secure boot, crypto, keybox, power standby | 300,248 / 300,248 B | Complete |
| [Motion MCUs](lab/mcu-rebrew/README.md) | Klipper v0.11 on the mainboard and extruder board | 72,420 / 72,420 B | Complete |
| [Extruder bootloader](lab/eboard-iap-rebrew/README.md) | Factory 64-KiB bootloader that takes firmware updates over serial (IAP) | 9,356 / 9,356 B | Complete |
| [HiFi4 DSP](lab/dsp-rebrew/README.md) | FreeRTOS firmware for the audio core, unused at printer runtime | 261,240 / 261,240 B | Complete |

By size, `firmwareExe` is at 2,866,052 of 3,559,576 B of machine code in `.text` (80.52%). A function can match in two ways:

- EXACT (4,130 functions): every byte is the same.
- RELOC (14,556 functions): the instructions are the same, but addresses are not compared, so a call target or string can still be wrong. [An audit compares them](lab/firmwareexe-rebrew/README.md#what-reloc-does-not-check) for 6,945 functions.

Everything around these parts, from boot0 and U-Boot to the kernel, partitions and libraries, is in the [status tracker](docs/board-notes/full-firmware-rebuild-tracker.md).

<details>
<summary>Targets, toolchains and checks</summary>

- [`lab/firmwareexe-rebrew/`](lab/firmwareexe-rebrew/README.md): the Qt 4.8.6 GUI at `/opt/PROGRAM/firmwareExe` on `p6`, 9.95 MB with an unstripped `.symtab`. Built with Linaro GCC 4.9.4 (`4.9-2017.01`), Qt 4.8.6 and `eglibc 2.19`. 922 / 922 translation units compile. 6,989 linked functions (1,764,356 B) are spliced into a copy of the stock file, keeping stock operands where ours differ, so its SHA-256 `7cb00b58…` equals stock by construction. 29/29 `DT_NEEDED` libraries are satisfied.
- [`lab/tools-rebrew/`](lab/tools-rebrew/README.md): `play` 106/106 functions, `serial-test` 24/24, `NationsCommand` (flashes the mainboard MCU) 78/78, `IAPCommand` (flashes the extruder board MCU) 26/26 and the Go supervisor `ffstartup-arm` 37/37, all EXACT (5/5 binaries). Built with Linaro GCC 4.9.4 (`4.9-2017.01`) and Go `1.10.4` (`GOARM=5`).
- [`lab/optee-rebrew/`](lab/optee-rebrew/README.md): `optee.bin` (300,248 B, 0 diffs, `7ccd7a54…`) and the SRAM program `standby.bin` (8,400 B), both in TOC1. 1,229/1,229 `.ARM.exidx` functions and 7/7 sections match, with 0 warnings. Built with Linaro GCC 5.3.1 (`arm-linux-gnueabi`, Thumb-2 / ARM).
- [`lab/mcu-rebrew/`](lab/mcu-rebrew/README.md): two N32G455 images from one Klipper v0.11.0 tree that uses `#ifdef` for the differences. The mainboard (`ttyS5`) runs `Mainboard-20230831.bin`, 38,812 B, 334/334 functions, SHA-256 `8b5d42a7…`. The extruder board (`ttyS1`) runs `Eboard-20231012.hex`, 33,608 B, 300/300 functions, SHA-256 `fd56bf0b…`. Built with `gcc-arm-none-eabi` `10.3-2021.10` (`-O2 -fno-shrink-wrap -ffixed-r10`, Thumb-2) and the N32G45x SDK. [`build-stock-mcu.py`](lab/mcu-rebrew/build-stock-mcu.py) also builds `eboard_iap_64k.bin`, a clean-room GCC replacement for the extruder bootloader. It is 1,260 B, padded to 64 KiB.
- [`lab/eboard-iap-rebrew/`](lab/eboard-iap-rebrew/README.md): `ad5mpro_eboard_bootloader.elf` at `0x08000000`, 9,356 B active in a 64-KiB SWD dump, 0 diffs, SHA-256 `8b28b92a…`. 63/63 C and 16/16 runtime functions match; `SP = 0x20002908`, `Reset = 0x080001ad`. It receives XMODEM-1K over `USART1` DMA and starts the application at once on a warm reset with `BKP_DAT1 == 0x1234`. Built with Keil MDK 5.29 ARMCC 5.06u6 (`build 750`, `--cpu=Cortex-M4.fp -O0 --c99 -D__MICROLIB`) under Wine and the N32G45x SDK.
- [`lab/dsp-rebrew/`](lab/dsp-rebrew/README.md): `dsp0.elf` (261,240 B) and `dsp0.part` (1 MiB) in `p5`. 31/31 sections and 58/58 kernel C functions match, and 12/12 checks pass. Built with Cadence Xtensa XCC 14.04 (`RI-2020.4`, `aw_axi_cfg0`).

</details>

![AD5M stock firmware stack in boot order, with the reconstruction state of each part](docs/assets/stack-architecture.svg)

The stock MCUs run Klipper v0.11. The Klipper 13 that ReForge builds from source is a separate upgrade for the replacement OS.

## Quickstart: rebuild from source

This builds and verifies a 7.8 GB eMMC image with the stock layout, in four stages. [`docs/REBUILDING-FROM-SOURCE.md`](docs/REBUILDING-FROM-SOURCE.md) has the full walkthrough: toolchain URLs, checksums, source pins, verification inputs and the commands for each layer (L0 to L4).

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

Pass `--dry-run` to `build-stock-bootchain.sh` or `build-stock-rootfs.sh` to preview the stages without toolchains.

To put an image on a printer, or to recover one, follow [`docs/FLASHING-AND-RECOVERY.md`](docs/FLASHING-AND-RECOVERY.md) (USB, FEL, MCU, UART, SWD). A rebuilt image has not been booted on a printer yet (tracker item G12).

## Storage and memory

![7.8 GB eMMC and external N32G455 MCU flash layout, drawn to scale](docs/assets/emmc-partition-map.svg)

![Allwinner T113-S3 and Nationstech N32G455 memory and MMIO map](docs/assets/memory-mmio-map.svg)

## Hardware and tuning notes

- [Forge-X overclocking and extra RAM](docs/board-notes/forge-x-overclock-and-ram-mods.md): raises the CPU clock from `1008` to `1392 MHz` (`sunxi-pwm-regulator`) and the eMMC clock from `25` to `150 MHz` (`6×`). A software change adds `+7,232 kB` of RAM by reclaiming the DSP0 and unused OP-TEE SHM/TA regions; the 1 MiB `TEE_RAM` stays reserved.
- [256 MB RAM SoC swap](docs/board-notes/t113-s4-256mb-ram-upgrade.md): replaces the T113-S3 (128 MB) with the pin-compatible T113-S4 (`T113M4020DC0`, 256 MB). Covers the FEL wiring and the 256 MB `boot0`.

## Repository layout

| Path | Contents |
|---|---|
| [`lab/`](lab/README.md) | Rebrew projects listed above, plus stock image and UI analysis helpers |
| [`third_party/`](third_party/README.md) | Pinned shallow Git submodules: `qt` v4.8.6, `aliyun-oss-cpp-sdk`, `paho.mqtt.c` v1.3.13, `paho.mqtt.cpp` v1.2.0, `zlib` v1.2.11, `libqrencode` v4.0.2, `rtmpdump`, `klipper` v0.11.0, `n32g45x-sdk` |
| [`vendor/`](vendor/README.md) | Clean-room OP-TEE standby/carrier sources and patches (`vendor/optee/`), kernel stock patches (`vendor/kernels/`), GCC runtime sources (`vendor/runtime/`) |
| [`tools/`](tools/README.md) | Reproducible build and packing scripts in `tools/build/`: `boot0`, 2023/2025 U-Boot, OP-TEE, TOC1, BSP Linux 5.4.61 + `rtl8821cu.ko`, `boot-resource.part`, `env`, `boot.img`, `rootfs.ext4`, `udisk.ext4`, `reserved-gpt.bin`, whole-disk eMMC. The atlas site is in `tools/atlas/`; [`tools/docs/render-diagrams.py`](tools/docs/render-diagrams.py) generates the diagrams on this page |
| [`br-external/board/ad5m/stock/`](br-external/board/ad5m/stock/README.md) | Stock DTBs (`kernel.dts`, `toc.dts`, `toc-backup.dts`, `u-boot-control.dts`), U-Boot env, stock-ABI Buildroot defconfig, rootfs overlay |
| [`docs/`](docs/README.md) | [Rebuilding from source](docs/REBUILDING-FROM-SOURCE.md), [board notes](docs/board-notes/README.md), [reverse engineering](docs/reverse-engineering/README.md), [full firmware rebuild tracker](docs/board-notes/full-firmware-rebuild-tracker.md), [7-phase full stock OS rebuild plan](docs/plans/2026-12-11-full-stock-os-rebuild-plan.md) |
| [`tests/`](tests/README.md) | `pytest` verification suites and QEMU guest fixtures in `tests/release/` |

## Related repositories

- [`maci0/reforge`](https://github.com/maci0/reforge): ReForge OS, the replacement OS
- [`maci0/ff5adm-fw-archive`](https://github.com/maci0/ff5adm-fw-archive): stock firmware archive, 29 official OTA releases through 5.2.0
- [`maci0/rebrew`](https://github.com/maci0/rebrew): the matching decompilation toolkit

This is an independent project, not affiliated with FlashForge.
