# Stock Firmware Reverse Engineering

> Consolidated security findings (15 findings with severity + ReForge closure status): [`security-findings.md`](https://github.com/maci0/reforge/blob/main/docs/security-findings.md).

Binary RE reports for stock FlashForge AD5M Pro (`firmwareExe` `/opt/PROGRAM/software/5.1.4/`, Klipper config, BSP Linux 5.4.61), verified with `arm-linux-gnueabi` (`readelf -sW`, `c++filt`, `objdump -d`, `strings`). Platform reference: [`../board-notes/`](../board-notes/README.md).

## `firmwareExe` (`stock-ui/`)
- [firmwareexe-reverse-engineering.md](stock-ui/firmwareexe-reverse-engineering.md) — overview, architecture, security summary.
- [gdb-firmwareexe-injection.md](stock-ui/gdb-firmwareexe-injection.md) — shell-driven gdb method injection.
- [firmwareexe-local-print-api.md](stock-ui/firmwareexe-local-print-api.md) — Klippy `/tmp/uds` (ETX-framed) + print gcode.
- [firmwareexe-orcaserver-lan-api.md](stock-ui/firmwareexe-orcaserver-lan-api.md) — LAN HTTP API (`:8898`).
- [firmwareexe-lan-protocol-and-crypto.md](stock-ui/firmwareexe-lan-protocol-and-crypto.md) — TCP `8899`, UDP discovery, crypto/keys.
- [firmwareexe-cloud-command-surface.md](stock-ui/firmwareexe-cloud-command-surface.md) — MQTT/NIM remote control.
- [firmwareexe-cloud-rest-and-oss.md](stock-ui/firmwareexe-cloud-rest-and-oss.md) — cloud REST + Alibaba OSS upload.
- [firmwareexe-ota-update.md](stock-ui/firmwareexe-ota-update.md) — OTA path (MD5-only, unsigned).
- [firmwareexe-network-wifi.md](stock-ui/firmwareexe-network-wifi.md) — Wi-Fi/eth/AP/static shell-outs.
- [firmwareexe-filesystem-and-system.md](stock-ui/firmwareexe-filesystem-and-system.md) — `ffsdk`, filesystem map, USB, PWM, display.
- [firmwareexe-ui-classes.md](stock-ui/firmwareexe-ui-classes.md) — Keyboard/Language/Scanner/Guider/dialogs/QR.

## Stock Klipper & MCUs
- [ad5m-pro-klipper-hardware-config.md](ad5m-pro-klipper-hardware-config.md) — complete pin map / `printer.cfg` (cross-validated across `firmwareExe` 5.1.4, factory 3.1.3, forge-x).
- [ad5m-mcu-firmware-and-config.md](ad5m-mcu-firmware-and-config.md) — N32G455 MCUs (Klipper v11/v13) + config baselines/diffs.

## Stock Kernel, Modules & SoC
- [stock-kernel-genealogy.md](stock-kernel-genealogy.md) — mainline 5.4 → sun8iw20 BSP → Tina → `T113-Linux-Auto-v1.1` → FF, RTL8821CU v5.12.0, public-vs-NDA boundary.
- [stock-kernel-modules-packaging.md](stock-kernel-modules-packaging.md) — `/lib/modules/5.4.61/` vs flat `/lib/modules/8821cu.ko` (`insmod` in `auto_run.sh`) and inert `.mod.c` DWARF.
- [stock-kernel-byte-identical-build.md](stock-kernel-byte-identical-build.md) — historical Linaro 5.3.1 host-only kernel reproduction method (see also [`stock-bringup-rebuild.md`](../board-notes/stock-bringup-rebuild.md), [`2026-06-04-byte-identical-kernel-reproduction.md`](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-06-04-byte-identical-kernel-reproduction.md), mainline [`2026-06-01-t113-mainline-kernel-support.md`](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-06-01-t113-mainline-kernel-support.md)).
- [stock-kernel-build-id-provenance.md](stock-kernel-build-id-provenance.md) — GNU `ld 2.25` SHA-1 build-ID provenance and link-time `--build-id`.
- [kallsyms-symbol-diff.md](kallsyms-symbol-diff.md) — ours-vs-stock kallsyms classification (+236 B delta).

## Companion Locations
- **Releases & changelog** (Pro 2.3.1→5.2.0, 5M 3.1.3→5.2.0, `firmware-manifest.tsv`, `fetch-all-firmware.sh`): [`maci0/ff5adm-fw-archive`](https://github.com/maci0/ff5adm-fw-archive).
- **Platform/hardware/mods:** [`../board-notes/`](../board-notes/README.md) ([device-overview.md](../board-notes/device-overview.md), [forge-x-boot-architecture.md](../board-notes/forge-x-boot-architecture.md)).
- **ReForge research & recovery:** [`docs/research/`](https://github.com/maci0/reforge/blob/main/docs/research/README.md) · [`tools/recovery/`](https://github.com/maci0/reforge/blob/main/tools/recovery/recovery-sources.md) · Cedar VE ([`2026-06-04-cedar-ve-encode-and-camera-fw.md`](https://github.com/maci0/reforge/blob/main/docs/research/ui-camera/2026-06-04-cedar-ve-encode-and-camera-fw.md): no HW H.264 encode, HW JPEG works, stock uses x264).
