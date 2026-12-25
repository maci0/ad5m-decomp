# OP-TEE reconstruction patch log

Chronological reconstruction log for Allwinner T113 (`sun8iw20p1`) `optee.bin` (stock `300,248 B`). Build via `tools/build/build-stock-optee.sh SOURCE_TAR NEW_OUTPUT_DIR [ORIGINAL_OPTEE_REFERENCE]` (optional reference is hash-checked and compared strictly post-build; zero reference bytes enter compilation; no hardware execution). Full 0-diff status and setup: [`lab/optee-rebrew/README.md`](../../../lab/optee-rebrew/README.md).

**Base:** [OP-TEE `3.7.0` (`a2fa5018cb595a9cd9ab62e82c7485ca57a62084`)](https://github.com/OP-TEE/optee_os/commit/a2fa5018cb595a9cd9ab62e82c7485ca57a62084), SHA-256 `1662d74cd682ebfe1d52b3ced8a61c2d490a12a011b9c4255a73bd6b460e1b58`; pinned Linaro GCC 5.3.1. Default build emits honest version `3.7.0-reforge-reconstruction`, `TEE_IMPL_GIT_SHA1=0x0`, `#1`, `SOURCE_DATE_EPOCH=1571399438`. Opt-in `OPTEE_STOCK_METADATA=1` selects `53fe17e2-dirty`, `0x53fe17e2`, `#6`, `1645174491` (`Fri Feb 18 08:54:51 UTC 2022`). Outputs: `artifacts/optee.bin` (raw `tee-pager.bin` + Allwinner header) and `artifacts/tee.bin` (standard loader container).

## Foundation Patches (`0001`–`0007`) & Target-Runtime Audit

- **`0001`–`0002`** (unmodified upstream): [SM4 (`ade6f848e084`)](https://github.com/OP-TEE/optee_os/commit/ade6f848e084d7c63f1e3866d7c059b8a9f9e834) and [SM3 (`47645577`)](https://github.com/OP-TEE/optee_os/commit/47645577).
- **`0003`–`0004`**: Reconstructed T113 platform (`0x41b00000` core, `0x41c00000` TA, 2 MiB SHM @ `0x41900000`, 16 MMIO records, `itr_core_handler`, 8250 `console_init`, stats + stack canary) and Allwinner 4,092-B image header + 8-KiB alignment (matches first 8,192 B outside 3 link-derived TA pubkey offsets). Baseline build (2026-10-26): `258,536 B`, SHA-256 `ed4b751ceda60a2247debbbed463695ffc84b3d9ffaa8035e32472345c9f2915` (bounded git discovery fixed parent-SHA `0x3f2be1b1` / `fc98f9a5...` leak). Link map extracts **0 members** from `libgcc.a` (all 193 members come from source-built OP-TEE `libutils`). [Audit](../../../docs/board-notes/stock-runtime-link-audit.json).
- **`0005` (hash-list installer)**: Thumb asm for `0x41b14f20` (172 B; 128 B exact outside 11 relocs; unwind `0x8004afb0` @ `0x46c28`). Carrier `258,536 B`, SHA-256 `ed608f12a28dcf68edf33f6901a40d1d7c609cb283e4fee5bf44ed406e760bd0`. QEMU: `python3 tests/release/test_stock_optee_hash_installer.py`. [Proof](../../../docs/board-notes/stock-optee-hash-installer-proof.json).
- **`0006` (SMC config)**: Thumb asm for `sunxi_smc_config` (`0x41b13adc`, 400 B; 352 B exact outside 12 relocs; unwind `0x80063faf` @ `0x46b60`; partitions <=16 blocks 32 KiB..4 GiB). Carrier `258,536 B`, SHA-256 `becab365f99411fee5de13460aa2fe2c4d7aa39f527b0920d9d1458d0fb4dc2e`. QEMU: `python3 tests/release/test_stock_optee_smc.py`. [Proof](../../../docs/board-notes/stock-optee-smc-proof.json).
- **`0007` (HW-ID policy)**: Thumb asm for `check_hardware_info` (`0x41b2bcd4`, 336 B; 276 B exact outside 15 relocs; 16-B XOR table exact; `.cantunwind` @ `0x479c0`). Carrier `258,536 B`, SHA-256 `e53b9b393bf567607263ebf4bec6db9626f33f1d5af0301a18491adccb9af53b` (12 bodies / 1,528 B matched outside relocs). QEMU (15 cases): `python3 tests/release/test_stock_optee_hardware_policy.py`. [Proof](../../../docs/board-notes/stock-optee-hardware-policy-proof.json).

## Standalone SRAM Standby & Host/PSCI Milestones (`0008`–`0016`)

Detailed byte/relocation counts, QEMU scopes, and test commands live in [`../standby-src/README.md`](../standby-src/README.md) and [`../standby-host-src/README.md`](../standby-host-src/README.md):

- **SRAM standby progression (`standby-src/`)**: [memory/runtime](../standby-src/README.md) (536 B) -> [delays](../standby-src/README.md#counted-delay-recovery-2026-10-28) (+116 B) -> [TWI](../standby-src/README.md#connected-twi-engine-2026-10-28) (932 B) -> [regulators/stack](../standby-src/README.md#connected-regulator-and-stack-recovery-2026-10-28) (2,696-B block) -> [PMIC setup/WFI](../standby-src/README.md#pmic-setup-grouped-control-and-secure-wfi-2026-10-28) (3,076-B block) -> [clock/suffix](../standby-src/README.md#clock-sequence-and-complete-initialized-suffix-2026-10-28) (4,556-B block) -> [full 8,400-B image](../standby-src/README.md#complete-initialized-image-and-dram-reconstruction-2026-10-28) (initially 8 address diffs from 16-B BSS gap, later 0 diffs via `standby_dram_state[110]`).
- **`0008` (standby wrapper)**: Embeds source SRAM image + 48-B ARM NOP tail + 7,936 zero bytes; carrier `283,112 B` (241,732 shared-extent diffs). [Proof](../../../docs/board-notes/stock-optee-standby-wrapper-proof.json).
- **`0009` (MMU split)**: `TTBCR_N_VALUE=5` (128 MiB / 512 B per thread); carrier `283,112 B`. [Proof](../../../docs/board-notes/stock-optee-mmu-split-proof.json).
- **`0010` (late reset)**: Links `reset-late.S` (`plat_cpu_reset_late`, 232 B, unwind `0x80a8b0b0`). [Proof](../../../docs/board-notes/stock-optee-late-reset-proof.json).
- **`0011` (secondary boot / PSCI)**: `CFG_BOOT_SECONDARY_REQUEST=y`, `CFG_PSCI_ARM32=y`; carrier `287,208 B`. [Proof](../../../docs/board-notes/stock-optee-secondary-boot-proof.json).
- **`0012`–`0016` (PSCI overrides)**: Links identification, CPU-on/affinity, watchdog reset, CPU-off, and CPU-suspend overrides ([details](../standby-host-src/README.md#psci-version-and-advertised-feature-responses)).

## Carrier Integration & Closure Patches (`0017`–`0032`)

- [0017](0017-source-arisc-wakeup.patch): ARISC wake handlers + typed standby state ([details](../standby-host-src/README.md#arisc-wake-configuration)).
- [0018](0018-runtime-memory-bounds.patch): Core/TA/SHM bounds for `core_pbuf_is` ([proof](../../../docs/board-notes/stock-optee-memory-bounds-proof.json)).
- [0019](0019-upstream-sm2-and-config.patch): Backports upstream OP-TEE SM2 DSA+PKE (`43be6453dd`..`72d11d95d4`, `algo=0`), sets `CFG_WITH_VFP=n`, `CFG_TEE_CORE_LOG_LEVEL=4`, `CFG_CRYPTO_SM2_{DSA,PKE}=y`; all 5 SM2 unwinds match (`0x8026afb0`, `0x802baeb0`, `0x800cafb0`, `0x80023faf`, `0x803aafb0`).
- [0020](0020-source-standby-host-integration.patch): Exports `reset_vect_table`/`unhandled_cpu`; links all 6 host standby units (`mmu.S`, `type.S`, `suspend.S`, `system-suspend.c`, `resume.S`, `resume-primary.S`) + 240-B `standby_host_configuration`.
- [0021](0021-source-entry-fast-vendor-smcs.patch): Fast-call SMCs in `entry_fast.c` (`0xb2000211`/`212` reg rw, `0xb200020f` DRM info, `0xb2000213` ARISC paras, `0xb2000214` resume entry, `0xb2000218`/`219`, `0xb200021b`).
- [0022](0022-ldelf-weak-sym-helper.patch): `ldelf/ta_elf_rel.c` weak-symbol helper (7/7 funcs / 1,808 B exact).
- [0023](0023-system-pta-secstor-workaround.patch): `"Secure Storage TA"` workaround in `core/pta/system.c` (`invoke_command` 2,096/2,096 B exact).
- [0024](0024-trace-level-and-config.patch): `CFG_TEE_CORE_LOG_LEVEL := 1` with runtime `IMSG`/`DMSG`/`FMSG` enabled in `trace.h`.
- [0025](0025-mmu-drm-mobj-phys-map-order.patch): Exact `phys_mem_map` order, `core_mmu_{is_drm_va,drm_va_to_pa,map_drm_user}`, `tee_mmu_set_ctx` DRM hook, `teecore_init_ta_ram` & `mobj_init` guards.
- [0026](0026-source-vendor-ce-sid-and-sunxi-utils-wiring.patch): Wires [vendor-ce-sid](../vendor-ce-sid/README.md) (9 C + 2 H) and [vendor-ta-core](../vendor-ta-core/README.md) (`sunxi_utils.ta`) into `sub.mk`, `entry_fast.c` (`0xb2000210`/`218`/`219`), and `ree_fs_ta.c`.
- [0027](0027-source-cache-api-custom-syscalls-ree-ta-close.patch): `CFG_CACHE_API := y`, DRM VA fallback in `svc_cache.c`/`cache.c`, custom syscalls SCN 71–74 (`TEE_SCN_MAX = 74`, closing `.data` delta to 0 B), `mobj_free` branch in `ree_fs_ta_close`.
- [0028](0028-source-driver-and-plat-link-order.patch): Aligns object/link order across `core_mmu.c`, `gic.c` (`sunxi_gic_secondary_cpuif_init`, `main_secondary_init_gic`), `entry_fast.c` (`0xb2000215` `tee_entry_efuse_rw`), `resume_primary.S`, and `core/drivers/sub.mk`.
- [0029](0029-source-entry-fast-efuse-noinline-and-main-order.patch): `__noinline` `tee_entry_efuse_rw`; consolidates `itr_core_handler`/`generic_boot_get_handlers`/`console_init` into `main.c`.
- [0030](0030-source-core-mmu-ree-fs-sm2-and-boot-fixes.patch): `CFG_TEE_RAM_VA_SIZE=0x100000`, `CFG_MMAP_REGIONS=24`, `CFG_SCTLR_ALIGNMENT_CHECK=n`, `core_init_mmu_map` EMSG (1,900 B), `ree_fs_ta_open` cleanup (556/42/54 B), `sm2-pke.c` `ltc_res != CRYPT_OK || inf` (968 B), `plat_cpu_reset_early` unwind (56 B), `warm_boot.S` (`0x070005c0 == 0xfa50392f`, `_start` 164 B) + `eGON.BT0` 1,068-B resume header (`1,352 B`).
- [0031](0031-source-entry-fast-gic-and-order-fixes.patch): `__noinline` `tee_entry_reg_rw` switch (220 B), `tee_entry_efuse_rw` (100 B), fast-SMCs `0xb2000064`/`217`/`218`/`219`, `sunxi_gic.c` (34 B), `generic_boot.c` resume+hooks (152/40 B), `handlers.c` / `hash_install_asm.S` / `hardware_info_asm.S` (392 B `CANTUNWIND`) ordering.
- [0032](0032-source-standby-host-unwind-directives.patch) (post-copy): EHABI unwind directives on `type.S` (52 B `0x80028400`), `suspend.S` (532 B `0x8002a9b0`), and `mmu.S`; drops relocated symbols from `cpu_suspend.S`/`system_suspend.c`.

**Checkpoint (`0001`–`0032`):** Exact **300,248 B** (0-B delta, 0 `WARNS=3` warnings). Confirmed stock uses upstream dev TA key (`keys/default_ta.pem`, exponent `65537` @ `0x39c64`, 256-B modulus exact). `.rodata` (`0x41b34000`) & `.data` (`0x41b49000`, `0x4d8` B, 0 non-pointer diffs) on stock page boundaries; 16-KiB standby wrapper 0 diffs; `.ARM.exidx` 1,215/1,229 default (1,217/1,229 with `OPTEE_STOCK_METADATA=1`).

## Wave 6: `.ARM.exidx` 1,226/1,229 & `.bss` End (`0033`–`0034`)

- **`0033-source-entry-fast-main-otp-and-submk-order.patch`**: Moves fast-SMC helpers below `tee_entry_exchange_capabilities` (`DMSG` line 125) and matches 756-B `__tee_entry_fast` dispatch; moves `tee_otp_get_die_id` (52 B) / `tee_otp_get_hw_unique_key` (36 B) to `main.c`; splits `sunxi_dump.c`, `sunxi_smc_drm_info.c`, `sunxi_smc_ops.c` in `core/drivers/sub.mk`.
- **`0034-source-driver-func-order.patch`** (post-copy): 4-B aligns `standby_host_configuration` (`uint32_t[60]`, closing `-240 B` `.bss` end to exact `0x41b54efc`); moves `standby_cpu_get_core` (48 B) to `cpu_suspend.S` with `.rodata.str1.1` string merging (-191 B dupes); reorders `efuse_search_key_by_name` and trims split driver halves.
- **Checkpoint (`OPTEE_STOCK_METADATA=1`):** Header 3 diffs (`0x0104` `-15 B` `.rodata`, `0x21b4`/`0x21bc` `-4 B` from `sunxi_keybox_store`); `.ARM.exidx` 1,226/1,229 (first 339 funcs `va_delta=0`, trailing 888 at `-4 B`).

## Wave 7: `.rodata` & `.ARM.exidx` Closure (`0035`–`0037`)

- **`0035-source-entry-std-order.patch`**: Fixes `copy_in_params`/`default_mobj_init` swap (`-fno-toplevel-reorder`, stock `.bss` order, `+1` `__LINE__` at 52/461/513/527). Alongside `sunxi_keybox.c` (`__builtin_expect` closing `sunxi_keybox_store` 692->696 B, snapping all 888 trailing VAs to `0`) and `sunxi_utils.c` (`int res;` matching `{r4-sl, lr}` unwind, 174->36 diffs).
- **`0036-source-rodata-uid-and-drift.patch` & `0037-source-rodata-drivers-post-copy.patch`**:
  - `utee_syscalls.h` (+17 `DECL_UID` from 4 Allwinner syscalls) + `ta_elf_rel.c` (`size_t st_shndx __unused`, +1 `DECL_UID`): embedded `ldelf` (`0x34000..0x39000`, 20,480 B) -> **0 diffs**.
  - Core header `DECL_UID` alignment (`core_mmu.h` +9, `tee_svc.h` +9, `tee_mmu.h` +6): snaps 20 core TUs to **0 diffs**.
  - Closes `-15 B` `.rodata` drift (`+1 B` `generic_boot.c` `\n`, `tee_mmu.c`/`mobj.o` merge, `register_phys_mem_pgdir` moved to `sunxi_ce.c`, `+18 B` `"%s not implement\n"`, `-4 B` `hash_install_asm.S` `.rodata.str1.1` tail-merge): `hdr 0x0104 = 0x00041f42` exact, `ta_pub_key..libutils` (`0x41f42..0x45de0`, 16,030 B) **0 diffs**.
- **Checkpoint (`0001`–`0037`, `OPTEE_STOCK_METADATA=1`):** Header, standby, `.ARM.exidx` (1,229/1,229), `.ARM.extab`, `.data` all **0 diffs**; `.text` 2,372 diffs (98.68%); total `10,481` diffs (96.51%, down from `166,266`).

## Wave 10: `.text` / `.rodata` / `.bss` Closure (`0041`–`0042`)

Reduces diffs **795 B -> 224 B (99.9254% exact, -571 B)** (deterministic SHA-256 `3a8afa51d3a01215eed8fae09ff038188a09be9f51cef4ddf8fb28ce8cb76b54`; later closed to 0 B in `0043`–`0046`):

- **`0041-source-wave10-core.patch`**: `entry_std.c` `-fno-ipa-cp` + 4 `DECL_UID` pads (**-209 B -> 0**); weak `is_{read,write}_addr_valid` moved to `handlers.c` + `#line 125` (**-30 B -> 0**); `CORE_MEM_TEE_RAM` `0x80000` in `core_pbuf_is` (**-2 B -> 0**); `#line` fixes across `ree_fs_ta.c`/`thread.c`/`thread_optee_smc.c`/`generic_boot.c`/`tee_mmu.c`/`init.c` (**-14 B -> 0**).
- **`0042-source-wave10-post-copy.patch`**: `standby_counter_frequency` moved to `main.c` (**-15 B -> 0**); `can_ccu_base` -> `can_ccu_map` (**-4 B -> 0**); `smc_asm.S` `.rodata.str1.1` `"aMS",%progbits,1` (**-12 B** strings, **-19 B** veneers); `sunxi_ta_preprocess.c` `always_inline` `decrypt_ta_body` + 7 `DECL_UID` pads (**-97 B -> 0**); `sunxi_keybox_store` restructure (**-219 B** `.text`, +54 B `.rodata`); `sunxi_utils.c` `#line` 63/93/130/137/232 (**-4 B**).
- **Remaining 224 B at Wave 10:** `sunxi_keybox_store` 130 B (76 `.text` + 54 `.rodata`), `console_init` 34 B, `secure_object_down` 28 B, `tee_shm_phys_to_virt` 23 B, ARM/Thumb veneers 9 B.
