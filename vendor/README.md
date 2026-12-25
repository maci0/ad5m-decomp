# Vendor sources, patches, and runtime components

Clean-room platform sources, minimal patches against pinned upstream trees, and retained GNU runtime sources for stock firmware builds.

> **Toolchains & upstream tarballs are never committed.** Stage toolchains in gitignored `vendor/toolchains/` and upstream Buildroot in `vendor/buildroot/`; see [`docs/REBUILDING-FROM-SOURCE.md`](../docs/REBUILDING-FROM-SOURCE.md).

## Directory layout

| Path | Description |
|---|---|
| `vendor/optee/` | Clean-room T113-S3 OP-TEE OS 3.7.0 reconstruction: |
| ├─ [`vendor/optee/standby-src/`](optee/standby-src/README.md) | 8,400-byte SRAM standby C/asm (`standby.bin`) + [`runtime/`](optee/standby-src/runtime/README.md). |
| ├─ [`vendor/optee/standby-host-src/`](optee/standby-host-src/README.md) | Host-side OP-TEE suspend/resume, PSCI, MMU, late-reset sources. |
| ├─ [`vendor/optee/stock-patches/`](optee/stock-patches/README.md) | Ordered patch series on upstream `OP-TEE/optee_os` `3.7.0`. |
| ├─ [`vendor/optee/vendor-ce-sid/`](optee/vendor-ce-sid/README.md) | Reconstructed Allwinner Crypto Engine (CE) & SID/eFuse drivers. |
| └─ [`vendor/optee/vendor-ta-core/`](optee/vendor-ta-core/README.md) | Reconstructed Allwinner keybox/SST/hardware-policy TA core. |
| `vendor/kernels/` | Allwinner T113-S3 Linux 5.4.61 BSP kernel patches: |
| ├─ [`vendor/kernels/patches/`](kernels/patches/README.md) | General BSP kernel fixes. |
| └─ `vendor/kernels/stock-patches/` | Stock-identical Linux 5.4.61 & `rtl8821cu.ko` patches for `tools/build/build-bsp-kernel-stock.sh`. |
| [`vendor/runtime/gcc-7.2.0-arm/`](runtime/gcc-7.2.0-arm/README.md) | Unmodified GNU ARM runtime (`_udivsi3`, `_divsi3`, `_dvmd_lnx`) built from source for `boot0` (replaces prebuilt `libgcc.a`). |
| [`vendor/upstream-snippets/pwm-sunxi-g_dev/`](upstream-snippets/pwm-sunxi-g_dev/README.md) | Reference Allwinner `pwm-sunxi` driver snippet. |
