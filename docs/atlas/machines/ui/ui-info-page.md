# Information page and engineering console

Generated from [`data/ui/ui-info-page.json`](../../data/ui/ui-info-page.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Touchscreen](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Touchscreen application](ui-overview.md)

Two pages of printer data hide an engineering console. Holding the Back button for ten seconds opens it, and it sends any typed G-code to the printer without a password.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-info-page)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 5 | 21 |  |

![State diagram: Information page and engineering console](../../svg/ui/ui-info-page.svg)

```mermaid
stateDiagram-v2
    state "Page 1/2" as s0
    state "Page 2/2" as s1
    state "Back button held" as s2
    state "Language list" as s3
    state "Engineering console" as s4
    [*] --> s0
    s0 --> s1: page-right
    s1 --> s0: page-left
    s0 --> s2: back-press
    s1 --> s2: back-press
    s2 --> s0: back-release
    s2 --> s4: ten-seconds
    s0 --> s3: tap-language
    s3 --> s0: pick-language
    s3 --> s0: close
    s4 --> s4: second
    s4 --> s4: send-gcode
    s4 --> s4: export-config [!usbPresent]
    s4 --> s4: export-config
    s4 --> s4: import-config [!usbPresent]
    s4 --> s4: import-config
    s4 --> s4: pid-plus
    s4 --> s4: pid-start
    s4 --> s4: servo-step [servoAngle ＞ 270]
    s4 --> s4: servo-step
    s4 --> s4: switch-server
    s4 --> s0: close
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Page 1/2 |  | initial | The page shows the first two blocks of printer data. |  |
| Page 2/2 |  | normal | The page shows the other two blocks of printer data. |  |
| Back button held |  | normal | A ten second timer runs while the finger stays down. |  |
| Language list |  | normal | The list has thirteen language buttons, and the current one is highlighted. |  |
| Engineering console |  | normal | The console offers raw G-code, fans, servo, motion tests, PID tuning and the Klipper config files. | [XY endurance test](ui-motion-soak.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Page 1/2 | page-right |  | Page 2/2 | The second pair of blocks replaces the first. |  |  | [`ff_batch11_moreinfo.cpp:1472`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_moreinfo.cpp#L1472) |
| 1 | Page 2/2 | page-left |  | Page 1/2 | The first pair of blocks returns. |  |  | [`ff_batch11_moreinfo.cpp:1453`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_moreinfo.cpp#L1453) |
| 2 | Page 1/2 | back-press |  | Back button held | The hold timer starts. |  | `QTimer::start 10000` | [`machine_info.cpp:478`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/machine_info.cpp#L478) |
| 3 | Page 2/2 | back-press |  | Back button held | The hold timer starts. |  | `QTimer::start 10000` | [`machine_info.cpp:478`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/machine_info.cpp#L478) |
| 4 | Back button held | back-release |  | Page 1/2 | The finger left too early, so the timer stops and nothing opens. |  | `QTimer::stop` | [`machine_info.cpp:486`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/machine_info.cpp#L486) |
| 5 | Back button held | ten-seconds |  | Engineering console | The timer ran out. The hidden weight block appears on the page and the console covers the screen. |  | `slot_debug`<br>`MoreInfo::setVisible` | [`ff_batch7_extra.cpp:926`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_extra.cpp#L926) |
| 6 | Page 1/2 | tap-language |  | Language list | The language dialog opens. |  | `Language::Language` | [`ff_batch8_ui_dialogs.cpp:785`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L785) |
| 7 | Language list | pick-language |  | Page 1/2 | The choice goes to the page by signal and the dialog closes. |  | `confirmLanguage`<br>`close` | [`language_filament_ui.cpp:849`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/language_filament_ui.cpp#L849) |
| 8 | Language list | close |  | Page 1/2 | The dialog closes without a change. |  |  | [`language_filament_ui.cpp:929`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/language_filament_ui.cpp#L929) |
| 9 | Engineering console | second |  | Engineering console | The temperature line is appended to the log and the timer is set again. The log is never shortened here. |  | `getTemperatureStr` | [`ff_batch11_moreinfo.cpp:552`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_moreinfo.cpp#L552) |
| 10 | Engineering console | send-gcode |  | Engineering console | The typed line goes to Klipper unchecked and the answer is shown. | `commandsSent += 1` | `sendGcodeCmd` | [`more_info_w12.cpp:331`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/more_info_w12.cpp#L331) |
| 11 | Engineering console | export-config | `!usbPresent` | Engineering console | The message "Please insert USB Disk !" opens. |  | `ConfirmDialog::show` | [`ff_batch10_ui_core.cpp:2093`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L2093) |
| 12 | Engineering console | export-config |  | Engineering console | The files printer.cfg, printer.base.cfg and levelPrint.cfg are copied to the stick. | `filesSaved = 3` | `system`<br>`sync` | [`ff_batch10_ui_core.cpp:2106`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L2106) |
| 13 | Engineering console | import-config | `!usbPresent` | Engineering console | The message "Please insert USB Disk !" opens. |  | `ConfirmDialog::show` | [`ff_batch10_ui_core.cpp:2123`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L2123) |
| 14 | Engineering console | import-config |  | Engineering console | The files printer.cfg and printer.base.cfg are copied back. levelPrint.cfg stays on the stick. | `filesRestored = 2` | `system`<br>`sync` | [`ff_batch10_ui_core.cpp:2135`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L2135) |
| 15 | Engineering console | pid-plus |  | Engineering console | The number beside the button goes up by 5. | `pidField += 5` |  | [`ff_batch11_moreinfo.cpp:992`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_moreinfo.cpp#L992) |
| 16 | Engineering console | pid-start |  | Engineering console | The command always asks for 280 degrees. The number beside the button is not read. | `pidTarget = 280` | `PID_CALIBRATE` | [`ff_batch11_moreinfo.cpp:983`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_moreinfo.cpp#L983) |
| 17 | Engineering console | servo-step | `servoAngle > 270` | Engineering console | The angle passed 270, so it starts again at 10. | `servoSent = 10`<br>`servoAngle = 20` | `SET_SERVO` | [`moreinfo_close_w47.cpp:84`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moreinfo_close_w47.cpp#L84) |
| 18 | Engineering console | servo-step |  | Engineering console | The servo moves to the next angle, 10 degrees further. | `servoSent = servoAngle`<br>`servoAngle += 10` | `SET_SERVO` | [`moreinfo_close_w47.cpp:87`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moreinfo_close_w47.cpp#L87) |
| 19 | Engineering console | switch-server |  | Engineering console | The other server is stored in the settings file. The log says that a restart is needed. | `testServer = !testServer` | `setUpdateTestEnv` | [`moreinfo_swenv_w62.cpp:47`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moreinfo_swenv_w62.cpp#L47) |
| 20 | Engineering console | close |  | Page 1/2 | The console closes. The weight block stays visible on the page. |  | `close` | [`ff_batch7_ui.cpp:262`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui.cpp#L262) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `page-right` | Right arrow | Shows the second page. |
| `page-left` | Left arrow | Shows the first page. |
| `back-press` | Back button down | A finger touches the Back button. |
| `back-release` | Back button up | The finger leaves the Back button. |
| `ten-seconds` | 10 s pass | The hold timer of 10000 ms runs out. |
| `tap-language` | Language | The language row of the page. |
| `pick-language` | A language | One of thirteen language buttons. |
| `close` | Close | The close button of the open dialog. |
| `second` | 1 s passes | The console timer runs out. |
| `send-gcode` | Send | Sends the text of the input line. |
| `export-config` | Get cfg | Copies the Klipper config files to the USB stick. |
| `import-config` | Put cfg | Copies the Klipper config files back from the USB stick. |
| `pid-plus` | PID plus | Raises the number beside the PID button. |
| `pid-start` | PID start | Starts heater tuning. |
| `servo-step` | Servo | Turns the servo one step further. |
| `switch-server` | Switch env | Changes between release and test server. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `usbPresent` | input | bool | 0 |  | A USB stick is plugged in. |
| `commandsSent` | output | int | 0 |  | G-code lines typed into the console and sent. |
| `filesSaved` | output | int | 0 |  | Klipper config files copied to the USB stick in one tap. |
| `filesRestored` | output | int | 0 |  | Klipper config files copied back from the USB stick in one tap. |
| `pidField` | internal | int | 250 |  | Temperature shown next to the PID button. |
| `pidTarget` | output | int | 0 |  | Temperature that the PID command asks for. |
| `servoAngle` | internal | int | 20 | 10 to 280 | Angle for the next tap on the servo button. |
| `servoSent` | output | int | 0 |  to 270 | Last angle sent to the servo. |
| `testServer` | internal | bool | 0 |  | The update client uses the test server after the next restart. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `MachineInfo::on_back_pressed` | `0x19ed60` | code | [`machine_info.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/machine_info.cpp) |
| `MachineInfo::on_back_released` | `0x19ed74` | code | [`machine_info.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/machine_info.cpp) |
| `MachineInfo::slot_debug` | `0x19ed7c` | code | [`ff_batch7_extra.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_extra.cpp) |
| `MachineInfo::on_left_clicked` | `0x19f2e0` | code | [`ff_batch11_moreinfo.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_moreinfo.cpp) |
| `MachineInfo::on_right_clicked` | `0x19f3d0` | code | [`ff_batch11_moreinfo.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_moreinfo.cpp) |
| `MachineInfo::on_btnLanguage_clicked` | `0x19d65c` | code | [`ff_batch8_ui_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp) |
| `Language::on_btnEnglish_clicked` | `0x126ec4` | code | [`language_filament_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/language_filament_ui.cpp) |
| `Language::on_toolButton_clicked` | `0x126f8c` | code | [`language_filament_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/language_filament_ui.cpp) |
| `MachineInfo::on_btnName_clicked` | `0x19d1c0` | code | [`machine_info_w6.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/machine_info_w6.cpp) |
| `MoreInfo::MoreInfo` | `0x92e30` | code | [`tu_moreinfo_w65.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_moreinfo_w65.cpp) |
| `MoreInfo::slot_temp` | `0x8cbc4` | code | [`ff_batch11_moreinfo.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_moreinfo.cpp) |
| `MoreInfo::on_send_clicked` | `0x8df14` | code | [`more_info_w12.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/more_info_w12.cpp) |
| `MoreInfo::on_getCfg_clicked` | `0x8edb4` | code | [`ff_batch10_ui_core.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp) |
| `MoreInfo::on_putCfg_clicked` | `0x8ef48` | code | [`ff_batch10_ui_core.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp) |
| `MoreInfo::on_pid_inc_clicked` | `0x90868` | code | [`ff_batch11_moreinfo.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_moreinfo.cpp) |
| `MoreInfo::on_pid_clicked` | `0x9079c` | code | [`ff_batch11_moreinfo.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_moreinfo.cpp) |
| `MoreInfo::on_servo_clicked` | `0x902f0` | code | [`moreinfo_close_w47.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moreinfo_close_w47.cpp) |
| `MoreInfo::on_switchEnv_clicked` | `0x9135c` | code | [`moreinfo_swenv_w62.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moreinfo_swenv_w62.cpp) |
| `MoreInfo::on_close_clicked` | `0x8fd44` | code | [`ff_batch7_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui.cpp) |

## Machines inside this one

- [XY endurance test](ui-motion-soak.md): Two timers start each other to repeat eight long moves. A tap on Stop counts only while the first timer runs, because Start clears the stop flag at the beginning of every round.

## Open questions and notes

- What a normal tap on Back does, and which of the two pages is open after the hold, was not traced.
- The console can also restart Klipper, send M112, toggle single fans and store offsets. Those buttons work like the send button with fixed commands.
