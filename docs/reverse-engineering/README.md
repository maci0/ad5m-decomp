# Stock firmware reverse engineering

> The 15 security findings, with severity and ReForge closure status, are collected in [`security-findings.md`](https://github.com/maci0/reforge/blob/main/docs/security-findings.md).

Reverse-engineering reports on the stock FlashForge AD5M Pro firmware: the `firmwareExe` UI (`/opt/PROGRAM/software/5.1.4/`), the Klipper config and the BSP Linux 5.4.61 kernel. Findings were verified with the `arm-linux-gnueabi` tools (`readelf -sW`, `c++filt`, `objdump -d`, `strings`). Platform reference: [`../board-notes/`](../board-notes/README.md).

## `firmwareExe` (`stock-ui/`)
- [firmwareexe-reverse-engineering.md](stock-ui/firmwareexe-reverse-engineering.md): overview, architecture, security summary.
- [gdb-firmwareexe-injection.md](stock-ui/gdb-firmwareexe-injection.md): calling UI methods from shell scripts through gdb.
- [firmwareexe-local-print-api.md](stock-ui/firmwareexe-local-print-api.md): the Klippy socket `/tmp/uds` (ETX-framed) and the print G-code.
- [firmwareexe-orcaserver-lan-api.md](stock-ui/firmwareexe-orcaserver-lan-api.md): LAN HTTP API (`:8898`).
- [firmwareexe-lan-protocol-and-crypto.md](stock-ui/firmwareexe-lan-protocol-and-crypto.md): TCP `8899`, UDP discovery, crypto and keys.
- [firmwareexe-cloud-command-surface.md](stock-ui/firmwareexe-cloud-command-surface.md): remote control over MQTT and NIM.
- [firmwareexe-cloud-rest-and-oss.md](stock-ui/firmwareexe-cloud-rest-and-oss.md): cloud REST API and Alibaba OSS upload.
- [firmwareexe-ota-update.md](stock-ui/firmwareexe-ota-update.md): OTA path (MD5-only, unsigned).
- [firmwareexe-network-wifi.md](stock-ui/firmwareexe-network-wifi.md): the shell commands behind Wi-Fi, Ethernet, hotspot and static IP.
- [firmwareexe-filesystem-and-system.md](stock-ui/firmwareexe-filesystem-and-system.md): `ffsdk`, filesystem map, USB, PWM, display.
- [firmwareexe-ui-classes.md](stock-ui/firmwareexe-ui-classes.md): keyboard, language, scanner, first-run wizard, dialogs, QR code.

## Stock Klipper and MCUs
- [ad5m-pro-klipper-hardware-config.md](ad5m-pro-klipper-hardware-config.md): complete pin map and `printer.cfg`, cross-validated across `firmwareExe` 5.1.4, factory 3.1.3 and forge-x.
- [ad5m-mcu-firmware-and-config.md](ad5m-mcu-firmware-and-config.md): N32G455 MCUs (Klipper v11/v13), config baselines and differences.

## Stock kernel, modules and SoC
- [stock-kernel-genealogy.md](stock-kernel-genealogy.md): lineage from mainline 5.4 through the sun8iw20 BSP, Tina and `T113-Linux-Auto-v1.1` to FlashForge; RTL8821CU v5.12.0; which parts are public and which are under NDA.
- [stock-kernel-modules-packaging.md](stock-kernel-modules-packaging.md): `/lib/modules/5.4.61/` compared with the flat `/lib/modules/8821cu.ko` (`insmod` in `auto_run.sh`), and the inert `.mod.c` DWARF.
- [stock-kernel-byte-identical-build.md](stock-kernel-byte-identical-build.md): historical method for reproducing the kernel with Linaro 5.3.1, host only (see also [`stock-bringup-rebuild.md`](../board-notes/stock-bringup-rebuild.md), [`2026-06-04-byte-identical-kernel-reproduction.md`](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-06-04-byte-identical-kernel-reproduction.md), mainline [`2026-06-01-t113-mainline-kernel-support.md`](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-06-01-t113-mainline-kernel-support.md)).
- [stock-kernel-build-id-provenance.md](stock-kernel-build-id-provenance.md): where the GNU `ld 2.25` SHA-1 build ID comes from, and setting it at link time with `--build-id`.
- [kallsyms-symbol-diff.md](kallsyms-symbol-diff.md): classification of the kallsyms differences between our build and stock (+236 B delta).

## Companion locations
- Releases and changelog (Pro 2.3.1 to 5.2.0, 5M 3.1.3 to 5.2.0, `firmware-manifest.tsv`, `fetch-all-firmware.sh`): [`maci0/ff5adm-fw-archive`](https://github.com/maci0/ff5adm-fw-archive).
- Platform, hardware and mods: [`../board-notes/`](../board-notes/README.md) ([device-overview.md](../board-notes/device-overview.md), [forge-x-boot-architecture.md](../board-notes/forge-x-boot-architecture.md)).
- ReForge research and recovery: [`docs/research/`](https://github.com/maci0/reforge/blob/main/docs/research/README.md), [`tools/recovery/`](https://github.com/maci0/reforge/blob/main/tools/recovery/recovery-sources.md), and the Cedar VE study ([`2026-06-04-cedar-ve-encode-and-camera-fw.md`](https://github.com/maci0/reforge/blob/main/docs/research/ui-camera/2026-06-04-cedar-ve-encode-and-camera-fw.md): no HW H.264 encode, HW JPEG works, stock uses x264).
