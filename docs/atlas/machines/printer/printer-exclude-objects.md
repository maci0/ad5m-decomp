# Skipping single objects

Generated from [`data/printer/printer-exclude-objects.json`](../../data/printer/printer-exclude-objects.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Printing and motion control](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Printer control](printer-overview.md) / [Print job](printer-print-job.md)

If one of several objects fails, the user can skip it and print the rest. The last remaining object cannot be skipped. The list of skipped names is saved for a restart after a power cut.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/printer-exclude-objects)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (component) | 4 | 14 |  |

![State diagram: Skipping single objects](../../svg/printer/printer-exclude-objects.svg)

```mermaid
stateDiagram-v2
    state "Button hidden" as s0
    state "Button shown" as s1
    state "Drawing open" as s2
    state "One left?" as s3
    [*] --> s0
    s0 --> s1: print-starts [objects ＞ 1]
    s0 --> s0: print-starts
    s0 --> s0: restore [saved == 0]
    s0 --> s0: restore
    s0 --> s0: gcode-loaded [resend]
    s0 --> s0: gcode-loaded
    s1 --> s2: open
    s2 --> s3: confirm
    s3 --> s2: [marked ≥ objects - skipped && objects ＞ skipped]
    s3 --> s1
    s2 --> s1: close
    s2 --> s2: zoom-in
    s2 --> s2: zoom-out
    s1 --> s1: save-names
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Button hidden |  | initial | The Skip button is not shown. |  |
| Button shown |  | normal | The Skip button is visible on the print page. |  |
| Drawing open |  | normal | The plate is drawn and objects can be marked. |  |
| One left? |  | choice | At least one object has to remain. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Button hidden | print-starts | `objects > 1` | Button shown | More than one object is on the plate, so the button appears. |  |  | [`print_ui.cpp:1014`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp#L1014) |
| 1 | Button hidden | print-starts |  | Button hidden | With a single object the button stays hidden. |  |  | [`print_ui.cpp:1016`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp#L1016) |
| 2 | Button hidden | restore | `saved == 0` | Button hidden | The file has no skipped names. |  |  | [`print_w28.cpp:278`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w28.cpp#L278) |
| 3 | Button hidden | restore |  | Button hidden | Saved names are looked up on the plate and marked again. | `resend = 1` |  | [`print_w28.cpp:304`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w28.cpp#L304) |
| 4 | Button hidden | gcode-loaded | `resend` | Button hidden | The restored objects are sent to Klipper once. | `resend = 0`<br>`skipped = min(saved, objects)` |  | [`print_methods_w4.cpp:557`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L557) |
| 5 | Button hidden | gcode-loaded |  | Button hidden | Nothing was restored, so nothing is sent. |  |  | [`print_methods_w4.cpp:555`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L555) |
| 6 | Button shown | open |  | Drawing open | The drawing opens with the current list. |  |  | [`ff_batch11_print_wifi.cpp:1701`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L1701) |
| 7 | Drawing open | confirm |  | One left? | Marked objects and remaining objects are counted. |  |  | [`draw_widget.cpp:248`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/draw_widget.cpp#L248) |
| 8 | One left? | automatic | `marked >= objects - skipped && objects > skipped` | Drawing open | The message "Unable to skip the last model." appears and nothing changes. |  |  | [`draw_widget.cpp:256`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/draw_widget.cpp#L256) |
| 9 | One left? | automatic |  | Button shown | The marked objects are skipped from now on and the drawing closes. | `skipped = min(objects, skipped + marked)`<br>`marked = 0` |  | [`draw_widget.cpp:263`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/draw_widget.cpp#L263) |
| 10 | Drawing open | close |  | Button shown | The drawing closes and nothing changes. |  |  | [`draw_widget.cpp:272`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/draw_widget.cpp#L272) |
| 11 | Drawing open | zoom-in |  | Drawing open | The scale grows by 0.5. There is no upper limit. | `zoom += 5` |  | [`draw_widget.cpp:286`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/draw_widget.cpp#L286) |
| 12 | Drawing open | zoom-out |  | Drawing open | The scale shrinks by 0.5 and stops at 0.5. | `zoom = max(5, zoom - 5)` |  | [`draw_widget.cpp:298`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/draw_widget.cpp#L298) |
| 13 | Button shown | save-names |  | Button shown | The names are joined with commas and written to the power-loss file. Names that contain a comma are left out. | `saved = skipped` |  | [`print_w28.cpp:262`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w28.cpp#L262) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `print-starts` | Print starts | The first line of the file is under way. |
| `restore` | Restore names | The page continues a print that lost power. |
| `gcode-loaded` | File loaded | Klipper has loaded the file of the continued print. |
| `open` | Tap Skip | The user opens the drawing of the plate. |
| `confirm` | Tap Set | The user confirms the marked objects. |
| `close` | Tap Close | The user leaves the drawing. |
| `zoom-in` | Zoom in | The user enlarges the drawing. |
| `zoom-out` | Zoom out | The user shrinks the drawing. |
| `save-names` | Save names | The page stores the skipped names. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `objects` | input | int | 3 | 0 to 20 | Objects on the plate. |
| `marked` | input | int | 1 | 0 to 20 | Objects the user has marked in the drawing. |
| `saved` | input | int | 0 | 0 to 20 | Names in the power-loss file. |
| `skipped` | internal | int | 0 | 0 to  | Objects that are skipped already. |
| `resend` | internal | bool | 0 |  | Names were restored and still have to be sent to Klipper. |
| `zoom` | output | int | 20 | 5 to  | Scale of the drawing in tenths. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `Print::homePrintStartSendGcode` | `0x130a68` | code | [`print_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp) |
| `Print::on_exclude_clicked` | `0x131df4` | code | [`ff_batch11_print_wifi.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp) |
| `DrawWidget::on_set_clicked` | `0x244534` | code | [`draw_widget.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/draw_widget.cpp) |
| `DrawWidget::on_close_clicked` | `0x244684` | code | [`draw_widget.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/draw_widget.cpp) |
| `DrawWidget::on_xInc_clicked` | `0x2449f4` | code | [`draw_widget.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/draw_widget.cpp) |
| `DrawWidget::on_xDec_clicked` | `0x244c10` | code | [`draw_widget.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/draw_widget.cpp) |
| `Print::saveExcludeObjectsToRecovery` | `0x13b2f8` | code | [`print_w28.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w28.cpp) |
| `Print::restoreRecoveryExcludeObjects` | `0x13b74c` | code | [`print_w28.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w28.cpp) |
| `Print::homeGcodeLoadedDoRecoveryExclude` | `0x13c25c` | code | [`print_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp) |
| `SerialObject::setRecoveryExcludeObjects` | `0xc1788` | code | [`serial_object_w27.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w27.cpp) |

## Findings

- An object whose name contains a comma or a line break is skipped now, but it is missing from the power-loss file and would be printed after a restart.

## Open questions and notes

- updateExcludeList, which sends the command to Klipper, and the touch code of the drawing are not matched. The marks are an input here.
- When the names are saved is not shown.
