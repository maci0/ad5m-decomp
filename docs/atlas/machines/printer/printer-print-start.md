# Preparing a print

Generated from [`data/printer/printer-print-start.json`](../../data/printer/printer-print-start.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Printing and motion control](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Printer control](printer-overview.md) / [Print job](printer-print-job.md)

The steps between the Start button and the first line of the file: a preparation thread, an optional bed measurement, heating the bed (with a cooling fan if it is too hot), and a three second pause.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/printer-print-start)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (component) | 12 | 15 |  |

![State diagram: Preparing a print](../../svg/printer/printer-print-start.svg)

```mermaid
stateDiagram-v2
    state "Page open" as s0
    state "Preparing" as s1
    state "Measuring the bed" as s2
    state "Result" as s3
    state "Bed heating" as s4
    state "Bed too hot?" as s5
    state "Heating" as s6
    state "Short pause" as s7
    state "Sending the file" as s8
    state "Print runs" as s9
    state "Cancelled" as s10
    state "Page closed" as s11
    [*] --> s0
    s0 --> s1: start
    s1 --> s2: measure [level_each_print]
    s1 --> s3: prep-done
    s3 --> s10: [cancelled]
    s3 --> s11: [prep_error]
    s3 --> s4
    s2 --> s10: measured [mesh_error]
    s2 --> s4: measured
    s4 --> s5: wait-3s
    s5 --> s10: [cancelled]
    s5 --> s6: [bed_real - bed_target ≥ 10]
    s5 --> s6
    s6 --> s7: hot
    s7 --> s8: wait-3s
    s8 --> s9: file-opens
    s9 --> [*]
    s10 --> [*]
    s11 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Page open |  | initial | The step list shows three steps, or four with Calibration. |  |
| Preparing |  | normal | A thread prepares the file while the page shows the first step. |  |
| Measuring the bed |  | normal | The probe measures a grid of points before the print. | [Bed measurement before a print](printer-print-mesh.md) |
| Result |  | choice | A cancel is handled before an error. |  |
| Bed heating |  | normal | The bed target is sent. The page shows "- Pre-Heating -". On entry: `time_extra = bed_target > 79 ? 25 : 0`. |  |
| Bed too hot? |  | choice | The application checks for a cancel and compares the bed with its target. |  |
| Heating |  | normal | The page waits until the temperatures are reached. |  |
| Short pause |  | normal | The job data is reset and the nozzle temperature is stored. |  |
| Sending the file |  | normal | A thread with an 8 MB stack gives the file to Klipper. |  |
| Print runs |  | final | The first line is under way. |  |
| Cancelled |  | final | The cancel routine runs. |  |
| Page closed |  | final | A message named the problem. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Page open | start |  | Preparing | The stop and pause buttons become active and the preparation thread starts. |  |  | [`print_w24.cpp:156`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w24.cpp#L156) |
| 1 | Preparing | measure | `level_each_print` | Measuring the bed | The bed measurement starts in its own thread. |  |  | [`print_w24.cpp:201`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w24.cpp#L201) |
| 2 | Preparing | prep-done |  | Result | The thread signals the page. |  |  | [`ff_batch7_controllers.cpp:609`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_controllers.cpp#L609) |
| 3 | Result | automatic | `cancelled` | Cancelled | Z moves to 200 and the cancel routine runs. |  |  | [`print_w9.cpp:91`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w9.cpp#L91) |
| 4 | Result | automatic | `prep_error` | Page closed | A message shows the error text and the page closes. |  |  | [`print_w9.cpp:99`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w9.cpp#L99) |
| 5 | Result | automatic |  | Bed heating | Preheating starts 10 milliseconds later. |  |  | [`print_w9.cpp:102`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w9.cpp#L102) |
| 6 | Measuring the bed | measured | `mesh_error` | Cancelled | The measurement failed, so the print is cancelled. |  |  | [`print_methods_w5.cpp:175`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w5.cpp#L175) |
| 7 | Measuring the bed | measured |  | Bed heating | The measurement view closes and preheating starts. |  |  | [`print_methods_w5.cpp:177`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w5.cpp#L177) |
| 8 | Bed heating | wait-3s |  | Bed too hot? | The bed target was sent and three seconds have passed. |  |  | [`print_w7.cpp:121`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w7.cpp#L121) |
| 9 | Bed too hot? | automatic | `cancelled` | Cancelled | Z moves to 200 and the cancel routine runs. |  |  | [`print_w7.cpp:132`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w7.cpp#L132) |
| 10 | Bed too hot? | automatic | `bed_real - bed_target >= 10` | Heating | The bed is at least 10 degrees above its target, so the chamber fan runs at full speed. | `chamber_fan = 1` |  | [`print_w7.cpp:136`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w7.cpp#L136) |
| 11 | Bed too hot? | automatic |  | Heating | The page counts as prepared and waits for the heat. |  |  | [`print_w7.cpp:149`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w7.cpp#L149) |
| 12 | Heating | hot |  | Short pause | The job data is set up for a new print or for a print that lost power. |  | `SerialObject::initPrint` | [`print_methods_w4.cpp:458`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L458) |
| 13 | Short pause | wait-3s |  | Sending the file | The start is delayed by three seconds. |  |  | [`print_methods_w4.cpp:460`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L460) |
| 14 | Sending the file | file-opens |  | Print runs | The page changes to Play. |  |  | [`print_ui.cpp:1008`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp#L1008) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `start` | Start | The print page has opened and the buttons become active. |
| `measure` | Measure the bed | The step list contains Calibration. |
| `prep-done` | Preparation done | The preparation thread reports its end. |
| `measured` | Bed measured | The bed measurement is over. |
| `wait-3s` | 3 s pass | A single timer of 3000 milliseconds runs out. |
| `hot` | Temperatures reached | Bed and nozzle reached their targets. |
| `file-opens` | File thread runs | The thread hands the file to Klipper. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `mesh_error` | input | bool | 0 |  | The level probe or the bed measurement failed. |
| `level_each_print` | input | bool | 1 |  | The setting to measure the bed before every print. |
| `cancelled` | input | bool | 0 |  | The user cancelled during the preparation. |
| `prep_error` | input | bool | 0 |  | The preparation found a problem with the file. |
| `bed_target` | input | int | 60 | 0 to 110 | Bed temperature from the file. |
| `bed_real` | input | int | 25 | 0 to 120 | Measured bed temperature. |
| `time_extra` | output | int | 0 | 0 = none, 25 = 0.025 | Addition to the shown total time in thousandths of its unit. |
| `chamber_fan` | output | bool | 0 |  | The chamber fan cools a bed that is too hot. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `Print::initPrintStep` | `0x12f334` | code | [`ff_batch10_ui_core.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp) |
| `Print::preStartPrint` | `0x133830` | code | [`print_w24.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w24.cpp) |
| `pthreadPreparation` | `0x140c74` | code | [`ff_batch7_controllers.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_controllers.cpp) |
| `Print::slot_preparationFinished` | `0x141fd8` | code | [`print_w9.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w9.cpp) |
| `Print::startAutoCalibrationThread` | `0x1335bc` | code | [`print_w24.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w24.cpp) |
| `Print::hideDataWidget` | `0x142520` | code | [`print_methods_w5.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w5.cpp) |
| `Print::preHeatingPrint` | `0x12ffc4` | code | [`print_w7.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w7.cpp) |
| `Print::preHeatingPrintDo` | `0x142144` | code | [`print_w7.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w7.cpp) |
| `Print::startPrint` | `0x134684` | code | [`print_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp) |
| `SerialObject::startPrintPthread` | `0xb96e4` | code | [`serial_object_w25.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w25.cpp) |
| `SerialObject::printNow` | `0xc8ce8` | code | [`serial_object_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w4.cpp) |
| `Print::homePrintStartSendGcode` | `0x130a68` | code | [`print_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp) |

## Machines inside this one

- [Bed measurement before a print](printer-print-mesh.md): With the option for leveling before every print, the probe measures 25 points three times each. Afterwards the Z position is shifted by 0.25 mm. If the probe or the measurement fails, the print is cancelled.

## Findings

- The chamber fan that cools an overheated bed is switched on here. No matched function of this sequence switches it off.

## Open questions and notes

- The order of measuring and heating follows the step list: Homing, Calibration, Move to start position, Preheating. The function that starts the measurement is not matched.
- doPreparation, delayStartPrint and the check that the temperatures are reached are not matched. A cancel after the bed check is therefore not modelled.
- The unit of the added time is not named in the code. It is added for bed targets above 79 degrees.
