# Probe height and bed mesh

Generated from [`data/printer/printer-leveling.json`](../../data/printer/printer-leveling.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Printing and motion control](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Printer control](printer-overview.md)

The full leveling run of the setup guide and the calibration page. With the bed and nozzle hot, Klipper finds the height of the bed. The nozzle then makes short wiping moves and cools down before 25 points are measured.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/printer-leveling)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (feature) | 12 | 15 |  |

![State diagram: Probe height and bed mesh](../../svg/printer/printer-leveling.svg)

```mermaid
stateDiagram-v2
    state "Head in place" as s0
    state "Probe clear?" as s1
    state "Sensor fault" as s2
    state "Heating the bed" as s3
    state "Heating the nozzle" as s4
    state "Probe calibration" as s5
    state "Waiting for the height" as s6
    state "Wiping" as s7
    state "Cooling" as s8
    state "Measuring the mesh" as s9
    state "Result sent" as s10
    state "Given up" as s11
    [*] --> s0
    s0 --> s1: begin
    s1 --> s2: [!pin_ok]
    s1 --> s3
    s2 --> s0: again
    s2 --> s11: stop
    s3 --> s4: bed-warm
    s4 --> s5: nozzle-there
    s5 --> s10: probe-reply [!probe_ok]
    s5 --> s6: probe-reply
    s6 --> s7: height
    s7 --> s8: wiped
    s8 --> s9: nozzle-there
    s9 --> s9: height [samples ＜ 75]
    s9 --> s9: height
    s9 --> s10: mesh-reply
    s10 --> [*]
    s11 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Head in place |  | initial | The old mesh is cleared and the axes are homed. |  |
| Probe clear? |  | choice | The application clears the level probe before it is used. |  |
| Sensor fault |  | normal | The message "Level probe can not clear." asks the user to check the probe. |  |
| Heating the bed |  | normal | The bed heats to 60 degrees. The thread asks once a second. |  |
| Heating the nozzle |  | normal | The nozzle heats to 230 degrees. The thread asks once a second. |  |
| Probe calibration |  | normal | PROBE_CALIBRATE finds the height of the bed. |  |
| Waiting for the height |  | normal | The thread waits for the line with the height. |  |
| Wiping |  | normal | The hot nozzle moves in short lines from Y 111 to Y 108. |  |
| Cooling |  | normal | The nozzle cools to 120 degrees. |  |
| Measuring the mesh |  | normal | The probe measures the grid, and every sample arrives as one line. |  |
| Result sent |  | final | The answer of Klipper goes to the page, which decides about the next step. |  |
| Given up |  | final | The page closes. In the guide the filament step follows. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Head in place | begin |  | Probe clear? | The level probe is cleared before anything heats up. |  |  | [`guider_autocal_w50.cpp:86`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_autocal_w50.cpp#L86) |
| 1 | Probe clear? | automatic | `!pin_ok` | Sensor fault | Z moves to 150 and the page shows the buttons to repeat or stop. |  |  | [`guider_autocal_w50.cpp:105`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_autocal_w50.cpp#L105) |
| 2 | Probe clear? | automatic |  | Heating the bed | The measurement runs in its own thread and starts with the bed. | `bed_target = 60`<br>`samples = 0` |  | [`autocal_mesh_guider_w53.cpp:49`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/autocal_mesh_guider_w53.cpp#L49) |
| 3 | Sensor fault | again |  | Head in place | The run starts again with homing. |  |  | [`printer_dialogs.cpp:934`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/printer_dialogs.cpp#L934) |
| 4 | Sensor fault | stop |  | Given up | The leveling is left out and the filament step opens. |  |  | [`printer_dialogs.cpp:921`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/printer_dialogs.cpp#L921) |
| 5 | Heating the bed | bed-warm |  | Heating the nozzle | The nozzle starts to heat only when the bed is warm. | `nozzle_target = 230` |  | [`autocal_mesh_guider_w53.cpp:54`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/autocal_mesh_guider_w53.cpp#L54) |
| 6 | Heating the nozzle | nozzle-there |  | Probe calibration | Bed and nozzle are hot, so Klipper starts its probe calibration. | returns `PROBE_CALIBRATE` |  | [`autocal_mesh_guider_w53.cpp:61`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/autocal_mesh_guider_w53.cpp#L61) |
| 7 | Probe calibration | probe-reply | `!probe_ok` | Result sent | The answer contains an error. The function ends here with both heaters on. |  |  | [`autocal_mesh_guider_w53.cpp:63`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/autocal_mesh_guider_w53.cpp#L63) |
| 8 | Probe calibration | probe-reply |  | Waiting for the height | The command succeeded. The height itself comes in a separate message. |  |  | [`autocal_mesh_guider_w53.cpp:68`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/autocal_mesh_guider_w53.cpp#L68) |
| 9 | Waiting for the height | height |  | Wiping | The height arrives, the manual probe mode of Klipper ends with ABORT, and the part fan runs at full speed. | `wipe_z = probe_z + 15` |  | [`bed_mesh_twins_w44.cpp:35`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/bed_mesh_twins_w44.cpp#L35) |
| 10 | Wiping | wiped |  | Cooling | The nozzle target drops while the nozzle rests 0.1 mm lower than during the wiping. | `nozzle_target = 120`<br>`wipe_z -= 10` |  | [`autocal_mesh_guider_w53.cpp:86`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/autocal_mesh_guider_w53.cpp#L86) |
| 11 | Cooling | nozzle-there |  | Measuring the mesh | The nozzle is at 120 degrees and the mesh measurement starts. |  | `SerialObject::cmdBedCalibration` | [`autocal_mesh_guider_w53.cpp:99`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/autocal_mesh_guider_w53.cpp#L99) |
| 12 | Measuring the mesh | height | `samples < 75` | Measuring the mesh | The sample is stored under its point. Every third sample moves on to the next point. | `samples += 1` |  | [`bed_mesh_twins_w44.cpp:40`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/bed_mesh_twins_w44.cpp#L40) |
| 13 | Measuring the mesh | height |  | Measuring the mesh | All 25 points are full, so the line is ignored. |  |  | [`bed_mesh_twins_w44.cpp:38`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/bed_mesh_twins_w44.cpp#L38) |
| 14 | Measuring the mesh | mesh-reply |  | Result sent | The answer is passed on, with or without an error in it. |  |  | [`autocal_mesh_guider_w53.cpp:100`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/autocal_mesh_guider_w53.cpp#L100) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `begin` | Start probing | Homing is done and the head stands at X -20, Y 111, Z 5. |
| `bed-warm` | Bed warm | The bed reached its target. |
| `nozzle-there` | Nozzle at target | The nozzle reached its target. |
| `probe-reply` | Probe answer | Klipper answers PROBE_CALIBRATE. |
| `height` | Height or sample | Klipper sends a line with "z=". |
| `wiped` | Wiping done | The moves across the rear edge are finished. |
| `mesh-reply` | Mesh answer | Klipper answers the mesh command. |
| `again` | Tap Again | The user repeats the leveling. |
| `stop` | Tap Stop | The user gives up. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `pin_ok` | input | bool | 1 |  | The level probe can be cleared. |
| `probe_ok` | input | bool | 1 |  | PROBE_CALIBRATE answers without "No trigger", "Probe triggered prior to movement" or "!!". |
| `probe_z` | input | int | 120 | -500 to 500 | Height that Klipper reports after the calibration, in hundredths of a millimeter. |
| `bed_target` | output | int | 0 |  | Bed target in degrees. |
| `nozzle_target` | output | int | 0 |  | Nozzle target in degrees. |
| `wipe_z` | output | int | 0 |  | Height of the wiping moves in hundredths of a millimeter. |
| `samples` | internal | int | 0 | 0 to 75 | Mesh samples stored, three for each of the 25 points. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `GuiderLevelPrint::doZCalibrationShowUI` | `0x190538` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `GuiderLevelPrint::doAutoCalibration` | `0x19318c` | code | [`guider_autocal_w50.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_autocal_w50.cpp) |
| `GuiderLevelPrint::doAutoCalibrationMesh` | `0x194c20` | code | [`autocal_mesh_guider_w53.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/autocal_mesh_guider_w53.cpp) |
| `Settings::doAutoCalibrationMesh` | `0x7c678` | code | [`autocal_mesh_settings_w53.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/autocal_mesh_settings_w53.cpp) |
| `GuiderLevelPrint::showBedMeshInfo` | `0x193f04` | code | [`bed_mesh_twins_w44.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/bed_mesh_twins_w44.cpp) |
| `GuiderLevelPrint::on_zAutoAgain_clicked` | `0x19174c` | code | [`printer_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/printer_dialogs.cpp) |
| `GuiderLevelPrint::on_zAutoStop_clicked` | `0x191704` | code | [`printer_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/printer_dialogs.cpp) |
| `GuiderLevelPrint::startSavePrinter` | `0x192aac` | code | [`guider_level_print_w5.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_level_print_w5.cpp) |

## Machines inside this one

- [Saving the Klipper config](printer-save-config.md): SAVE_CONFIG makes Klipper write its config file and restart. The application sets a flag, waits for fixed times, opens the socket again and subscribes to the messages once more.

## Findings

- The wait for the height has no time limit. If the line with "z=" is lost, the thread keeps sleeping and checking while bed and nozzle stay hot.
- The guide reads the recommended shaper values and builds the matching command text, but it throws the text away.
- The countdown of the guide starts at 490 seconds, and only when the mesh measurement begins. The heating before it is not counted.

## Open questions and notes

- The page for calibration runs the same function with the same numbers. The run around it, with vibration test and PID tuning, belongs to the interface machines.
- slot_doAutoCalibrationMesh, which reads the result, is not matched on either page. The check of the level probe is only matched for the guide.
- The number of points and samples is the size of the table in the application. Klipper decides what it really measures.
