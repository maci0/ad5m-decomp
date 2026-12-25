# Loading and changing filament

Generated from [`data/printer/printer-filament-load.json`](../../data/printer/printer-filament-load.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Printing and motion control](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Printer control](printer-overview.md)

The Load and Change panels heat the nozzle to 220 degrees, push 200 or 300 mm of filament and count down. Their state number advances once a second. Overheating and a limit of ten minutes stop the run.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/printer-filament-load)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 8 | 25 | `LoadFilament::m_state` |

![State diagram: Loading and changing filament](../../svg/printer/printer-filament-load.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Heating" as s1
    state "Hot" as s2
    state "Feed command" as s3
    state "Countdown" as s4
    state "Countdown over" as s5
    state "Finished" as s6
    state "Aborted" as s7
    [*] --> s0
    s0 --> s1: start
    s1 --> s7: tick [nozzle ＞ 400 && too_hot ≥ 2]
    s1 --> s1: tick [nozzle ＞ 400]
    s1 --> s7: tick [ticks ≥ 600]
    s2 --> s7: tick [nozzle ＞ 400 && too_hot ≥ 2]
    s2 --> s2: tick [nozzle ＞ 400]
    s2 --> s7: tick [ticks ≥ 600]
    s3 --> s7: tick [nozzle ＞ 400 && too_hot ≥ 2]
    s3 --> s3: tick [nozzle ＞ 400]
    s3 --> s7: tick [ticks ≥ 600]
    s4 --> s7: tick [nozzle ＞ 400 && too_hot ≥ 2]
    s4 --> s4: tick [nozzle ＞ 400]
    s4 --> s7: tick [ticks ≥ 600]
    s1 --> s2: tick [nozzle ≥ target - 2 && nozzle ≤ target + 19]
    s1 --> s1: tick
    s2 --> s3: tick
    s3 --> s4: tick [panel == 1]
    s3 --> s4: tick
    s4 --> s5: tick [countdown ≤ 1]
    s4 --> s4: tick
    s5 --> s6: tick
    s1 --> s0: cancel
    s7 --> s0: three-seconds
    s6 --> s0: close
    s6 --> s1: again
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Idle | `0` | initial | The panel shows the filament type and the Start button. |  |
| Heating | `1` | normal | The panel shows the measured and the wanted temperature. |  |
| Hot | `2` | normal | The nozzle is between 2 degrees below and 19 degrees above the target. |  |
| Feed command | `3` | normal | The next tick sends the extrusion. |  |
| Countdown | `4` | normal | The extruder pushes filament while the panel counts down. |  |
| Countdown over | `5` | normal | The next tick ends the run. |  |
| Finished | `5` | normal | The panel says "Loading finished." The heater is off and the timer stands still. |  |
| Aborted |  | normal | The panel resets itself after three seconds. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | start |  | Heating | The nozzle heats and the timer starts. Without a print the motors are released; with an open print page the head moves to X 108, Y 108. | `heater = 1`<br>`ticks = 0`<br>`too_hot = 0`<br>`countdown = panel ? (tpu ? 75 : 45) : (tpu ? 100 : 40)` |  | [`ff_batch11_dialogs.cpp:1681`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L1681) |
| 1 | Heating | tick | `nozzle > 400 && too_hot >= 2` | Aborted | A third reading above 400 degrees in a row ends the run. The timer stops. | `ticks += 1`<br>`too_hot += 1` |  | [`twins_1600_w40.cpp:163`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L163) |
| 2 | Heating | tick | `nozzle > 400` | Heating | A reading above 400 degrees is counted and nothing else happens in this second. | `ticks += 1`<br>`too_hot += 1` |  | [`twins_1600_w40.cpp:159`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L159) |
| 3 | Heating | tick | `ticks >= 600` | Aborted | The run has taken more than 600 seconds. The timer stops. | `ticks += 1`<br>`too_hot = 0` |  | [`twins_1600_w40.cpp:171`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L171) |
| 4 | Hot | tick | `nozzle > 400 && too_hot >= 2` | Aborted | A third reading above 400 degrees in a row ends the run. The timer stops. | `ticks += 1`<br>`too_hot += 1` |  | [`twins_1600_w40.cpp:163`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L163) |
| 5 | Hot | tick | `nozzle > 400` | Hot | A reading above 400 degrees is counted and nothing else happens in this second. | `ticks += 1`<br>`too_hot += 1` |  | [`twins_1600_w40.cpp:159`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L159) |
| 6 | Hot | tick | `ticks >= 600` | Aborted | The run has taken more than 600 seconds. The timer stops. | `ticks += 1`<br>`too_hot = 0` |  | [`twins_1600_w40.cpp:171`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L171) |
| 7 | Feed command | tick | `nozzle > 400 && too_hot >= 2` | Aborted | A third reading above 400 degrees in a row ends the run. The timer stops. | `ticks += 1`<br>`too_hot += 1` |  | [`twins_1600_w40.cpp:163`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L163) |
| 8 | Feed command | tick | `nozzle > 400` | Feed command | A reading above 400 degrees is counted and nothing else happens in this second. | `ticks += 1`<br>`too_hot += 1` |  | [`twins_1600_w40.cpp:159`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L159) |
| 9 | Feed command | tick | `ticks >= 600` | Aborted | The run has taken more than 600 seconds. The timer stops. | `ticks += 1`<br>`too_hot = 0` |  | [`twins_1600_w40.cpp:171`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L171) |
| 10 | Countdown | tick | `nozzle > 400 && too_hot >= 2` | Aborted | A third reading above 400 degrees in a row ends the run. The timer stops. | `ticks += 1`<br>`too_hot += 1` |  | [`twins_1600_w40.cpp:163`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L163) |
| 11 | Countdown | tick | `nozzle > 400` | Countdown | A reading above 400 degrees is counted and nothing else happens in this second. | `ticks += 1`<br>`too_hot += 1` |  | [`twins_1600_w40.cpp:159`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L159) |
| 12 | Countdown | tick | `ticks >= 600` | Aborted | The run has taken more than 600 seconds. The timer stops. | `ticks += 1`<br>`too_hot = 0` |  | [`twins_1600_w40.cpp:171`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L171) |
| 13 | Heating | tick | `nozzle >= target - 2 && nozzle <= target + 19` | Hot | The nozzle is close enough to its target. | `ticks += 1`<br>`too_hot = 0` |  | [`twins_1600_w40.cpp:179`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L179) |
| 14 | Heating | tick |  | Heating | The panel shows the new temperature. | `ticks += 1`<br>`too_hot = 0` |  | [`twins_1600_w40.cpp:176`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L176) |
| 15 | Hot | tick |  | Feed command | The panel says "Heating completed. Loading...". | `ticks += 1`<br>`too_hot = 0` |  | [`twins_1600_w40.cpp:188`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L188) |
| 16 | Feed command | tick | `panel == 1` | Countdown | The Change panel pushes 300 mm. | `ticks += 1`<br>`too_hot = 0`<br>`feed_left = 300 * 60 / (tpu ? 120 : 300)`<br>returns `G1 E300 F<speed>` |  | [`twins_1600_w40.cpp:263`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L263) |
| 17 | Feed command | tick |  | Countdown | The Load panel pushes 200 mm. | `ticks += 1`<br>`too_hot = 0`<br>`feed_left = 200 * 60 / (tpu ? 120 : 300)`<br>returns `G1 E200 F<speed>` |  | [`twins_1600_w40.cpp:192`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L192) |
| 18 | Countdown | tick | `countdown <= 1` | Countdown over | The countdown has reached zero. | `ticks += 1`<br>`too_hot = 0`<br>`countdown = 0`<br>`feed_left = max(0, feed_left - 1)` |  | [`twins_1600_w40.cpp:199`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L199) |
| 19 | Countdown | tick |  | Countdown | The countdown drops by one second. | `ticks += 1`<br>`too_hot = 0`<br>`countdown -= 1`<br>`feed_left = max(0, feed_left - 1)` |  | [`twins_1600_w40.cpp:196`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L196) |
| 20 | Countdown over | tick |  | Finished | The timer stops, the heater goes off and the pages are unlocked. | `ticks += 1`<br>`too_hot = 0`<br>`heater = 0`<br>`feed_left = max(0, feed_left - 1)` |  | [`twins_1600_w40.cpp:209`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp#L209) |
| 21 | Heating | cancel |  | Idle | The user answers Yes to "Are you sure to cancel load?". The heater goes off and the panel resets. | `heater = 0` |  | [`small_sweep_w45.cpp:407`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_sweep_w45.cpp#L407) |
| 22 | Aborted | three-seconds |  | Idle | The heater goes off and the panel resets without a question. | `heater = 0` |  | [`small_sweep_w45.cpp:392`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_sweep_w45.cpp#L392) |
| 23 | Finished | close |  | Idle | The panel resets without a question. |  |  | [`ff_batch11_dialogs.cpp:1696`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L1696) |
| 24 | Finished | again |  | Heating | The state returns to 0, and the application triggers the Start button itself. | `heater = 1`<br>`feed_left = 0`<br>`countdown = panel ? (tpu ? 75 : 45) : (tpu ? 100 : 40)` |  | [`ff_batch7_ui2.cpp:879`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui2.cpp#L879) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `start` | Tap Start | The user starts the run. |
| `tick` | 1 s passes | The timer of the panel runs out. |
| `three-seconds` | 3 s pass | The delay after an abort is over. |
| `cancel` | Cancel and confirm | The user closes the panel and answers the question with Yes. |
| `close` | Tap Start or Close | The user leaves the finished run. |
| `again` | Tap Again | The user repeats the run. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `panel` | input | int | 0 | 0 = Load, 1 = Change | Panel in use. |
| `tpu` | input | bool | 0 |  | The filament type is TPU, which is pushed more slowly. |
| `nozzle` | input | int | 25 | -50 to 600 | Measured nozzle temperature. |
| `target` | internal | int | 220 |  | Nozzle target in degrees. |
| `heater` | output | bool | 0 |  | The nozzle heater has a target. |
| `ticks` | internal | int | 0 | 0 to  | Seconds since the start. |
| `too_hot` | internal | int | 0 | 0 to  | Readings above 400 degrees in a row. |
| `countdown` | output | int | 40 | 0 to  | Seconds until the panel reports success. |
| `feed_left` | output | int | 0 | 0 to  | Seconds of extrusion that remain, computed from the length and speed in the G-code. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `LoadFilament::initWidget` | `0x11ab64` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `LoadFilament::on_start_clicked` | `0x11b55c` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `LoadFilament::doLoadProgress` | `0x11ad54` | code | [`twins_1600_w40.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp) |
| `LoadFilament::closeWidget` | `0x11b3e0` | code | [`small_sweep_w45.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_sweep_w45.cpp) |
| `LoadFilament::on_again_clicked` | `0x11b944` | code | [`ff_batch7_ui2.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui2.cpp) |
| `LoadFilament::showFilamentType` | `0x11a5fc` | code | [`load_filament_type_w39.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/load_filament_type_w39.cpp) |
| `ChangeFilament::on_start_clicked` | `0x1a66ec` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `ChangeFilament::doLoadProgress` | `0x1a5ee4` | code | [`twins_1600_w40.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/twins_1600_w40.cpp) |
| `ChangeFilament::showFilamentType` | `0x1a5800` | code | [`change_filament_type_w49.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/change_filament_type_w49.cpp) |
| `Filament::initUnloadWidget` | `0x8b658` | code | [`filament_w15.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_w15.cpp) |

## Machines inside this one

- [Unloading filament](printer-filament-unload.md): The unload panel first pushes 50 mm, pulls back 10 mm, switches the heater off, waits 15 seconds and pulls out another 40 mm. The whole application stands still during the wait.

## Findings

- The Load panel counts exactly as long as the extrusion takes: 40 seconds for 200 mm, 100 seconds for TPU. The Change panel counts 45 seconds for an extrusion of 60 seconds, and 75 seconds for 150 seconds with TPU. It reports success and switches the heater off while the extruder still pushes.
- The type PAHT sets a name but no speed and no countdown, so the values of the type chosen before stay in use.
- Again restores the countdown but not the second counter. Several runs in a row without closing the panel share one limit of 600 seconds, so a later run can stop early.

## Open questions and notes

- Both panels have the same steps. The cited lines are those of the Load panel unless the text names the Change panel.
- The time of the extrusion is length divided by speed. It ignores acceleration and any limit in the Klipper config.
- The checks for heat and time also run in the last second of the countdown. The model leaves that out.
