# Standalone SRAM standby reconstruction

The current build (2026-10-28) emits the complete 8,400-byte initialized SRAM image (7,144 B of functions and 1,256 B of parameters, data, and literals). It is byte-identical to stock without normalization (SHA-256 `4b3d43d353d9419e107d556a2e4ded905ad658a59816ae0c18097b8b67decdca`, 0 diffs). BSS spans 460 B (`.bss` `0x220d0..0x2229c` exclusive: saved SP, 440-B `standby_dram_state[110]`, aux word `0x2228c`, TWI state `0x22290`). The entry clear loop uses unsigned `BLS` and clears through `0x2229c` inclusively, 1 B past the last BSS object.

Notes that apply to all sections:
- Verified compiler profile: pinned Linaro GCC 5.3.1, `-O2 -marm -march=armv7-a -mtune=cortex-a9 -ffreestanding -fno-builtin -fno-unwind-tables -ffunction-sections`. This does not establish the original compiler or C spelling.
- Every unit test below builds twice from copied sources to check repeatability (no undefined symbols, no imported target runtime) and runs in userspace ARM QEMU against virtual MMIO banks, where a SIGSEGV trap emulates word loads and stores. No physical PMIC/TWI, DRAM retention, clock stability, CP15/WFI, or suspend/resume hardware execution has been performed.
- The preserved stock quirks are documented for fidelity. Code that keeps them must NOT be treated as a corrected or hardware-safe driver.
- [Division runtime](runtime/README.md) documents the U-Boot `lib1funcs.S` origin of the 420-B runtime and `standby-div0.patch`. The earlier milestone sections below are kept as bounded historical checks; they predate `standby_dram_state[110]`.

## Memory helpers (`memory.c`)

| C helper | Original SRAM | Carrier offset | Bytes |
|---|---:|---:|---:|
| `standby_dram_master_enable` | `0x202a0` | `0x42a0` | 36 |
| `standby_dram_master_disable` | `0x202c4` | `0x42c4` | 32 |
| `standby_dram_checksum` | `0x20ed4` | `0x4ed4` | 48 |

The first two helpers write the DRAM master-access masks (`0x03102020`, `0x03102024`, `0x03102028`). The checksum reads its start and byte count from parameter indices 33/34 and sums 32-bit words, preserving wrap and partial-word truncation. The QEMU tests cover enable/disable/enable, neighboring words, and empty, full, partial, overflow, and wrap checksums. [Proof](../../../docs/board-notes/stock-optee-standby-memory-proof.json).

```sh
standby_cross="$PWD/vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-"
standby_out=$(mktemp -d)
"${standby_cross}gcc" -c -O2 -marm -march=armv7-a -mtune=cortex-a9 \
  -ffreestanding -fno-builtin -fno-unwind-tables -ffunction-sections \
  vendor/optee/standby-src/memory.c -o "$standby_out/memory.o"
python3 tests/release/test_stock_optee_standby_memory.py
```

## Counted-delay recovery (2026-10-28)

`spin.S` (exact) has a 40-B repeated 17-pass loop @ `0x21b10` and a 12-B countdown @ `0x21b38`. `delay.S` has an 8-B scaled delay, `(count << 2) mod 2^32`, @ `0x210a4` and a 56-B chunked delay (40,000-iter/10-chunk + `rem * 1000 << 2`) @ `0x210ac`; its 3 branch relocations target `standby_delay_cycles`. The countdown runs 1 subtraction even for 0. `runtime/with-spin.lds` links the loops and the division runtime into a 472-B exact block @ carrier `0x5b10`. QEMU checks counts 0..17, scaling wrap, and chunk boundaries 10/11/20/21/25. [Proof](../../../docs/board-notes/stock-optee-standby-delay-proof.json).

```sh
python3 tests/release/test_stock_optee_standby_delay.py
```

## Descriptor selection recovery (2026-10-28)

`descriptor.S` is an exact 88-B selector @ `0x21260` (carrier `0x5260`). The inclusive bound is at `+8` and the array pointer at `+12`. If bit 0 is set, the selector returns entry 0. Otherwise the lowest set bit within the bound returns `base + index * 48`, and no such bit returns null. ARM register-shift semantics are preserved. QEMU covers single-bit masks for bounds 0..33, bit-0 priority, multi-bit masks, and empty masks through 256. [Proof](../../../docs/board-notes/stock-optee-standby-descriptor-proof.json).

