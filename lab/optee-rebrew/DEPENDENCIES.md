# Stock T113 OP-TEE dependency and component inventory (Allwinner `sun8iw20p1`)

Complete component and provenance inventory for FlashForge's stock Allwinner T113 (`sun8iw20p1`) OP-TEE Secure World binary:

- `optee.bin`: `300,248 B` (7 sections, 1,229 `.ARM.exidx` functions, load VA `0x41b00000`), SHA-256 `7ccd7a54ae2142f68d6bac60e3e2b36ccbfa2ec677aa6ce84342cc6f1b821c99`
- `standby.bin` (embedded SRAM payload at `0x4000..0x7fff`): `8,400 B` (16,384-B wrapped region), SHA-256 `4b3d43d353d9419e107d556a2e4ded905ad658a59816ae0c18097b8b67decdca`

Both `optee.bin` and `standby.bin` reproduce byte-identically (`0` differing bytes) from upstream OP-TEE OS `3.7.0`, the tracked patches and clean-room vendor sources, built with Linaro GCC 5.3.1 (`2016.05`, `arm-linux-gnueabi`).

---

## 1. Component provenance summary

| Component | Version / Identity | Compiler / ABI | License | Upstream / Source |
|---|---|---|---|---|
| OP-TEE OS Core | `3.7.0` (commit `a2fa5018cb595a9cd9ab62e82c7485ca57a62084`) | Linaro GCC `5.3.1`, ARMv7-A Cortex-A7 Thumb-2 (`-Os -mthumb -mfloat-abi=soft -funwind-tables`) | BSD-2-Clause | [`OP-TEE/optee_os` (`3.7.0`)](https://github.com/OP-TEE/optee_os/tree/a2fa5018cb595a9cd9ab62e82c7485ca57a62084) |
| `libmpa` | Bundled OP-TEE OS `3.7.0` multi-precision arithmetic library (`lib/libmpa/`) | Same as OP-TEE core | BSD-2-Clause | Upstream `optee_os` `3.7.0` |
| `libtomcrypt` | Bundled OP-TEE OS `3.7.0` crypto library (`core/lib/libtomcrypt/`) + SM2/SM3/SM4 patches (`0001`, `0002`, `0019`) | Same as OP-TEE core | Unlicense / BSD-2-Clause | Upstream `optee_os` `3.7.0` + [`vendor/optee/stock-patches/`](../../vendor/optee/stock-patches/) |
| `libutils` and `libutee` / `ldelf` | Bundled OP-TEE OS `3.7.0` (`lib/libutils/`, `lib/libutee/`, `ldelf/`) + weak-symbol helper (`0022`) and `hardware_info_asm.S` | Same as OP-TEE core (`ldelf` embedded in `.rodata` `0x34000..0x39000`) | BSD-2-Clause | Upstream `optee_os` `3.7.0` + [`vendor/optee/stock-patches/`](../../vendor/optee/stock-patches/) |
| Allwinner `sun8iw20p1` Vendor CE / SID / Keybox / DRM / CAN | 49 reconstructed vendor functions (`6,544 B` code + `688 B` `.data` + `48 B` `smc_ops_table`) across 9 TUs: `sunxi_efuse.c`, `sunxi_ce.c`, `sunxi_keybox.c`, `sunxi_hash.c`, `sunxi_ta_preprocess.c`, `sunxi_smc_drm.c`, `sunxi_can_drv.c`, `sunxi_can.c`, `sunxi_can_smc.c` | Same as OP-TEE core (`WARNS=3 -Werror`) | Clean-room reconstruction | [`vendor/optee/vendor-ce-sid/`](../../vendor/optee/vendor-ce-sid/README.md) |
| Allwinner `sunxi_utils.ta` Pseudo-TA | 5 reconstructed functions (`724 B`, UUID `475f147a-69c5-11ea-10b8-005056977883`): `efuse_burn`, `sunxi_rpmb_key_burn`, `secure_object_down`, `invoke_command`, `mobj_get_va` | Same as OP-TEE core (`WARNS=3 -Werror`) | Clean-room reconstruction | [`vendor/optee/vendor-ta-core/`](../../vendor/optee/vendor-ta-core/README.md) |
| Allwinner SRAM Standby (`standby.bin`) | Standalone SRAM suspend/resume payload (`8,400 B`) + host wrapper and PSCI/CPU-control assembly (`16,384 B` wrapped region) | Linaro GCC `5.3.1`, ARM32 (`-marm -O2`) | Clean-room reconstruction | [`vendor/optee/standby-src/`](../../vendor/optee/standby-src/) and [`vendor/optee/standby-host-src/`](../../vendor/optee/standby-host-src/) |
| Carrier Stock Patches | 46 ordered patches (`0001`..`0046`) applied cleanly with `patch --fuzz=0` by [`build-stock-optee.sh`](../../tools/build/build-stock-optee.sh) | N/A | Clean-room reconstruction | [`vendor/optee/stock-patches/`](../../vendor/optee/stock-patches/) |
| Toolchain and Host Scripts | Linaro GCC `5.3.1` (`2016.05`), Python 3 (`pyelftools`, `cryptography`, `pycryptodome`) for TA signing / header generation | Host x86_64 Linux | GPL-3.0 / BSD / Apache-2.0 | `releases.linaro.org` + host packages |

---

## 2. Rebrew attribution and verification scope

- Rebrew workspace (`src/optee/`): catalogs all 54 reconstructed Allwinner vendor functions (`7,268 B` across 10 TUs: 49 from `vendor-ce-sid/` and 5 from `vendor-ta-core/sunxi_utils.c`). Each `src/optee/*.c` file is a thin `#include` wrapper that points at `../../vendor/optee/`, so Rebrew always verifies the canonical tracked sources.
- Full carrier and standby verification: [`tools/build/build-stock-optee.sh`](../../tools/build/build-stock-optee.sh) compiles both `standby.bin` (via [`tools/build/build-stock-optee-standby.sh`](../../tools/build/build-stock-optee-standby.sh)) and the complete OP-TEE OS `3.7.0` carrier from source and produces a byte-identical `optee.bin` (`300,248 B`, 0 differing bytes) when `OPTEE_STOCK_METADATA=1` is set.
