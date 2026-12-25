# Task loop and watchdog

Generated from [`data/mcu/mcu-task-loop.json`](../../data/mcu/mcu-task-loop.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Motion boards](mcu-overview.md)

The endless loop that runs all work outside interrupts. On the extruder board every pass also feeds a hardware watchdog; the mainboard has none.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/mcu-task-loop)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 4 | 8 | `SchedStatus.tasks_status` |

![State diagram: Task loop and watchdog](../../svg/mcu/mcu-task-loop.svg)

```mermaid
stateDiagram-v2
    state "Running tasks" as s0
    state "Idle" as s1
    state "Stuck in fault handler" as s2
    state "Watchdog restart" as s3
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: wake
    s0 --> s0: pass-done [again]
    s0 --> s1: pass-done
    s1 --> s0: wake
    s0 --> s2: crash
    s1 --> s2: crash
    any_state --> s3: time [extruder_board && dog ≤ elapsed]
    any_state --> any_state: time
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Running tasks | `1` | initial | Commands, temperature reports, button reports and sensor reads are handled one after the other. |  |
| Idle | `-1` | normal | There is nothing to do. The loop only lets interrupts through and looks for a request. |  |
| Stuck in fault handler |  | normal | The fault handler is an endless loop, so no task runs and no command is answered. |  |
| Watchdog restart |  | final | The watchdog restarts the extruder board. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Running tasks | wake |  | Running tasks | New work arrives during a pass, so another pass follows. | `again = 1` |  | [`sched.c:145`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L145) |
| 1 | Running tasks | pass-done | `again` | Running tasks | The pass is over and the next one starts at once. | `again = 0`<br>`passes++`<br>`dog = 4095` | `ctr_run_taskfuncs` | [`sched.c:284`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L284) |
| 2 | Running tasks | pass-done |  | Idle | The pass is over and nobody asked for more, so the loop goes idle. | `passes++`<br>`dog = 4095` | `ctr_run_taskfuncs` | [`sched.c:276`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L276) |
| 3 | Idle | wake |  | Running tasks | The idle loop sees the request and starts a pass. |  |  | [`sched.c:279`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L279) |
| 4 | Running tasks | crash |  | Stuck in fault handler | The processor jumps to the fault handler and stays there. |  |  | [`n32g45x_it.c:11`](../../../../lab/mcu-rebrew/src/mcu/n32g45x_it.c#L11) |
| 5 | Idle | crash |  | Stuck in fault handler | A fault in an interrupt also ends in the endless loop. |  |  | [`n32g45x_it.c:11`](../../../../lab/mcu-rebrew/src/mcu/n32g45x_it.c#L11) |
| 6 | any state | time | `extruder_board && dog <= elapsed` | Watchdog restart | Nobody fed the watchdog in time. The chip restarts without the 0x1234 mark, so the bootloader waits for the host. |  |  | [`ff_system.c:238`](../../../../lab/mcu-rebrew/src/mcu/ff_system.c#L238) |
| 7 | any state | time |  | same state | The counter falls. On the mainboard nothing counts, so a hang lasts until the power is cut. | `dog -= extruder_board ? elapsed : 0` |  | [`ff_lookup.c:116`](../../../../lab/mcu-rebrew/src/mcu/ff_lookup.c#L116) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `wake` | Work requested | A timer, a received 0x7E byte or the 100 ms housekeeping timer sets tasks_status to 0. |
| `pass-done` | Pass ends | All task functions have been called once. |
| `crash` | Processor fault | Code reads a bad address or runs a bad instruction. |
| `time` | Time passes | The watchdog counter runs on its own. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `extruder_board` | input | bool | 1 |  | 1 for the extruder board, 0 for the mainboard. |
| `elapsed` | input | int | 1000 | 1 to 5000 | Watchdog counts that pass at the next time step. |
| `dog` | internal | int | 4095 |  | Watchdog counts left before the chip is restarted. The reload value is 0x0FFF. |
| `again` | internal | bool | 0 |  | Something asked for work during the current pass. |
| `passes` | output | int | 0 |  | Completed passes through all tasks. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `run_tasks` |  | code | [`sched.c`](../../../../lab/mcu-rebrew/src/mcu/sched.c) |
| `sched_wake_tasks` | `0x08002bd8` | code | [`sched.c`](../../../../lab/mcu-rebrew/src/mcu/sched.c) |
| `periodic_event` | `0x08002aa8` | code | [`sched.c`](../../../../lab/mcu-rebrew/src/mcu/sched.c) |
| `ctr_run_taskfuncs` | `0x0800491c` | code | [`ff_lookup.c`](../../../../lab/mcu-rebrew/src/mcu/ff_lookup.c) |
| `watchdog_reset` | `0x0801566c` | code | [`ff_system.c`](../../../../lab/mcu-rebrew/src/mcu/ff_system.c) |
| `watchdog_init` | `0x0801567c` | code | [`ff_system.c`](../../../../lab/mcu-rebrew/src/mcu/ff_system.c) |
| `HardFault_Handler` | `0x08005948` | code | [`n32g45x_it.c`](../../../../lab/mcu-rebrew/src/mcu/n32g45x_it.c) |

## Open questions and notes

- The source holds the watchdog prescaler (0) and reload (0x0FFF) but not the clock, so the timeout in milliseconds is not known here.
- On the mainboard the name watchdog_reset is linked to another function (build-stock-mcu.py:126), and the watchdog calls are compiled only for the extruder board.
