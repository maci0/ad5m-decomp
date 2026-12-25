# Documentation Index

Documentation for the **FlashForge Adventurer 5M / 5M Pro** (`sun8iw20` / Allwinner T113-S3) stock firmware decompilation and byte-identical rebuild.

## Top-Level Guides

- **[`REBUILDING-FROM-SOURCE.md`](REBUILDING-FROM-SOURCE.md)** — Fresh-clone to verified 7.8 GiB eMMC image guide (toolchains, checksums, source pins, L0→L4 builds, Rebrew verification).
- **[`FLASHING-AND-RECOVERY.md`](FLASHING-AND-RECOVERY.md)** — USB/partition/FEL/MCU flashing, UART/FEL/SWD debug pinouts, unbrick playbooks.
- **[`board-notes/full-firmware-rebuild-tracker.md`](board-notes/full-firmware-rebuild-tracker.md)** — Live completion tracker (✅/🔄/❌) across boot stages, kernel, partitions, userspace, and MCUs.
- **[`plans/2026-12-11-full-stock-os-rebuild-plan.md`](plans/2026-12-11-full-stock-os-rebuild-plan.md)** — 7-phase plan for rebuilding `p6` ext4 rootfs and the whole-disk eMMC image from source.

## Subdirectories

| Directory | Contents |
|---|---|
| [`board-notes/`](board-notes/README.md) | Hardware inventory, canonical eMMC partition map, stock rootfs provenance, upgrade paths, overclocking / 256 MB RAM swap, byte-identity gap ledger, proof JSONs. |
| [`reverse-engineering/`](reverse-engineering/README.md) | Binary RE reports for `firmwareExe` (11 docs in `stock-ui/`), stock Klipper config, N32G455 MCUs, BSP Linux 5.4.61 genealogy and build-ID provenance. |
| `plans/` | Phased rebuild plans ([`2026-12-11-full-stock-os-rebuild-plan.md`](plans/2026-12-11-full-stock-os-rebuild-plan.md)). |

> **ReForge OS docs** (deployment, OTA, security, mainline kernel): [`maci0/reforge`](https://github.com/maci0/reforge/tree/main/docs).
