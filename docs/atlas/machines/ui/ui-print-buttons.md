# Print page buttons

Generated from [`data/ui/ui-print-buttons.json`](../../data/ui/ui-print-buttons.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Touchscreen](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Touchscreen application](ui-overview.md)

Most buttons wait until the preparation is over. Pausing and resuming are requests: the page changes state only when the print job answers.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-print-buttons)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 9 | 29 | `m_printState` |

![State diagram: Print page buttons](../../svg/ui/ui-print-buttons.svg)

```mermaid
stateDiagram-v2
    state "Preparing" as s0
    state "Pre-heating" as s1
    state "Printing" as s2
    state "Pausing" as s3
    state "Paused" as s4
    state "Resuming" as s5
    state "Cancelled" as s6
    state "Finished" as s7
    state "Page closed" as s8
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: prepared
    s1 --> s2: gcode-starts
    s0 --> s6: cancelled
    s1 --> s3: pause-accepted
    s2 --> s3: pause-accepted
    s2 --> s3: filament-out
    s3 --> s3: filament-out
    s4 --> s4: filament-out
    s3 --> s4: pause-finished
    s3 --> s3: tap-resume
    s4 --> s4: tap-resume [!filament]
    s4 --> s5: tap-resume [pausedWhileHeating]
    s4 --> s5: tap-resume
    s5 --> s2: resume-finished
    any_state --> any_state: speed-up [speed + 10 ≥ 150]
    any_state --> any_state: speed-up
    any_state --> any_state: speed-down [speed - 10 ≤ 50]
    any_state --> any_state: speed-down
    s0 --> s0: tap-info
    any_state --> any_state: tap-info
    s1 --> s6: cancelled
    s2 --> s6: cancelled
    s4 --> s6: cancelled
    s2 --> s7: completed
    any_state --> s8: job-error
    s6 --> s8: close
    s7 --> s8: close
    s7 --> s0: next
    s7 --> s7: power-timer
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Preparing |  | initial | Extraction, leveling and the other steps before heating run. Most buttons are refused. On entry: `pausedWhileHeating = 0`. |  |
| Pre-heating | `1` | normal | The bed and nozzle warm up, and the buttons work. |  |
| Printing | `2` | normal | The job sends the file. |  |
| Pausing | `3` | normal | The dialog "Pause..." covers the page. |  |
| Paused | `4` | normal | The head is parked. The filament page may be opened. |  |
| Resuming | `5` | normal | A dialog asks the user to wait while the nozzle heats. |  |
| Cancelled | `6` | normal | The cancel dialog is on the screen. |  |
| Finished | `7` | normal | The completion dialog shows the time used. |  |
| Page closed |  | final | The home page returns. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Preparing | prepared |  | Pre-heating | The preparation lock ends and the page shows the heating step. |  |  | [`print_w7.cpp:149`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w7.cpp#L149) |
| 1 | Pre-heating | gcode-starts |  | Printing | The nozzle is hot and the first lines are on their way. |  |  | [`print_ui.cpp:1008`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp#L1008) |
| 2 | Preparing | cancelled |  | Cancelled | The user cancels in the preparation window. |  | `homePrintCancel` | [`print_methods_w5.cpp:158`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w5.cpp#L158) |
| 3 | Pre-heating | pause-accepted |  | Pausing | The dialog "Pause..." opens. The cloud services hear about it half a second later. | `pausedWhileHeating = 1` | `delayPauseStatus` | [`print_w25.cpp:213`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w25.cpp#L213) |
| 4 | Printing | pause-accepted |  | Pausing | The dialog "Pause..." opens. The cloud services hear about it half a second later. | `pausedWhileHeating = 0` | `delayPauseStatus` | [`print_w25.cpp:213`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w25.cpp#L213) |
| 5 | Printing | filament-out |  | Pausing | The message "Not detected the filament." opens, and the application triggers Pause itself. |  | `ConfirmDialog::setVisible`<br>`on_pause_clicked` | [`print_w12.cpp:167`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w12.cpp#L167) |
| 6 | Pausing | filament-out |  | Pausing | A pause is already running, so the report is ignored. |  |  | [`print_w12.cpp:151`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w12.cpp#L151) |
| 7 | Paused | filament-out |  | Paused | The print is paused already, so the report is ignored. |  |  | [`print_w12.cpp:151`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w12.cpp#L151) |
| 8 | Pausing | pause-finished |  | Paused | The dialog closes and the filament page is unlocked. |  | `printPauseToMain` | [`print_w10.cpp:67`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w10.cpp#L67) |
| 9 | Pausing | tap-resume |  | Pausing | Resume works only in the paused state, so the tap is dropped. |  |  | [`print_w22.cpp:248`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w22.cpp#L248) |
| 10 | Paused | tap-resume | `!filament` | Paused | The message "Not detected the filament." opens and the print stays paused. | `refusal = 2` | `ConfirmDialog::setVisible` | [`print_w22.cpp:260`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w22.cpp#L260) |
| 11 | Paused | tap-resume | `pausedWhileHeating` | Resuming | The print was paused while heating, so both heaters get their targets again. | `refusal = 0` | `setRightNozzleTemp`<br>`setPlatformHeat` | [`print_w22.cpp:283`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w22.cpp#L283) |
| 12 | Paused | tap-resume |  | Resuming | The job is told to go on. A dialog asks the user to wait for the heating. | `refusal = 0` | `resumeBuild` | [`print_w22.cpp:287`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w22.cpp#L287) |
| 13 | Resuming | resume-finished |  | Printing | The dialog closes and the filament page is locked again. |  | `printBuildToMain` | [`print_w15.cpp:227`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w15.cpp#L227) |
| 14 | any state | speed-up | `speed + 10 >= 150` | same state | The speed is at its upper limit of 150 percent and is sent again. | `speed = 150` | `M220` | [`print_methods_w4.cpp:430`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L430) |
| 15 | any state | speed-up |  | same state | The speed rises by 10 percent and M220 is sent. | `speed += 10` | `M220` | [`print_ui.cpp:1061`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp#L1061) |
| 16 | any state | speed-down | `speed - 10 <= 50` | same state | The speed is at its lower limit of 50 percent and is sent again. | `speed = 50` | `M220` | [`print_methods_w4.cpp:428`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L428) |
| 17 | any state | speed-down |  | same state | The speed falls by 10 percent and M220 is sent. | `speed -= 10` | `M220` | [`print_ui.cpp:1053`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp#L1053) |
| 18 | Preparing | tap-info |  | Preparing | The notice "Preparation. operation not allowed." shows for 2 seconds. | `refusal = 1` | `AutoCloseDialog::show` | [`ff_batch11_print_wifi.cpp:1678`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L1678) |
| 19 | any state | tap-info |  | same state | The second page with temperatures, speed and fans opens. | `refusal = 0` |  | [`ff_batch11_print_wifi.cpp:1680`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L1680) |
| 20 | Pre-heating | cancelled |  | Cancelled | The job stops and the cancel dialog opens. |  | `homePrintCancel` | [`ff_batch11_print_wifi.cpp:1824`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L1824) |
| 21 | Printing | cancelled |  | Cancelled | The job stops and the cancel dialog opens. |  | `homePrintCancel` | [`ff_batch11_print_wifi.cpp:1824`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L1824) |
| 22 | Paused | cancelled |  | Cancelled | The job stops and the cancel dialog opens. |  | `homePrintCancel` | [`ff_batch11_print_wifi.cpp:1824`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L1824) |
| 23 | Printing | completed |  | Finished | The file is done and the completion dialog opens. |  | `homePrintCompleted` | [`ff_batch11_print_wifi.cpp:1825`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L1825) |
| 24 | any state | job-error |  | Page closed | The page tells the cloud services, clears the error flag and closes. |  | `resetIsError`<br>`close` | [`print_methods_w4.cpp:580`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L580) |
| 25 | Cancelled | close |  | Page closed | The cancel dialog is gone and the page closes with it. |  |  | [`print_ui.cpp:1025`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp#L1025) |
| 26 | Finished | close |  | Page closed | The power timer stops, extracted models are deleted and the page closes. |  |  | [`print_methods_w4.cpp:420`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L420) |
| 27 | Finished | next |  | Preparing | The same file starts again without a new page. |  | `continuePrint` | [`print_ui.cpp:1237`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp#L1237) |
| 28 | Finished | power-timer |  | Finished | The command SET_PIN PIN=power_off VALUE=0 switches the printer off. | `powerCut = 1` | `sendGcodeCmd` | [`print_methods_w4.cpp:517`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L517) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `prepared` | Preparation done | The preparation thread has finished and pre-heating begins. |
| `gcode-starts` | First G-code sent | The print job starts to send the file. |
| `pause-accepted` | Pause begins | The print job reports that it is pausing. |
| `pause-finished` | Pause complete | The print job reports that the head is parked. |
| `filament-out` | Filament missing | The serial object reports a missing filament. |
| `tap-resume` | Resume | The Resume button. |
| `resume-finished` | Resume complete | The print job reports that it prints again. |
| `speed-up` | Speed plus | Raises the speed by 10 percent. |
| `speed-down` | Speed minus | Lowers the speed by 10 percent. |
| `tap-info` | Details | Opens the second page with settings. |
| `cancelled` | Cancelled | The print job reports a cancel, or the user cancels during preparation. |
| `completed` | Completed | The print job reports the end of the file. |
| `job-error` | Job error | The print job reports a failure. |
| `close` | Close | The close button of the result dialog. |
| `next` | Print again | The other button of the completion dialog. |
| `power-timer` | Power timer | The delay before the automatic power-off runs out. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `filament` | input | bool | 1 |  | The runout sensor sees filament. |
| `pausedWhileHeating` | internal | bool | 0 |  | The pause came before the first line of G-code was sent. |
| `speed` | internal | int | 100 | 50 to 150 | Print speed in percent. |
| `powerCut` | output | bool | 0 |  | The command for the power-off pin was sent. |
| `refusal` | output | int | 0 | 0 = none, 1 = still preparing, 2 = no filament | Why the last tap did nothing. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `Print::preHeatingPrintDo` | `0x142144` | code | [`print_w7.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w7.cpp) |
| `Print::homePrintStartSendGcode` | `0x130a68` | code | [`print_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp) |
| `Print::homePrintPause` | `0x1384cc` | code | [`print_w25.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w25.cpp) |
| `Print::homePrintPauseFinish` | `0x138804` | code | [`print_w10.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w10.cpp) |
| `Print::doNoFilament` | `0x13995c` | code | [`print_w12.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w12.cpp) |
| `Print::on_resume_clicked` | `0x139b24` | code | [`print_w22.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w22.cpp) |
| `Print::homePrintResumeFinish` | `0x138ca0` | code | [`print_w15.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w15.cpp) |
| `Print::on_dataCancel_clicked` | `0x142388` | code | [`print_methods_w5.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w5.cpp) |
| `Print::on_info_clicked` | `0x131468` | code | [`ff_batch11_print_wifi.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp) |
| `Print::on_extruderL_clicked` | `0x130fb0` | code | [`print_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp) |
| `Print::resetSpeed` | `0x130ca4` | code | [`print_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp) |
| `Print::on_speedInc_clicked` | `0x130fa0` | code | [`print_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp) |
| `Print::on_speedDec_clicked` | `0x130f90` | code | [`print_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp) |
| `Print::homePrintHappendError` | `0x14182c` | code | [`print_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp) |
| `Print::completeDialogClose` | `0x130b5c` | code | [`print_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp) |
| `Print::completeDialogNext` | `0x1479d8` | code | [`print_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp) |
| `Print::printCompletedPowerOff` | `0x138fb0` | code | [`print_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp) |
| `Print::cancelDialogClose` | `0x130b58` | code | [`print_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp) |
| `Print::qt_static_metacall` | `0x26ba1c` | code | [`ff_batch11_print_wifi.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp) |
| `Print::showPrintState` | `0x139204` | code | [`print_w20.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w20.cpp) |

## Open questions and notes

- on_pause_clicked, on_stop_clicked, homePrintCancel, homePrintCompleted and continuePrint are not matched. The model uses their reported effects only.
- The speed buttons are offered in every state here. When the page shows them was not traced.
- Whether the power timer runs depends on settings that were not traced.
- What follows a resume that only heats again is not covered.
