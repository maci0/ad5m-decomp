# Idle screen protection

Generated from [`data/ui/ui-idle-screen.json`](../../data/ui/ui-idle-screen.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Touchscreen](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Touchscreen application](ui-overview.md)

After 15 minutes without a touch a full-screen picture covers the interface. Any dialog or a tap removes it. The code that shows it does not change the backlight.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-idle-screen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 4 | 10 |  |

![State diagram: Idle screen protection](../../svg/ui/ui-idle-screen.svg)

```mermaid
stateDiagram-v2
    state "Timer running" as s0
    state "Finger down" as s1
    state "Screen covered" as s2
    state "Finger on the cover" as s3
    [*] --> s0
    s0 --> s2: minutes-pass [protectOn]
    s0 --> s0: minutes-pass
    s2 --> s2: minutes-pass
    s0 --> s1: press
    s1 --> s0: release
    s2 --> s3: press
    s3 --> s0: release
    s2 --> s0: dialog
    s0 --> s0: toggle-setting [protectOn]
    s0 --> s0: toggle-setting
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Timer running |  | initial | Nobody touches the screen. The 15 minute timer counts. On entry: `minutes = 0`. |  |
| Finger down |  | normal | The timer is stopped while a finger rests on the screen. On entry: `minutes = 0`. |  |
| Screen covered |  | normal | A borderless 800 by 480 picture button lies over everything. The timer keeps repeating. |  |
| Finger on the cover |  | normal | The press reached the application, and the cover waits for the click to finish. | [From signal to slot](ui-qt-dispatch.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Timer running | minutes-pass | `protectOn` | Screen covered | The setting is on, so the cover opens on top of the current page. | `minutes = 15` | `lowerLcdDisplay`<br>`emitShowLcdProtect`<br>`LcdProtect::show` | [`ff_batch11_mainwindow.cpp:1223`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1223) |
| 1 | Timer running | minutes-pass |  | Timer running | The setting is off. The timeout only writes a log line. | `minutes = 0` |  | [`ff_batch11_mainwindow.cpp:1227`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1227) |
| 2 | Screen covered | minutes-pass |  | Screen covered | The cover is already open, so the repeated timeout does nothing. |  |  | [`ff_batch11_mainwindow.cpp:1219`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1219) |
| 3 | Timer running | press |  | Finger down | The press stops the idle timer. |  | `QTimer::stop` | [`ff_batch8_ui_dialogs.cpp:866`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L866) |
| 4 | Finger down | release |  | Timer running | The release restarts the idle timer from zero. |  | `QTimer::start` | [`ff_batch8_ui_dialogs.cpp:872`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L872) |
| 5 | Screen covered | press |  | Finger on the cover | The press stops the repeating timer. The cover takes the touch, so the page below does not react. |  | `QTimer::stop` | [`ff_batch8_ui_dialogs.cpp:866`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L866) |
| 6 | Finger on the cover | release |  | Timer running | The release restarts the timer and completes a click on the cover, which closes. |  | `QTimer::start`<br>`LcdProtect::close` | [`ff_batch10_utils.cpp:316`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_utils.cpp#L316) |
| 7 | Screen covered | dialog |  | Timer running | A new dialog closes the cover before it shows itself. |  | `LcdProtect::close` | [`auto_close_dialog.cpp:94`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/auto_close_dialog.cpp#L94) |
| 8 | Timer running | toggle-setting | `protectOn` | Timer running | The owner turns screen protection off. | `protectOn = 0` |  | [`ff_batch11_moreinfo.cpp:1534`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_moreinfo.cpp#L1534) |
| 9 | Timer running | toggle-setting |  | Timer running | The owner turns screen protection on. | `protectOn = 1` |  | [`ff_batch11_moreinfo.cpp:1537`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_moreinfo.cpp#L1537) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `minutes-pass` | 15 min pass | The idle timer reaches 900000 ms. It repeats until a touch stops it. |
| `press` | Finger down | Any mouse button press event anywhere in the application. |
| `release` | Finger up | Any mouse button release event. |
| `dialog` | Dialog opens | A notice, question or error needs the screen. |
| `toggle-setting` | LCD protection switch | The switch on the machine information page. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `protectOn` | internal | bool | 1 |  | The LCD protection setting in the configuration file. The value on a new printer was not checked. |
| `minutes` | output | int | 0 | 0 to 15 | Minutes on the idle timer. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `GlobalApplication::GlobalApplication` | `0x1a9c20` | code | [`ff_batch9_final_o2.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch9_final_o2.cpp) |
| `GlobalApplication::notify` | `0x1a9cf4` | code | [`ff_batch8_ui_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp) |
| `GlobalApplication::onTimeOut` | `0x1a9ce4` | code | [`ff_batch7_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui.cpp) |
| `MainWindow::lowerLcdDisplay` | `0x49840` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::emitShowLcdProtect` | `0x2666b4` | code | [`moc_main_window.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_main_window.cpp) |
| `MainWindow::showLcdProtect` | `0x49910` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::higherLcdDisplay` | `0x49a4c` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `LcdProtect::LcdProtect` | `0x1aa0d4` | code | [`lcd_protect.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/lcd_protect.cpp) |
| `LcdProtect::on_btnClose_clicked` | `0x1a9d58` | code | [`ff_batch10_utils.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_utils.cpp) |
| `AutoCloseDialog::AutoCloseDialog` | `0x198c54` | code | [`auto_close_dialog.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/auto_close_dialog.cpp) |
| `MachineInfo::on_btnLcd_clicked` | `0x19fc54` | code | [`ff_batch11_moreinfo.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_moreinfo.cpp) |

## Open questions and notes

- lowerLcdDisplay only emits a signal and higherLcdDisplay only logs. The function that writes the backlight level, LcdDisplay::setLcdDisplayLevel, is not called by either.
- Select, confirm, error, resume, wait and notice dialogs close the cover in the same way. DelayDialog does not.
- A dialog does not restart the timer: only a touch does. After a dialog the next timeout can come sooner than 15 minutes, which this model leaves out.
