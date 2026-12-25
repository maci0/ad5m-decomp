# Main pages and navigation buttons

Generated from [`data/ui/ui-page-switch.json`](../../data/ui/ui-page-switch.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Touchscreen](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Touchscreen application](ui-overview.md)

Six numbered pages share one area of the main window. Every button first checks whether a print or a filament operation forbids the change.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-page-switch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (feature) | 7 | 29 | `m_mainWidget` |

![State diagram: Main pages and navigation buttons](../../svg/ui/ui-page-switch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Home" as s0
    state "Print" as s1
    state "File list" as s2
    state "Settings" as s3
    state "Filament" as s4
    state "Calibration (empty)" as s5
    state "Machine information" as s6
    state "any state" as any_state
    [*] --> s0
    any_state --> any_state: tap-home [printOpen && !prepared]
    any_state --> any_state: tap-home [filamentBusy]
    s0 --> s0: tap-home
    s1 --> s1: tap-home
    any_state --> s1: tap-home [printOpen]
    any_state --> s0: tap-home
    any_state --> any_state: tap-build [printOpen && !prepared]
    any_state --> any_state: tap-build [filamentBusy]
    s2 --> s2: tap-build
    any_state --> s2: tap-build
    any_state --> any_state: tap-settings [printOpen && !prepared]
    any_state --> any_state: tap-settings [filamentBusy]
    s3 --> s3: tap-settings
    any_state --> s3: tap-settings
    any_state --> any_state: tap-filament [printOpen && !filamentAllowed]
    s4 --> s4: tap-filament
    any_state --> s4: tap-filament
    any_state --> any_state: tap-info [printOpen && !prepared]
    any_state --> any_state: tap-info [filamentBusy]
    s6 --> s6: tap-info
    any_state --> s6: tap-info
    s5 --> s5: tap-calibration
    any_state --> s5: tap-calibration
    s0 --> s1: print-opens
    s2 --> s1: print-opens
    any_state --> any_state: print-prepared [printOpen]
    any_state --> any_state: print-paused [printOpen]
    any_state --> any_state: print-resumed [printOpen]
    any_state --> s0: print-closed [printOpen]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Home | `0` | initial | The page shows temperatures, the light and the status of an idle printer. |  |
| Print | `0` | normal | The page shows the running job. It uses the same page number as the home page. | [Print page buttons](ui-print-buttons.md) |
| File list | `1` | normal | The page lists files in printer storage or on a USB stick. | [File list and file preview](ui-file-list.md) |
| Settings | `2` | normal | The page holds network, cloud, axis move, calibration, camera and filter controls. | [Settings page](ui-settings.md) |
| Filament | `3` | normal | The page can load, unload, change and clean filament. |  |
| Calibration (empty) | `4` | normal | Page 4 is recorded but has no page object. The previous page stays visible. |  |
| Machine information | `5` | normal | The page shows name, version, language, screen protection and the hidden console. | [Information page and engineering console](ui-info-page.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | tap-home | `printOpen && !prepared` | same state | A print is still preparing. The notice "Preparation. operation not allowed." shows for 2 seconds and the page stays. | `refusal = 1` | `AutoCloseDialog::show` | [`main_window_methods_w4.cpp:1179`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1179) |
| 1 | any state | tap-home | `filamentBusy` | same state | Filament is being loaded or changed. The notice "Operation filament.Please wait." shows for 2 seconds and the page stays. | `refusal = 2` | `AutoCloseDialog::show` | [`main_window_methods_w4.cpp:1186`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1186) |
| 2 | Home | tap-home |  | Home | Page 0 is already open, so nothing happens. | `refusal = 0` |  | [`main_window_methods_w4.cpp:1194`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1194) |
| 3 | Print | tap-home |  | Print | The print page is also page 0, so nothing happens. | `refusal = 0` |  | [`main_window_methods_w4.cpp:1194`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1194) |
| 4 | any state | tap-home | `printOpen` | Print | A print object exists, so the home button brings back the print page. | `refusal = 0` | `changeMainwindow` | [`ff_batch10_ui_core.cpp:1921`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L1921) |
| 5 | any state | tap-home |  | Home | The home page is created and shown. | `refusal = 0` | `changeMainwindow` | [`ff_batch10_ui_core.cpp:1927`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L1927) |
| 6 | any state | tap-build | `printOpen && !prepared` | same state | A print is still preparing. The notice "Preparation. operation not allowed." shows for 2 seconds and the page stays. | `refusal = 1` | `AutoCloseDialog::show` | [`main_window_methods_w4.cpp:1050`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1050) |
| 7 | any state | tap-build | `filamentBusy` | same state | Filament is being loaded or changed. The notice "Operation filament.Please wait." shows for 2 seconds and the page stays. | `refusal = 2` | `AutoCloseDialog::show` | [`main_window_methods_w4.cpp:1056`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1056) |
| 8 | File list | tap-build |  | File list | The file list page is already open, so nothing happens. | `refusal = 0` |  | [`main_window_methods_w4.cpp:1062`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1062) |
| 9 | any state | tap-build |  | File list | The current page object is closed and the file list page is created and shown. | `refusal = 0` | `changeMainwindow` | [`main_window_methods_w4.cpp:1064`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1064) |
| 10 | any state | tap-settings | `printOpen && !prepared` | same state | A print is still preparing. The notice "Preparation. operation not allowed." shows for 2 seconds and the page stays. | `refusal = 1` | `AutoCloseDialog::show` | [`main_window_methods_w4.cpp:1075`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1075) |
| 11 | any state | tap-settings | `filamentBusy` | same state | Filament is being loaded or changed. The notice "Operation filament.Please wait." shows for 2 seconds and the page stays. | `refusal = 2` | `AutoCloseDialog::show` | [`main_window_methods_w4.cpp:1081`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1081) |
| 12 | Settings | tap-settings |  | Settings | The settings page is already open, so nothing happens. | `refusal = 0` |  | [`main_window_methods_w4.cpp:1087`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1087) |
| 13 | any state | tap-settings |  | Settings | The current page object is closed and the settings page is created and shown. | `refusal = 0` | `changeMainwindow` | [`main_window_methods_w4.cpp:1089`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1089) |
| 14 | any state | tap-filament | `printOpen && !filamentAllowed` | same state | A print is running. The notice "Please pause the print." shows for 2 seconds and the page stays. | `refusal = 3` | `AutoCloseDialog::show` | [`main_window_methods_w4.cpp:1100`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1100) |
| 15 | Filament | tap-filament |  | Filament | The filament page is already open, so nothing happens. | `refusal = 0` |  | [`main_window_methods_w4.cpp:1106`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1106) |
| 16 | any state | tap-filament |  | Filament | The filament page is created and shown. | `refusal = 0` | `changeMainwindow` | [`main_window_methods_w4.cpp:1108`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1108) |
| 17 | any state | tap-info | `printOpen && !prepared` | same state | A print is still preparing. The notice "Preparation. operation not allowed." shows for 2 seconds and the page stays. | `refusal = 1` | `AutoCloseDialog::show` | [`main_window_methods_w4.cpp:1119`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1119) |
| 18 | any state | tap-info | `filamentBusy` | same state | Filament is being loaded or changed. The notice "Operation filament.Please wait." shows for 2 seconds and the page stays. | `refusal = 2` | `AutoCloseDialog::show` | [`main_window_methods_w4.cpp:1125`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1125) |
| 19 | Machine information | tap-info |  | Machine information | The machine information page is already open, so nothing happens. | `refusal = 0` |  | [`main_window_methods_w4.cpp:1131`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1131) |
| 20 | any state | tap-info |  | Machine information | The current page object is closed and the machine information page is created and shown. | `refusal = 0` | `changeMainwindow` | [`main_window_methods_w4.cpp:1133`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1133) |
| 21 | Calibration (empty) | tap-calibration |  | Calibration (empty) | Page 4 is already recorded as open, so nothing happens. | `refusal = 0` |  | [`main_window.cpp:1265`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window.cpp#L1265) |
| 22 | any state | tap-calibration |  | Calibration (empty) | Page number 4 is stored and only its icon changes. The case for page 4 is empty, so the old page stays on the screen. | `refusal = 0` | `changeMainwindow` | [`ff_batch10_ui_core.cpp:1974`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L1974) |
| 23 | Home | print-opens |  | Print | The file list starts a print and its page replaces the current one. | `printOpen = 1`<br>`prepared = 0`<br>`filamentAllowed = 0` | `showPrintWidget` | [`show_file_list_methods_w4.cpp:413`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_file_list_methods_w4.cpp#L413) |
| 24 | File list | print-opens |  | Print | The file list starts a print and its page replaces the current one. | `printOpen = 1`<br>`prepared = 0`<br>`filamentAllowed = 0` | `showPrintWidget` | [`show_file_list_methods_w4.cpp:413`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_file_list_methods_w4.cpp#L413) |
| 25 | any state | print-prepared | `printOpen` | same state | The preparation steps are done and pre-heating has begun. The preparation lock on the buttons ends. | `prepared = 1` |  | [`print_w7.cpp:149`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w7.cpp#L149) |
| 26 | any state | print-paused | `printOpen` | same state | The print has paused, so the filament page may be opened. | `filamentAllowed = 1` |  | [`ff_batch11_mainwindow.cpp:2024`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L2024) |
| 27 | any state | print-resumed | `printOpen` | same state | The print runs again, so the filament page is locked again. | `filamentAllowed = 0` |  | [`ff_batch11_mainwindow.cpp:2015`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L2015) |
| 28 | any state | print-closed | `printOpen` | Home | The print page is gone. All other pages are closed and the home page is shown. | `printOpen = 0`<br>`prepared = 0`<br>`refusal = 0` | `doShowHome` | [`ff_batch11_mainwindow.cpp:2005`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L2005) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `tap-home` | Home button | The first button of the navigation bar. |
| `tap-build` | Build button | Opens the file list. |
| `tap-settings` | Settings button | Opens the settings page. |
| `tap-filament` | Filament button | Opens the filament page. |
| `tap-calibration` | Calibration button | A button that the main window hides at start. |
| `tap-info` | Info button | Opens the machine information page. |
| `print-opens` | Print starts | A file was chosen and confirmed. |
| `print-prepared` | Preparation done | The print page has run its preparation steps and starts pre-heating. |
| `print-paused` | Print paused | The print page reports a pause. |
| `print-resumed` | Print runs | The print page reports that the build goes on. |
| `print-closed` | Print ends | The print page closes and hands the screen back. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `printOpen` | internal | bool | 0 |  | A print page object exists. It takes the place of the home page. |
| `prepared` | internal | bool | 0 |  | The current print has finished its preparation steps. |
| `filamentAllowed` | internal | bool | 1 |  | Set at start-up and on pause, cleared while a print runs. The reconstruction calls this field m_fanRunInit, but nothing here uses it for fans. |
| `filamentBusy` | input | bool | 0 |  | The load or change filament dialog is working. It sets this when Start is tapped. |
| `refusal` | output | int | 0 | 0 = none, 1 = print is preparing, 2 = filament operation, 3 = pause the print first | Which notice the last button tap produced. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `MainWindow::changeMainwindow` | `0x58778` | code | [`ff_batch10_ui_core.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp) |
| `MainWindow::showMainIcon` | `0x57ce8` | code | [`ff_batch10_ui_core.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp) |
| `MainWindow::on_home_clicked` | `0x593a0` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `MainWindow::on_build_clicked` | `0x58a94` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `MainWindow::on_settings_clicked` | `0x58bcc` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `MainWindow::on_filament_clicked` | `0x58e4c` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `MainWindow::on_calibration_clicked` | `0x58f14` | code | [`main_window.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window.cpp) |
| `MainWindow::on_info_clicked` | `0x58f48` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `MainWindow::doShowHome` | `0x597d0` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::doPrintPauseToMain` | `0x59a0c` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::doPintBuildToMain` | `0x5993c` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `Print::preHeatingPrintDo` | `0x142144` | code | [`print_w7.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w7.cpp) |
| `ShowFileList::preBuildPrint` | `0x6a374` | code | [`show_file_list_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_file_list_methods_w4.cpp) |

## Open questions and notes

- showMainwindow hides the calibration button (ff_batch11_mainwindow.cpp:1965), and doShowHome disables it (line 1989), so page 4 should not be reachable by touch.
- The filament button does not check for a running filament operation. The four other visible buttons do.
- The print page constructor is not matched. That it locks the filament page when a print opens was read from the call list of the stock binary, not from a source file here.
