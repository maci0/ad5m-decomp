# Build & Packing Tools (`tools/build/`)

Deterministic, host-only build, packing, and verification scripts for all FlashForge AD5M / 5M Pro stock firmware layers. End-to-end usage, toolchains, and source pins: **[`docs/REBUILDING-FROM-SOURCE.md`](../docs/REBUILDING-FROM-SOURCE.md)**.

## Top-Level Orchestrators

- `tools/build/build-stock-bootchain.sh` — Full L0/L1/p1/p2/p3 pipeline (`board-data` → `boot0` → Primary & Backup U-Boot → OP-TEE → TOC1s → `reserved-gpt.bin` → `boot-resource.part` → `SHA256SUMS`); supports `--dry-run`.
- `tools/build/build-stock-rootfs.sh` — Full L3 stock-ABI Buildroot pipeline (`generate-stock-splashes.py` → `select-stock-model.py` → Buildroot `ad5m_stock_abi_defconfig` → `build-stock-ext4-parts.py`); supports `--dry-run`.
- `tools/build/build-stock-disk-image.py` — Assembles and verifies (`--verify`) the `7,818,182,656`-byte sparse eMMC image + Backup GPT.

## Scripts by Firmware Layer

### Layer 0 — eMMC Reserved Prefix & SPL
- `tools/build/build-stock-boot0.sh` ([docs](build/README-stock-boot0.md)) — Builds `boot0.bin` (49,152 B) from pinned `szemzoa/sun8iw20_spl` + retained GNU ARM runtime (`--commit-label 5224261`).
- `tools/build/pack-stock-boot0.py` — Deterministic eGON header/padding/checksum packer for `boot0.bin`.
- `tools/build/build-stock-reserved-gpt.py` — Builds 36-MiB `reserved-gpt.bin` (protective MBR, primary GPT, 20-MiB Allwinner mirror, `sdmmc_arg`, `boot0`, TOC1 slots).

### Layer 1 — Secure World & Bootloader (TOC1)
- `tools/build/build-stock-uboot.sh` — Builds Primary 2023 (`--profile 2023-primary`) and Backup April 2025 (`--profile 2025-backup`) U-Boot (966,656 B each).
- `tools/build/stock-uboot-image.py` — U-Boot image inspection/verification helper.
- `tools/build/build-stock-optee-standby.sh` — Compiles 8,400-byte OP-TEE SRAM standby (`standby.bin`).
- `tools/build/build-stock-optee.sh` — Builds 300,248-byte OP-TEE secure OS carrier (`optee.bin`, embedding standby).
- `tools/build/pack-stock-toc1.py` ([docs](build/README-stock-toc1.md)) — Packs 1,343,488-byte unencrypted 3-member `sunxi-package` TOC1 (`u-boot`, `optee`, `dtb`).

### Layer 2 — Kernel, Wi-Fi Module, Boot Partitions (`p1`..`p4`)
- `tools/build/build-bsp-kernel-stock.sh` — Builds BSP Linux 5.4.61 (`Image`, `zImage`, `uImage`) and `rtl8821cu.ko` in `bubblewrap` with link-time `--build-id`.
- `tools/build/build-stock-board-data.py` — Compiles stock DTBs (`sunxi.dtb`, `toc-padded.dtb`, `u-boot-control.dtb`) and `p2`/`p3` U-Boot envs (`env.bin`, `env-redund.bin`).
- `tools/build/build-stock-boot-resource.py` — Builds `p1` FAT16 `boot-resource.part` (35,264,512 B; clean or `--stock-layout`).
- `tools/build/generate-stock-splashes.py` — Generates deterministic BMP + BGRA32 boot splashes.
- `tools/build/build-stock-boot-img.py` & `tools/build/unpack-android-bootimg.py` — Deterministic Android `boot.img` v0 builder (`p4`, 36,044,800 B) and unpacker.
- Kernel verification helpers: `calculate-stock-build-id.py`, `compare-stock-kernel.py`, `compare-stock-module.py`, `patch-stock-kernel-build-id.py`, `stock-kernel-wrappers.py`.

### Layer 3 — Rootfs (`p6`) & Data (`p7`)
- `tools/build/select-stock-model.py` — Stages model-specific (`ad5m` or `ad5m-pro`) stock rootfs overlay.
- `tools/build/build-stock-ext4-parts.py` — Rootless, deterministic Linux 5.4.61-safe ext4 builders for `p6` (`rootfs.ext4`) and `p7` (`udisk.ext4`).
- `tools/build/env.sh` — Shared Buildroot env vars.
- `tools/build/patches/` — Source patches for `boot0` and U-Boot (`2023-primary`, `2025-backup`).

## Decompilation & ELF Metadata Tools (`tools/`)

- `tools/cpp_elf_import.py` — Standalone C++ / Qt 4 / DWARF ELF metadata importer for unstripped targets (e.g., `firmwareExe`):
  - `summary <elf>` — Inventory of `STT_FILE` TUs, Itanium ABI classes/vtables, Qt 4 `QMetaObject`s, DWARF `.debug_info`.
  - `tus <elf> [--rebrew-toml ...] [--emit-skeletons <dir>]` — Groups functions by original `STT_FILE` TU (ARM/AArch64 `$t`/`$a`/`$x` mapping symbols + DWARF `low_pc` for global/weak attribution), reports Rebrew coverage, scaffolds per-TU `.cpp` stubs.
  - `classes <elf> [--class <regex>] [--emit-headers <dir>]` — Parses Itanium ABI RTTI (`_ZTI*` single/multiple/virtual bases & offsets), vtables (`_ZTV*` slot indices), and demangled `.symtab` methods; scaffolds `.h` headers.
  - `qt-meta <elf> [--class <regex>]` — Decodes Qt 4 `QMetaObject` (`*16staticMetaObjectE`) superclass, signals, slots, properties, enums, classinfo.
  - `dwarf <elf> [--emit-header <path>]` — Extracts DWARF `.debug_info` compile units, struct layouts with byte offsets, and function ranges; emits a C header.
  - `consolidate <elf> [--rebrew-toml ...] [--src-dir ...] [--filter ...] [--emit-markdown <path>] [--json]` — Read-only plan to fold fragmented sources (`ff_batch*_*.cpp`, `lib_batch*_*.cpp`) into original class/TU files: groups matched functions by `STT_FILE`, isolates `moc_*.cpp`, refuses mixed `-O0`/`-O2`, flags duplicate-VA/unbound functions, and emits `rebrew source rehome ... --dry-run` + `rebrew test <target> --no-promote` / `rebrew test --all --no-promote` commands. Never moves bodies or edits the toml.

