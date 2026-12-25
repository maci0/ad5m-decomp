# Secure-world standby caller helpers

These are reconstructed ARM/Thumb units for the main secure OS, separate from the `../standby-src/` SRAM image. All tests below run in userspace QEMU with modeled MMIO and privileged hooks; no hardware SMC, cache/MMU, reset, power, or suspend/resume execution has been performed. Unless noted, two clean carrier builds reproduce identical deployable binaries, while the earlier staged checkpoints failed strict whole-carrier equality.

## MMU / cache helpers (`mmu.S`)

`mmu.S` reconstructs the 5 contiguous Thumb helpers at `0x41b2c966..0x41b2ca2b` (198 B in total). 190/198 B match stock outside 2 external call relocations, both to upstream `dcache_op_all`, whose 20-B body matches source OP-TEE. The delay loop, cache ops, SCTLR/ACTLR accesses, and barriers keep the stock order. The caller disables the D-cache, enters the ARM SRAM image, enables the MMU, then disables the MMU; symbol names describe register effects. QEMU checks all 6 symbolic relocations and 6 delay inputs. [Proof](../../../docs/board-notes/stock-optee-host-mmu-proof.json).

```sh
python3 tests/release/test_stock_optee_host_mmu.py
```

## Suspend caller (`suspend.S`)

This is a 532-B text/literal unit; 380/532 B match outside 38 call/data relocations (object-level check). Ten QEMU cases cover both standby types and 0..4 PMU-byte pairs. They use a test-only 16-KiB wrapper and an ARM entry recorder, linked away from SRAM, and verify all 240 parameter bytes, the wrapper suffix, 12 diagnostics, and cache/copy/entry/return order. [Proof](../../../docs/board-notes/stock-optee-host-suspend-proof.json).

```sh
python3 tests/release/test_stock_optee_host_suspend.py
```

## Standby-type reader (`type.S`)

This 52-B reader sits at `0x41b11354`; 36/52 B match outside 1 call and 3 data relocations. The request flags at offset 4 select type 2 if bit 3 is set, else type 1; the audio diagnostic is preserved. QEMU verifies 1,024 cases (256 low bytes × 4 upper-word patterns) and that request words stay unchanged. The reader is linked directly into the 10 suspend caller cases. [Proof](../../../docs/board-notes/stock-optee-host-type-proof.json).

```sh
python3 tests/release/test_stock_optee_host_type.py
```

## ARM resume entry and reset path (`resume.S`)

`resume.S` has the branch at `0x41b0c0fc` and a 156-B ARM routine at `0x41b0c52c..0x41b0c5c7` (100/156 B match outside 14 relocations). The link test uses trap fixtures to verify ARM/Thumb modes, the unsupported-CPU and vector branches, and zero unresolved symbols. `__get_core_pos` and all three `cpu_mmu_enable*` bodies (92 B) match upstream OP-TEE byte for byte. Three vendor setup calls use descriptive names; none is an empty stub. [Proof](../../../docs/board-notes/stock-optee-host-resume-proof.json).

```sh
python3 tests/release/test_stock_optee_host_resume.py
```

## Stock MMU split restored

Patch `0009-source-mmu-table-split.patch` restores `TTBCR_N_VALUE=5` (128 MiB / 128 L1 entries / 512 B per thread; upstream uses 7). Initializer diffs drop from 31 to 11. Outside 6 relocations, only the panic line differed (253 vs 249); no line padding is applied. At that checkpoint the carrier was 283,112 B (+40 shared-extent diffs from the layout shift caused by the table size; debug ELFs differ). [Proof](../../../docs/board-notes/stock-optee-mmu-split-proof.json).

## Late-reset hook and console binding

Primary reset and resume call `plat_cpu_reset_late`, then `console_init`. In patch 0004, `console_init` scans 6 UART clock bits and registers an 8250 console. A host test covers 128 cases (64 masks × 2 upper-bit patterns) and the no-port diagnostic; the instruction shape differs from stock. `reset-late.S` (patch 0010) provides a strong `plat_cpu_reset_late` (primary counter/CCU init, secondary CNTFRQ restore): 232 B in total, of which 196 B match outside 9 relocations, unwind `0x80a8b0b0`. [Proof](../../../docs/board-notes/stock-optee-late-reset-proof.json).

```sh
python3 tests/release/test_stock_optee_console.py
python3 tests/release/test_stock_optee_host_resume.py
```

## Primary resume initialization

`resume-primary.S` implements `generic_boot_resume_primary` (84 B; 44 B match outside 10 relocations; unwind `0x8001a8b0`) and two observed `bx lr` hooks, whose names describe call placement. Sixteen QEMU cases model NSACR reads and writes with a SIGILL handler while executing all other Thumb instructions natively. They check call order, masking, the saved entry, preserved NSACR bits, diagnostics, and return. The [proof](../../../docs/board-notes/stock-optee-resume-primary-proof.json) also documents the saved-entry producer `0xb2000214` (stores a1, returns the secure resume vector in a0, cleans/invalidates the D-cache).

```sh
python3 tests/release/test_stock_optee_resume_primary.py
```

## Secondary-boot and PSCI source inputs

