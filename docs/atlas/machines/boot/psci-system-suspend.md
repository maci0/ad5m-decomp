# Suspend to memory

Generated from [`data/boot/psci-system-suspend.json`](../../data/boot/psci-system-suspend.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Boot, system start and recovery](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Boot chain](boot-overview.md) / [OP-TEE request dispatch](optee-smc-dispatch.md)

Suspend stops the memory itself, so the code that does it cannot run from memory. OP-TEE copies a small program into the on-chip SRAM, hands it the settings and jumps there. A second path rebuilds OP-TEE after a wake through reset.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/psci-system-suspend)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (component) | 8 | 10 |  |

![State diagram: Suspend to memory](../../svg/boot/psci-system-suspend.svg)

```mermaid
stateDiagram-v2
    state "Linux runs" as s0
    state "Copy program" as s1
    state "Set parameters" as s2
    state "SRAM program runs" as s3
    state "Back in OP-TEE" as s4
    state "Resume entry" as s5
    state "Rebuild secure world" as s6
    state "Core parked" as s7
    [*] --> s0
    s0 --> s1: suspend
    s1 --> s2: step [audio_wake]
    s1 --> s2: step
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s0: step
    s3 --> s5: wake-by-reset
    s5 --> s7: step [core ≥ 2]
    s5 --> s6: step
    s6 --> s0: step
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Linux runs |  | initial | Linux runs as usual in the normal world. |  |
| Copy program |  | normal | The memory cache is switched off and the standby program goes to the start of SRAM. |  |
| Set parameters |  | normal | Timer, check settings, wake type and power chip data are placed next to the program. |  |
| SRAM program runs |  | normal | The processor runs only from SRAM. The main memory sleeps. | [Standby program in SRAM](sram-standby.md) |
| Back in OP-TEE |  | normal | The memory works again and the cache settings are restored. |  |
| Resume entry |  | normal | A core comes out of reset at the resume address. |  |
| Rebuild secure world |  | normal | Stack, clocks, console and page tables are set up again. |  |
| Core parked |  | final | A core number that this chip does not have ends up here. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Linux runs | suspend |  | Copy program | The address where Linux wants to continue is saved first. |  | `standby_host_suspend`<br>`standby_host_dcache_disable` | [`system-suspend.c:20`](../../../../vendor/optee/standby-host-src/system-suspend.c#L20) |
| 1 | Copy program | step | `audio_wake` | Set parameters | The program is in SRAM. The audio interrupt selects the audio type. | `standby_type = 2` |  | [`type.S:23`](../../../../vendor/optee/standby-host-src/type.S#L23) |
| 2 | Copy program | step |  | Set parameters | The program is in SRAM. The normal type is used. | `standby_type = 1` |  | [`type.S:26`](../../../../vendor/optee/standby-host-src/type.S#L26) |
| 3 | Set parameters | step |  | SRAM program runs | OP-TEE prints a line and jumps into the SRAM program. |  |  | [`suspend.S:171`](../../../../vendor/optee/standby-host-src/suspend.S#L171) |
| 4 | SRAM program runs | step |  | Back in OP-TEE | The SRAM program returned like a normal function, without a reset. |  | `standby_host_mmu_enable`<br>`standby_host_mmu_disable` | [`suspend.S:172`](../../../../vendor/optee/standby-host-src/suspend.S#L172) |
| 5 | Back in OP-TEE | step |  | Linux runs | Linux continues at the saved address. | returns `0` |  | [`system-suspend.c:22`](../../../../vendor/optee/standby-host-src/system-suspend.c#L22) |
| 6 | SRAM program runs | wake-by-reset |  | Resume entry | A magic number in the real-time clock block tells OP-TEE that this start is a wake and not a boot. |  |  | [`0030-source-core-mmu-ree-fs-sm2-and-boot-fixes.patch:200`](../../../../vendor/optee/stock-patches/0030-source-core-mmu-ree-fs-sm2-and-boot-fixes.patch#L200) |
| 7 | Resume entry | step | `core >= 2` | Core parked | Only cores 0 and 1 exist. |  |  | [`resume.S:33`](../../../../vendor/optee/standby-host-src/resume.S#L33) |
| 8 | Resume entry | step |  | Rebuild secure world | The core gets its own stack and starts the setup. |  | `plat_cpu_reset_early` | [`resume.S:40`](../../../../vendor/optee/standby-host-src/resume.S#L40) |
| 9 | Rebuild secure world | step |  | Linux runs | The secure world is ready and hands over to Linux at the saved address. |  | `generic_boot_resume_primary` | [`resume.S:54`](../../../../vendor/optee/standby-host-src/resume.S#L54) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `suspend` | SYSTEM_SUSPEND | Linux asks to suspend the whole system. |
| `step` | Step | The current part of the sequence finishes. |
| `wake-by-reset` | Wake through reset | The core lost its state and starts again from its reset address. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `audio_wake` | input | bool | 0 |  | Interrupt 35 is in the wake list. |
| `core` | input | int | 0 | 0 to 3 | Number of the core that wakes through reset. |
| `standby_type` | output | int | 0 | 0 = not set, 1 = normal, 2 = audio | Type handed to the SRAM program. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `psci_system_suspend` | `0x41b11338` | code | [`system-suspend.c`](../../../../vendor/optee/standby-host-src/system-suspend.c) |
| `standby_host_suspend` |  | code | [`suspend.S`](../../../../vendor/optee/standby-host-src/suspend.S) |
| `standby_host_get_type` | `0x41b11354` | code | [`type.S`](../../../../vendor/optee/standby-host-src/type.S) |
| `standby_host_resume` | `0x41b0c52c` | code | [`resume.S`](../../../../vendor/optee/standby-host-src/resume.S) |
| `sunxi_check_warm_boot` |  | code | [`0030-source-core-mmu-ree-fs-sm2-and-boot-fixes.patch`](../../../../vendor/optee/stock-patches/0030-source-core-mmu-ree-fs-sm2-and-boot-fixes.patch) |

## Machines inside this one

- [Standby program in SRAM](sram-standby.md): The program that runs while the main memory sleeps. It puts the memory into self refresh, turns the clocks down, waits for an interrupt and brings everything back in reverse order. It sums up a block of memory before and after, but does not compare the two numbers.

## Open questions and notes

- None of this has been run on real hardware by the project. The code was rebuilt from the stock binary and tested in an emulator.
- The suspend call shown here never picks type 0, the only type for which the SRAM program stores a reset address. The path through reset therefore belongs to other callers, such as CPU_SUSPEND on core 0.
- Whether the stock printer ever suspends was not checked.
