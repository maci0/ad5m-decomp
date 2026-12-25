# Touchscreen application

Generated from [`data/ui/ui-overview.json`](../../data/ui/ui-overview.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Touchscreen](README.md) / [Adventurer 5M firmware](../root/ad5m.md)

The Qt application behind the touchscreen, from its start-up dialog to the power-off question. A row of buttons switches between pages. Dialogs, errors and the idle picture appear on top of them.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 1 (overview) | 13 | 29 |  |

![State diagram: Touchscreen application](../../svg/ui/ui-overview.svg)

```mermaid
stateDiagram-v2
    state "Starting" as s0
    state "Setup guide" as s1
    state "Home page" as s2
    state "File list" as s3
    state "Settings" as s4
    state "Machine information" as s5
    state "Print page" as s6
    state "Temperature dialog" as s7
    state "Keyboard" as s8
    state "Idle picture" as s9
    state "Error dialog" as s10
    state "Turn off?" as s11
    state "Power cut requested" as s12
    [*] --> s0
    s0 --> s1: started [guideFlag]
    s0 --> s2: started
    s1 --> s2: guide-done
    s2 --> s3: tap-files
    s2 --> s4: tap-settings
    s2 --> s5: tap-info
    s3 --> s6: tap-home [printOpen]
    s4 --> s6: tap-home [printOpen]
    s5 --> s6: tap-home [printOpen]
    s3 --> s2: tap-home
    s4 --> s2: tap-home
    s5 --> s2: tap-home
    s3 --> s6: start-print [!printOpen]
    s6 --> s3: tap-files
    s6 --> s4: tap-settings
    s6 --> s5: tap-info
    s6 --> s2: print-closed
    s2 --> s7: tap-temperature
    s7 --> s2: dialog-done
    s5 --> s8: tap-name
    s8 --> s5: dialog-done
    s2 --> s9: minutes-pass [protectOn]
    s9 --> s2: tap-screen
    s2 --> s10: error-report
    s6 --> s10: error-report
    s10 --> s2: dialog-done
    s2 --> s11: power-button
    s11 --> s12: tap-yes
    s11 --> s2: tap-no
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Starting |  | initial | Services start one after the other behind the "Initialization..." dialog. | [Application start](ui-startup.md) |
| Setup guide |  | normal | Language, Wi-Fi, self-test and filament on a new printer. | [First-run setup guide](ui-setup-guide.md) |
| Home page |  | normal | The page shows temperatures, the light and shortcuts. | [Main pages and navigation buttons](ui-page-switch.md) |
| File list |  | normal | The list shows files in printer storage and on a USB stick. | [File list and file preview](ui-file-list.md) |
| Settings |  | normal | The page has six tabs, from manual moves to the air filter. | [Settings page](ui-settings.md) |
| Machine information |  | normal | The page shows the version, name and usage data of the printer. | [Information page and engineering console](ui-info-page.md) |
| Print page |  | normal | The page shows the progress of the running job, with pause, cancel and speed. | [Print page buttons](ui-print-buttons.md) |
| Temperature dialog |  | normal | The dialog has number keys for a heater target. | [Temperature entry dialog](ui-set-temp.md) |
| Keyboard |  | normal | The on-screen keyboard takes text. | [On-screen keyboard](ui-keyboard.md) |
| Idle picture |  | normal | A full-screen picture protects the display. | [Idle screen protection](ui-idle-screen.md) |
| Error dialog |  | normal | The dialog shows the message of Klipper with an Ok button. | [Printer error dialog and its flag](ui-serial-error.md) |
| Turn off? |  | normal | A question with Yes and No. The caller waits for the answer. | [Dialogs and notices](ui-dialogs.md) |
| Power cut requested |  | normal | Klipper was told to switch the power pin. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Starting | started | `guideFlag` | Setup guide | The guide flag is still set, so the guide opens. |  | `showGuiderWidget` | [`main_window_methods_w4.cpp:1167`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1167) |
| 1 | Starting | started |  | Home page | The home page opens. |  | `showMainwindow` | [`main_window_methods_w4.cpp:1169`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1169) |
| 2 | Setup guide | guide-done |  | Home page | The flag is cleared and the home page opens. | `guideFlag = 0` | `setGuideStatus`<br>`showMainwindow` | [`ff_batch11_mainwindow.cpp:1977`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1977) |
| 3 | Home page | tap-files |  | File list | The file list page replaces the home page. |  | `changeMainwindow` | [`main_window_methods_w4.cpp:1064`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1064) |
| 4 | Home page | tap-settings |  | Settings | The settings page replaces the home page. |  | `changeMainwindow` | [`main_window_methods_w4.cpp:1089`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1089) |
| 5 | Home page | tap-info |  | Machine information | The information page replaces the home page. |  | `changeMainwindow` | [`main_window_methods_w4.cpp:1133`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1133) |
| 6 | File list | tap-home | `printOpen` | Print page | A print exists, so its page comes back. |  |  | [`ff_batch10_ui_core.cpp:1921`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L1921) |
| 7 | Settings | tap-home | `printOpen` | Print page | A print exists, so its page comes back. |  |  | [`ff_batch10_ui_core.cpp:1921`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L1921) |
| 8 | Machine information | tap-home | `printOpen` | Print page | A print exists, so its page comes back. |  |  | [`ff_batch10_ui_core.cpp:1921`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L1921) |
| 9 | File list | tap-home |  | Home page | The home page returns. |  |  | [`ff_batch10_ui_core.cpp:1927`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L1927) |
| 10 | Settings | tap-home |  | Home page | The home page returns. |  |  | [`ff_batch10_ui_core.cpp:1927`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L1927) |
| 11 | Machine information | tap-home |  | Home page | The home page returns. |  |  | [`ff_batch10_ui_core.cpp:1927`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L1927) |
| 12 | File list | start-print | `!printOpen` | Print page | The print page opens and the job begins. | `printOpen = 1` | `showPrintWidget` | [`show_file_list_methods_w4.cpp:413`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_file_list_methods_w4.cpp#L413) |
| 13 | Print page | tap-files |  | File list | Pages can be changed during a print once its preparation is over. |  | `changeMainwindow` | [`main_window_methods_w4.cpp:1064`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1064) |
| 14 | Print page | tap-settings |  | Settings | Pages can be changed during a print once its preparation is over. |  | `changeMainwindow` | [`main_window_methods_w4.cpp:1089`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1089) |
| 15 | Print page | tap-info |  | Machine information | Pages can be changed during a print once its preparation is over. |  | `changeMainwindow` | [`main_window_methods_w4.cpp:1133`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1133) |
| 16 | Print page | print-closed |  | Home page | All pages close and the home page is created again. | `printOpen = 0` | `doShowHome` | [`ff_batch11_mainwindow.cpp:2005`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L2005) |
| 17 | Home page | tap-temperature |  | Temperature dialog | The dialog opens with the current nozzle target. |  | `SetTempDialog::SetTempDialog` | [`ff_batch8_settings_ui.cpp:430`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_settings_ui.cpp#L430) |
| 18 | Temperature dialog | dialog-done |  | Home page | The dialog closes. OK has sent the number to the page before that. |  | `close` | [`ff_batch11_kb_temp.cpp:1509`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1509) |
| 19 | Machine information | tap-name |  | Keyboard | The keyboard opens with the present name. |  | `Keyboard::Keyboard` | [`machine_info_w6.cpp:155`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/machine_info_w6.cpp#L155) |
| 20 | Keyboard | dialog-done |  | Machine information | The text goes to the page by signal and the keyboard closes. |  | `sendData`<br>`close` | [`kb_enter_w52.cpp:96`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/kb_enter_w52.cpp#L96) |
| 21 | Home page | minutes-pass | `protectOn` | Idle picture | The idle picture covers the page. |  | `LcdProtect::show` | [`ff_batch11_mainwindow.cpp:1223`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1223) |
| 22 | Idle picture | tap-screen |  | Home page | The picture closes. The page below did not get the tap. |  | `close` | [`ff_batch10_utils.cpp:316`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_utils.cpp#L316) |
| 23 | Home page | error-report |  | Error dialog | The error dialog opens on an idle printer. |  | `ErrorDialog::setVisible` | [`mw_w30.cpp:203`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mw_w30.cpp#L203) |
| 24 | Print page | error-report |  | Error dialog | The error dialog opens and the running print is told to cancel. | `printOpen = 0` | `ErrorDialog::setVisible`<br>`sig_errorCancelPrint` | [`mw_w30.cpp:207`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mw_w30.cpp#L207) |
| 25 | Error dialog | dialog-done |  | Home page | The dialog closes. After a failed print the home page is below it. |  | `close` | [`ff_batch7_ui2.cpp:1019`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui2.cpp#L1019) |
| 26 | Home page | power-button |  | Turn off? | "Do you want to turn off the printer ?" opens. |  | `SelectDialog::exec` | [`main_window_methods_w4.cpp:755`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L755) |
| 27 | Turn off? | tap-yes |  | Power cut requested | The command SET_PIN PIN=power_off VALUE=0 is sent. |  | `sendGcodeCmd` | [`main_window_methods_w4.cpp:758`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L758) |
| 28 | Turn off? | tap-no |  | Home page | The question closes and nothing happens. |  | `close` | [`ff_batch7_ui.cpp:285`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui.cpp#L285) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `started` | Start-up done | The "Initialization..." dialog closes. |
| `guide-done` | Guide finished | The last page of the guide was finished or skipped. |
| `tap-home` | Home button | The home button of the main bar. |
| `tap-files` | File button | The file list button of the main bar. |
| `tap-settings` | Settings button | The gear button of the main bar. |
| `tap-info` | Info button | The machine information button of the main bar. |
| `start-print` | Start a file | A file was chosen and Print was tapped. |
| `print-closed` | Print page closes | The print has ended and its page is gone. |
| `tap-temperature` | Nozzle temperature | The nozzle field of the home page. |
| `tap-name` | Printer name | The name field of the information page. |
| `dialog-done` | Dialog closes | OK, Enter, Back or Cancel in the open dialog. |
| `minutes-pass` | 15 min without touch | The idle timer runs out. |
| `tap-screen` | Touch | A tap anywhere on the idle picture. |
| `error-report` | Printer error | Klipper reports an error. |
| `power-button` | Power button | Klipper reports the power button. |
| `tap-yes` | Yes | The Yes button of the question. |
| `tap-no` | No | The No button of the question. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `guideFlag` | input | bool | 0 |  | The setup guide has not been finished yet. |
| `protectOn` | input | bool | 1 |  | The screen protection setting. |
| `printOpen` | internal | bool | 0 |  | A print page exists. The home button then leads to it. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `MainWindow::checkSendCmd` | `0x59218` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `MainWindow::guiderCompleteGoMain` | `0x591c4` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::on_build_clicked` | `0x58a94` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `MainWindow::on_settings_clicked` | `0x58bcc` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `MainWindow::on_info_clicked` | `0x58f48` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `MainWindow::on_home_clicked` | `0x593a0` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `MainWindow::doShowHome` | `0x597d0` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::showLcdProtect` | `0x49910` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::doPowerOff` | `0x49b14` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `MainWindow::doShowSerialError` | `0x4b484` | code | [`mw_w30.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mw_w30.cpp) |
| `Home::on_extruderL_clicked` | `0x62180` | code | [`ff_batch8_settings_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_settings_ui.cpp) |
| `MachineInfo::on_btnName_clicked` | `0x19d1c0` | code | [`machine_info_w6.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/machine_info_w6.cpp) |
| `LcdProtect::on_btnClose_clicked` | `0x1a9d58` | code | [`ff_batch10_utils.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_utils.cpp) |

