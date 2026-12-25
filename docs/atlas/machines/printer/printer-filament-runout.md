# Filament runout

Generated from [`data/printer/printer-filament-runout.json`](../../data/printer/printer-filament-runout.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Printing and motion control](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Printer control](printer-overview.md) / [Print job](printer-print-job.md)

When the runout sensor reports missing filament, the printer posts error code E0113 and a running print pauses. If another error code is already stored, E0113 is not posted.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/printer-filament-runout)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 3 (component) | 4 | 12 |  |

![State diagram: Filament runout](../../svg/printer/printer-filament-runout.svg)

```mermaid
stateDiagram-v2
    state "No error code" as s0
    state "E0113 posted" as s1
    state "Other code stored" as s2
    state "Pause needed?" as s3
    [*] --> s0
    s0 --> s1: filament-gone
    s1 --> s0: filament-back
    s2 --> s2: filament-gone
    s2 --> s2: filament-back
    s0 --> s2: other-error
    s1 --> s2: other-error
    s2 --> s2: error-reset
    s1 --> s3: no-filament-notice
    s3 --> s1: [print_state == 3 || print_state == 4]
    s3 --> s1
    s1 --> s1: resume [print_state == 4]
    s0 --> s0: resume [print_state == 4]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| No error code |  | initial | No code is stored. |  |
| E0113 posted |  | normal | The code says that the filament ran out. |  |
| Other code stored |  | normal | A different error came first and keeps its place. |  |
| Pause needed? |  | choice | The print page looks at its own state. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No error code | filament-gone |  | E0113 posted | The code E0113 is stored because no other code is present. | `filament = 0`<br>`code = 1` |  | [`serial_object_w5.cpp:65`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w5.cpp#L65) |
| 1 | E0113 posted | filament-back |  | No error code | The code is E0113, so it is removed. | `filament = 1`<br>`code = 0` |  | [`serial_object_w5.cpp:61`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w5.cpp#L61) |
| 2 | Other code stored | filament-gone |  | Other code stored | Another code is stored, so E0113 is not posted. | `filament = 0` |  | [`serial_object_w5.cpp:64`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w5.cpp#L64) |
| 3 | Other code stored | filament-back |  | Other code stored | The stored code is not E0113, so it stays. | `filament = 1` |  | [`serial_object_w5.cpp:60`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w5.cpp#L60) |
| 4 | No error code | other-error |  | Other code stored | The error dialog opens and its code is stored. | `code = 2` |  | [`mw_w30.cpp:196`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mw_w30.cpp#L196) |
| 5 | E0113 posted | other-error |  | Other code stored | The new code replaces E0113. | `code = 2` |  | [`mw_w30.cpp:196`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mw_w30.cpp#L196) |
| 6 | Other code stored | error-reset |  | Other code stored | The flag that blocks new error dialogs is cleared. The stored code stays. |  |  | [`main_window.cpp:808`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window.cpp#L808) |
| 7 | E0113 posted | no-filament-notice |  | Pause needed? | The notice reaches the print page. |  |  | [`print_w12.cpp:150`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w12.cpp#L150) |
| 8 | Pause needed? | automatic | `print_state == 3 \|\| print_state == 4` | E0113 posted | The print is pausing or paused already. |  |  | [`print_w12.cpp:151`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w12.cpp#L151) |
| 9 | Pause needed? | automatic |  | E0113 posted | The message "Not detected the filament." opens and the print pauses as if the Pause button had been tapped. | `pauses += 1`<br>`print_state = 3` | `Print::on_pause_clicked` | [`print_w12.cpp:167`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w12.cpp#L167) |
| 10 | E0113 posted | resume | `print_state == 4` | E0113 posted | Resume is refused with the same message until the sensor sees filament. |  |  | [`print_w22.cpp:260`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w22.cpp#L260) |
| 11 | No error code | resume | `print_state == 4` | No error code | The sensor sees filament, so the print resumes. | `print_state = 5` |  | [`print_w22.cpp:262`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w22.cpp#L262) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `filament-gone` | Filament gone | The sensor reports no filament. |
| `filament-back` | Filament back | The sensor reports filament. |
| `no-filament-notice` | Print is told | The print page receives the notice about missing filament. |
| `other-error` | Another error | Klipper or the board reports a different error. |
| `error-reset` | Error cleaned up | A failed print closes and resets the error flag. |
| `resume` | Tap Resume | The user continues the paused print. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `print_state` | input | int | 2 | 0 = None, 2 = Play, 3 = Pause, 4 = Paused, 5 = Resuming | State number of the print page. |
| `filament` | internal | bool | 1 |  | Last sensor report. |
| `code` | output | int | 0 | 0 = none, 1 = E0113, 2 = another code | Error code that the cloud services and the phone app can read. |
| `pauses` | output | int | 0 | 0 to  | Pauses requested because of missing filament. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `SerialObject::setE0Filament` | `0xb5868` | code | [`serial_object_w5.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w5.cpp) |
| `SerialObject::getE0Filament` | `0xb59f4` | code | [`serial_object.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object.cpp) |
| `MainWindow::doShowSerialError` | `0x4b484` | code | [`mw_w30.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mw_w30.cpp) |
| `MainWindow::resetIsError` | `0x44e94` | code | [`main_window.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window.cpp) |
| `MainWindow::setErrorCode` | `0x4aae8` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `Print::doNoFilament` | `0x13995c` | code | [`print_w12.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w12.cpp) |
| `Print::on_resume_clicked` | `0x139b24` | code | [`print_w22.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w22.cpp) |
| `filament_switch_sensor e0_sensor` |  | verified notes | [`firmwareexe-local-print-api.md`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-local-print-api.md) |

## Findings

- No matched function clears a code other than E0113, and the reset after a failed print leaves the text in place. After such an error the runout code is not posted any more.
- doNoFilament prepares the texts "Left extruder" and "Right extruder" and then overwrites both with "Not detected the filament."

## Open questions and notes

- The code that reads e0_sensor from the Klipper status and sends the notice is not matched. In the model the notice is only sent while E0113 is posted.
