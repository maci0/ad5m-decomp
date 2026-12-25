# Setup guide: load filament

Generated from [`data/ui/ui-guide-filament.json`](../../data/ui/ui-guide-filament.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Touchscreen](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Touchscreen application](ui-overview.md) / [First-run setup guide](ui-setup-guide.md)

A one-second timer walks through six numbered states: the nozzle heats to 220 degrees, 200 mm of filament are pushed, and a countdown of 40 seconds runs. The page gives up after three readings in a row that are too hot, or after ten minutes.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-guide-filament)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (component) | 7 | 15 | `m_state` |

![State diagram: Setup guide: load filament](../../svg/ui/ui-guide-filament.svg)

```mermaid
stateDiagram-v2
    state "Ready to load" as s0
    state "Preheating" as s1
    state "Hot enough" as s2
    state "Push filament" as s3
    state "Loading" as s4
    state "Loaded" as s5
    state "Giving up" as s6
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: tap-load
    any_state --> s6: tick [timerOn && nozzle ＞ 400 && hotCount ≥ 2]
    any_state --> any_state: tick [timerOn && nozzle ＞ 400]
    any_state --> s6: tick [timerOn && ticks ≥ 600]
    s1 --> s2: tick [nozzle ≥ target - 2 && nozzle ≤ target + 19]
    s1 --> s1: tick
    s2 --> s3: tick
    s3 --> s4: tick
    s4 --> s5: tick [countdown ≤ 1]
    s4 --> s4: tick
    s5 --> s5: tick [timerOn]
    s1 --> s0: tap-cancel
    s2 --> s0: tap-cancel
    s6 --> s0: three-seconds
    s5 --> s0: tap-back2 [!timerOn]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Ready to load | `0` | initial | Load and Skip are visible. The type is fixed to PLA because its button is disabled. |  |
| Preheating | `1` | normal | The text shows the measured and the target temperature. |  |
| Hot enough | `2` | normal | The temperature is in range. The next tick removes the Cancel button. |  |
| Push filament | `3` | normal | The next tick sends the extrusion command. |  |
| Loading | `4` | normal | The extruder moves while the page counts down. |  |
| Loaded | `5` | normal | The heater goes off and the Print button appears. |  |
| Giving up |  | normal | The timer has stopped. The page resets itself 3 seconds later. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Ready to load | tap-load |  | Preheating | The heater gets its target and the timer starts. Back and Skip disappear. | `target = 220`<br>`timerOn = 1`<br>`backShown = 0` | `setNozzleHeat` | [`ff_batch11_dialogs.cpp:2067`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L2067) |
| 1 | any state | tick | `timerOn && nozzle > 400 && hotCount >= 2` | Giving up | The third reading in a row is above 400 degrees. The timer stops and Cancel is called 3 seconds later. | `ticks += 1`<br>`hotCount += 1`<br>`timerOn = 0` | `QTimer::singleShot 3000` | [`filament_qren_w41.cpp:222`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L222) |
| 2 | any state | tick | `timerOn && nozzle > 400` | same state | A reading above 400 degrees is counted and the rest of the step is left out. | `ticks += 1`<br>`hotCount += 1` |  | [`filament_qren_w41.cpp:224`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L224) |
| 3 | any state | tick | `timerOn && ticks >= 600` | Giving up | More than 600 seconds have passed. The timer stops and Cancel is called 3 seconds later. | `ticks += 1`<br>`hotCount = 0`<br>`timerOn = 0` | `QTimer::singleShot 3000` | [`filament_qren_w41.cpp:230`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L230) |
| 4 | Preheating | tick | `nozzle >= target - 2 && nozzle <= target + 19` | Hot enough | The nozzle is between 2 degrees below and 19 degrees above its target. | `ticks += 1`<br>`hotCount = 0` |  | [`filament_qren_w41.cpp:238`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L238) |
| 5 | Preheating | tick |  | Preheating | The nozzle is not in range yet, and the text is updated. | `ticks += 1`<br>`hotCount = 0` |  | [`filament_qren_w41.cpp:235`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L235) |
| 6 | Hot enough | tick |  | Push filament | "Heating completed. Loading..." appears and the Cancel button goes away. | `ticks += 1`<br>`hotCount = 0` |  | [`filament_qren_w41.cpp:246`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L246) |
| 7 | Push filament | tick |  | Loading | The extruder position is set to zero and 200 mm are pushed at 300 mm per minute, which takes 40 seconds. | `ticks += 1`<br>`hotCount = 0` | `G92 E0`<br>`G1 E200 F300` | [`filament_qren_w41.cpp:251`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L251) |
| 8 | Loading | tick | `countdown <= 1` | Loaded | The countdown reaches zero. | `ticks += 1`<br>`hotCount = 0`<br>`countdown = 0` |  | [`filament_qren_w41.cpp:257`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L257) |
| 9 | Loading | tick |  | Loading | The countdown drops by one second. Nothing checks whether filament really moves. | `ticks += 1`<br>`hotCount = 0`<br>`countdown -= 1` |  | [`filament_qren_w41.cpp:254`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L254) |
| 10 | Loaded | tick | `timerOn` | Loaded | The timer stops, the heater goes off and the page with the Print button opens. | `ticks += 1`<br>`timerOn = 0`<br>`target = 0` | `setNozzleHeat` | [`filament_qren_w41.cpp:266`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp#L266) |
| 11 | Preheating | tap-cancel |  | Ready to load | The heater goes off and the page is set up again. The Back button stays hidden. | `target = 0`<br>`timerOn = 0`<br>`ticks = 0`<br>`hotCount = 0`<br>`countdown = 40` | `setNozzleHeat`<br>`initWidget` | [`ff_batch11_dialogs.cpp:2086`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L2086) |
| 12 | Hot enough | tap-cancel |  | Ready to load | Cancel still works for the second before the next tick removes it. | `target = 0`<br>`timerOn = 0`<br>`ticks = 0`<br>`hotCount = 0`<br>`countdown = 40` | `setNozzleHeat`<br>`initWidget` | [`ff_batch11_dialogs.cpp:2086`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L2086) |
| 13 | Giving up | three-seconds |  | Ready to load | The page behaves as if Cancel had been tapped. No message explains the failure. | `target = 0`<br>`ticks = 0`<br>`hotCount = 0`<br>`countdown = 40` | `on_cancel_clicked` | [`ff_batch11_dialogs.cpp:2081`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L2081) |
| 14 | Loaded | tap-back2 | `!timerOn` | Ready to load | The page returns to its first view and filament can be loaded again. | `ticks = 0`<br>`hotCount = 0`<br>`countdown = 40` | `initWidget` | [`ff_batch7_ui.cpp:540`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui.cpp#L540) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `tap-load` | Load | The Load button. It is visible only before loading. |
| `tick` | 1 s passes | The page timer fires once per second. |
| `tap-cancel` | Cancel | The Cancel button. It is visible while the nozzle heats. |
| `tap-back2` | Back on the last page | The Back button beside the Print button. |
| `three-seconds` | 3 s pass | The one-shot timer after a failure runs out. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `nozzle` | input | int | 25 | 0 to 500 | Measured nozzle temperature in degrees. |
| `target` | output | int | 0 |  to 220 | Nozzle target in degrees. |
| `ticks` | internal | int | 0 |  to 601 | Seconds since Load was tapped. |
| `hotCount` | internal | int | 0 |  to 3 | Readings above 400 degrees in a row. |
| `countdown` | internal | int | 40 |  to 40 | Seconds left for the filament to travel. |
| `timerOn` | internal | bool | 0 |  | The one-second timer is running. |
| `backShown` | output | bool | 1 |  | The Back button is visible. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `GuiderFilament::initWidget` | `0x18d238` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `GuiderFilament::on_load_clicked` | `0x18d8c0` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `GuiderFilament::doLoadProgress` | `0x18debc` | code | [`filament_qren_w41.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/filament_qren_w41.cpp) |
| `GuiderFilament::on_cancel_clicked` | `0x18dc00` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `GuiderFilament::on_back2_clicked` | `0x18d4a4` | code | [`ff_batch7_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui.cpp) |
| `GuiderFilament::on_filamentType_clicked` | `0x18d4a8` | code | [`flashforge_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_ui.cpp) |

## Open questions and notes

- In the tick that passes 600 seconds the stock code still runs the current step once after stopping the timer. The model leaves that out.
- On the first page the Back, Skip and Print buttons leave this step. ui-setup-guide shows where they lead.