## Machines inside this one

- [Application start](ui-startup.md): From the "Initialization..." dialog to the first usable screen. Four fixed waits add up to 17 seconds before the dialog closes, however fast Klipper answers.
- [Dialogs and notices](ui-dialogs.md): Each dialog class keeps one global pointer. A second message replaces the text of the open dialog instead of adding another one. Notices and the calibration question close by themselves.
- [File list and file preview](ui-file-list.md): The page shows printer storage or a USB stick, six files at a time. The user can look at one file and then print, copy or delete it. A file on a stick is always copied to the printer before it prints.
- [First-run setup guide](ui-setup-guide.md): The guide covers language, Wi-Fi, app pairing, self-test, filament and a test print. It opens at every start until something clears the guide flag, and any later step may be skipped.
- [From signal to slot](ui-qt-dispatch.md): How Qt runs a method by its number. Every button tap and signal passes through generated code that subtracts the methods of each class in turn. The main window alone has 149 of them.
- [Idle screen protection](ui-idle-screen.md): After 15 minutes without a touch a full-screen picture covers the interface. Any dialog or a tap removes it. The code that shows it does not change the backlight.
- [Information page and engineering console](ui-info-page.md): Two pages of printer data hide an engineering console. Holding the Back button for ten seconds opens it, and it sends any typed G-code to the printer without a password.
- [Main pages and navigation buttons](ui-page-switch.md): Six numbered pages share one area of the main window. Every button first checks whether a print or a filament operation forbids the change.
- [On-screen keyboard](ui-keyboard.md): One dialog with four key sets serves names and Wi-Fi passwords. Enter checks for empty text and for the length only when the caller asked for it.
- [Print page buttons](ui-print-buttons.md): Most buttons wait until the preparation is over. Pausing and resuming are requests: the page changes state only when the print job answers.
- [Printer error dialog and its flag](ui-serial-error.md): An error from Klipper opens one dialog and sets a flag that blocks every later error. Only the cleanup of a failed print clears the flag, so an error on an idle printer keeps it set.
- [Settings page](ui-settings.md): The settings page has six tabs. The network tab holds one of five panels at a time, and the two filter switches exclude each other. Closing the page switches the heaters off when no print is running.
- [Temperature entry dialog](ui-set-temp.md): The dialog behind the nozzle and bed fields. Its plus and minus buttons respect both limits, the digit keys respect only the upper one, and OK checks nothing.

## Open questions and notes

- The idle picture, errors and the power question can appear on top of every page. This overview shows them on the home page, and errors also on the print page.
- The filament page and the calibration button are shown in ui-page-switch. How a tap reaches its C++ function is shown in ui-qt-dispatch.
