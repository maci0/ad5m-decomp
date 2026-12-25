# Trigger synchronization

Generated from [`data/mcu/mcu-trsync.json`](../../data/mcu/mcu-trsync.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Motion boards](mcu-overview.md) / [Endstop homing](mcu-endstop-homing.md)

One stop signal shared by several motors. An endstop, a timeout or the host can fire it. Only the first trigger counts, and every registered motor stops in the same interrupt.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/mcu-trsync)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (component) | 4 | 19 | `ts->flags` |

![State diagram: Trigger synchronization](../../svg/mcu/mcu-trsync.svg)

```mermaid
stateDiagram-v2
    state "Off" as s0
    state "Armed" as s1
    state "Fired" as s2
    state "Shut down" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: shutdown
    s0 --> s1: start
    s1 --> s1: start
    s2 --> s1: start
    s1 --> s3: add-motor [listening]
    s1 --> s1: add-motor
    s1 --> s1: set-timeout
    s2 --> s2: set-timeout
    s1 --> s2: endstop-hit
    s1 --> s2: expire [timer_set]
    s2 --> s2: endstop-hit
    s2 --> s2: expire [timer_set]
    s1 --> s1: report-timer
    s2 --> s2: report-timer
    s1 --> s1: task [report]
    s2 --> s2: task [report]
    s1 --> s0: host-trigger
    s2 --> s0: host-trigger
    s0 --> s0: host-trigger
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Off | `0` | initial | The signal does nothing and stops no motor. |  |
| Armed | `TSF_CAN_TRIGGER` | normal | The first trigger will stop all linked motors. |  |
| Fired | `0` | normal | The motors are stopped. Later triggers have no effect. |  |
| Shut down |  | normal | The board stopped with "Can't add signal that is already active". |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | shutdown |  | Off | Both timers and all links are removed. | `motors = 0`<br>`report = 0`<br>`reason = 0`<br>`timer_set = 0` |  | [`ff_lookup.c:99`](../../../../lab/mcu-rebrew/src/mcu/ff_lookup.c#L99) |
| 1 | Off | start |  | Armed | Old links are removed and the signal is armed. | `motors = 0`<br>`report = 0`<br>`reason = 0`<br>`timer_set = 0` |  | [`trsync.c:125`](../../../../lab/mcu-rebrew/src/mcu/trsync.c#L125) |
| 2 | Armed | start |  | Armed | Arming again starts from zero. Motors must be linked again. | `motors = 0`<br>`report = 0`<br>`reason = 0`<br>`timer_set = 0` |  | [`trsync.c:125`](../../../../lab/mcu-rebrew/src/mcu/trsync.c#L125) |
| 3 | Fired | start |  | Armed | The signal is ready for the next homing move. | `motors = 0`<br>`report = 0`<br>`reason = 0`<br>`timer_set = 0` |  | [`trsync.c:125`](../../../../lab/mcu-rebrew/src/mcu/trsync.c#L125) |
| 4 | Armed | add-motor | `listening` | Shut down | A motor can listen to one signal only. The board stops. |  | `sched_shutdown` | [`trsync.c:102`](../../../../lab/mcu-rebrew/src/mcu/trsync.c#L102) |
| 5 | Armed | add-motor |  | Armed | The motor will stop when the signal fires. | `motors++` |  | [`trsync.c:106`](../../../../lab/mcu-rebrew/src/mcu/trsync.c#L106) |
| 6 | Armed | set-timeout |  | Armed | The deadline moves to the time the host gave. | `timer_set = 1` | `sched_add_timer` | [`trsync.c:144`](../../../../lab/mcu-rebrew/src/mcu/trsync.c#L144) |
| 7 | Fired | set-timeout |  | Fired | The signal has fired, so a new deadline is ignored. |  |  | [`trsync.c:141`](../../../../lab/mcu-rebrew/src/mcu/trsync.c#L141) |
| 8 | Armed | endstop-hit |  | Fired | All linked motors stop inside this interrupt and a message is prepared. | `reason = endstop_reason`<br>`stopped = motors`<br>`motors = 0`<br>`report = 1` | `stepper_stop` | [`trsync.c:68`](../../../../lab/mcu-rebrew/src/mcu/trsync.c#L68) |
| 9 | Armed | expire | `timer_set` | Fired | The host did not move the deadline in time. The board stops the motors by itself. | `reason = expire_reason`<br>`stopped = motors`<br>`motors = 0`<br>`report = 1`<br>`timer_set = 0` | `trsync_do_trigger`<br>`stepper_stop` | [`trsync.c:85`](../../../../lab/mcu-rebrew/src/mcu/trsync.c#L85) |
| 10 | Fired | endstop-hit |  | Fired | A second trigger changes neither the motors nor the stored reason. |  |  | [`trsync.c:66`](../../../../lab/mcu-rebrew/src/mcu/trsync.c#L66) |
| 11 | Fired | expire | `timer_set` | Fired | The deadline passes after the endstop was hit and is ignored. | `timer_set = 0` |  | [`trsync.c:66`](../../../../lab/mcu-rebrew/src/mcu/trsync.c#L66) |
| 12 | Armed | report-timer |  | Armed | The board tells the host at fixed intervals that nothing has happened yet. | `report = 1` | `sched_wake_task` | [`trsync.c:47`](../../../../lab/mcu-rebrew/src/mcu/trsync.c#L47) |
| 13 | Fired | report-timer |  | Fired | Regular messages go on after the trigger until the host ends the use of the signal. | `report = 1` | `sched_wake_task` | [`trsync.c:47`](../../../../lab/mcu-rebrew/src/mcu/trsync.c#L47) |
| 14 | Armed | task | `report` | Armed | The state message goes out with can_trigger set. | `report = 0`<br>`messages++` | `command_sendf` | [`trsync.c:187`](../../../../lab/mcu-rebrew/src/mcu/trsync.c#L187) |
| 15 | Fired | task | `report` | Fired | The host learns that the signal fired and why. | `report = 0`<br>`messages++` | `command_sendf` | [`trsync.c:187`](../../../../lab/mcu-rebrew/src/mcu/trsync.c#L187) |
| 16 | Armed | host-trigger |  | Off | The host stops the motors itself and gets the final state as reply. | `reason = host_reason`<br>`stopped = motors`<br>`motors = 0`<br>`report = 0`<br>`timer_set = 0`<br>`messages++` | `trsync_do_trigger` | [`trsync.c:166`](../../../../lab/mcu-rebrew/src/mcu/trsync.c#L166) |
| 17 | Fired | host-trigger |  | Off | The host closes the signal. The reply still carries the first reason, not the one in this command. | `report = 0`<br>`timer_set = 0`<br>`messages++` | `trsync_do_trigger` | [`trsync.c:168`](../../../../lab/mcu-rebrew/src/mcu/trsync.c#L168) |
| 18 | Off | host-trigger |  | Off | Nothing is armed. The host gets the last stored reason. | `messages++` |  | [`trsync.c:168`](../../../../lab/mcu-rebrew/src/mcu/trsync.c#L168) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `start` | trsync_start command | The host arms the signal for a new move. |
| `add-motor` | stepper_stop_on_trigger command | The host links a motor to the signal. |
| `set-timeout` | trsync_set_timeout command | The host sets a new deadline. |
| `endstop-hit` | Endstop confirmed | The endstop code fires the signal. |
| `expire` | Deadline passes | The host did not extend the timeout in time. |
| `report-timer` | Report timer fires | It is time for a regular state message. |
| `task` | Task loop runs | The trsync task sends waiting messages. |
| `host-trigger` | trsync_trigger command | The host fires the signal itself, or ends the use of it. |
| `shutdown` | Board shuts down | The shutdown hooks reset the signal. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `endstop_reason` | input | int | 1 | 0 to 255 | Reason code the host gave to the endstop. Its meaning is up to the host. |
| `expire_reason` | input | int | 2 | 0 to 255 | Reason code the host gave for a timeout. |
| `host_reason` | input | int | 3 | 0 to 255 | Reason code in the host's own trigger command. |
| `listening` | input | bool | 0 |  | The motor to be added already listens to a stop signal. |
| `timer_set` | internal | bool | 0 |  | The timeout timer is running. |
| `report` | internal | bool | 0 |  | A state message is waiting to be sent. |
| `motors` | internal | int | 0 |  | Motors that will be stopped. |
| `reason` | output | int | 0 |  | Reason code of the first trigger. |
| `stopped` | output | int | 0 |  | Motors stopped by the trigger. |
| `messages` | output | int | 0 |  | State messages sent to the host. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `command_trsync_start` | `0x080046d0` | code | [`trsync.c`](../../../../lab/mcu-rebrew/src/mcu/trsync.c) |
| `trsync_do_trigger` | `0x08004630` | code | [`trsync.c`](../../../../lab/mcu-rebrew/src/mcu/trsync.c) |
| `trsync_expire_event` | `0x08004678` | code | [`trsync.c`](../../../../lab/mcu-rebrew/src/mcu/trsync.c) |
| `trsync_report_event` | `0x080045e4` | code | [`trsync.c`](../../../../lab/mcu-rebrew/src/mcu/trsync.c) |
| `command_trsync_set_timeout` | `0x08004740` | code | [`trsync.c`](../../../../lab/mcu-rebrew/src/mcu/trsync.c) |
| `command_trsync_trigger` | `0x08004788` | code | [`trsync.c`](../../../../lab/mcu-rebrew/src/mcu/trsync.c) |
| `trsync_add_signal` | `0x08004694` | code | [`trsync.c`](../../../../lab/mcu-rebrew/src/mcu/trsync.c) |
| `trsync_task` | `0x080047e4` | code | [`trsync.c`](../../../../lab/mcu-rebrew/src/mcu/trsync.c) |
| `trsync_shutdown` | `0x08004870` | code | [`ff_lookup.c`](../../../../lab/mcu-rebrew/src/mcu/ff_lookup.c) |

## Open questions and notes

- How the host uses the timeout when the endstop and the motors sit on different boards is not shown by these files.
