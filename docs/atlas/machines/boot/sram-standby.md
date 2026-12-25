# Standby program in SRAM

Generated from [`data/boot/sram-standby.json`](../../data/boot/sram-standby.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Boot, system start and recovery](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Boot chain](boot-overview.md) / [OP-TEE request dispatch](optee-smc-dispatch.md) / [Suspend to memory](psci-system-suspend.md)

The program that runs while the main memory sleeps. It puts the memory into self refresh, turns the clocks down, waits for an interrupt and brings everything back in reverse order. It sums up a block of memory before and after, but does not compare the two numbers.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/sram-standby)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (flag or counter) | 11 | 14 |  |

![State diagram: Standby program in SRAM](../../svg/boot/sram-standby.svg)

```mermaid
stateDiagram-v2
    state "Program entered" as s0
    state "First checksum" as s1
    state "Memory to sleep" as s2
    state "Clocks down" as s3
    state "Asleep" as s4
    state "Counting down" as s5
    state "Super standby" as s6
    state "Clocks back" as s7
    state "Memory back" as s8
    state "Second checksum" as s9
    state "Back to OP-TEE" as s10
    [*] --> s0
    s0 --> s1: step [checksum_on]
    s0 --> s2: step
    s1 --> s2: step
    s2 --> s3: step
    s3 --> s6: step [standby_type == 0]
    s3 --> s5: step [wakeup_ms != 0]
    s3 --> s4: step
    s4 --> s7: interrupt
    s6 --> s7: interrupt
    s5 --> s7: delay-over
    s7 --> s8: step
    s8 --> s9: step [checksum_on]
    s8 --> s10: step
    s9 --> s10: step
    s10 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Program entered |  | initial | The program clears its own variables, and the stack moves into SRAM. |  |
| First checksum |  | normal | The configured block of main memory is added up. |  |
| Memory to sleep |  | normal | Other bus masters are locked out, and the memory refreshes itself. |  |
| Clocks down |  | normal | The main clocks move to a slow source. |  |
| Asleep |  | normal | The core stands still until an interrupt arrives. |  |
| Counting down |  | normal | The core runs a counted loop. It does not sleep here. |  |
| Super standby |  | normal | The resume address is stored in the real-time clock block and the core waits with secure settings. |  |
| Clocks back |  | normal | The fast clocks run again. |  |
| Memory back |  | normal | The memory controller is set up again and the bus is open. |  |
| Second checksum |  | normal | The same block is added up again. |  |
| Back to OP-TEE |  | final | The old stack is restored and the program returns 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Program entered | step | `checksum_on` | First checksum | The check is switched on. |  |  | [`entry.S:36`](../../../../vendor/optee/standby-src/entry.S#L36) |
| 1 | Program entered | step |  | Memory to sleep | The check is switched off, and the memory goes to sleep right away. |  |  | [`entry.S:59`](../../../../vendor/optee/standby-src/entry.S#L59) |
| 2 | First checksum | step |  | Memory to sleep | The sum is stored in SRAM and in a register of the real-time clock block. | `sum_before = 1` | `standby_dram_checksum` | [`entry.S:113`](../../../../vendor/optee/standby-src/entry.S#L113) |
| 3 | Memory to sleep | step |  | Clocks down | With the memory asleep, the clocks can go down. |  | `standby_clock_enter` | [`entry.S:61`](../../../../vendor/optee/standby-src/entry.S#L61) |
| 4 | Clocks down | step | `standby_type == 0` | Super standby | A flag and the resume address go into the real-time clock block for the next start. |  | `standby_secure_wfi` | [`entry.S:105`](../../../../vendor/optee/standby-src/entry.S#L105) |
| 5 | Clocks down | step | `wakeup_ms != 0` | Counting down | A timer was requested. The program counts loops in place of sleeping. |  | `standby_delay_cycles` | [`entry.S:68`](../../../../vendor/optee/standby-src/entry.S#L68) |
| 6 | Clocks down | step |  | Asleep | The core executes its wait instruction. |  |  | [`entry.S:74`](../../../../vendor/optee/standby-src/entry.S#L74) |
| 7 | Asleep | interrupt |  | Clocks back | The interrupt lets the core continue after the wait instruction. |  | `standby_clock_leave` | [`entry.S:79`](../../../../vendor/optee/standby-src/entry.S#L79) |
| 8 | Super standby | interrupt |  | Clocks back | If the core was not reset, it simply continues. |  |  | [`entry.S:109`](../../../../vendor/optee/standby-src/entry.S#L109) |
| 9 | Counting down | delay-over |  | Clocks back | The loop is done. |  |  | [`entry.S:121`](../../../../vendor/optee/standby-src/entry.S#L121) |
| 10 | Clocks back | step |  | Memory back | The memory leaves self refresh. |  | `standby_dram_resume_all` | [`entry.S:81`](../../../../vendor/optee/standby-src/entry.S#L81) |
| 11 | Memory back | step | `checksum_on` | Second checksum | The check is still switched on. |  |  | [`entry.S:87`](../../../../vendor/optee/standby-src/entry.S#L87) |
| 12 | Memory back | step |  | Back to OP-TEE | Without the check the program cleans up and returns. | returns `0` |  | [`entry.S:85`](../../../../vendor/optee/standby-src/entry.S#L85) |
| 13 | Second checksum | step |  | Back to OP-TEE | The second sum is stored. This program does not look at it again. | `sum_after = 1`<br>returns `0` |  | [`entry.S:88`](../../../../vendor/optee/standby-src/entry.S#L88) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `step` | Step | The current part finishes. |
| `interrupt` | Wake interrupt | An interrupt from the wake list arrives. |
| `delay-over` | Delay loop ends | The counted loop has run down. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `checksum_on` | input | bool | 1 |  | Sum up a memory block before and after sleep. On by default. |
| `standby_type` | input | int | 1 | 0 = super, 1 = normal, 2 = audio | Type set by OP-TEE. 0 is a deeper mode that wakes through reset. |
| `wakeup_ms` | input | int | 0 | 0 to  | Time for a timed wake. 0 means that an interrupt ends the sleep. |
| `sum_before` | output | bool | 0 |  | The first sum has been stored. |
| `sum_after` | output | bool | 0 |  | The second sum has been stored. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `standby_entry` |  | code | [`entry.S`](../../../../vendor/optee/standby-src/entry.S) |
| `standby_secure_wfi` |  | code | [`power.S`](../../../../vendor/optee/standby-src/power.S) |
| `standby_dram_checksum` |  | code | [`memory.c`](../../../../vendor/optee/standby-src/memory.c) |
| `standby_dram_suspend_all` |  | code | [`dram.S`](../../../../vendor/optee/standby-src/dram.S) |
| `standby_clock_enter` |  | code | [`clock.S`](../../../../vendor/optee/standby-src/clock.S) |

## Open questions and notes

- By default the check covers only 256 bytes at the start of main memory.
- The loop count is the time multiplied by 16. How long that takes at the slow clock was not measured.
- OP-TEE has no code in this repository that compares the two sums later.
