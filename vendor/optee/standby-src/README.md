# Standalone SRAM standby reconstruction

Current build (2026-10-28) emits the **complete 8,400-byte initialized SRAM image** (7,144 B functions + 1,256 B parameter/data/literals), **100% byte-identical** to stock without normalization (SHA-256 `4b3d43d353d9419e107d556a2e4ded905ad658a59816ae0c18097b8b67decdca`, 0 diffs). BSS spans 460 B (`.bss` `0x220d0..0x2229c` exclusive: saved SP, 440-B `standby_dram_state[110]`, aux word `0x2228c`, TWI state `0x22290`); the entry clear loop uses unsigned `BLS` and clears **through `0x2229c` inclusively** (1 B past the last BSS object).

**Global notes:**
- Verified compiler profile: pinned Linaro GCC 5.3.1, `-O2 -marm -march=armv7-a -mtune=cortex-a9 -ffreestanding -fno-builtin -fno-unwind-tables -ffunction-sections` (does not establish original compiler/C spelling).
- All unit tests below use dual copied-source repeatability checks (no undefined symbols / no imported target runtime) and userspace ARM QEMU against virtual MMIO banks (SIGSEGV trap emulates word loads/stores). No physical PMIC/TWI, DRAM retention, clock stability, CP15/WFI, or suspend/resume hardware execution has been performed.
- Preserved stock quirks are documented for fidelity and must NOT be treated as corrected/hardware-safe drivers.
- [Division runtime](runtime/README.md) documents the 420-B U-Boot `lib1funcs.S` source origin and `standby-div0.patch`. Earlier milestone sections below are retained as bounded historical checks (predating `standby_dram_state[110]`).

## Memory helpers (`memory.c`)

| C helper | Original SRAM | Carrier offset | Bytes |
|---|---:|---:|---:|
| `standby_dram_master_enable` | `0x202a0` | `0x42a0` | 36 |
| `standby_dram_master_disable` | `0x202c4` | `0x42c4` | 32 |
| `standby_dram_checksum` | `0x20ed4` | `0x4ed4` | 48 |

Writes DRAM master-access masks (`0x03102020`, `0x03102024`, `0x03102028`); checksum reads start/byte-count from parameter indices 33/34 and sums 32-bit words preserving wrap and partial-word truncation. QEMU tests enable/disable/enable, neighboring words, empty/full/partial/overflow/wrap checksums. [Proof](../../../docs/board-notes/stock-optee-standby-memory-proof.json).

```sh
standby_cross="$PWD/vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-"
standby_out=$(mktemp -d)
"${standby_cross}gcc" -c -O2 -marm -march=armv7-a -mtune=cortex-a9 \
  -ffreestanding -fno-builtin -fno-unwind-tables -ffunction-sections \
  vendor/optee/standby-src/memory.c -o "$standby_out/memory.o"
python3 tests/release/test_stock_optee_standby_memory.py
```

## Counted-delay recovery (2026-10-28)

`spin.S` (40-B repeated 17-pass loop @ `0x21b10`, 12-B countdown @ `0x21b38`, exact) + `delay.S` (8-B scaled `(count << 2) mod 2^32` @ `0x210a4`, 56-B chunked 40,000-iter/10-chunk + `rem * 1000 << 2` @ `0x210ac`, 3 branch relocs -> `standby_delay_cycles`). Countdown runs 1 subtraction even for 0. `runtime/with-spin.lds` links loops + division runtime into a 472-B exact block @ carrier `0x5b10`. QEMU checks counts 0..17, scaling wrap, and chunk boundaries 10/11/20/21/25. [Proof](../../../docs/board-notes/stock-optee-standby-delay-proof.json).

```sh
python3 tests/release/test_stock_optee_standby_delay.py
```

## Descriptor selection recovery (2026-10-28)

`descriptor.S`: 88-B exact selector @ `0x21260` (carrier `0x5260`). Inclusive bound at `+8`, array pointer at `+12`; bit 0 selects entry 0, else lowest set bit within bound returns `base + index * 48`, else null. Preserves ARM register-shift semantics. QEMU covers single-bit masks for bounds 0..33, bit-0 priority, multi-bit, and empty masks through 256. [Proof](../../../docs/board-notes/stock-optee-standby-descriptor-proof.json).

