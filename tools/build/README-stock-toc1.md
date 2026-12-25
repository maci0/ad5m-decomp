# Stock AD5M TOC1 packing

`pack-stock-toc1.py` constructs the unencrypted 3-member `sunxi-package` from explicit payloads (no reference image/header/proprietary tool required). Refuses to overwrite existing outputs.

```sh
python3 tools/build/pack-stock-toc1.py \
  SOURCE_BUILD/u-boot.bin SOURCE_BUILD/optee.bin SOURCE_BUILD/toc-padded.dtb \
  NEW_OUTPUT/sunxi-package.bin
```

Callers must establish payload provenance. Both U-Boot profiles (`2023-primary`, `2025-backup`) and both 59,392-B padded TOC DTBs (`toc.dts` PWM6, `toc-backup.dts` PWM7) are reconstructed byte-identically from source; OP-TEE source closure is tracked under G02.

Wire format (`include/private_toc.h`): 64-B main header + 368-B item headers; 3 unencrypted binary items (`u-boot`, `optee`, `dtb`), zero run addresses/indices and zero main serial/status/version/reserved fields; terminal tags `0x3b45494d` (main) / `0x3b454949` (item); 2-KiB payload alignment; 16-KiB zero-padded container; checksum is LE32 word sum mod 2^32 with checksum field temporarily `0x5f0a6c39`.

## Source-Built Members

- **Primary 2023 U-Boot** (`31aaa8a085b4985dafdad87d97637fcc1d35a300101295edfaf51c826ff53019`, 966,656 B):
  `tools/build/build-stock-uboot.sh --profile 2023-primary SOURCE_ZIP CROSS_PREFIX OUTPUT_DIR`
- **Backup 2025-04-18 U-Boot** (`b31940650d2072b403cd109b4def5e435abf1326f8fd1292d67c83d0898ecfe3`, 966,656 B):
  `tools/build/build-stock-uboot.sh --profile 2025-backup SOURCE_ZIP CROSS_PREFIX OUTPUT_DIR`
  Applies `tools/build/patches/stock-uboot-2025-backup.patch` to `CamelShoko/longan-t113-u-boot-2018` (`fc662c13...`): reverts 2023 debug `printf`s and `cmd/sunxi_burn.c` early return, updates `drivers/mmc/` (`uboot2018:2023-08-29 10:12:00`) + `drivers/sunxi_flash/sunxi_flashmap.c`, adds FlashForge `ifreq = CLK_25M;` cap in `sunxi_switch_to_best_bus`. Uses identical `br-external/board/ad5m/stock/u-boot-control.dts` (`488d06df...`). Fixed factory build metadata (private Git repo unrecovered): 128-B `/dev/urandom` `sunxi_challenge[]`, `LOCALVERSION=-g2a24076-dirty`, timestamp `Apr 18 2025 - 11:25:23 +0800`.
- **Primary TOC DTB** (`2629b7fca484cad18a8a80094a6d3dcc544720637ea3ff0f28fb7ab385672c29`, 59,392 B): `br-external/board/ad5m/stock/toc.dts` (PWM6) compiled via `dtc`, zero-padded to 59,392 B.
- **Backup TOC DTB** (`9cc6dbe97217514628c34741d905224e75e28c0958745cc552cbe438fc7f1e04`, 59,392 B): `br-external/board/ad5m/stock/toc-backup.dts` (PWM7, matches `kernel.dts`, 1-B diff at `0x8a67`), zero-padded to 59,392 B.

## Verification

Paired with OP-TEE (`7ccd7a54...`), both golden TOCs match byte-for-byte (1,343,488 B):
- Primary: `9345c28b17c90b994e7688bf611ca275b5be230ce6e9a0e9e74b8c7983f1bc07`
- Backup: `8f6d733683e8e3bba479584983002be88fca56de01b08b4ddc8f0d84a9664849`

Reference OP-TEE is used only for validation (never committed or implicitly consumed). See [proof record](../../docs/board-notes/stock-toc-format-proof.json). No package has been flashed or booted on hardware.

```sh
python3 tests/release/test_stock_toc1_packer.py   # layout, alignment, padding, checksum, empty-input, no-overwrite
python3 tests/release/test_stock_uboot.py
```
