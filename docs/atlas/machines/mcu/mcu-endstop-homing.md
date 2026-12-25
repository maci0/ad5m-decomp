# Endstop homing

Generated from [`data/mcu/mcu-endstop-homing.json`](../../data/mcu/mcu-endstop-homing.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Motion boards](mcu-overview.md)

While an axis homes, the board polls the endstop pin on a timer. Several equal readings in a row are needed before the motors are told to stop.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/mcu-endstop-homing)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 4 | 8 | `e->time.func` |

![State diagram: Endstop homing](../../svg/mcu/mcu-endstop-homing.svg)

```mermaid
stateDiagram-v2
    state "Not homing" as s0
    state "Slow polling" as s1
    state "Confirming" as s2
    state "Triggered" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: home [sample_count == 0]
    any_state --> s1: home
    s1 --> s1: poll [!at_trigger]
    s1 --> s3: poll [left == 1]
    s1 --> s2: poll
    s2 --> s1: poll [!at_trigger]
    s2 --> s3: poll [left == 1]
    s2 --> s2: poll
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Not homing |  | initial | The pin is not watched. |  |
| Slow polling |  | normal | The pin is read once per rest interval while the axis moves towards the endstop. |  |
| Confirming |  | normal | The pin looked triggered. It is now read faster to rule out a glitch. |  |
| Triggered |  | normal | The endstop is confirmed and the linked trsync stops the motors. | [Trigger synchronization](mcu-trsync.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | home | `sample_count == 0` | Not homing | The host is done with this endstop. The timer is removed and the flag cleared. | `homing = 0` | `sched_del_timer` | [`endstop.c:84`](../../../../lab/mcu-rebrew/src/mcu/endstop.c#L84) |
| 1 | any state | home |  | Slow polling | The board starts to watch the pin at the time the host chose. | `homing = 1`<br>`left = sample_count` | `sched_add_timer` | [`endstop.c:93`](../../../../lab/mcu-rebrew/src/mcu/endstop.c#L93) |
| 2 | Slow polling | poll | `!at_trigger` | Slow polling | The endstop is not reached. The next reading follows after the rest interval. |  |  | [`endstop.c:66`](../../../../lab/mcu-rebrew/src/mcu/endstop.c#L66) |
| 3 | Slow polling | poll | `left == 1` | Triggered | One reading is enough with this setting, so the motors stop at once. | `left = 0` | `trsync_do_trigger` | [`endstop.c:51`](../../../../lab/mcu-rebrew/src/mcu/endstop.c#L51) |
| 4 | Slow polling | poll |  | Confirming | The pin changed. This reading already counts and faster sampling begins. | `left--` | `endstop_oversample_event` | [`endstop.c:70`](../../../../lab/mcu-rebrew/src/mcu/endstop.c#L70) |
| 5 | Confirming | poll | `!at_trigger` | Slow polling | The pin fell back, so it was a glitch. Counting starts over and the slow schedule continues where it would have been. | `left = sample_count`<br>`false_starts++` |  | [`endstop.c:44`](../../../../lab/mcu-rebrew/src/mcu/endstop.c#L44) |
| 6 | Confirming | poll | `left == 1` | Triggered | Enough equal readings were seen. The board stops the motors itself, without asking the host. | `left = 0` | `trsync_do_trigger` | [`endstop.c:51`](../../../../lab/mcu-rebrew/src/mcu/endstop.c#L51) |
| 7 | Confirming | poll |  | Confirming | One more equal reading. The next follows after the short sample time. | `left--` |  | [`endstop.c:54`](../../../../lab/mcu-rebrew/src/mcu/endstop.c#L54) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `home` | endstop_home command | The host starts or cancels homing. |
| `poll` | Sample timer fires | The board reads the endstop pin. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `at_trigger` | input | bool | 0 |  | The pin has the level that means the endstop is reached. |
| `sample_count` | input | int | 4 | 0 to 255 | Equal readings needed. 0 cancels homing. |
| `left` | internal | int | 0 |  | Readings still needed. |
| `homing` | output | bool | 0 |  | Homing flag that endstop_query_state reports. |
| `false_starts` | output | int | 0 |  | Times the pin fell back before enough readings were collected. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `command_endstop_home` | `0x08001868` | code | [`endstop.c`](../../../../lab/mcu-rebrew/src/mcu/endstop.c) |
| `endstop_event` | `0x08001820` | code | [`endstop.c`](../../../../lab/mcu-rebrew/src/mcu/endstop.c) |
| `endstop_oversample_event` | `0x080017b8` | code | [`endstop.c`](../../../../lab/mcu-rebrew/src/mcu/endstop.c) |
| `command_endstop_query_state` | `0x080018cc` | code | [`endstop.c`](../../../../lab/mcu-rebrew/src/mcu/endstop.c) |

## Machines inside this one

- [Trigger synchronization](mcu-trsync.md): One stop signal shared by several motors. An endstop, a timeout or the host can fire it. Only the first trigger counts, and every registered motor stops in the same interrupt.

## Open questions and notes

- Nothing clears the homing flag when the endstop triggers. endstop_query_state reports homing until the host sends endstop_home with a sample count of 0.
