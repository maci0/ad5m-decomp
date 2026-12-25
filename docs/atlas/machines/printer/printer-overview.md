# Printer control

Generated from [`data/printer/printer-overview.json`](../../data/printer/printer-overview.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Printing and motion control](README.md) / [Adventurer 5M firmware](../root/ad5m.md)

How the touchscreen application takes the printer from power on to a finished job. It talks to Klipper, the program that moves the motors, and hands each activity to one of the machines below.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/printer-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 1 (overview) | 10 | 19 |  |

![State diagram: Printer control](../../svg/printer/printer-overview.svg)

```mermaid
stateDiagram-v2
    state "Waiting for Klipper" as s0
    state "Connecting" as s1
    state "First page" as s2
    state "Setup guide" as s3
    state "Home button" as s4
    state "Idle" as s5
    state "File preview" as s6
    state "Print job" as s7
    state "Filament page" as s8
    state "Calibration" as s9
    [*] --> s0
    s0 --> s1: wait-over
    s1 --> s2: klipper-ready
    s2 --> s3: [guide_pending]
    s2 --> s5
    s3 --> s5: guide-done
    s5 --> s6: choose-file
    s6 --> s7: confirm-print
    s6 --> s5: leave-file
    s7 --> s5: job-closed
    s5 --> s8: open-filament
    s7 --> s8: open-filament
    s8 --> s8: filament-start
    s8 --> s8: filament-end
    s8 --> s8: home [filament_busy]
    s8 --> s4: home
    s4 --> s7: [print_open]
    s4 --> s5
    s5 --> s9: start-calibration
    s9 --> s5: calibration-saved
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Waiting for Klipper |  | initial | A thread sleeps ten seconds before the application tries to connect. The screen shows "Initialization...". |  |
| Connecting |  | normal | The application opens the Klipper socket and repeats once a second until that works. | [Connection to Klipper](printer-connection.md) |
| First page |  | choice | The heaters report, the cloud services and timers are started, and the first page is chosen. |  |
| Setup guide |  | normal | The setup guide levels the printer and loads filament. |  |
| Home button |  | choice | The home button returns to the print page while a job exists, otherwise to the idle page. |  |
| Idle |  | normal | No job exists. The home page shows temperatures and waits for the user. |  |
| File preview |  | normal | The chosen file is unpacked and checked before printing. | [File preview before a print](printer-precheck.md) |
| Print job |  | normal | One print job owns the printer. | [Print job](printer-print-job.md) |
| Filament page |  | normal | The user loads or changes filament. A paused print can stay open behind this page. | [Loading and changing filament](printer-filament-load.md) |
| Calibration |  | normal | The printer measures its bed or its vibration, or tunes a heater. | [Probe height and bed mesh](printer-leveling.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for Klipper | wait-over |  | Connecting | The thread reports Klipper as ready after a fixed ten second sleep. It does not ask Klipper. |  | `MainWindow::readyKlipper` | [`ff_batch7_controllers.cpp:393`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_controllers.cpp#L393) |
| 1 | Connecting | klipper-ready |  | First page | The connection object exists. One second later the application sends its first commands. |  | `MainWindow::checkSendCmd` | [`ff_batch11_mainwindow.cpp:1202`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1202) |
| 2 | First page | automatic | `guide_pending` | Setup guide | A printer that has not finished its guide opens the guide first. |  |  | [`main_window_methods_w4.cpp:1167`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1167) |
| 3 | First page | automatic |  | Idle | The home page opens. One second later the application looks for a print that lost power. |  | `MainWindow::checkRocoveryPrint` | [`main_window_methods_w4.cpp:1169`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1169) |
| 4 | Setup guide | guide-done |  | Idle | The guide is marked as done in the settings file and the home page opens. | `guide_pending = 0` |  | [`ff_batch11_mainwindow.cpp:1976`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1976) |
| 5 | Idle | choose-file |  | File preview | The file list page opens and the user picks a file. |  |  | [`ff_batch10_ui_core.cpp:1940`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L1940) |
| 6 | File preview | confirm-print |  | Print job | The file preview sends the path, the leveling choice and the plate number to the file list, which starts the job. | `print_open = 1` |  | [`pre_build.cpp:198`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build.cpp#L198) |
| 7 | File preview | leave-file |  | Idle | The page closes and nothing is printed. |  |  | [`flashforge_app_extra.cpp:652`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_app_extra.cpp#L652) |
| 8 | Print job | job-closed |  | Idle | The unpacked model folder is deleted, and the print page closes. | `print_open = 0` |  | [`print_methods_w4.cpp:420`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L420) |
| 9 | Idle | open-filament |  | Filament page | The filament page replaces the home page. |  |  | [`ff_batch10_ui_core.cpp:1968`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L1968) |
| 10 | Print job | open-filament |  | Filament page | The print page is hidden, not closed, and the filament page opens in front of it. |  |  | [`ff_batch10_ui_core.cpp:1961`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L1961) |
| 11 | Filament page | filament-start |  | Filament page | The main window remembers that a filament run is active. | `filament_busy = 1` |  | [`main_window.cpp:1124`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window.cpp#L1124) |
| 12 | Filament page | filament-end |  | Filament page | The main window clears the mark. | `filament_busy = 0` |  | [`main_window.cpp:1124`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window.cpp#L1124) |
| 13 | Filament page | home | `filament_busy` | Filament page | A short notice says "Operation filament.Please wait." and the page stays. |  |  | [`main_window_methods_w4.cpp:1190`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1190) |
| 14 | Filament page | home |  | Home button | The home page is requested. |  |  | [`main_window_methods_w4.cpp:1196`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1196) |
| 15 | Home button | automatic | `print_open` | Print job | A job exists, so the print page is shown again. |  |  | [`ff_batch10_ui_core.cpp:1921`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L1921) |
| 16 | Home button | automatic |  | Idle | No job exists, so the idle home page is shown. |  |  | [`ff_batch10_ui_core.cpp:1927`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L1927) |
| 17 | Idle | start-calibration |  | Calibration | The old bed mesh is cleared and the axes are homed. |  |  | [`settings_methods_w4.cpp:428`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp#L428) |
| 18 | Calibration | calibration-saved |  | Idle | The page unlocks after the results are stored. |  |  | [`settings_methods_w4.cpp:368`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp#L368) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `wait-over` | 10 s pass | The start thread finishes its fixed sleep. |
| `klipper-ready` | Socket connected | The connection to Klipper is open and one more second has passed. |
| `guide-done` | Guide finished | The user completes or drops the setup guide. |
| `choose-file` | Pick a file | The user opens a print file from the file list. |
| `confirm-print` | Tap Print | The user confirms the job on the file preview. |
| `leave-file` | Close the preview | The user closes the file preview without printing. |
| `job-closed` | Print page closed | The user closes the page of a finished job. |
| `open-filament` | Open Filament | The user opens the filament page. |
| `filament-start` | Filament run starts | The user taps Start on the load or change panel. |
| `filament-end` | Filament run ends | The run finishes or is cancelled. |
| `home` | Tap Home | The user taps the home button. |
| `start-calibration` | Start calibration | The user starts leveling, the vibration test or PID tuning. |
| `calibration-saved` | Calibration saved | The results are stored and Klipper is connected again. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `guide_pending` | input | bool | 0 |  | The setup guide has not been completed yet (guideStatus in the settings file). |
| `print_open` | internal | bool | 0 |  | A print page exists. The main window keeps it until the job is closed. |
| `filament_busy` | internal | bool | 0 |  | A filament load or change is running, so the home button is refused. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `pthreadCheckKlipperStart` | `0x49744` | code | [`ff_batch7_controllers.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_controllers.cpp) |
| `MainWindow::doReadyKlipper` | `0x49764` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::checkSendCmd` | `0x59218` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `MainWindow::guiderCompleteGoMain` | `0x591c4` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::changeMainwindow` | `0x58778` | code | [`ff_batch10_ui_core.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp) |
| `MainWindow::on_home_clicked` | `0x593a0` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `MainWindow::setOperationFilament` | `0x465a8` | code | [`main_window.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window.cpp) |
| `PreBuild::on_print_clicked` | `0x99ad8` | code | [`pre_build.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build.cpp) |
| `Print::completeDialogClose` | `0x130b5c` | code | [`print_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp) |
| `Settings::homeFirst` | `0x7d44c` | code | [`settings_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp) |
| `Settings::doSaveCfg` | `0x7add0` | code | [`settings_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp) |

