# Verification Test Suite (`tests/release/`)

`pytest` / `unittest` verification suites and freestanding ARM QEMU guest fixtures for reconstructed AD5M stock firmware components.

## Running Tests

Core host-side checks (no hardware or proprietary blobs):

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

Full release suite (auto-skips tests missing optional local toolchains, `qemu-arm`, or golden captures):

```bash
pytest -q tests/release/
```

## Test Categories (`tests/release/`)

| Category | Tests |
|---|---|
| **L0 — `boot0` & Reserved GPT** | `test_stock_boot0_packer.py`, `test_stock_boot0_runtime.py`, `test_stock_phase3.py` |
| **L1 — U-Boot, TOC1 & Board Data** | `test_stock_uboot.py`, `test_stock_toc1_packer.py`, `test_stock_board_data.py`, `test_stock_boot_extract.py` |
| **L1 — OP-TEE Standby & Carrier** | `test_stock_optee*.py` (30 suites) + `stock_optee_*_guest.c` / `stock_optee_host_suspend_fixture.S` freestanding QEMU ARM guests |
| **L2 — Kernel, Build-ID, Wi-Fi & `boot.img`** | `test_stock_kernel.py`, `test_stock_kernel_build_id.py`, `test_stock_kernel_build_id_patch.py`, `test_stock_kernel_compare.py`, `test_stock_kernel_wrappers.py`, `test_stock_build_id.py`, `test_stock_module.py`, `test_stock_boot_img.py` |
| **L3 — Rootfs, `ad5m-tools` & Whole-Disk Image** | `test_stock_rootfs_overlay.py`, `test_ad5m_tools.py`, `test_stock_disk_image.py` |
