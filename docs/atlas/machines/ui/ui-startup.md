# Application start

Generated from [`data/ui/ui-startup.json`](../../data/ui/ui-startup.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Touchscreen](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Touchscreen application](ui-overview.md)

From the "Initialization..." box to the first usable screen. Four fixed waits add up to 17 seconds before the box closes, however fast the motion software answers.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-startup)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (feature) | 9 | 8 |  |

![State diagram: Application start](../../svg/ui/ui-startup.svg)

```mermaid
stateDiagram-v2
    state "Window created" as s0
    state "Waiting for Klipper" as s1
    state "Wait over" as s2
    state "Serial object open" as s3
    state "Print server starting" as s4
    state "Services running" as s5
    state "Box closed" as s6
    state "First-run guide" as s7
    state "Main window" as s8
    [*] --> s0
    s0 --> s1: show-window
    s1 --> s2: ten-seconds
    s2 --> s3: ready-signal
    s3 --> s4: one-second
    s4 --> s5: three-seconds
    s5 --> s6: three-seconds
    s6 --> s7: [guideFlag]
    s6 --> s8
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Window created |  | initial | The main window object exists but has not started any service. |  |
| Waiting for Klipper |  | normal | A background thread sleeps for 10 seconds to give the motion software time to start. |  |
| Wait over |  | normal | The thread has finished and the ready signal is on its way to the interface thread. |  |
| Serial object open |  | normal | The serial object for /tmp/printer exists. A one-second timer runs before anything is sent. |  |
| Print server starting |  | normal | The local network print server on port 8899 has been started, followed by a blocking sleep. |  |
| Services running |  | normal | Serial receive thread, cloud clients, main page, USB watch, filament sensor, light and timers are set up. A second blocking sleep follows. |  |
| Box closed |  | choice | The wait box is gone and the guide flag decides what comes next. |  |
| First-run guide |  | normal | The language page of the setup guide is on the screen. | [First-run setup guide](ui-setup-guide.md) |
| Main window |  | normal | The home page is on the screen. One second later the application looks for an interrupted print. | [Main pages and navigation buttons](ui-page-switch.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Window created | show-window |  | Waiting for Klipper | The "Initialization..." box appears and a thread starts in the background. | `waitBox = 1` | `WaitMovieDialog::show`<br>`pthread_create` | [`main_window_methods_w4.cpp:730`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L730) |
| 1 | Waiting for Klipper | ten-seconds |  | Wait over | The thread sleeps for a fixed 10 seconds. It does not ask whether the motion software is up. | `fixedWait += 10` | `MainWindow::readyKlipper` | [`ff_batch7_controllers.cpp:392`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_controllers.cpp#L392) |
| 2 | Wait over | ready-signal |  | Serial object open | The interface thread creates the serial object for /tmp/printer. |  | `SerialObject::getInstance` | [`ff_batch11_mainwindow.cpp:1201`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1201) |
| 3 | Serial object open | one-second |  | Print server starting | The long start-up routine begins. The local print server is its first network service. | `fixedWait += 1` | `initClearEthStatus`<br>`FanRunInfo::initFanInfo`<br>`startFlashPrint` | [`main_window_methods_w4.cpp:1147`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1147) |
| 4 | Print server starting | three-seconds |  | Services running | The print server start ends with a 3 second sleep on the interface thread, then the remaining services start one after another. | `fixedWait += 3` | `initSerialObject`<br>`startFlashCloud`<br>`startPrinterOs`<br>`startPolarCloud`<br>`startApp`<br>`initMainWindow`<br>`startHotPlug`<br>`startPthread`<br>`initFilamentDetect`<br>`initLed`<br>`setPrinterName`<br>`initTimer` | [`main_window_dbg_w13.cpp:519`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w13.cpp#L519) |
| 5 | Services running | three-seconds |  | Box closed | A last 3 second sleep ends, the printer status is set to idle and the wait box closes. | `fixedWait += 3`<br>`waitBox = 0` | `setPrinterStatus`<br>`WaitMovieDialog::close` | [`main_window_methods_w4.cpp:1160`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1160) |
| 6 | Box closed | automatic | `guideFlag` | First-run guide | The guide flag is still set, so the printer opens the first-run guide. |  | `showGuiderWidget` | [`main_window_methods_w4.cpp:1167`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1167) |
| 7 | Box closed | automatic |  | Main window | The guide was finished or skipped earlier, so the home page opens. |  | `showMainwindow`<br>`checkRocoveryPrint after 1 s` | [`main_window_methods_w4.cpp:1169`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1169) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `show-window` | Main window shown | The main window asks for its first-show routine. |
| `ten-seconds` | 10 s pass | The start-up thread finishes its sleep. |
| `ready-signal` | Ready signal | The thread tells the user interface thread that it may open the printer connection. |
| `one-second` | 1 s passes | The one-shot timer set after opening the connection runs out. |
| `three-seconds` | 3 s pass | A blocking sleep inside the start-up routine ends. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `guideFlag` | input | bool | 0 |  | Guide status stored in the configuration file. While it is set, the first-run guide opens instead of the main window. |
| `fixedWait` | output | int | 0 | 0 to 17 | Seconds of unconditional delay spent so far. |
| `waitBox` | output | bool | 0 |  | Whether the "Initialization..." box covers the screen. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `MainWindow::firstMainShow` | `0x4914c` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `pthreadCheckKlipperStart` | `0x49744` | code | [`ff_batch7_controllers.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_controllers.cpp) |
| `MainWindow::readyKlipper` | `0x49674` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::doReadyKlipper` | `0x49764` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::checkSendCmd` | `0x59218` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `MainWindow::startFlashPrint` | `0x4bf20` | code | [`main_window_dbg_w13.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w13.cpp) |
| `MainWindow::initSerialObject` | `0x4a9b0` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `MainWindow::initTimer` | `0x4a540` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |

## Open questions and notes

- The body of pthreadCheckKlipperStart was matched without comparing text or call targets. Its first line prints a message in the reconstruction. docs/reverse-engineering/ad5m-pro-klipper-hardware-config.md records the shell command that starts Klipper.
- checkRocoveryPrint has no reconstructed body, so what happens after a power loss is not modelled here.
- Each sleep in checkSendCmd and startFlashPrint runs on the interface thread, so the screen does not react to touch while it lasts.