```sh
python3 tests/release/test_stock_optee_standby_descriptor.py
```

## PMIC register helpers and tables (2026-10-28)

- `pmic.c`: read (`0x212b8`, 20 B), write (`0x212cc`, 20 B), and masked update (`0x212e0`, 120 B), all exact outside 4 `standby_twi_transfer` (`0x21880`) branches. Preserved quirk: the update compares `(old & mask)` against the **unmasked** request before skipping the write; the write computes `(old & ~mask) | (request & mask)` truncated to a byte. QEMU runs 327,680 cases (256 old × 256 mask × 5 requests) plus the error and no-write paths.
- `pmic-data.c`: a 16-B device record (its address starts at 0), 16×48-B entries, and 3 piecewise voltage tables (112 B). Together they are 896 B @ carrier `0x5d08..0x5d77`, `0x5dc0..0x60cf`, exact outside 4 `R_ARM_ABS32` pointers. The selector treats the table count 16 as inclusive, so bit 16 returns a one-past-end pointer. Relative link paths keep the build directory out of `STT_FILE`. [Proof](../../../docs/board-notes/stock-optee-standby-pmic-proof.json).

```sh
python3 tests/release/test_stock_optee_standby_pmic.py
```

## Connected TWI engine (2026-10-28)

`twi.c` (`-fno-section-anchors`), `twi-transfer.S`, and `twi.h` reconstruct the 932-B block @ `0x21754..0x21af7` (carrier `0x5754..0x5af7`): stop/poll (144 B asm), save/divider/reset (80 B C), set divider (24 B C), restore (52 B C), and single-register transfer (632 B asm). They also provide a 20-B table of 5 controllers (`0x21d78`) and 12 B of BSS state (`0x22290`). `twi.lds` matches outside 12 MOVW/MOVT address immediates (`0x000f0fff`). Preserved quirks: only op `1` writes (all others read); transfer ignores stop errors; the final byte is copied before the status is rejected; status is narrowed to 8 bits while register and repeated-start writes use the full word; init waits indefinitely for reset, while restore does not wait. QEMU tests all 5 controllers, full 327,679-iteration timeouts, errors, and real PMIC callers. [Proof](../../../docs/board-notes/stock-optee-standby-twi-proof.json).

```sh
python3 tests/release/test_stock_optee_standby_twi.py
```

## Connected regulator and stack recovery (2026-10-28)

`regulator.S`/`regulator.h` set and get voltage and enable (@ `0x21358..0x21753`, 1,020 B). `stack.S` has a 12-B stack switch, an 8-B restore, and the 4-B literal `0x20000 + 0x8000 - 16` (@ `0x21af8..0x21b0f`); SP changes only in assembly. `pmic-twi-runtime.lds` links the selector through the division runtime into a 2,696-B block @ carrier `0x5260..0x5ce7` (all branches exact; only 12 TWI MOVW/MOVT immediates masked). Preserved quirks: linear voltage rounds up without a maximum clamp; piecewise voltage rounds down; codes are not masked before the merge; the default disable encoding can write an already-clear bit; explicit enable/disable compares the whole byte; an invalid selection faults on a null read. QEMU verifies 4,096 voltage and 4,096 enable reads, edge cases, SIGSEGV null-read checks, and stack switch/restore in virtual SRAM. [Proof](../../../docs/board-notes/stock-optee-standby-regulator-proof.json).

```sh
python3 tests/release/test_stock_optee_standby_regulator.py
```

## PMIC setup, grouped control and secure WFI (2026-10-28)

- `pmic-setup.c` (prep 108 B, register-3 read 20 B, init 24 B), `pmic-group.S` (132 B of grouped control, in ARM assembly for exact signed-byte loads and register allocation), and `pmic-setup.h`. Preserved quirks: prep writes `0xff` to `0x48..0x4a` and ignores the statuses, then writes `0x1d` to `0x26` and returns its status; group scans bits 0..15, matches the full register field, and calls update even when empty; init stores the full address word, calls TWI init, and always returns 0. QEMU runs 1,048,576 grouped cases (all 16-bit subsets × 4 regs × 4 old bytes) plus error, prep, ID, and init checks.
- `power.S`: the 96-B secure-WFI routine @ `0x210e4` (exact; compared statically only, never executed in QEMU).
- `pmic-control-runtime.lds`: a 3,076-B block @ carrier `0x50e4..0x5ce7` (all branches exact; 18 MOVW/MOVT immediates masked, 6 for device record `0x21dc0` and 12 for TWI). [Proof](../../../docs/board-notes/stock-optee-standby-pmic-setup-proof.json).

