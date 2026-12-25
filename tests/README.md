# Verification test suite (`tests/release/`)

`pytest` / `unittest` verification suites and freestanding ARM QEMU guest fixtures for reconstructed AD5M stock firmware components.

## Running tests

The core host-side checks need no hardware and no proprietary blobs:

```bash
pytest -q tests/release/test_stock_boot_img.py \
          tests/release/test_stock_disk_image.py \
          tests/release/test_stock_kernel_build_id.py \
          tests/release/test_stock_boot0_packer.py \
          tests/release/test_stock_toc1_packer.py \
          tests/release/test_stock_board_data.py \
          tests/release/test_stock_rootfs_overlay.py \
          tests/release/test_ad5m_tools.py
```

The full release suite skips tests whose optional local toolchains, `qemu-arm`, or golden captures are missing:

```bash
pytest -q tests/release/
```

## Test categories (`tests/release/`)

| Category | Tests |
|---|---|
| L0: `boot0` and reserved GPT | `test_stock_boot0_packer.py`, `test_stock_boot0_runtime.py`, `test_stock_phase3.py` |
| L1: U-Boot, TOC1, and board data | `test_stock_uboot.py`, `test_stock_toc1_packer.py`, `test_stock_board_data.py`, `test_stock_boot_extract.py` |
| L1: OP-TEE standby and carrier | `test_stock_optee*.py` (30 suites) + `stock_optee_*_guest.c` / `stock_optee_host_suspend_fixture.S` freestanding QEMU ARM guests |
| L2: kernel, build ID, Wi-Fi, and `boot.img` | `test_stock_kernel.py`, `test_stock_kernel_build_id.py`, `test_stock_kernel_build_id_patch.py`, `test_stock_kernel_compare.py`, `test_stock_kernel_wrappers.py`, `test_stock_build_id.py`, `test_stock_module.py`, `test_stock_boot_img.py` |
| L3: rootfs, `ad5m-tools`, and whole-disk image | `test_stock_rootfs_overlay.py`, `test_ad5m_tools.py`, `test_stock_disk_image.py` |
