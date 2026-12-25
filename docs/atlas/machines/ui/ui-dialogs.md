# Dialogs and notices

Generated from [`data/ui/ui-dialogs.json`](../../data/ui/ui-dialogs.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Touchscreen](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Touchscreen application](ui-overview.md)

Each dialog class keeps one global pointer. A second message replaces the text of the open dialog instead of adding another one. Notices and the calibration question close by themselves.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-dialogs)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (feature) | 5 | 14 |  |

![State diagram: Dialogs and notices](../../svg/ui/ui-dialogs.svg)

```mermaid
stateDiagram-v2
    state "No dialog" as s0
    state "Message with OK" as s1
    state "Yes or No question" as s2
    state "Notice without buttons" as s3
    state "Continue (n)" as s4
    [*] --> s0
    s0 --> s1: message
    s1 --> s1: message
    s1 --> s0: tap-yes
    s0 --> s2: power-question
    s2 --> s0: tap-yes
    s2 --> s0: tap-no
    s0 --> s3: notice
    s3 --> s3: second [secondsLeft ＞ 1]
    s3 --> s0: second
    s0 --> s4: calibration-question
    s4 --> s4: second [secondsLeft ＞ 1]
    s4 --> s0: second
    s4 --> s0: tap-yes
    s4 --> s0: tap-no
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| No dialog |  | initial | All dialog pointers are empty. |  |
| Message with OK |  | normal | The dialog has one line of text, an icon and one button. On entry: `answer = 0`. |  |
| Yes or No question |  | normal | The question blocks: the function that opened it waits for the answer. On entry: `answer = 0`. |  |
| Notice without buttons |  | normal | The notice is a text that goes away by itself. |  |
| Continue (n) |  | normal | The confirm button counts down. At zero the dialog confirms by itself. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No dialog | message |  | Message with OK | A new dialog is created and shown. |  | `ConfirmDialog::ConfirmDialog` | [`main_window_dbg_w11.cpp:120`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w11.cpp#L120) |
| 1 | Message with OK | message |  | Message with OK | The dialog is open already. Its icon and text are replaced, and the first message is lost. |  | `ConfirmDialog::setLabelText` | [`main_window_dbg_w11.cpp:118`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w11.cpp#L118) |
| 2 | Message with OK | tap-yes |  | No dialog | The dialog reports its closing by signal and deletes itself. | `answer = 1` | `sigClose` | [`ff_batch7_ui2.cpp:848`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui2.cpp#L848) |
| 3 | No dialog | power-question |  | Yes or No question | "Do you want to turn off the printer ?" opens and blocks the caller. |  | `SelectDialog::exec` | [`main_window_methods_w4.cpp:755`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L755) |
| 4 | Yes or No question | tap-yes |  | No dialog | Yes was tapped. The command SET_PIN PIN=power_off VALUE=0 goes to Klipper. | `answer = 1`<br>`powerCut = 1` | `SerialObject::sendGcodeCmd` | [`main_window_methods_w4.cpp:758`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L758) |
| 5 | Yes or No question | tap-no |  | No dialog | No was tapped. The dialog closes and the caller does nothing. | `answer = 2` |  | [`ff_batch7_ui.cpp:285`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui.cpp#L285) |
| 6 | No dialog | notice |  | Notice without buttons | A two second notice opens. | `secondsLeft = 2` | `AutoCloseDialog::AutoCloseDialog` | [`main_window_methods_w4.cpp:1057`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1057) |
| 7 | Notice without buttons | second | `secondsLeft > 1` | Notice without buttons | The single timer of the notice is still running. | `secondsLeft -= 1` |  | [`auto_close_dialog.cpp:98`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/auto_close_dialog.cpp#L98) |
| 8 | Notice without buttons | second |  | No dialog | The timer ends and the notice closes. | `secondsLeft = 0` |  | [`ff_batch7_ui.cpp:584`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui.cpp#L584) |
| 9 | No dialog | calibration-question |  | Continue (n) | The question opens with 5 on its counter and a one-second timer. | `answer = 0`<br>`secondsLeft = 5` |  | [`dialog_ctors_b_w13.cpp:153`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/dialog_ctors_b_w13.cpp#L153) |
| 10 | Continue (n) | second | `secondsLeft > 1` | Continue (n) | The button text becomes "Continue (n)" and the timer is set again. | `secondsLeft -= 1` |  | [`delaydlg_slot_w62.cpp:35`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/delaydlg_slot_w62.cpp#L35) |
| 11 | Continue (n) | second |  | No dialog | The counter reaches zero. The dialog calls its own confirm function. | `secondsLeft = 0`<br>`answer = 1` | `on_confirm_clicked` | [`delaydlg_slot_w62.cpp:31`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/delaydlg_slot_w62.cpp#L31) |
| 12 | Continue (n) | tap-yes |  | No dialog | Continue was tapped before the counter ended. | `answer = 1` |  | [`ff_batch7_ui2.cpp:923`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui2.cpp#L923) |
| 13 | Continue (n) | tap-no |  | No dialog | The question closes without an answer. Its timer goes with it. | `answer = 2` |  | [`ff_batch7_ui.cpp:530`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui.cpp#L530) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `message` | One-button message | Some part of the application reports a result. |
| `power-question` | Power-off request | The serial object reports a press of the power button. |
| `notice` | Short notice | A button was refused, for example the Build button while filament is loading. |
| `calibration-question` | Calibration question | The dialog "Calibration before print" is created. |
| `tap-yes` | OK, Yes or Continue | The confirming button of the open dialog. |
| `tap-no` | No or Close | The other button of the open dialog. |
| `second` | 1 s passes | One second on the clock. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `secondsLeft` | internal | int | 0 | 0 to 5 | Time left on a dialog that closes by itself. |
| `answer` | output | int | 0 | 0 = none, 1 = accepted, 2 = closed without accepting | Result of the last dialog. |
| `powerCut` | output | bool | 0 |  | The command for the power-off pin was sent. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `MainWindow::dialogOneButtonShow` | `0x53dd4` | code | [`main_window_dbg_w11.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w11.cpp) |
| `ConfirmDialog::setLabelText` | `0xd0294` | code | [`dialog_labels_w13.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/dialog_labels_w13.cpp) |
| `ConfirmDialog::on_close_clicked` | `0xd04cc` | code | [`ff_batch7_ui2.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui2.cpp) |
| `MainWindow::doPowerOff` | `0x49b14` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `SelectDialog::on_confirm_clicked` | `0xcf16c` | code | [`ff_batch7_ui2.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui2.cpp) |
| `SelectDialog::on_close_clicked` | `0xcf184` | code | [`ff_batch7_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui.cpp) |
| `AutoCloseDialog::AutoCloseDialog` | `0x198c54` | code | [`auto_close_dialog.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/auto_close_dialog.cpp) |
| `AutoCloseDialog::autoClose` | `0x198a6c` | code | [`ff_batch7_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui.cpp) |
| `MainWindow::on_build_clicked` | `0x58a94` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `DelayDialog::DelayDialog` | `0x18bce0` | code | [`dialog_ctors_b_w13.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/dialog_ctors_b_w13.cpp) |
| `DelayDialog::slot_delay` | `0x18b8d0` | code | [`delaydlg_slot_w62.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/delaydlg_slot_w62.cpp) |
| `DelayDialog::on_confirm_clicked` | `0x18b8b8` | code | [`ff_batch7_ui2.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui2.cpp) |
| `DelayDialog::on_close_clicked` | `0x18bb18` | code | [`ff_batch7_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui.cpp) |

## Open questions and notes

- The power question stands for every SelectDialog. Other callers send other commands after Yes.
- No creator of DelayDialog was found, neither in the reconstructed files nor in the call list of the stock binary. The same holds for PrintCompleteDialog, whose place CompletePrintDialog takes.
- ErrorDialog, ResumeDialog, CancelDialog, CompletePrintDialog and WaitMovieDialog follow the same single-pointer pattern. WaitMovieDialog has no button: only the code that opened it can close it.
