# Allwinner sun8iw20p1 (T113) OP-TEE `sunxi_utils.ta`, `ldelf` weak-symbol helper, and core/MMU/config deltas

These are source-only reconstructions for G02 OP-TEE (`optee.bin`, stock 300,248 B, SHA-256 `7ccd7a54ae2142f68d6bac60e3e2b36ccbfa2ec677aa6ce84342cc6f1b821c99`), compiled and verified with the pinned Linaro GCC 5.3.1 (`arm-linux-gnueabi-`) under full OP-TEE `WARNS=3 -Werror`.

## Files in `vendor/optee/vendor-ta-core/`

1. `sunxi_utils.c`: the Allwinner `sunxi_utils.ta` pseudo-TA (`core/pta/sunxi_utils.c`, UUID `475f147a-69c5-11ea-10b8-005056977883`, `PTA_DEFAULT_FLAGS`):
   - `efuse_burn` (`0x41b16fa8`): 188/188 B exact
   - `sunxi_rpmb_key_burn` (`0x41b17064`): 36/36 B exact (Rebrew `STATUS → RELOC`)
   - `secure_object_down` (`0x41b17088`): 384/384 B near-exact (exact size, frame, control flow, and EMSG lines 93/130/137; only register rotation differs)
   - `invoke_command` (`0x41b17208`): 100/100 B exact (Rebrew `STATUS → RELOC`)
   - `mobj_get_va` (`0x41b2dc3c`): 16/16 B exact (out-of-line static inline from `mobj.h`)
   - Calls `sunxi_efuse_write`, `tee_otp_get_hw_unique_key`, `sunxi_aes_decrypt_with_hardware_key`, `sunxi_keybox_store`, `sunxi_keybox_read` (provided by `vendor/optee/vendor-ce-sid/`).

2. `0022-ldelf-weak-sym-helper.patch`, for `ldelf/ta_elf_rel.c`:
   - Adds `__sunxi_resolve_weak_sym`, `sunxi_resolve_weak_sym_helper`, and an `STB_WEAK` fallback in `ta_elf_resolve_sym`, matching the exact stock assert/`err` line numbers (44, 71, 82, 105, 132, 144, 195, 208).
   - 7/7 functions (1,808/1,808 B) are exact against stock `ldelf_data` (`0x34000..0x39000`).

3. `0023-system-pta-secstor-workaround.patch`, for `core/pta/system.c`:
   - Adds the `"Secure Storage TA"` `TEE_ERROR_GENERIC` workaround in `system_open_ta_binary` (`"seems Secure Storage TA not recognized by optee client, go on"`).
   - `invoke_command` (`0x41b16778`): 2,096/2,096 B exact.

4. `0024-trace-level-and-config.patch`, for `core/arch/arm/plat-sun8iw20p1/conf.mk` and `lib/libutils/ext/include/trace.h`:
   - Sets `CFG_TEE_CORE_LOG_LEVEL := 1`. This matches stock `trace_level = 1` in both core `.data` @ `0x49004` and `ldelf` `.data`. It removes `dhex_dump` / `"Hex dump error"` from both core and `ldelf`, and `TRACE_SYSCALLS` / `"syscall #%zu (%s)"` with the 4-byte `tee_svc_syscall_table` entries.
   - Unconditionally enables `IMSG`/`DMSG`/`FMSG` in `trace.h` so runtime `trace_set_level()` works while compile-time `TRACE_LEVEL == 1` stays. This matches stock, where all `IMSG`/`DMSG`/`FMSG` strings are present in `.rodata`.

5. `0025-mmu-drm-mobj-phys-map-order.patch`, for `core/arch/arm/include/mm/core_mmu.h`, `plat-sun8iw20p1/main.c`, `core/arch/arm/mm/{core_mmu.c,core_mmu_v7.c,tee_mmu.c,mobj.c}`:
   - Reverses the 16 `register_phys_mem*` declarations in `main.c` so GCC 5.3.1 emits `phys_mem_map` in exact stock order (`SRAM_BASE` to `0x03040000 + 0x800`).
   - Adds `core_mmu_is_drm_va` (`0x41b2c280`, 32/32 B exact), `core_mmu_drm_va_to_pa` (`0x41b2c2a0`, 16/16 B exact), and `core_mmu_map_drm_user` (`0x41b2c682`, 48/48 B exact, maps the 32 MiB DRM region at user VA `0x02000000` with `0xc1e` L1 section descriptors).
   - Updates `tee_mmu_set_ctx` (`0x41b0e3a0`, 124/124 B exact) to call `core_mmu_map_drm_user(&map, smc_get_drm_addr(), smc_get_drm_size(), 0x02000000)` (linking against `smc_get_drm_addr`/`smc_get_drm_size` in `vendor-ce-sid/sunxi_smc_drm.c`).
   - Updates `teecore_init_ta_ram` (`0x41b0e994`, 180/180 B exact) with the `"No TA RAM found, skip TA RAM init"` early return, and `mobj_init` (`0x41b0f890`, 120/120 B exact) with the `if (tee_mm_sec_ddr.entry)` guard.

## Additional cataloged non-CE/non-SID deltas (for the final integration pass)

- 17+ single-immediate core diffs: all identified as `assert()` / `DMSG()` `__LINE__` shifts caused by stock edits earlier in `thread.c` (+1/+7), `abort.c` (+5), `core_mmu.c` (+30/+34/+41), `tee_mmu.c` (+1), `core_mmu_v7.c` (+4/+6).
- Custom TEE syscalls SCN 71..74 (`TEE_SCN_MAX = 74` in `arch_svc.c`; the +4 lines move `tee_svc_handler` to line 208): `0x41b2e16c` (4 B, tail-calls `0x41b13d3c`), `0x41b2e170` (4 B, tail-calls keybox read at `0x41b1409c`), `0x41b2e174` (20 B, calls efuse read at `0x41b2d812`), `0x41b19648` (68 B, calls `sunxi_efuse_write` at `0x41b14b1c`).
- `syscall_cache_operation` (`0x41b100c0`) calls `core_mmu_is_drm_va` (`0x41b2c280`) as a fallback when `tee_mmu_check_access_rights` fails.
- `generic_boot.c`: stock places `generic_boot_resume_primary` (`0x41b0c038`, 84 B) immediately after `generic_boot_init_secondary` (`0x41b0bff4`, 68 B) rather than in `plat-sun8iw20p1/resume_primary.S`.
- Version string and build metadata: `TEE_IMPL_VERSION=53fe17e2-dirty`, `SOURCE_DATE_EPOCH=1645174491` (`Fri Feb 18 08:54:51 UTC 2022`), build count `#6`.

## Integration into `tools/build/build-stock-optee.sh`

Patches `0022`..`0025` live canonically in `vendor/optee/stock-patches/`, alongside the wiring patch `0026-source-vendor-ce-sid-and-sunxi-utils-wiring.patch`. `tools/build/build-stock-optee.sh` first applies its `patches` list (`0001`..`0041`, excluding the post-copy set) from `vendor/optee/stock-patches/` with `patch --batch --forward --fuzz=0 -p1`. It then copies `vendor/optee/vendor-ta-core/sunxi_utils.c` and `vendor/optee/vendor-ce-sid/*.{c,h}` into the extracted upstream source tree. Last, it applies its `post_copy_patches` list (`0032`, `0034`, `0037`, `0039`, `0042`..`0046`) from the same directory with the same options.