```sh
python3 tests/release/test_stock_optee_standby_descriptor.py
```

## PMIC register helpers and tables (2026-10-28)

- `pmic.c`: read (`0x212b8`, 20 B), write (`0x212cc`, 20 B), masked update (`0x212e0`, 120 B) — exact outside 4 `standby_twi_transfer` (`0x21880`) branches. Preserved quirk: compares `(old & mask)` against **unmasked** request before skipping write; write computes `(old & ~mask) | (request & mask)` truncated to byte. QEMU runs 327,680 cases (256 old × 256 mask × 5 requests) + error/no-write paths.
- `pmic-data.c`: 16-B device record (address starts at 0), 16×48-B entries, 3 piecewise voltage tables (112 B) = 896 B @ carrier `0x5d08..0x5d77`, `0x5dc0..0x60cf` (exact outside 4 `R_ARM_ABS32` pointers; table count 16 is inclusive in selector so bit 16 returns one-past-end pointer). Relative link paths avoid build-dir `STT_FILE` leakage. [Proof](../../../docs/board-notes/stock-optee-standby-pmic-proof.json).

```sh
python3 tests/release/test_stock_optee_standby_pmic.py
```

## Connected TWI engine (2026-10-28)

`twi.c` (`-fno-section-anchors`), `twi-transfer.S`, `twi.h` reconstruct the 932-B block @ `0x21754..0x21af7` (carrier `0x5754..0x5af7`): stop/poll (144 B asm), save/divider/reset (80 B C), set divider (24 B C), restore (52 B C), single-reg transfer (632 B asm), plus 20-B 5-controller table (`0x21d78`) and 12-B BSS state (`0x22290`). `twi.lds` matches outside 12 MOVW/MOVT address immediates (`0x000f0fff`). Preserved quirks: only op `1` writes (others read); transfer ignores stop errors; final byte copied before status rejection; status narrowed to 8 bits while reg/repeated-start writes use full word; init waits indefinitely for reset while restore does not wait. QEMU tests all 5 controllers, full 327,679-iter timeouts, errors, and real PMIC callers. [Proof](../../../docs/board-notes/stock-optee-standby-twi-proof.json).

```sh
python3 tests/release/test_stock_optee_standby_twi.py
```

## Connected regulator and stack recovery (2026-10-28)

`regulator.S`/`regulator.h` (set/get voltage & enable @ `0x21358..0x21753`, 1,020 B) + `stack.S` (12-B switch, 8-B restore, 4-B literal `0x20000 + 0x8000 - 16` @ `0x21af8..0x21b0f`; assembly-only SP change). `pmic-twi-runtime.lds` links selector..division runtime into a 2,696-B block @ carrier `0x5260..0x5ce7` (all branches exact; only 12 TWI MOVW/MOVT immediates masked). Preserved quirks: linear voltage rounds up without max clamp, piecewise rounds down, codes unmasked before merge, default disable encoding can write already-clear bit, explicit enable/disable compares whole byte, invalid selection faults on null read. QEMU verifies 4,096 voltage + 4,096 enable reads, edge cases, SIGSEGV null-read checks, and virtual-SRAM stack switch/restore. [Proof](../../../docs/board-notes/stock-optee-standby-regulator-proof.json).

```sh
python3 tests/release/test_stock_optee_standby_regulator.py
```

## PMIC setup, grouped control and secure WFI (2026-10-28)

- `pmic-setup.c` (prep 108 B, reg-3 read 20 B, init 24 B), `pmic-group.S` (132 B grouped control, ARM asm for exact signed-byte loads/regalloc), `pmic-setup.h`. Preserved quirks: prep writes `0xff` to `0x48..0x4a` (ignoring statuses) then `0x1d` to `0x26` (returning its status); group scans bits 0..15 matching full reg field and calls update even when empty; init stores full address word, calls TWI init, always returns 0. QEMU runs 1,048,576 grouped cases (all 16-bit subsets × 4 regs × 4 old bytes) + error/prep/ID/init checks.
- `power.S`: 96-B secure-WFI @ `0x210e4` (100% exact; static-only, never executed in QEMU).
- `pmic-control-runtime.lds`: 3,076-B block @ carrier `0x50e4..0x5ce7` (all branches exact; 18 MOVW/MOVT immediates masked: 6 device record `0x21dc0` + 12 TWI). [Proof](../../../docs/board-notes/stock-optee-standby-pmic-setup-proof.json).