## Machines inside this one

- [Buzzer](printer-buzzer.md): One object plays tunes on the buzzer. Its thread takes tune numbers from a queue. A failed print starts the thread and queues the first tune.
- [Connection to Klipper](printer-connection.md): One object owns the socket to Klipper, /tmp/uds. It is created at the first use and retries once a second without a limit. Once connected, it asks for the temperatures every second.
- [File preview before a print](printer-precheck.md): The page between choosing a file and starting it. It unpacks 3mf files, offers leveling, and refuses to start with a broken temperature sensor or while another job exists.
- [Heater and air fan commands](printer-heat-fans.md): Requests from the touchscreen and the phone app become G-code. A heater whose sensor reads below -10 degrees is switched off instead of heated. Three commands switch the air filter fans.
- [Loading and changing filament](printer-filament-load.md): The Load and Change panels heat the nozzle to 220 degrees, push 200 or 300 mm of filament and count down. Their state number advances once a second. Overheating and a limit of ten minutes stop the run.
- [Print after a power cut](printer-power-loss.md): A text file, /opt/config/PowerOff, holds what is needed to continue a print: file position, temperatures, speed, Z offset and skipped objects. The file is rewritten during the print and reset for a new job.
- [Print job](printer-print-job.md): The life of one job on the print page. The page keeps one state number and changes it when Klipper reports the start, the pause, the end or the cancel.
- [Probe height and bed mesh](printer-leveling.md): The full leveling run of the setup guide and the calibration page. With the bed and nozzle hot, Klipper finds the height of the bed. The nozzle then makes short wiping moves and cools down before 25 points are measured.
- [Settings file](printer-config-file.md): All settings live in one JSON file, /opt/config/Adventurer5M.json. Reading a missing setting stores its default. Every change writes the whole file again, directly over the old one.

## Findings

- The thread is named pthreadCheckKlipperStart, but it checks nothing: it sleeps ten seconds and reports success.

## Open questions and notes

- Matched functions are cited with RELOC or EXACT status. RELOC compares the bytes after masking addresses, so control flow, numbers and field positions are checked against the stock binary, but the text of a command and the name of a called function come from the reconstruction.
- The screen cover and the error dialog belong to the interface machines.
- checkRocoveryPrint, which offers to continue a print after a power cut, is not matched.
