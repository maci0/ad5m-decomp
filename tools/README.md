# Build and packing tools (`tools/build/`)

Deterministic, host-only build, packing, and verification scripts for all FlashForge AD5M / 5M Pro stock firmware layers. For end-to-end usage, toolchains, and source pins, see [`docs/REBUILDING-FROM-SOURCE.md`](../docs/REBUILDING-FROM-SOURCE.md).

## Top-level orchestrators

- `tools/build/build-stock-bootchain.sh`: runs the full L0/L1/p1/p2/p3 pipeline in this order: `board-data`, `boot0`, primary and backup U-Boot, OP-TEE, TOC1s, `reserved-gpt.bin`, `boot-resource.part`, `SHA256SUMS`. Supports `--dry-run`.
- `tools/build/build-stock-rootfs.sh`: runs the full L3 stock-ABI Buildroot pipeline in this order: `generate-stock-splashes.py`, `select-stock-model.py`, Buildroot `ad5m_stock_abi_defconfig`, `build-stock-ext4-parts.py`. Supports `--dry-run`.
- `tools/build/build-stock-disk-image.py`: assembles and verifies (`--verify`) the `7,818,182,656`-byte sparse eMMC image and its backup GPT.

## Scripts by firmware layer

### Layer 0: eMMC reserved prefix and SPL
- `tools/build/build-stock-boot0.sh` ([docs](build/README-stock-boot0.md)): builds `boot0.bin` (49,152 B) from pinned `szemzoa/sun8iw20_spl` and the retained GNU ARM runtime (`--commit-label 5224261`).
- `tools/build/pack-stock-boot0.py`: packs `boot0.bin` deterministically (eGON header, padding, checksum).
- `tools/build/build-stock-reserved-gpt.py`: builds the 36-MiB `reserved-gpt.bin` (protective MBR, primary GPT, 20-MiB Allwinner mirror, `sdmmc_arg`, `boot0`, TOC1 slots).

### Layer 1: secure world and bootloader (TOC1)
- `tools/build/build-stock-uboot.sh`: builds the primary 2023 (`--profile 2023-primary`) and backup April 2025 (`--profile 2025-backup`) U-Boot (966,656 B each).
- `tools/build/stock-uboot-image.py`: inspects and verifies U-Boot images.
- `tools/build/build-stock-optee-standby.sh`: compiles the 8,400-byte OP-TEE SRAM standby (`standby.bin`).
- `tools/build/build-stock-optee.sh`: builds the 300,248-byte OP-TEE secure OS carrier (`optee.bin`), which embeds the standby image.
- `tools/build/pack-stock-toc1.py` ([docs](build/README-stock-toc1.md)): packs the 1,343,488-byte unencrypted 3-member `sunxi-package` TOC1 (`u-boot`, `optee`, `dtb`).

### Layer 2: kernel, Wi-Fi module, boot partitions (`p1`..`p4`)
- `tools/build/build-bsp-kernel-stock.sh`: builds BSP Linux 5.4.61 (`Image`, `zImage`, `uImage`) and `rtl8821cu.ko` in `bubblewrap` with link-time `--build-id`.
- `tools/build/build-stock-board-data.py`: compiles the stock DTBs (`sunxi.dtb`, `toc-padded.dtb`, `u-boot-control.dtb`) and the `p2`/`p3` U-Boot environments (`env.bin`, `env-redund.bin`).
- `tools/build/build-stock-boot-resource.py`: builds the `p1` FAT16 `boot-resource.part` (35,264,512 B; clean or `--stock-layout`).
- `tools/build/generate-stock-splashes.py`: generates the BMP and BGRA32 boot splashes deterministically.
- `tools/build/build-stock-boot-img.py` and `tools/build/unpack-android-bootimg.py`: deterministic Android `boot.img` v0 builder (`p4`, 36,044,800 B) and unpacker.
- Kernel verification helpers: `calculate-stock-build-id.py`, `compare-stock-kernel.py`, `compare-stock-module.py`, `patch-stock-kernel-build-id.py`, `stock-kernel-wrappers.py`.

### Layer 3: rootfs (`p6`) and data (`p7`)
- `tools/build/select-stock-model.py`: stages the model-specific (`ad5m` or `ad5m-pro`) stock rootfs overlay.
- `tools/build/build-stock-ext4-parts.py`: builds the ext4 images for `p6` (`rootfs.ext4`) and `p7` (`udisk.ext4`) without root, deterministically, and with features Linux 5.4.61 can mount.
- `tools/build/env.sh`: sets the shared Buildroot environment variables.
- `tools/build/patches/`: source patches for `boot0` and U-Boot (`2023-primary`, `2025-backup`).

## Decompilation and ELF metadata tools (`tools/`)

- `tools/cpp_elf_import.py`: standalone importer of C++, Qt 4, and DWARF metadata from unstripped ELF targets (e.g., `firmwareExe`):
  - `summary <elf>`: lists `STT_FILE` TUs, Itanium ABI classes/vtables, Qt 4 `QMetaObject`s, DWARF `.debug_info`.
  - `tus <elf> [--rebrew-toml ...] [--emit-skeletons <dir>]`: groups functions by original `STT_FILE` TU (ARM/AArch64 `$t`/`$a`/`$x` mapping symbols + DWARF `low_pc` for global/weak attribution), reports Rebrew coverage, and scaffolds per-TU `.cpp` stubs.
  - `classes <elf> [--class <regex>] [--emit-headers <dir>]`: parses Itanium ABI RTTI (`_ZTI*` single/multiple/virtual bases & offsets), vtables (`_ZTV*` slot indices), and demangled `.symtab` methods; scaffolds `.h` headers.
  - `qt-meta <elf> [--class <regex>]`: decodes the Qt 4 `QMetaObject` (`*16staticMetaObjectE`) superclass, signals, slots, properties, enums, classinfo.
  - `dwarf <elf> [--emit-header <path>]`: extracts DWARF `.debug_info` compile units, struct layouts with byte offsets, and function ranges; emits a C header.
  - `consolidate <elf> [--rebrew-toml ...] [--src-dir ...] [--filter ...] [--emit-markdown <path>] [--json]`: prints a read-only plan for folding fragmented sources (`ff_batch*_*.cpp`, `lib_batch*_*.cpp`) into the original class/TU files. It groups matched functions by `STT_FILE`, isolates `moc_*.cpp`, refuses mixed `-O0`/`-O2`, flags duplicate-VA/unbound functions, and emits `rebrew source rehome ... --dry-run` + `rebrew test <target> --no-promote` / `rebrew test --all --no-promote` commands. Never moves bodies or edits the TOML.

