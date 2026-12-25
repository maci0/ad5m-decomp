# Labs and Rebrew workspaces

Five tracked [Rebrew](https://github.com/maci0/rebrew) decompilation workspaces plus stock-firmware analysis helpers.

> Stock binaries are **never committed**; stage verification targets under gitignored `original/`. Toolchain setup: [`docs/REBUILDING-FROM-SOURCE.md`](../docs/REBUILDING-FROM-SOURCE.md).

## Rebrew decompilation projects

| Lab | Scope | Target | Status |
|---|---|---|---|
| [`dsp-rebrew/`](dsp-rebrew/README.md) | HiFi4 DSP coprocessor firmware (FreeRTOS DSP core in `p5`) | `dsp0.elf` (261,240 B) + `dsp0.part` (1 MiB) | Byte-identical |
| [`optee-rebrew/`](optee-rebrew/README.md) | ARM TrustZone Secure World OS (`optee.bin` and the SRAM program `standby.bin` in TOC1) | `optee.bin` (300,248 B) + `standby.bin` (8,400 B) | Byte-identical |
| [`firmwareexe-rebrew/`](firmwareexe-rebrew/README.md) | Touchscreen UI and printer app (Qt 4.8.6 GUI, cloud/Wi-Fi/camera/OTA, Klipper bridge) | `firmwareExe` (9.95 MB, unstripped `.symtab`) | In progress: 18,642 / 18,989 functions (98.17%), 2,797,470 / 3,559,576 B (78.59%) matched, [addresses not compared](firmwareexe-rebrew/README.md#what-reloc-does-not-check) |
| [`mcu-rebrew/`](mcu-rebrew/README.md) | External N32G455 MCUs: Klipper v0.11 for Mainboard and Eboard from one `#ifdef` source tree, plus a clean-room GCC drop-in for the IAP bootloader | `Mainboard-20230831.bin` + `Eboard-20231012.hex` + `eboard_iap_64k.bin` | Both MCU images byte-identical, plus the GCC drop-in |
| [`eboard-iap-rebrew/`](eboard-iap-rebrew/README.md) | Factory AD5M Pro Eboard 64-KiB IAP bootloader (Keil MDK 5.29 ARMCC 5.06u6, SWD dump) | `ad5mpro_eboard_bootloader.elf` (`9,356 B` active / `64 KiB` SWD dump) | Byte-identical (9,356/9,356 B, SHA-256) |

Each of these labs except `eboard-iap-rebrew/` includes a `DEPENDENCIES.md` for upstream libraries, provenance, and `FUNCTION` vs `LIBRARY` attribution rules.

## Analysis helpers and findings

| Directory | Purpose |
|---|---|
| [`ad5m-vs-pro/`](ad5m-vs-pro/findings.md) | AD5M vs AD5M Pro stock firmware, config, and binary diff analysis. |
| `spike-stockui/` | Shell helpers (`extract.sh`, `analyze.sh`) to unpack and inspect stock `firmwareExe` OTA archives. |
| [`stock-image-repro/`](stock-image-repro/findings.md) | Forensic notes on reproducing the stock eMMC image, FAT16 `boot-resource` layout, and partition geometry. |
