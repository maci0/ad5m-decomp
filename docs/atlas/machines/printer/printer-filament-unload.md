# Unloading filament

Generated from [`data/printer/printer-filament-unload.json`](../../data/printer/printer-filament-unload.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Printing and motion control](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Printer control](printer-overview.md) / [Loading and changing filament](printer-filament-load.md)

The unload panel first pushes 50 mm, pulls back 10 mm, switches the heater off, waits 15 seconds and pulls out another 40 mm. The whole application stands still during the wait.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/printer-filament-unload)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (component) | 10 | 25 | `UnloadFilament::m_state` |

![State diagram: Unloading filament](../../svg/printer/printer-filament-unload.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Heating" as s1
    state "Hot" as s2
    state "Push and pull" as s3
    state "Application asleep" as s4
    state "Settling" as s5
    state "Almost done" as s6
    state "Finished" as s7
    state "Aborted" as s8
    state "Closed" as s9
    [*] --> s0
    s0 --> s1: start
    s1 --> s8: tick [nozzle ＞ 400 && too_hot ≥ 2]
    s1 --> s1: tick [nozzle ＞ 400]
    s1 --> s8: tick [ticks ≥ 600]
    s2 --> s8: tick [nozzle ＞ 400 && too_hot ≥ 2]
    s2 --> s2: tick [nozzle ＞ 400]
    s2 --> s8: tick [ticks ≥ 600]
    s3 --> s8: tick [nozzle ＞ 400 && too_hot ≥ 2]
    s3 --> s3: tick [nozzle ＞ 400]
    s3 --> s8: tick [ticks ≥ 600]
    s5 --> s8: tick [nozzle ＞ 400 && too_hot ≥ 2]
    s5 --> s5: tick [nozzle ＞ 400]
    s5 --> s8: tick [ticks ≥ 600]
    s1 --> s2: tick [nozzle ≥ target - 2 && nozzle ≤ target + 19]
    s1 --> s1: tick
    s2 --> s3: tick
    s3 --> s4: tick
    s4 --> s5: fifteen-seconds
    s5 --> s6: tick [count ≥ 19]
    s5 --> s5: tick
    s6 --> s7: tick
    s7 --> s9: close
    s1 --> s9: close [confirm]
    s1 --> s1: close
    s8 --> s9: three-seconds
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Idle | `0` | initial | The panel shows the filament type and the Start button. |  |
| Heating | `1` | normal | The nozzle heats to 220 degrees. |  |
| Hot | `2` | normal | The nozzle is between 2 degrees below and 19 degrees above the target. |  |
| Push and pull | `3` | normal | The next tick sends the extruder moves. |  |
| Application asleep | `3` | normal | sleep(15) runs in the thread that draws the screen and reads the touch panel. On entry: `frozen = 1`. |  |
| Settling | `4` | normal | Twenty more seconds pass. |  |
| Almost done | `5` | normal | The next tick ends the run. |  |
| Finished | `5` | normal | The panel says "UnLoad finished." |  |
| Aborted |  | normal | The panel closes itself after three seconds. |  |
| Closed |  | final | The heater is off and the panel is gone. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | start |  | Heating | The nozzle heats and the timer starts. | `heater = 1` |  | [`ff_batch11_dialogs.cpp:1757`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L1757) |
| 1 | Heating | tick | `nozzle > 400 && too_hot >= 2` | Aborted | A third reading above 400 degrees in a row ends the run. The timer stops. | `ticks += 1`<br>`too_hot += 1` |  | [`filament_qren_w41.cpp:286`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L286) |
| 2 | Heating | tick | `nozzle > 400` | Heating | A reading above 400 degrees is counted and nothing else happens in this second. | `ticks += 1`<br>`too_hot += 1` |  | [`filament_qren_w41.cpp:282`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L282) |
| 3 | Heating | tick | `ticks >= 600` | Aborted | The run has taken more than 600 seconds. The timer stops. | `ticks += 1`<br>`too_hot = 0` |  | [`filament_qren_w41.cpp:294`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L294) |
| 4 | Hot | tick | `nozzle > 400 && too_hot >= 2` | Aborted | A third reading above 400 degrees in a row ends the run. The timer stops. | `ticks += 1`<br>`too_hot += 1` |  | [`filament_qren_w41.cpp:286`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L286) |
| 5 | Hot | tick | `nozzle > 400` | Hot | A reading above 400 degrees is counted and nothing else happens in this second. | `ticks += 1`<br>`too_hot += 1` |  | [`filament_qren_w41.cpp:282`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L282) |
| 6 | Hot | tick | `ticks >= 600` | Aborted | The run has taken more than 600 seconds. The timer stops. | `ticks += 1`<br>`too_hot = 0` |  | [`filament_qren_w41.cpp:294`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L294) |
| 7 | Push and pull | tick | `nozzle > 400 && too_hot >= 2` | Aborted | A third reading above 400 degrees in a row ends the run. The timer stops. | `ticks += 1`<br>`too_hot += 1` |  | [`filament_qren_w41.cpp:286`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L286) |
| 8 | Push and pull | tick | `nozzle > 400` | Push and pull | A reading above 400 degrees is counted and nothing else happens in this second. | `ticks += 1`<br>`too_hot += 1` |  | [`filament_qren_w41.cpp:282`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L282) |
| 9 | Push and pull | tick | `ticks >= 600` | Aborted | The run has taken more than 600 seconds. The timer stops. | `ticks += 1`<br>`too_hot = 0` |  | [`filament_qren_w41.cpp:294`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L294) |
| 10 | Settling | tick | `nozzle > 400 && too_hot >= 2` | Aborted | A third reading above 400 degrees in a row ends the run. The timer stops. | `ticks += 1`<br>`too_hot += 1` |  | [`filament_qren_w41.cpp:286`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L286) |
| 11 | Settling | tick | `nozzle > 400` | Settling | A reading above 400 degrees is counted and nothing else happens in this second. | `ticks += 1`<br>`too_hot += 1` |  | [`filament_qren_w41.cpp:282`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L282) |
| 12 | Settling | tick | `ticks >= 600` | Aborted | The run has taken more than 600 seconds. The timer stops. | `ticks += 1`<br>`too_hot = 0` |  | [`filament_qren_w41.cpp:294`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L294) |
| 13 | Heating | tick | `nozzle >= target - 2 && nozzle <= target + 19` | Hot | The nozzle is close enough to its target. | `ticks += 1`<br>`too_hot = 0` |  | [`filament_qren_w41.cpp:302`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L302) |
| 14 | Heating | tick |  | Heating | The panel shows the new temperature. | `ticks += 1`<br>`too_hot = 0` |  | [`filament_qren_w41.cpp:299`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L299) |
| 15 | Hot | tick |  | Push and pull | The panel says "Heating completed. Unloading...". | `ticks += 1`<br>`too_hot = 0` |  | [`filament_qren_w41.cpp:312`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L312) |
| 16 | Push and pull | tick |  | Application asleep | 50 mm go forward, 10 mm come back, and the heater goes off. Then the function sleeps. | `ticks += 1`<br>`too_hot = 0`<br>`filament_mm = 50 - 10`<br>`heater = 0` |  | [`filament_qren_w41.cpp:322`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L322) |
| 17 | Application asleep | fifteen-seconds |  | Settling | The filament has cooled and is pulled out another 40 mm. | `frozen = 0`<br>`filament_mm -= 40` |  | [`filament_qren_w41.cpp:326`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L326) |
| 18 | Settling | tick | `count >= 19` | Almost done | The twentieth second has passed. | `ticks += 1`<br>`too_hot = 0`<br>`count = 0` |  | [`filament_qren_w41.cpp:334`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L334) |
| 19 | Settling | tick |  | Settling | Another second has passed. | `ticks += 1`<br>`too_hot = 0`<br>`count += 1` |  | [`filament_qren_w41.cpp:331`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L331) |
| 20 | Almost done | tick |  | Finished | The timer stops and the heater gets its off command again. | `ticks += 1`<br>`too_hot = 0`<br>`heater = 0` |  | [`filament_qren_w41.cpp:345`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L345) |
| 21 | Finished | close |  | Closed | A finished run closes without a question. |  |  | [`ff_batch11_dialogs.cpp:1738`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L1738) |
| 22 | Heating | close | `confirm` | Closed | The heater goes off and the panel closes. | `heater = 0` |  | [`ff_batch11_dialogs.cpp:1734`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L1734) |
| 23 | Heating | close |  | Heating | The user answers No and the run goes on. |  |  | [`ff_batch11_dialogs.cpp:1730`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L1730) |
| 24 | Aborted | three-seconds |  | Closed | The heater goes off and the panel closes without a question. | `heater = 0` |  | [`ff_batch11_dialogs.cpp:1734`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L1734) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `start` | Tap Start | The user starts the run. |
| `tick` | 1 s passes | The timer of the panel runs out. |
| `fifteen-seconds` | 15 s pass | The sleep inside the timer function ends. |
| `three-seconds` | 3 s pass | The delay after an abort is over. |
| `close` | Tap Close | The user closes the panel. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `nozzle` | input | int | 25 | -50 to 600 | Measured nozzle temperature. |
| `confirm` | input | bool | 1 |  | Answer to the question "Are you sure to cancel unload?". |
| `target` | internal | int | 220 |  | Nozzle target in degrees. |
| `heater` | output | bool | 0 |  | The nozzle heater has a target. |
| `ticks` | internal | int | 0 | 0 to  | Seconds counted by the panel. |
| `too_hot` | internal | int | 0 | 0 to  | Readings above 400 degrees in a row. |
| `count` | internal | int | 0 | 0 to 20 | Seconds after the pull. |
| `filament_mm` | output | int | 0 |  | Sum of the extruder moves in millimeters. Negative values point out of the nozzle. |
| `frozen` | output | bool | 0 |  | The screen does not react. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `UnloadFilament::initWidget` | `0x11fa30` | code | [`ui_1400_w39.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ui_1400_w39.cpp) |
| `UnloadFilament::on_start_clicked` | `0x11f36c` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `UnloadFilament::doLoadProgress` | `0x11e91c` | code | [`filament_qren_w41.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp) |
| `UnloadFilament::closeWidget` | `0x11f234` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |

## Findings

- The 15 second sleep blocks the interface thread. During that time the screen ignores every touch, the temperature display stands still and Cancel does not work.

## Open questions and notes

- No matched function creates this panel. The Unload tab of the filament page creates the Change panel instead (filament_w15.cpp:102), so this one may be left over.
- The moves 50, -10 and -40 mm add up to zero. The text of the commands comes from the reconstruction.