```sh
python3 tests/release/test_stock_optee_standby_pmic_setup.py
```

## Clock sequence and complete initialized suffix (2026-10-28)

`clock.S` has the selection (96 B), entry (208 B), and exit (112 B) routines @ `0x20f04..0x210a3`. `clock-data.c` has 84 B of exact data: 8 PLL registers, 6×8-B saved records, and the SRAM param-base word. A 4-B BSS aux word sits 4 B before the TWI state. Preserved quirks: selection ORs `(mode << 31) | (mode << 30) | (mode << 29)` with the low 29 bits; entry saves once when flag==0, sets flag=1, writes the controls twice, and keeps an unused read; exit restores aux/PLL without clearing the record fields. QEMU runs the unmodified clock and delay objects against two 4-KiB virtual MMIO banks, asserting exactly 16/42/24 ops per select/entry/exit. `clock-control-runtime.lds` links 4,556 B @ carrier `0x4f04..0x60cf` (3,556 B of code and 1,000 B of data; all branches exact; 26 MOVW/MOVT + 4 relative-exact ABS32 pointers). It revealed a preceding BSS offset of 444 B. [Proof](../../../docs/board-notes/stock-optee-standby-clock-proof.json).

```sh
python3 tests/release/test_stock_optee_standby_clock.py
```

## Complete initialized image and DRAM reconstruction (2026-10-28)

This step adds `entry.S`, `dram.S`, `parameters.c` (a 24-word `dram_v2.h` prefix and 36 extension slots, together the 240-B ABI), `dram-state.c` (saved SP and `standby_dram_state[110]` = 440 B: 106 snapshot words with maximum offset `0x1a4`, and 4 words that place `standby_clock_saved_aux` @ `0x2228c` and `standby_twi_state` @ `0x22290`), and `standby.lds` (hardware SRAM origin and size, derived BSS bounds, inclusive `__bss_end` @ `0x2229c`).

The [builder](../../../tools/build/build-stock-optee-standby.sh) compiles in a fresh output directory that must not already exist (default Linaro 5.3.1, overridable via `CROSS_COMPILE`). The optional reference binary is used only after linking (exits 1 on any diff):

```sh
tools/build/build-stock-optee-standby.sh build/standby-source-new
tools/build/build-stock-optee-standby.sh build/standby-source-check build/stock-optee-standby-recovery/standby.reference.bin
```

The source candidate and the stock SRAM image are both 8,400 B, SHA-256 `4b3d43d353d9419e107d556a2e4ded905ad658a59816ae0c18097b8b67decdca` (0 diffs). QEMU runs the unmodified DRAM, state, and memory objects on 4 virtual MMIO banks (132 snapshot ops / 106 words, 17 destructive writes, 3 ready-poll iterations, 83 lane-restore ops, 4 common-config ops, 8 modulation modes, TPR5/6 policy). The test also verifies that the builder rejects a 1-B diff or a trailing byte. [Proof](../../../docs/board-notes/stock-optee-standby-full-proof.json). Entry/CP15/WFI, PLL-lock polling, and full DRAM resume remain untested in QEMU.

```sh
python3 tests/release/test_stock_optee_standby_full.py
```

## Source-built carrier wrapper integration (2026-10-30)

Patch `0008-source-standby-wrapper.patch` embeds the source-built SRAM image with an assembler-aligned 48-B ARM NOP tail and 7,936 zero bytes (0 diffs across the entire 16-KiB wrapper). At this historical checkpoint the carrier was 283,112 B (241,732 shared-extent diffs; debug ELFs differ while allocated sections match). [Proof](../../../docs/board-notes/stock-optee-standby-wrapper-proof.json); verify with `python3 tests/release/test_stock_optee_standby_wrapper.py`.
