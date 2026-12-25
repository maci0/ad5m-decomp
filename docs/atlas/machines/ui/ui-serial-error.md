# Printer error dialog and its latch

Generated from [`data/ui/ui-serial-error.json`](../../data/ui/ui-serial-error.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Touchscreen](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Touchscreen application](ui-overview.md)

Errors from the motion software open one dialog and set a flag that blocks every later error. Only the cleanup of a failed print clears the flag, so an error on an idle printer keeps it set.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-serial-error)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 3 | 8 | `m_isError` |

![State diagram: Printer error dialog and its latch](../../svg/ui/ui-serial-error.svg)

```mermaid
stateDiagram-v2
    state "Application starting" as s0
    state "Armed" as s1
    state "Latched" as s2
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: serial-init
    s2 --> s2: error-report
    s1 --> s1: error-report [codeE0011 && !force && count ＜ 4]
    s1 --> s2: error-report [printing]
    s1 --> s2: error-report
    any_state --> any_state: tap-ok [dialogOpen]
    any_state --> any_state: print-opens [!printing]
    s2 --> s1: print-failed [printing]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Application starting |  | initial | The serial object is not connected to the main window yet. |  |
| Armed | `false` | normal | The next error opens the dialog. |  |
| Latched | `true` | normal | One error was shown. Every further report returns at the first check. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Application starting | serial-init |  | Armed | The flag and the stored error code are cleared and the error signal is connected. |  | `connect showSerialError` | [`main_window_methods_w4.cpp:789`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L789) |
| 1 | Latched | error-report |  | Latched | An earlier error still holds the flag, so this report shows nothing and cancels nothing. | `ignored += 1` |  | [`mw_w30.cpp:186`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mw_w30.cpp#L186) |
| 2 | Armed | error-report | `codeE0011 && !force && count < 4` | Armed | The first four E0011 reports are counted and dropped. | `count += 1` |  | [`mw_w30.cpp:191`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mw_w30.cpp#L191) |
| 3 | Armed | error-report | `printing` | Latched | The dialog opens and the running print is told to cancel. | `count = 0`<br>`dialogOpen = 1` | `setErrorCode`<br>`ErrorDialog::setVisible`<br>`sig_errorCancelPrint` | [`mw_w30.cpp:207`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mw_w30.cpp#L207) |
| 4 | Armed | error-report |  | Latched | The dialog opens. No print is running, so nothing is cancelled. | `count = 0`<br>`dialogOpen = 1` | `setErrorCode`<br>`ErrorDialog::setVisible` | [`mw_w30.cpp:203`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mw_w30.cpp#L203) |
| 5 | any state | tap-ok | `dialogOpen` | same state | The dialog closes. The flag stays as it is. | `dialogOpen = 0` | `ErrorDialog::close` | [`ff_batch7_ui2.cpp:1019`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui2.cpp#L1019) |
| 6 | any state | print-opens | `!printing` | same state | A new print page opens. It does not clear the flag. | `printing = 1` | `showPrintWidget` | [`show_file_list_methods_w4.cpp:413`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_file_list_methods_w4.cpp#L413) |
| 7 | Latched | print-failed | `printing` | Armed | The failed print clears the flag, resets the stored code and closes its page. | `printing = 0` | `FlashClient::doCmdCancel`<br>`resetIsError`<br>`Print::close` | [`print_methods_w4.cpp:575`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L575) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `error-report` | Error report | The serial object sends message, code and force flag. |
| `tap-ok` | OK | The owner closes the error dialog. |
| `print-opens` | Print starts | A print page is created. |
| `print-failed` | Print cleanup | The print job reports its failure and the print page cleans up. |
| `serial-init` | Serial start | The application sets up the serial connection during start-up. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `codeE0011` | input | bool | 0 |  | The report carries error code E0011. Its meaning is not recorded in the sources used here. |
| `force` | input | bool | 0 |  | The sender asks for the dialog at once. |
| `count` | internal | int | 0 | 0 to 5 | E0011 reports seen since the last dialog. Time does not reset it. |
| `printing` | internal | bool | 0 |  | A print page object exists. |
| `dialogOpen` | output | bool | 0 |  | The error dialog is on the screen. |
| `ignored` | output | int | 0 |  | Reports dropped while the flag was set. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `MainWindow::doShowSerialError` | `0x4b484` | code | [`mw_w30.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mw_w30.cpp) |
| `MainWindow::initSerialObject` | `0x4a9b0` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `MainWindow::resetIsError` | `0x44e94` | code | [`main_window.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window.cpp) |
| `ErrorDialog::on_close_clicked` | `0x2366d4` | code | [`ff_batch7_ui2.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui2.cpp) |
| `Print::homePrintHappendError` | `0x14182c` | code | [`print_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp) |
| `ShowFileList::preBuildPrint` | `0x6a374` | code | [`show_file_list_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_file_list_methods_w4.cpp) |

## Open questions and notes

- Three places write the flag: initSerialObject, doShowSerialError and resetIsError. homePrintHappendError is the only caller of resetIsError.
- The path from sig_errorCancelPrint to homePrintHappendError runs through the print job and is not modelled here.
- A normal end of a print also leaves the flag as it is.
