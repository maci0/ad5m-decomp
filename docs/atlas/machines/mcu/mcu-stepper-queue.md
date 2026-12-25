# Stepper queue

Generated from [`data/mcu/mcu-stepper-queue.json`](../../data/mcu/mcu-stepper-queue.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Motion boards](mcu-overview.md)

The host sends moves as step count, interval and change per step. The board plays them back to one motor and refuses new ones after a stop until the step clock is set again.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/mcu-stepper-queue)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 4 | 18 | `s->count, s->flags` |

![State diagram: Stepper queue](../../svg/mcu/mcu-stepper-queue.svg)

```mermaid
stateDiagram-v2
    state "Standing still" as s0
    state "Stepping" as s1
    state "Waiting for a new step clock" as s2
    state "Shut down" as s3
    [*] --> s0
    s0 --> s3: queue-step [pool_empty]
    s1 --> s3: queue-step [pool_empty]
    s0 --> s3: queue-step [steps == 0]
    s1 --> s3: queue-step [steps == 0]
    s0 --> s1: queue-step
    s1 --> s1: queue-step
    s1 --> s1: step [steps_left ＞ 1]
    s1 --> s3: step [queued ＞ 0 && late_us ＞ 1000]
    s1 --> s1: step [queued ＞ 0]
    s1 --> s0: step
    s1 --> s2: trigger
    s0 --> s2: trigger
    s2 --> s2: queue-step [!pool_empty && steps ＞ 0]
    s2 --> s3: queue-step
    s2 --> s0: reset-clock
    s0 --> s0: reset-clock
    s1 --> s3: reset-clock
    s3 --> s2: clear-shutdown
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Standing still |  | initial | The queue is empty and the step clock is valid, so a new move starts at once. |  |
| Stepping |  | normal | The step timer plays the current move and loads the next one when it is done. |  |
| Waiting for a new step clock | `SF_NEED_RESET` | normal | The motor was stopped from outside. Moves already on their way from the host are dropped. |  |
| Shut down |  | normal | The board is in shutdown. The shutdown code has stopped the motor and emptied the queue. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Standing still | queue-step | `pool_empty` | Shut down | The host sent more moves than the board can hold. The board stops with "Move queue overflow". |  | `sched_shutdown` | [`basecmd.c:77`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c#L77) |
| 1 | Stepping | queue-step | `pool_empty` | Shut down | The host sent more moves than the board can hold. The board stops with "Move queue overflow". | `queued = 0`<br>`steps_left = 0` | `sched_shutdown` | [`basecmd.c:77`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c#L77) |
| 2 | Standing still | queue-step | `steps == 0` | Shut down | A move without steps is an error. The board stops with "Invalid count parameter". |  | `sched_shutdown` | [`stepper.c:233`](../../../../lab/mcu-rebrew/src/mcu/stepper.c#L233) |
| 3 | Stepping | queue-step | `steps == 0` | Shut down | A move without steps is an error. The board stops with "Invalid count parameter". | `queued = 0`<br>`steps_left = 0` | `sched_shutdown` | [`stepper.c:233`](../../../../lab/mcu-rebrew/src/mcu/stepper.c#L233) |
| 4 | Standing still | queue-step |  | Stepping | The motor starts on the new move. | `steps_left = steps` | `stepper_load_next`<br>`sched_add_timer` | [`stepper.c:252`](../../../../lab/mcu-rebrew/src/mcu/stepper.c#L252) |
| 5 | Stepping | queue-step |  | Stepping | The move waits behind the ones already queued. | `queued++` | `move_queue_push` | [`stepper.c:245`](../../../../lab/mcu-rebrew/src/mcu/stepper.c#L245) |
| 6 | Stepping | step | `steps_left > 1` | Stepping | The motor makes one step. The wait before the next one changes by a fixed amount, which gives the acceleration. | `position += dir ? 1 : -1`<br>`steps_left--` |  | [`stepper.c:145`](../../../../lab/mcu-rebrew/src/mcu/stepper.c#L145) |
| 7 | Stepping | step | `queued > 0 && late_us > 1000` | Shut down | The next move should have started more than 1 ms ago. The board stops with "Stepper too far in past". | `position += dir ? 1 : -1`<br>`queued = 0`<br>`steps_left = 0` | `sched_shutdown` | [`stepper.c:159`](../../../../lab/mcu-rebrew/src/mcu/stepper.c#L159) |
| 8 | Stepping | step | `queued > 0` | Stepping | The last step of this move is done and the next move begins. Its pool entry is free again. | `position += dir ? 1 : -1`<br>`queued--`<br>`steps_left = steps` | `stepper_load_next`<br>`move_free` | [`stepper.c:153`](../../../../lab/mcu-rebrew/src/mcu/stepper.c#L153) |
| 9 | Stepping | step |  | Standing still | The last step of the last move is done and the motor stands still. | `position += dir ? 1 : -1`<br>`steps_left = 0` |  | [`stepper.c:106`](../../../../lab/mcu-rebrew/src/mcu/stepper.c#L106) |
| 10 | Stepping | trigger |  | Waiting for a new step clock | The motor stops between two steps. Unfinished moves are deleted and the position keeps only the steps that were made. | `steps_left = 0`<br>`queued = 0` | `sched_del_timer`<br>`move_free` | [`stepper.c:199`](../../../../lab/mcu-rebrew/src/mcu/stepper.c#L199) |
| 11 | Standing still | trigger |  | Waiting for a new step clock | The motor was already standing, but it still needs a new step clock before it moves again. |  |  | [`stepper.c:199`](../../../../lab/mcu-rebrew/src/mcu/stepper.c#L199) |
| 12 | Waiting for a new step clock | queue-step | `!pool_empty && steps > 0` | Waiting for a new step clock | The host had not heard of the stop yet. Its move is dropped without an error. | `discarded++` | `move_free` | [`stepper.c:247`](../../../../lab/mcu-rebrew/src/mcu/stepper.c#L247) |
| 13 | Waiting for a new step clock | queue-step |  | Shut down | The checks for an empty pool and for zero steps come first, even for a move that would be dropped. |  | `sched_shutdown` | [`stepper.c:231`](../../../../lab/mcu-rebrew/src/mcu/stepper.c#L231) |
| 14 | Waiting for a new step clock | reset-clock |  | Standing still | The host knows about the stop and gives a new start time. Moves are accepted again. |  |  | [`stepper.c:281`](../../../../lab/mcu-rebrew/src/mcu/stepper.c#L281) |
| 15 | Standing still | reset-clock |  | Standing still | The start time for the next move is set, for example before the first move. |  |  | [`stepper.c:278`](../../../../lab/mcu-rebrew/src/mcu/stepper.c#L278) |
| 16 | Stepping | reset-clock |  | Shut down | The clock must not change while the motor runs. The board stops with "Can't reset time when stepper active". | `queued = 0`<br>`steps_left = 0` | `sched_shutdown` | [`stepper.c:275`](../../../../lab/mcu-rebrew/src/mcu/stepper.c#L275) |
| 17 | Shut down | clear-shutdown |  | Waiting for a new step clock | The shutdown code stopped every motor, so each one needs a new step clock. |  | `sched_clear_shutdown` | [`stepper.c:321`](../../../../lab/mcu-rebrew/src/mcu/stepper.c#L321) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `queue-step` | queue_step command | The host adds a move. |
| `step` | Step is due | The step timer fires for the next motor step. |
| `trigger` | Stop signal | An endstop or a timeout fires the trsync that this motor listens to. |
| `reset-clock` | reset_step_clock command | The host sets the time from which the next move is counted. |
| `clear-shutdown` | clear_shutdown command | The host lets the board work again after a shutdown. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `steps` | input | int | 5 | 0 to 65535 | Steps in each queued move. |
| `dir` | input | bool | 1 |  | Direction from set_next_step_dir: 1 counts up, 0 counts down. |
| `pool_empty` | input | bool | 0 |  | The move pool shared by all motors has no free entry. |
| `late_us` | input | int | 0 | 0 to 5000 | Microseconds by which the next move starts behind schedule. |
| `steps_left` | internal | int | 0 |  | Steps left in the current move. |
| `queued` | internal | int | 0 |  | Moves waiting behind the current one. |
| `position` | output | int | 0 |  | Motor position in steps, as stepper_get_position reports it. |
| `discarded` | output | int | 0 |  | Moves thrown away because the step clock was not set. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `command_queue_step` | `0x08003d40` | code | [`stepper.c`](../../../../lab/mcu-rebrew/src/mcu/stepper.c) |
| `stepper_load_next` | `0x08003a9c` | code | [`stepper.c`](../../../../lab/mcu-rebrew/src/mcu/stepper.c) |
| `stepper_event_full` | `0x08003b18` | code | [`stepper.c`](../../../../lab/mcu-rebrew/src/mcu/stepper.c) |
| `stepper_event_edge` | `0x08003d08` | code | [`stepper.c`](../../../../lab/mcu-rebrew/src/mcu/stepper.c) |
| `command_reset_step_clock` | `0x08003e28` | code | [`stepper.c`](../../../../lab/mcu-rebrew/src/mcu/stepper.c) |
| `stepper_stop` | `0x08003c84` | code | [`stepper.c`](../../../../lab/mcu-rebrew/src/mcu/stepper.c) |
| `move_alloc` | `0x08000c1c` | code | [`basecmd.c`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c) |

## Open questions and notes

- The model counts whole steps and uses one step count for all queued moves. The firmware counts two pin edges per step, except for drivers that step on both edges (stepper.c:113-119).
- The firmware fixes the direction when a move is queued. The model reads dir at each step.
