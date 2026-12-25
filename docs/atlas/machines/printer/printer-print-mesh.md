# Bed measurement before a print

Generated from [`data/printer/printer-print-mesh.json`](../../data/printer/printer-print-mesh.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Printing and motion control](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Printer control](printer-overview.md) / [Print job](printer-print-job.md) / [Preparing a print](printer-print-start.md)

With the option for leveling before every print, the probe measures 25 points three times each. Afterwards the Z position is shifted by 0.25 mm. An error skips the shift, but the matched code still goes on to preheating.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/printer-print-mesh)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (flag or counter) | 7 | 12 |  |

![State diagram: Bed measurement before a print](../../svg/printer/printer-print-mesh.svg)

```mermaid
stateDiagram-v2
    state "Not started" as s0
    state "Moving to a corner" as s1
    state "Probe clear?" as s2
    state "Probing" as s3
    state "Any error?" as s4
    state "Shift Z" as s5
    state "To preheating" as s6
    [*] --> s0
    s0 --> s1: begin
    s1 --> s2: two-seconds
    s2 --> s4: [!pin_ok]
    s2 --> s3
    s3 --> s3: sample [row ≤ 24 && col ＜ 2]
    s3 --> s3: sample [row ≤ 24]
    s3 --> s3: sample
    s3 --> s4: mesh-reply [probe_error]
    s3 --> s4: mesh-reply
    s4 --> s6: [pin_failed || mesh_failed]
    s4 --> s5
    s5 --> s6
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Not started |  | initial | The page shows the Calibration step. |  |
| Moving to a corner |  | normal | The head moves to X -100, Y -100 and then to Z 5. The nozzle does not touch the bed there. |  |
| Probe clear? |  | choice | The application clears the level probe before it is used. |  |
| Probing |  | normal | The probe touches the bed 75 times: 25 points with three samples each. |  |
| Any error? |  | choice | Three error flags are checked together. |  |
| Shift Z |  | normal | The position is read, and G92 declares it 0.25 mm higher than it was. On entry: `z_shift = 25`. |  |
| To preheating |  | final | The view closes and the bed is heated for the print. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not started | begin |  | Moving to a corner | The point counter returns to 0 and the bed target drops 2 degrees below the measured value. | `row = 0`<br>`bed_target = bed_real - 2` |  | [`print_w24.cpp:118`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w24.cpp#L118) |
| 1 | Moving to a corner | two-seconds |  | Probe clear? | The application clears the level probe after two seconds of rest. |  |  | [`print_w24.cpp:123`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w24.cpp#L123) |
| 2 | Probe clear? | automatic | `!pin_ok` | Any error? | The level probe cannot be cleared. Z moves to 200 and the bed heater is switched off. | `pin_failed = 1`<br>`bed_target = 0` |  | [`print_w24.cpp:124`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w24.cpp#L124) |
| 3 | Probe clear? | automatic |  | Probing | Klipper starts the bed measurement. |  | `SerialObject::cmdBedCalibration` | [`print_w24.cpp:131`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w24.cpp#L131) |
| 4 | Probing | sample | `row <= 24 && col < 2` | Probing | The first and second samples of a point are stored side by side. | `col += 1` |  | [`print_w24.cpp:178`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w24.cpp#L178) |
| 5 | Probing | sample | `row <= 24` | Probing | The third sample completes the point. | `col = 0`<br>`row += 1` |  | [`print_w24.cpp:181`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w24.cpp#L181) |
| 6 | Probing | sample |  | Probing | All 25 points are full. Further samples are ignored. |  |  | [`print_w24.cpp:184`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w24.cpp#L184) |
| 7 | Probing | mesh-reply | `probe_error` | Any error? | The error is noted. The rest runs as usual: Z moves to 200, the axes home and the bed heater stops. | `mesh_failed = 1`<br>`bed_target = 0` |  | [`print_w24.cpp:133`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w24.cpp#L133) |
| 8 | Probing | mesh-reply |  | Any error? | The measured mesh is loaded, Z moves to 200, the axes home and the bed heater stops. | `bed_target = 0` |  | [`print_w24.cpp:136`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w24.cpp#L136) |
| 9 | Any error? | automatic | `pin_failed \|\| mesh_failed` | To preheating | An error flag is set. The view closes and preheating follows without the Z shift. |  |  | [`print_ui.cpp:1148`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp#L1148) |
| 10 | Any error? | automatic |  | Shift Z | There is no error, and the Z position is corrected. |  | `Print::resetZcheck` | [`print_ui.cpp:1150`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp#L1150) |
| 11 | Shift Z | automatic |  | To preheating | The view closes and preheating follows. |  |  | [`print_w24.cpp:240`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w24.cpp#L240) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `begin` | Thread starts | The measurement thread begins. |
| `two-seconds` | 2 s pass | The head rests before the probe is cleared. |
| `sample` | Probe sample | Klipper reports a height with "z=". |
| `mesh-reply` | Measurement ends | Klipper answers the measurement command. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `pin_ok` | input | bool | 1 |  | The level probe can be cleared. |
| `probe_error` | input | bool | 0 |  | The answer to the measurement contains "No trigger" or "!!". |
| `bed_real` | input | int | 60 | 0 to 120 | Measured bed temperature at the start. |
| `row` | internal | int | 0 | 0 to 25 | Points finished so far. |
| `col` | internal | int | 0 | 0 to 2 | Samples taken at the current point. |
| `bed_target` | output | int | 60 |  | Bed target while measuring. |
| `pin_failed` | output | bool | 0 |  | The level probe could not be cleared. |
| `mesh_failed` | output | bool | 0 |  | The measurement failed. |
| `z_shift` | output | int | 0 |  | Shift of the Z position in hundredths of a millimeter. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `Print::startAutoCalibrationThread` | `0x1335bc` | code | [`print_w24.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w24.cpp) |
| `Print::doAutoCalibration` | `0x12fab4` | code | [`print_w24.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w24.cpp) |
| `Print::showBedMeshInfo` | `0x1353e4` | code | [`print_w24.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w24.cpp) |
| `Print::doAutoCalibrationComplete` | `0x13432c` | code | [`print_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp) |
| `Print::resetZcheck` | `0x1340c0` | code | [`print_w24.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w24.cpp) |
| `Print::hideDataWidget` | `0x142520` | code | [`print_methods_w5.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w5.cpp) |
| `Print::saveLevelPrintData` | `0x13eb80` | code | [`print_save_level_w54.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_save_level_w54.cpp) |

## Findings

- In the matched code a level probe that cannot be cleared or a failed measurement does not stop the print. Both paths end in preheating.
- The start resets the point counter but not the sample counter. A measurement that stops in the middle of a point would shift the samples of the next one on the same page.

## Open questions and notes

- A third error flag belongs to the check of the finished mesh: a spread above 1.5 mm or a lowest point above 5 mm sets it (print_w7.cpp:85 and :88). Its caller is not matched.
- The measurement command itself is a placeholder in the reconstruction. The reverse engineering notes name BED_MESH_CALIBRATE.
- Two buttons on the measurement view, one to go on and one to cancel, are left out because the code that shows them is not matched.
