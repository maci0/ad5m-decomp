# Labs & Rebrew Workspaces

Five tracked [Rebrew](https://github.com/maci0/rebrew) decompilation workspaces plus stock-firmware analysis helpers.

> Stock binaries are **never committed**; stage verification targets under gitignored `original/`. Toolchain setup: [`docs/REBUILDING-FROM-SOURCE.md`](../docs/REBUILDING-FROM-SOURCE.md).

## Rebrew Decompilation Projects

| Lab | Scope | Target | Status |
|---|---|---|---|
| [`dsp-rebrew/`](dsp-rebrew/README.md) | HiFi4 DSP coprocessor firmware (FreeRTOS DSP core in `p5`) | `dsp0.elf` (261,240 B) + `dsp0.part` (1 MiB) | ✅ **100% byte-identical** |
| [`optee-rebrew/`](optee-rebrew/README.md) | ARM TrustZone Secure World OS (`optee.bin` + SRAM `standby.bin` in TOC1) | `optee.bin` (300,248 B) + `standby.bin` (8,400 B) | ✅ **100% byte-identical** |
| [`firmwareexe-rebrew/`](firmwareexe-rebrew/README.md) | Touchscreen UI & printer app (Qt 4.8.6 GUI, cloud/Wi-Fi/camera/OTA, Klipper bridge) | `firmwareExe` (9.95 MB, unstripped `.symtab`) | 🔄 **Active: 18,637 / 18,989 functions (98.15%), 2,768,830 / 3,559,576 B (77.79%)** matched, [addresses not compared](firmwareexe-rebrew/README.md#what-reloc-does-not-check) |
| [`mcu-rebrew/`](mcu-rebrew/README.md) | External N32G455 MCUs (unified `#ifdef` Klipper v0.11 Mainboard/Eboard + clean-room GCC IAP drop-in) | `Mainboard-20230831.bin` + `Eboard-20231012.hex` + `eboard_iap_64k.bin` | ✅ **100% byte-identical MCUs + GCC drop-in** |
| [`eboard-iap-rebrew/`](eboard-iap-rebrew/README.md) | Factory AD5M Pro Eboard 64-KiB IAP bootloader (Keil MDK 5.29 ARMCC 5.06u6, SWD dump) | `ad5mpro_eboard_bootloader.elf` (`9,356 B` active / `64 KiB` SWD dump) | ✅ **100% byte-identical (9,356/9,356 B SHA-256)** |

Each Rebrew lab includes a `DEPENDENCIES.md` for upstream libraries, provenance, and `FUNCTION` vs `LIBRARY` attribution rules.

## Analysis Helpers & Findings

| Directory | Purpose |
|---|---|
| [`ad5m-vs-pro/`](ad5m-vs-pro/findings.md) | AD5M vs AD5M Pro stock firmware, config, and binary diff analysis. |
| `spike-stockui/` | Shell helpers (`extract.sh`, `analyze.sh`) to unpack and inspect stock `firmwareExe` OTA archives. |
| [`stock-image-repro/`](stock-image-repro/findings.md) | Forensic notes on reproducing the stock eMMC image, FAT16 `boot-resource` layout, and partition geometry. |