Patch 0011 enables `CFG_BOOT_SECONDARY_REQUEST=y` and `CFG_PSCI_ARM32=y`, which reproduces 4 unchanged upstream C functions (`generic_boot_core_release`, `generic_boot_core_hpen`, `smc_std_handler`, `tee_psci_handler`): 330 B in total, of which 238 B match outside 23 relocations. The compiler drops the spin-table store without a source change. At this checkpoint the carrier was 287,208 B (vs stock 300,248 B); 5 upstream PSCI defaults matched and 8 platform overrides remained. [Proof](../../../docs/board-notes/stock-optee-secondary-boot-proof.json).

## PSCI version and advertised feature responses

`psci-identification.c` (patch 0012) provides a strong `psci_version` (PSCI 1.0) and `psci_features` (advertising only VERSION, SYSTEM_RESET, FEATURES, SYSTEM_SUSPEND). All 42 instruction bytes and unwind descriptors match stock directly under `-Os` with zero relocations. QEMU checks 262,148 IDs across normal/wrong-owner/64-bit/boundary namespaces. [Proof](../../../docs/board-notes/stock-optee-psci-identification-proof.json); see [CPU-suspend handshake](#cpu-suspend-handshake).

```sh
python3 tests/release/test_stock_optee_psci_identification.py
```

## PSCI system-suspend wrapper

`system-suspend.c` reconstructs the 28-B wrapper at `0x41b11338` (16 B match outside 3 relocations; unwind `0x80b108a9`; asserts `sm_nsec_ctx.mon_lr` at `0x7c`) and the 2-B `bx lr` pre-suspend hook. Ten composed QEMU cases run the wrapper with `suspend.S` and `type.S`. They check the saved global, `mon_lr`, untouched monitor fields, the ignored context ID, the zero return, and the parameter/diagnostic path. [Proof](../../../docs/board-notes/stock-optee-system-suspend-proof.json).

```sh
python3 tests/release/test_stock_optee_system_suspend.py
```

## CPU-on and affinity control

`cpu-control.S` (patch 0013) retains `psci_cpu_on`, `psci_affinity_info`, and the outlined current-core query (252 B; 172 B match outside 20 relocations; both compact unwinds and the 12-B current-core unwind match). It reuses the upstream 24-B context setter. QEMU verifies 1,024 CPU-on, 6,288 affinity, and 1 IRQ-mask assertion case on private arrays. Stock quirks are preserved: CPU-on checks only the low byte of the ID; affinity ignores the level, uses ARM register-shift semantics, and can clear a control bit while reporting status. `plat_init` maps `0x41b49d00` to `0x09010000` (`cpucfg_base`) and `0x41b49d0c` to `0x07000400` (`rtc_base`). [Proof](../../../docs/board-notes/stock-optee-cpu-control-proof.json).

```sh
python3 tests/release/test_stock_optee_cpu_control.py
```

## Watchdog system reset

`system-reset.S` (patch 0014) provides a strong `psci_system_reset` (32 B; 28 B match outside 1 `phys_to_virt_io` relocation; 12-B unwind matches). It maps `0x07020800`, writes `0x203` at `+0x10` and `0x0d140001` at `+0x14`, then enters a non-returning WFI loop. Four QEMU cases verify the writes and untouched words, and confirm non-return by signal termination. [Proof](../../../docs/board-notes/stock-optee-system-reset-proof.json).

```sh
python3 tests/release/test_stock_optee_system_reset.py
```

## CPU-off wrapper and reused cache shutdown

`cpu-off.S` (patch 0015) provides a strong `psci_cpu_off` (60 B; 36 B match outside 6 relocations; unwind `0x80028400`). It accepts only core 1 (others return -2) and preserves the diagnostic, cache-shutdown call, exception mask 7, and WFI loop. It reuses upstream `psci_armv7_cpu_off` (52 B; matches outside 3 relocations) and `psci_disable_smp` (20 B exact). QEMU checks 5 invalid cores and 4 terminal paths. [Proof](../../../docs/board-notes/stock-optee-cpu-off-proof.json).

```sh
python3 tests/release/test_stock_optee_cpu_off.py
```

## CPU-suspend handshake

`cpu-suspend.S` (patch 0016) provides a strong `psci_cpu_suspend` (204 B; 152 B match outside 13 relocations; unwind `0x8003acb0`) and an exact 14-B helper that disables the GIC CPU interface. It reuses the verified RTC/GIC IO maps. Ten invalid-state and 8 terminal QEMU cases cover both cores and 4 affinity levels (diagnostics, state-ID rejection, RTC magic/vector/power, context publication, GIC control, call order, ARM shift semantics). [Proof](../../../docs/board-notes/stock-optee-cpu-suspend-proof.json). All 8 platform PSCI overrides have retained source: 7 are linked by patch 0016, and system suspend is wired in patch 0020.

```sh
python3 tests/release/test_stock_optee_cpu_suspend.py
```

## ARISC wake configuration

Patch 0017 links `arisc-wakeup.S` and typed `standby-state.c` through the OEM fast-call route and restores the 4-thread config. Commands `0x83000025`/`0x83000026` clear/set wake IRQs `< 1024`, or set/clear the timeout when the top 2 argument bits are set. Command `0x83000064` normalizes the enable byte and stores 2 arguments. IRQ 35 selects audio standby via `type.S`. See the ARISC proof for the modeled execution scope.
