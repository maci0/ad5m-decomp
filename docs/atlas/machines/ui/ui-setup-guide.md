# First-run setup guide

Generated from [`data/ui/ui-setup-guide.json`](../../data/ui/ui-setup-guide.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Touchscreen](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Touchscreen application](ui-overview.md)

The guide covers language, Wi-Fi, app pairing, self-test, filament and a test print. It opens at every start until something clears the guide flag, and any later step may be skipped.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-setup-guide)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (feature) | 18 | 37 |  |

![State diagram: First-run setup guide](../../svg/ui/ui-setup-guide.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Language" as s0
    state "Start page" as s1
    state "Wi-Fi, switched off" as s2
    state "Network list" as s3
    state "Password keyboard" as s4
    state "Connecting" as s5
    state "Waiting for an address" as s6
    state "App pairing" as s7
    state "Step 1, homing" as s8
    state "Probe check" as s9
    state "Step 2, leveling" as s10
    state "Step 3, vibration" as s11
    state "Step 4, saving" as s12
    state "Completed" as s13
    state "Probe problem" as s14
    state "Load the filament" as s15
    state "Test print" as s16
    state "Main window" as s17
    [*] --> s0
    s0 --> s0: tap-language
    s0 --> s1: tap-next
    s1 --> s0: tap-back
    s1 --> s2: tap-next
    s1 --> s17: tap-skip
    s2 --> s3: tap-switch
    s3 --> s2: tap-switch
    s3 --> s5: pick-open
    s3 --> s4: pick-locked
    s4 --> s3: password-entered [passwordLength == 0]
    s4 --> s3: password-entered [passwordLength ＜ 8]
    s4 --> s5: password-entered
    s4 --> s3: tap-back
    s5 --> s6: linked
    s5 --> s3: connect-failed
    s6 --> s6: second [!hasIp]
    s6 --> s7: second
    s2 --> s8: tap-skip
    s3 --> s8: tap-skip
    s7 --> s8: tap-next
    s7 --> s8: tap-skip
    s8 --> s9: homed
    s9 --> s14: [!probeClear]
    s9 --> s10
    s10 --> s11: mesh-done
    s10 --> s14: probe-fault
    s11 --> s12: shaper-done
    s12 --> s13: save-done
    s13 --> s15: three-seconds
    s14 --> s8: tap-again
    s14 --> s15: tap-stop
    s14 --> s15: tap-skip
    s15 --> s8: tap-back
    s15 --> s17: tap-skip
    s15 --> s16: tap-print [fileCopied]
    s15 --> s17: tap-print
    s16 --> s17: print-closed
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Language |  | initial | The page offers thirteen languages. The Skip button is hidden here. |  |
| Start page |  | normal | The page has the buttons Back, Next and Skip. |  |
| Wi-Fi, switched off |  | normal | The page always opens with Wi-Fi off and an empty list. |  |
| Network list |  | normal | The page lists the networks in range, seven per page. |  |
| Password keyboard |  | normal | The keyboard is open with the network name as its title. | [On-screen keyboard](ui-keyboard.md) |
| Connecting |  | normal | A "Please wait..." dialog covers the list. |  |
| Waiting for an address |  | normal | The link is up. The page asks once per second whether an address has arrived. |  |
| App pairing |  | normal | The page shows a QR code for the phone app, or the account name if one is already bound. |  |
| Step 1, homing |  | normal | The bed mesh is cleared and all axes are homed. On entry: `selfTests += 1`, `powerOffAllowed = 0`. |  |
| Probe check |  | choice | The input of the level probe is read once. |  |
| Step 2, leveling |  | normal | The bed heats to 60 degrees and the nozzle to 230. The probe height is measured, the nozzle is wiped and cools to 120, and the bed mesh is measured. |  |
| Step 3, vibration |  | normal | The input shaper test runs in its own thread. |  |
| Step 4, saving |  | normal | SAVE_CONFIG restarts Klipper. A thread waits until it answers again. |  |
| Completed |  | normal | All four steps are green. |  |
| Probe problem |  | normal | The platform is down and the page offers to repeat, stop or skip. |  |
| Load the filament |  | normal | The page has the buttons Load, Back and Skip. | [Setup guide: load filament](ui-guide-filament.md) |
| Test print |  | normal | The built-in file prints a cube. The ordinary print page is in charge. | [Print page buttons](ui-print-buttons.md) |
| Main window |  | normal | The home page is open, and the guide is over. | [Main pages and navigation buttons](ui-page-switch.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Language | tap-language |  | Language | The matching translation file is loaded and the page changes its language at once. |  | `chooseLanguage` | [`main_window.cpp:1358`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window.cpp#L1358) |
| 1 | Language | tap-next |  | Start page | The language page is hidden and the start page opens 10 ms later. |  | `showGuiderStart` | [`ff_batch7_extra.cpp:747`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_extra.cpp#L747) |
| 2 | Start page | tap-back |  | Language | The start page closes and the language page returns. |  | `showGuiderWidget` | [`ff_batch7_ui2.cpp:936`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui2.cpp#L936) |
| 3 | Start page | tap-next |  | Wi-Fi, switched off | The Wi-Fi page opens and the start page closes. |  | `GuiderWifi::GuiderWifi` | [`ff_batch7_app.cpp:821`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_app.cpp#L821) |
| 4 | Start page | tap-skip |  | Main window | The whole guide is skipped and the flag is cleared. | `guideFlag = 0` | `guiderCompleteGoMain` | [`ff_batch7_ui2.cpp:944`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui2.cpp#L944) |
| 5 | Wi-Fi, switched off | tap-switch |  | Network list | Wi-Fi starts, known networks are tried and the search begins 3 seconds later. |  | `wifiStaStart`<br>`wifiAutoConnect`<br>`startSearchWifi` | [`guider_wifi_w4.cpp:392`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp#L392) |
| 6 | Network list | tap-switch |  | Wi-Fi, switched off | Wi-Fi stops and the list disappears. |  | `wifiStaStop` | [`guider_wifi_w4.cpp:368`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp#L368) |
| 7 | Network list | pick-open |  | Connecting | No password is needed, so the connection starts at once. |  | `wifiStaStart`<br>`wifiConnect` | [`guider_wifi_w4.cpp:444`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp#L444) |
| 8 | Network list | pick-locked |  | Password keyboard | The keyboard opens. Here it checks neither for an empty text nor for the length. |  | `Keyboard::Keyboard` | [`guider_wifi_w4.cpp:453`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp#L453) |
| 9 | Password keyboard | password-entered | `passwordLength == 0` | Network list | Nothing was typed. The page returns to the list without a message. |  |  | [`guider_wifi_w4.cpp:318`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp#L318) |
| 10 | Password keyboard | password-entered | `passwordLength < 8` | Network list | The message "Password is less than 8 characters" opens and the text is thrown away. |  | `ConfirmDialog::show` | [`guider_wifi_w4.cpp:327`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp#L327) |
| 11 | Password keyboard | password-entered |  | Connecting | The password goes to the Wi-Fi service. |  | `setPassword`<br>`wifiStaStart`<br>`wifiConnect` | [`guider_wifi_w4.cpp:325`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp#L325) |
| 12 | Password keyboard | tap-back |  | Network list | The keyboard closes without sending anything and the Wi-Fi switch works again. |  | `closeKeyboard` | [`printer_dialogs.cpp:1269`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/printer_dialogs.cpp#L1269) |
| 13 | Connecting | linked |  | Waiting for an address | The service is connected. The page looks for an address one second later. |  | `closeMovieDialog` | [`printer_dialogs.cpp:1285`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/printer_dialogs.cpp#L1285) |
| 14 | Connecting | connect-failed |  | Network list | A message with the network name and "connection failed" opens and the list can be used again. |  | `ConfirmDialog::show` | [`guider_wifi_w4.cpp:344`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp#L344) |
| 15 | Waiting for an address | second | `!hasIp` | Waiting for an address | There is no address yet. The timer is set again, without a limit on the number of tries. |  | `QTimer::singleShot 1000` | [`guider_wifi_w4.cpp:799`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp#L799) |
| 16 | Waiting for an address | second |  | App pairing | The address is there. One second later slot_connected confirms the network and the pairing page follows. |  | `slot_connected` | [`guider_wifi_w4.cpp:838`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp#L838) |
| 17 | Wi-Fi, switched off | tap-skip |  | Step 1, homing | Without Wi-Fi there is nothing to pair, so the guide goes straight to the self-test. |  | `GuiderLevelPrint::GuiderLevelPrint` | [`printer_dialogs.cpp:1295`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/printer_dialogs.cpp#L1295) |
| 18 | Network list | tap-skip |  | Step 1, homing | The guide goes straight to the self-test and leaves out the pairing page. |  | `GuiderLevelPrint::GuiderLevelPrint` | [`printer_dialogs.cpp:1295`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/printer_dialogs.cpp#L1295) |
| 19 | App pairing | tap-next |  | Step 1, homing | The self-test page opens. It starts by itself after 20 ms. |  | `GuiderLevelPrint::GuiderLevelPrint` | [`guider_qrencode_w6.cpp:54`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_qrencode_w6.cpp#L54) |
| 20 | App pairing | tap-skip |  | Step 1, homing | Skip does the same as Next on this page. |  | `GuiderLevelPrint::GuiderLevelPrint` | [`guider_qrencode_w6.cpp:43`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_qrencode_w6.cpp#L43) |
| 21 | Step 1, homing | homed |  | Probe check | Homing is done. The head moves to the probe position before the check. |  | `doZCalibrationShowUI` | [`ui_1k_w18.cpp:141`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ui_1k_w18.cpp#L141) |
| 22 | Probe check | automatic | `!probeClear` | Probe problem | "Level probe can not clear. Please check the level probe." opens, the platform moves down and power-off is allowed again. | `powerOffAllowed = 1` | `ConfirmDialog::show`<br>`G1 Z150 F6000` | [`guider_autocal_w50.cpp:93`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_autocal_w50.cpp#L93) |
| 23 | Probe check | automatic |  | Step 2, leveling | The probe is free. The measurement starts in its own thread. |  | `pthread_create` | [`guider_autocal_w50.cpp:116`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_autocal_w50.cpp#L116) |
| 24 | Step 2, leveling | mesh-done |  | Step 3, vibration | Steps 1 and 2 turn green and the vibration test starts. |  | `startTestShaper` | [`ff_batch11_dialogs.cpp:2209`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L2209) |
| 25 | Step 2, leveling | probe-fault |  | Probe problem | The answer contains "No trigger", "Probe triggered prior to movement" or "!!". It is passed to the page, which shows the matching message. | `powerOffAllowed = 1` | `sig_doAutoCalibrationMesh` | [`autocal_mesh_guider_w53.cpp:63`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/autocal_mesh_guider_w53.cpp#L63) |
| 26 | Step 3, vibration | shaper-done |  | Step 4, saving | Step 3 turns green and saving starts half a second later. |  | `startSavePrinter` | [`ff_batch11_dialogs.cpp:2224`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L2224) |
| 27 | Step 4, saving | save-done |  | Completed | "Completed !" appears, power-off is allowed again and the page waits 3 seconds. | `powerOffAllowed = 1` | `setCanPoweroff`<br>`QTimer::singleShot 3000` | [`ff_batch11_dialogs.cpp:2177`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L2177) |
| 28 | Completed | three-seconds |  | Load the filament | The filament page opens and the self-test page closes. |  | `GuiderFilament::GuiderFilament` | [`ff_batch8_ui_dialogs.cpp:738`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L738) |
| 29 | Probe problem | tap-again |  | Step 1, homing | The self-test starts again from homing. |  | `doStartLeveling` | [`printer_dialogs.cpp:934`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/printer_dialogs.cpp#L934) |
| 30 | Probe problem | tap-stop |  | Load the filament | The rest of the self-test is left out. |  | `GuiderFilament::GuiderFilament` | [`printer_dialogs.cpp:922`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/printer_dialogs.cpp#L922) |
| 31 | Probe problem | tap-skip |  | Load the filament | Skip does the same as Stop on this page. |  | `GuiderFilament::GuiderFilament` | [`printer_dialogs.cpp:954`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/printer_dialogs.cpp#L954) |
| 32 | Load the filament | tap-back |  | Step 1, homing | The old self-test page is gone, so a new one is created. Its constructor starts the whole self-test again. |  | `GuiderLevelPrint::GuiderLevelPrint` | [`ff_batch7_app.cpp:831`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_app.cpp#L831) |
| 33 | Load the filament | tap-skip |  | Main window | The flag is cleared and the main window opens. | `guideFlag = 0` | `setGuideStatus`<br>`guiderCompleteGoMain` | [`ff_batch7_app.cpp:841`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_app.cpp#L841) |
| 34 | Load the filament | tap-print | `fileCopied` | Test print | The built-in Cube-PLA-Test.gcode was copied to /data and its print page opens. |  | `showPrintWidget` | [`ff_batch11_dialogs.cpp:2108`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L2108) |
| 35 | Load the filament | tap-print |  | Main window | Five attempts to copy the test file failed. The guide ends without a print. | `guideFlag = 0` | `guiderCompleteGoMain` | [`ff_batch11_dialogs.cpp:2110`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L2110) |
| 36 | Test print | print-closed |  | Main window | The main window hides the guide and shows the home page. | `guideFlag = 0` | `doShowHome` | [`ff_batch11_mainwindow.cpp:1994`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1994) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `tap-language` | A language | One of thirteen language buttons. |
| `tap-next` | Next | The Next button of the page. |
| `tap-back` | Back | The Back button of the page. |
| `tap-skip` | Skip | The Skip button of the page. |
| `tap-switch` | Wi-Fi switch | The switch above the network list. |
| `pick-open` | Open network | A tap on a network without a password. |
| `pick-locked` | Locked network | A tap on a network with a password. |
| `password-entered` | Enter | Enter on the keyboard page sends the text. |
| `linked` | Wi-Fi linked | The Wi-Fi service reports a connection. |
| `connect-failed` | Wi-Fi failed | The Wi-Fi service reports a failure. |
| `second` | 1 s passes | The one-shot timer of the page runs out. |
| `homed` | Homing done | All three axes have found their end position. |
| `mesh-done` | Bed measured | The grid measurement came back without an error. |
| `probe-fault` | Probe error | The answer of the measurement contains an error text. |
| `shaper-done` | Vibration test done | The vibration test command has returned. |
| `save-done` | Settings saved | Klipper restarted with the new values. |
| `three-seconds` | 3 s pass | The timer of the "Completed !" message runs out. |
| `tap-again` | Try again | The repeat button of the error page. |
| `tap-stop` | Stop | The stop button of the error page. |
| `tap-print` | Print | The print button of the finished filament page. |
| `print-closed` | Print page closes | The test print has ended and its page is gone. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `passwordLength` | input | int | 8 | 0 to 63 | Number of characters typed on the keyboard page. |
| `hasIp` | input | bool | 1 |  | The printer has received a network address. |
| `probeClear` | input | bool | 1 |  | The level probe reads as not touched before the measurement starts. |
| `fileCopied` | input | bool | 1 |  | The built-in test file could be written to /data. |
| `guideFlag` | output | bool | 1 |  | Guide status in the settings file. While it is set, the next start opens the guide again. |
| `powerOffAllowed` | output | bool | 1 |  | Whether the printer accepts a power-off request. |
| `selfTests` | output | int | 0 |  | How often the self-test was started. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `MainWindow::showGuiderWidget` | `0x46b6c` | code | [`ff_batch8_settings_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_settings_ui.cpp) |
| `MainWindow::on_Next_clicked` | `0x4878c` | code | [`ff_batch7_extra.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_extra.cpp) |
| `MainWindow::on_btnEnglish_clicked` | `0x5a3c0` | code | [`main_window.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window.cpp) |
| `MainWindow::guiderCompleteGoMain` | `0x591c4` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `GuiderStart::on_Next_clicked` | `0x18c594` | code | [`ff_batch7_app.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_app.cpp) |
| `GuiderStart::on_back_clicked` | `0x18c5d8` | code | [`ff_batch7_ui2.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui2.cpp) |
| `GuiderStart::on_drop_clicked` | `0x18c5f0` | code | [`ff_batch7_ui2.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui2.cpp) |
| `GuiderWifi::on_switchWifi_clicked` | `0x23883c` | code | [`guider_wifi_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp) |
| `GuiderWifi::itemClicked` | `0x239008` | code | [`guider_wifi_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp) |
| `GuiderWifi::handleReceiveData` | `0x2381a8` | code | [`guider_wifi_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp) |
| `GuiderWifi::closeKeyboard` | `0x237830` | code | [`printer_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/printer_dialogs.cpp) |
| `GuiderWifi::changeUIForWIFIConnected` | `0x237b80` | code | [`printer_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/printer_dialogs.cpp) |
| `GuiderWifi::changeUIForWIFIConnectFailed` | `0x238518` | code | [`guider_wifi_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp) |
| `GuiderWifi::closeMovieDialog` | `0x23d690` | code | [`guider_wifi_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp) |
| `GuiderWifi::on_drop_clicked` | `0x237ba8` | code | [`printer_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/printer_dialogs.cpp) |
| `GuiderQrencode::on_Next_clicked` | `0x23f898` | code | [`guider_qrencode_w6.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_qrencode_w6.cpp) |
| `GuiderLevelPrint::GuiderLevelPrint` | `0x193afc` | code | [`ctor_guider_level_print_w18.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ctor_guider_level_print_w18.cpp) |
| `GuiderLevelPrint::doStartLeveling` | `0x1901a8` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `GuiderLevelPrint::homeFirst` | `0x192d10` | code | [`ui_1k_w18.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ui_1k_w18.cpp) |
| `GuiderLevelPrint::doAutoCalibration` | `0x19318c` | code | [`guider_autocal_w50.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_autocal_w50.cpp) |
| `GuiderLevelPrint::doAutoCalibrationMesh` | `0x194c20` | code | [`autocal_mesh_guider_w53.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/autocal_mesh_guider_w53.cpp) |
| `GuiderLevelPrint::preTestShaper` | `0x191788` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `GuiderLevelPrint::completeTestShaper` | `0x191998` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `GuiderLevelPrint::doSaveCfg` | `0x19073c` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `GuiderLevelPrint::goLoadFilament` | `0x1916a8` | code | [`ff_batch8_ui_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp) |
| `GuiderFilament::on_back_clicked` | `0x18d460` | code | [`ff_batch7_app.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_app.cpp) |
| `GuiderFilament::on_drop_clicked` | `0x18dcac` | code | [`ff_batch7_app.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_app.cpp) |
| `GuiderFilament::on_print_clicked` | `0x18e928` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `MainWindow::doShowHome` | `0x597d0` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |

## Machines inside this one

- [Setup guide: load filament](ui-guide-filament.md): A one-second timer walks through six numbered states: the nozzle heats to 220 degrees, 200 mm of filament are pushed, and a countdown of 40 seconds runs. The page gives up after three readings in a row that are too hot, or after ten minutes.

## Open questions and notes

- slot_connected and the page slot that receives the measurement result are not matched. The stock binary shows that slot_connected opens a dialog with the address and creates the pairing page after Ok.
- That guideFlag is cleared after the test print was read from the call list of the Print destructor in the stock binary, which is not matched.
- The Print button belongs to the finished filament page. ui-guide-filament shows the steps before it.
- The self-test page hides its own Back button in the constructor, and no matched code shows it again.
- GuiderPrintState and GuiderComplete are result pages of the guide that nothing opens. See the curiosities.
