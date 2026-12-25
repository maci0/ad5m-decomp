# Timer dispatch

Generated from [`data/mcu/mcu-timer-dispatch.json`](../../data/mcu/mcu-timer-dispatch.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Motion boards](mcu-overview.md)

The SysTick interrupt runs every timed action: motor steps, sensor samples and timeouts. It must keep time without starving the rest of the firmware.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/mcu-timer-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 4 | 10 | `timer_repeat_until` |

![State diagram: Timer dispatch](../../svg/mcu/mcu-timer-dispatch.svg)

```mermaid
stateDiagram-v2
    state "Waiting for SysTick" as s0
    state "Timer function ran" as s1
    state "Waiting inside the interrupt" as s2
    state "Timer in the past" as s3
    [*] --> s0
    s0 --> s1: systick
    s0 --> s1: kick
    s0 --> s0: task-pass
    s1 --> s0: [diff ＞ 288]
    s1 --> s2: [window ≥ 0]
    s1 --> s3: [diff ＜ -144000 && !stopped]
    s1 --> s0: [busy]
    s1 --> s2
    s2 --> s1: due
    s3 --> s0: list-reset
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Waiting for SysTick |  | initial | The interrupt is over. Task code runs until the counter reaches zero. |  |
| Timer function ran |  | choice | The interrupt compares the next timer with the current time. |  |
| Waiting inside the interrupt |  | normal | The next timer is so close that leaving is not worth it. Other interrupts are allowed. |  |
| Timer in the past |  | normal | A timer is more than 1 ms behind. The board shuts down with "Rescheduled timer in the past". |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for SysTick | systick |  | Timer function ran | The timer at the head of the list runs, for example one motor step. | `window -= reload + cost` | `sched_timer_dispatch` | [`armcm_timer.c:63`](../../../../lab/mcu-rebrew/src/mcu/armcm_timer.c#L63) |
| 1 | Waiting for SysTick | kick |  | Timer function ran | A new earliest timer cannot wait for the old alarm, so the interrupt is raised by hand. | `window -= cost` | `timer_kick` | [`sched.c:238`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L238) |
| 2 | Waiting for SysTick | task-pass |  | Waiting for SysTick | The task loop moves an expired window up to now, so the signed time comparison cannot wrap. | `window = max(window, 0)` |  | [`armcm_timer.c:96`](../../../../lab/mcu-rebrew/src/mcu/armcm_timer.c#L96) |
| 3 | Timer function ran | automatic | `diff > 288` | Waiting for SysTick | More than 2 microseconds are left. The interrupt sets the alarm and ends. | `reload = diff` |  | [`armcm_timer.c:67`](../../../../lab/mcu-rebrew/src/mcu/armcm_timer.c#L67) |
| 4 | Timer function ran | automatic | `window >= 0` | Waiting inside the interrupt | The next timer is close and the window is open, so the interrupt waits for it. |  |  | [`armcm_timer.c:68`](../../../../lab/mcu-rebrew/src/mcu/armcm_timer.c#L68) |
| 5 | Timer function ran | automatic | `diff < -144000 && !stopped` | Timer in the past | The board is too busy to keep its schedule and stops the printer. | `stopped = 1` | `sched_try_shutdown` | [`armcm_timer.c:70`](../../../../lab/mcu-rebrew/src/mcu/armcm_timer.c#L70) |
| 6 | Timer function ran | automatic | `busy` | Waiting for SysTick | Tasks have waited too long. They get 5 microseconds, then timers may run for another 100. | `window = 14400`<br>`reload = 720`<br>`breaks++` |  | [`armcm_timer.c:73`](../../../../lab/mcu-rebrew/src/mcu/armcm_timer.c#L73) |
| 7 | Timer function ran | automatic |  | Waiting inside the interrupt | No task is waiting, so timers may run back to back for another 500 microseconds. | `window = 72000` |  | [`armcm_timer.c:76`](../../../../lab/mcu-rebrew/src/mcu/armcm_timer.c#L76) |
| 8 | Waiting inside the interrupt | due |  | Timer function ran | The next timer runs without leaving the interrupt. | `window -= max(diff, 0) + cost` | `sched_timer_dispatch` | [`armcm_timer.c:81`](../../../../lab/mcu-rebrew/src/mcu/armcm_timer.c#L81) |
| 9 | Timer in the past | list-reset |  | Waiting for SysTick | Only the housekeeping timers are left in the list. The interrupt is forced again. | `reload = 0` | `sched_timer_reset` | [`sched.c:139`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L139) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `systick` | SysTick fires | The programmed time has passed and the first timer in the list runs. |
| `due` | Next timer is due | The short wait inside the interrupt is over and the next timer runs. |
| `kick` | Earlier timer inserted | sched_add_timer put a timer in front of all others and forces the interrupt. |
| `task-pass` | timer_reset task runs | The task loop reaches timer_reset. |
| `list-reset` | Timer list reset | The shutdown code rebuilds the timer list and forces the interrupt. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `diff` | input | int | 2000 | -400000 to 14400000 | Ticks from now until the next timer is due. 144 ticks are 1 microsecond; negative means late. |
| `cost` | input | int | 300 | 0 to 200000 | Ticks used by the timer function that just ran. |
| `busy` | input | bool | 0 |  | Task code has work to do and is waiting for processor time. |
| `window` | internal | int | 0 |  | Ticks left in which timers may run back to back. |
| `reload` | internal | int | 2000 |  | Ticks loaded into SysTick. |
| `stopped` | internal | bool | 0 |  | The board is already in shutdown, so a late timer is not reported again. |
| `breaks` | output | int | 0 |  | Forced 5 microsecond gaps given to the tasks. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `SysTick_Handler` | `0x08006b40` | code | [`armcm_timer.c`](../../../../lab/mcu-rebrew/src/mcu/armcm_timer.c) |
| `timer_reset` | `0x08006bf8` | code | [`armcm_timer.c`](../../../../lab/mcu-rebrew/src/mcu/armcm_timer.c) |
| `timer_kick` | `0x08006ac8` | code | [`armcm_timer.c`](../../../../lab/mcu-rebrew/src/mcu/armcm_timer.c) |
| `sched_timer_dispatch` | `0x08002b2c` | code | [`sched.c`](../../../../lab/mcu-rebrew/src/mcu/sched.c) |
| `sched_add_timer` | `0x08002cac` | code | [`sched.c`](../../../../lab/mcu-rebrew/src/mcu/sched.c) |
| `sched_timer_reset` | `0x08002ba8` | code | [`sched.c`](../../../../lab/mcu-rebrew/src/mcu/sched.c) |

## Open questions and notes

- Set diff before each event: the firmware reads it from the timer list, which this model does not hold.
- The time that passed before an earlier timer was inserted is not subtracted from the window.
