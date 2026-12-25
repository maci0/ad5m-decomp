# Print job

Generated from [`data/printer/printer-print-job.json`](../../data/printer/printer-print-job.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Printing and motion control](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Printer control](printer-overview.md)

The life of one job on the print page. The page keeps one state number and changes it when Klipper reports the start, the pause, the end or the cancel.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/printer-print-job)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 10 | 26 | `Print::m_printState (+0x110)` |

![State diagram: Print job](../../svg/printer/printer-print-job.svg)

```mermaid
stateDiagram-v2
    state "Preparing" as s0
    state "Printing" as s1
    state "Pausing" as s2
    state "Paused" as s3
    state "Filament there?" as s4
    state "Resuming" as s5
    state "Cancelled" as s6
    state "Complete" as s7
    state "Page closed" as s8
    state "Power off" as s9
    [*] --> s0
    s0 --> s1: first-line
    s1 --> s1: faster
    s1 --> s1: slower
    s1 --> s2: pause-report
    s2 --> s3: pause-done
    s3 --> s4: resume
    s4 --> s3: [!filament]
    s4 --> s5
    s5 --> s1: resume-done
    s1 --> s7: file-done
    s1 --> s6: cancel
    s2 --> s6: cancel
    s3 --> s6: cancel
    s5 --> s6: cancel
    s6 --> s6: pause-report
    s6 --> s6: resume-done
    s6 --> s8: close
    s6 --> s8: platform-clear
    s7 --> s8: close
    s7 --> s8: platform-clear
    s7 --> s9: switch-off
    s0 --> s8: error
    s1 --> s8: error
    s2 --> s8: error
    s3 --> s8: error
    s5 --> s8: error
    s8 --> [*]
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Preparing |  | initial | Homing, leveling and heating happen before the first line of the file. | [Preparing a print](printer-print-start.md) |
| Printing | `2` | normal | Klipper runs the file. |  |
| Pausing | `3` | normal | The dialog "Pause..." is open until the head is parked. |  |
| Paused | `4` | normal | The head is parked and the Resume button is active. |  |
| Filament there? |  | choice | The runout sensor is read before the print goes on. |  |
| Resuming | `5` | normal | The heaters return to their targets. A dialog asks the user to wait. |  |
| Cancelled | `6` | normal | Klipper dropped the job. The cancel dialog is open. |  |
| Complete | `7` | normal | The file is finished. The final dialog is open. |  |
| Page closed |  | final | The print page is gone. |  |
| Power off |  | final | The command to cut the power was sent. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Preparing | first-line |  | Printing | The state becomes Play. With more than one object on the plate the button to skip objects appears. |  |  | [`print_ui.cpp:1008`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp#L1008) |
| 1 | Printing | faster |  | Printing | The speed rises by 10 percent, up to 150, and is saved for the case of a power cut. | `speed = min(150, speed + 10)`<br>returns `M220 S<speed>` |  | [`print_ui.cpp:1061`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp#L1061) |
| 2 | Printing | slower |  | Printing | The speed drops by 10 percent, down to 50, and is saved for the case of a power cut. | `speed = max(50, speed - 10)`<br>returns `M220 S<speed>` |  | [`print_ui.cpp:1053`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp#L1053) |
| 3 | Printing | pause-report |  | Pausing | The state becomes Pause and the cloud services are told half a second later. |  |  | [`print_w25.cpp:213`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w25.cpp#L213) |
| 4 | Pausing | pause-done |  | Paused | The state becomes Paused and the dialog closes. |  |  | [`print_w10.cpp:67`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w10.cpp#L67) |
| 5 | Paused | resume |  | Filament there? | Only a paused print can be resumed. |  |  | [`print_w22.cpp:250`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w22.cpp#L250) |
| 6 | Filament there? | automatic | `!filament` | Paused | The message "Not detected the filament." appears and the print stays paused. |  |  | [`print_w22.cpp:260`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w22.cpp#L260) |
| 7 | Filament there? | automatic |  | Resuming | The state becomes Resuming. If the pause came during preheating, nozzle and bed are heated again. |  |  | [`print_w22.cpp:262`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w22.cpp#L262) |
| 8 | Resuming | resume-done |  | Printing | The state becomes Play again and the wait dialog closes. |  |  | [`print_w15.cpp:227`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w15.cpp#L227) |
| 9 | Printing | file-done |  | Complete | Klipper finished the file. |  |  | [`firmwareexe-local-print-api.md:28`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-local-print-api.md#L28) |
| 10 | Printing | cancel |  | Cancelled | CANCEL_PRINT is sent, the speed returns to 100 percent and the file is released. | `cancelled = 1`<br>`speed = 100` |  | [`firmwareexe-local-print-api.md:53`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-local-print-api.md#L53) |
| 11 | Pausing | cancel |  | Cancelled | CANCEL_PRINT is sent, the speed returns to 100 percent and the file is released. | `cancelled = 1`<br>`speed = 100` |  | [`firmwareexe-local-print-api.md:53`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-local-print-api.md#L53) |
| 12 | Paused | cancel |  | Cancelled | CANCEL_PRINT is sent, the speed returns to 100 percent and the file is released. | `cancelled = 1`<br>`speed = 100` |  | [`firmwareexe-local-print-api.md:53`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-local-print-api.md#L53) |
| 13 | Resuming | cancel |  | Cancelled | CANCEL_PRINT is sent, the speed returns to 100 percent and the file is released. | `cancelled = 1`<br>`speed = 100` |  | [`firmwareexe-local-print-api.md:53`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-local-print-api.md#L53) |
| 14 | Cancelled | pause-report |  | Cancelled | A pause report that arrives late changes nothing. | `ignored += 1` |  | [`print_w25.cpp:211`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w25.cpp#L211) |
| 15 | Cancelled | resume-done |  | Cancelled | A resume report that arrives late changes nothing. | `ignored += 1` |  | [`print_w15.cpp:220`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w15.cpp#L220) |
| 16 | Cancelled | close |  | Page closed | The cancel dialog closes and takes the page with it. |  |  | [`print_ui.cpp:1025`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp#L1025) |
| 17 | Cancelled | platform-clear |  | Page closed | The cancel dialog closes without a tap on the screen. |  |  | [`print_ui.cpp:954`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp#L954) |
| 18 | Complete | close |  | Page closed | The unpacked model folder is deleted and the page closes. |  |  | [`print_methods_w4.cpp:420`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L420) |
| 19 | Complete | platform-clear |  | Page closed | The final dialog closes without a tap on the screen. |  |  | [`print_ui.cpp:957`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp#L957) |
| 20 | Complete | switch-off |  | Power off | The unpacked model folder is deleted and the power pin is set to 0. | returns `SET_PIN PIN=power_off VALUE=0` |  | [`print_methods_w4.cpp:517`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L517) |
| 21 | Preparing | error |  | Page closed | The state returns to None, the buzzer sounds if it is enabled, the cloud services are told, and the page closes. |  |  | [`print_methods_w4.cpp:576`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L576) |
| 22 | Printing | error |  | Page closed | The state returns to None, the buzzer sounds if it is enabled, the cloud services are told, and the page closes. |  |  | [`print_methods_w4.cpp:576`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L576) |
| 23 | Pausing | error |  | Page closed | The state returns to None, the buzzer sounds if it is enabled, the cloud services are told, and the page closes. |  |  | [`print_methods_w4.cpp:576`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L576) |
| 24 | Paused | error |  | Page closed | The state returns to None, the buzzer sounds if it is enabled, the cloud services are told, and the page closes. |  |  | [`print_methods_w4.cpp:576`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L576) |
| 25 | Resuming | error |  | Page closed | The state returns to None, the buzzer sounds if it is enabled, the cloud services are told, and the page closes. |  |  | [`print_methods_w4.cpp:576`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L576) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `first-line` | Print starts | The file thread begins to send the print. |
| `pause-report` | Pause begins | The print page is told that a pause began. |
| `pause-done` | Pause finished | The head is parked. |
| `resume` | Tap Resume | The user continues the print. |
| `resume-done` | Resume finished | Klipper prints again. |
| `cancel` | Confirm cancel | The user confirms the question about cancelling. |
| `file-done` | End of file | Klipper writes "Done printing file". |
| `error` | Printer error | The application is told that the print failed. |
| `faster` | Tap faster | The user taps the plus button for the speed. |
| `slower` | Tap slower | The user taps the minus button for the speed. |
| `platform-clear` | Platform cleared | The phone app or a desktop program reports an empty plate. |
| `close` | Tap Close | The user closes the final dialog. |
| `switch-off` | Automatic power off | The option to switch off after printing takes effect. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `filament` | input | bool | 1 |  | The runout sensor sees filament. |
| `cancelled` | internal | bool | 0 |  | The user confirmed a cancel. Late pause and resume reports are then ignored. |
| `speed` | output | int | 100 | 50 to 150 | Print speed in percent, sent as M220. |
| `ignored` | output | int | 0 | 0 to  | Late reports that were dropped after a cancel. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `Print::showPrintState` | `0x139204` | code | [`print_w20.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w20.cpp) |
| `Print::homePrintStartSendGcode` | `0x130a68` | code | [`print_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp) |
| `Print::homePrintPause` | `0x1384cc` | code | [`print_w25.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w25.cpp) |
| `Print::homePrintPauseFinish` | `0x138804` | code | [`print_w10.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w10.cpp) |
| `Print::on_resume_clicked` | `0x139b24` | code | [`print_w22.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w22.cpp) |
| `Print::homePrintResumeFinish` | `0x138ca0` | code | [`print_w15.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w15.cpp) |
| `Print::homePrintHappendError` | `0x14182c` | code | [`print_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp) |
| `Print::resetSpeed` | `0x130ca4` | code | [`print_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp) |
| `Print::on_speedInc_clicked` | `0x130fa0` | code | [`print_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp) |
| `Print::on_speedDec_clicked` | `0x130f90` | code | [`print_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp) |
| `Print::doPrintStateClear` | `0x12f108` | code | [`print_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp) |
| `Print::cancelDialogClose` | `0x130b58` | code | [`print_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp) |
| `Print::completeDialogClose` | `0x130b5c` | code | [`print_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp) |
| `Print::printCompletedPowerOff` | `0x138fb0` | code | [`print_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp) |
| `SerialObject::doApiResponse` |  | verified notes | [`firmwareexe-local-print-api.md`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-local-print-api.md) |

## Machines inside this one

- [Filament runout](printer-filament-runout.md): When the runout sensor reports missing filament, the printer posts error code E0113 and a running print pauses. If another error code is already stored, E0113 is not posted.
- [Preparing a print](printer-print-start.md): The steps between the Start button and the first line of the file: a preparation thread, an optional bed measurement, heating the bed (with a cooling fan if it is too hot), and a three second pause.
- [Skipping single objects](printer-exclude-objects.md): If one of several objects fails, the user can skip it and print the rest. The last remaining object cannot be skipped. The list of skipped names is saved for a restart after a power cut.

## Findings

- homePrintResumeFinish receives a success flag and tests it, but both branches write the same text, "- Printing -".
- The speed buttons and the phone app share one clamp, so a value from the app outside 50 to 150 percent is limited without a message.

## Open questions and notes

- The state number is stored at offset 0x110 of the print page. A log function names all eight values: None, Heating, Play, Pause, Paused, Resuming, Stop, Complete.
- No matched function assigns Heating (1), Stop (6) or Complete (7). The cancel and the end of the file are taken from the local print API note.
- The functions behind the pause and cancel buttons and the wiring of the printer error signal are not matched.
- Which setting triggers the automatic power off, and when, is not shown.