```sh
python3 tests/release/test_stock_optee_standby_pmic_setup.py
```

## Clock sequence and complete initialized suffix (2026-10-28)

`clock.S` (selection 96 B, entry 208 B, exit 112 B @ `0x20f04..0x210a3`) + `clock-data.c` (84 B exact data: 8 PLL regs, 6×8-B saved records, SRAM param-base word; 4-B BSS aux word spaced 4 B before TWI state). Preserved quirks: selection ORs `(mode << 31) | (mode << 30) | (mode << 29)` with low 29 bits; entry saves once when flag==0, sets flag=1, writes controls twice, keeps unused read; exit restores aux/PLL without clearing record fields. QEMU runs unmodified clock+delay objects against two 4-KiB virtual MMIO banks (asserting exact 16/42/24 ops per select/entry/exit). `clock-control-runtime.lds` links 4,556 B @ carrier `0x4f04..0x60cf` (3,556 B code + 1,000 B data; all branches exact; 26 MOVW/MOVT + 4 relative-exact ABS32 pointers; revealed 444-B preceding BSS offset). [Proof](../../../docs/board-notes/stock-optee-standby-clock-proof.json).

```sh
python3 tests/release/test_stock_optee_standby_clock.py
```

## Complete initialized image and DRAM reconstruction (2026-10-28)

`entry.S`, `dram.S`, `parameters.c` (24-word `dram_v2.h` prefix + 36 extension slots = 240-B ABI), `dram-state.c` (saved SP + `standby_dram_state[110]` = 440 B: 106 snapshot words max offset `0x1a4` + 4 words placing `standby_clock_saved_aux` @ `0x2228c` and `standby_twi_state` @ `0x22290`), and `standby.lds` (hardware SRAM origin/size, derived BSS bounds, inclusive `__bss_end` @ `0x2229c`).

[Builder](../../../tools/build/build-stock-optee-standby.sh) compiles in a fresh nonexistent output dir (default Linaro 5.3.1, overridable via `CROSS_COMPILE`); optional reference binary is used strictly post-link (exits 1 on any diff):

```sh
tools/build/build-stock-optee-standby.sh build/standby-source-new
tools/build/build-stock-optee-standby.sh build/standby-source-check build/stock-optee-standby-recovery/standby.reference.bin
```

Both source candidate and stock SRAM image are **8,400 B**, SHA-256 `4b3d43d353d9419e107d556a2e4ded905ad658a59816ae0c18097b8b67decdca` (0 diffs). QEMU tests unmodified DRAM/state/memory objects on 4 virtual MMIO banks (132 snapshot ops / 106 words, 17 destructive writes, 3 ready-poll iters, 83 lane-restore ops, 4 common-config ops, 8 modulation modes, TPR5/6 policy) and verifies strict builder rejection of 1-B diff or trailing byte. [Proof](../../../docs/board-notes/stock-optee-standby-full-proof.json). Entry/CP15/WFI, PLL-lock polling, and full DRAM resume remain untested in QEMU.

```sh
python3 tests/release/test_stock_optee_standby_full.py
```

## Source-built carrier wrapper integration (2026-10-30)

Patch `0008-source-standby-wrapper.patch` embeds the source-built SRAM image with assembler-aligned 48-B ARM NOP tail + 7,936 zero bytes (0 diffs across entire 16-KiB wrapper). At this historical checkpoint, carrier was 283,112 B (241,732 shared-extent diffs; debug ELFs differ while allocated sections match). [Proof](../../../docs/board-notes/stock-optee-standby-wrapper-proof.json); verify with `python3 tests/release/test_stock_optee_standby_wrapper.py`.
