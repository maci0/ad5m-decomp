# Remote command dispatch

Generated from [`data/cloud/app-command-dispatch.json`](../../data/cloud/app-command-dispatch.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Cloud services](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Cloud services](cloud-overview.md)

Commands from the phone app, the slicer or the web arrive as JSON over MQTT or HTTP polling and share one parser. Each command name leads to one handler, and most handlers end with a fresh status upload.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/app-command-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (feature) | 14 | 29 |  |

![State diagram: Remote command dispatch](../../svg/cloud/app-command-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Listening" as s0
    state "Parse" as s1
    state "Printer state" as s2
    state "Job control" as s3
    state "Heaters" as s4
    state "Fans" as s5
    state "Print tuning" as s6
    state "Light" as s7
    state "Camera" as s8
    state "Auto power-off" as s9
    state "Rename" as s10
    state "Calibration" as s11
    state "Log request" as s12
    state "Unregister" as s13
    [*] --> s0
    s0 --> s1: mqtt-message
    s0 --> s1: http-command
    s1 --> s3: [cmd == 1]
    s1 --> s4: [cmd == 2]
    s1 --> s5: [cmd == 3]
    s1 --> s6: [cmd == 4]
    s1 --> s7: [cmd == 5]
    s1 --> s8: [cmd == 6]
    s1 --> s9: [cmd == 7]
    s1 --> s10: [cmd == 8]
    s1 --> s11: [cmd == 9]
    s1 --> s12: [cmd == 10]
    s1 --> s13: [cmd == 11]
    s1 --> s2
    s2 --> s0
    s3 --> s0
    s4 --> s0
    s5 --> s0
    s6 --> s0: [printPageOpen]
    s6 --> s0
    s7 --> s0: [open]
    s7 --> s0
    s8 --> s0
    s9 --> s0: [open]
    s9 --> s0
    s10 --> s0
    s11 --> s0
    s12 --> s0
    s13 --> s0
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Listening |  | initial | The printer waits for the next command. |  |
| Parse |  | choice | The JSON is parsed and the command name is looked up. |  |
| Printer state |  | choice | The handler passes a state change to the print screen. |  |
| Job control |  | choice | The handler passes pause, resume or cancel to the main window. |  |
| Heaters |  | choice | The handler sets bed and nozzle targets. |  |
| Fans |  | choice | The handler switches the filter fans. |  |
| Print tuning |  | choice | The handler changes Z offset, speed and fans of the running job. |  |
| Light |  | choice | The handler switches the chamber light. |  |
| Camera |  | choice | The handler opens or closes the video stream. |  |
| Auto power-off |  | choice | The handler stores the automatic power-off setting. |  |
| Rename |  | choice | The handler stores a new printer name. |  |
| Calibration |  | choice | The handler starts bed leveling or vibration compensation. |  |
| Log request |  | choice | The handler starts the thread that packs and uploads log files. |  |
| Unregister |  | choice | The handler removes the printer from its account. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Listening | mqtt-message |  | Parse | The message goes to the shared parser, marked as MQTT. | `freshStatus = 0` |  | [`ff_batch10_net_cloud.cpp:879`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_net_cloud.cpp#L879) |
| 1 | Listening | http-command |  | Parse | The message goes to the same parser, marked as HTTP. | `freshStatus = 0` |  | [`ff_batch10_net_cloud.cpp:886`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_net_cloud.cpp#L886) |
| 2 | Parse | automatic | `cmd == 1` | Job control | The message asks to pause, resume or cancel the job. |  |  | [`firmwareexe-cloud-command-surface.md:30`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-cloud-command-surface.md#L30) |
| 3 | Parse | automatic | `cmd == 2` | Heaters | The message carries new target temperatures. |  |  | [`firmwareexe-cloud-command-surface.md:31`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-cloud-command-surface.md#L31) |
| 4 | Parse | automatic | `cmd == 3` | Fans | The message switches the internal or external filter fan. |  |  | [`firmwareexe-cloud-command-surface.md:32`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-cloud-command-surface.md#L32) |
| 5 | Parse | automatic | `cmd == 4` | Print tuning | The message changes the running job. |  |  | [`firmwareexe-cloud-command-surface.md:33`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-cloud-command-surface.md#L33) |
| 6 | Parse | automatic | `cmd == 5` | Light | The message switches the chamber light. |  |  | [`firmwareexe-cloud-command-surface.md:34`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-cloud-command-surface.md#L34) |
| 7 | Parse | automatic | `cmd == 6` | Camera | The message opens or closes the live picture. |  |  | [`firmwareexe-cloud-command-surface.md:35`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-cloud-command-surface.md#L35) |
| 8 | Parse | automatic | `cmd == 7` | Auto power-off | The message changes the automatic power-off. |  |  | [`firmwareexe-cloud-command-surface.md:36`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-cloud-command-surface.md#L36) |
| 9 | Parse | automatic | `cmd == 8` | Rename | The message carries a new printer name. |  |  | [`firmwareexe-cloud-command-surface.md:37`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-cloud-command-surface.md#L37) |
| 10 | Parse | automatic | `cmd == 9` | Calibration | The message starts a calibration, which homes and moves the axes. |  |  | [`firmwareexe-cloud-command-surface.md:38`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-cloud-command-surface.md#L38) |
| 11 | Parse | automatic | `cmd == 10` | Log request | The message asks for the printer log files. |  |  | [`firmwareexe-cloud-command-surface.md:41`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-cloud-command-surface.md#L41) |
| 12 | Parse | automatic | `cmd == 11` | Unregister | The message removes the printer from its account. |  |  | [`firmwareexe-cloud-command-surface.md:40`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-cloud-command-surface.md#L40) |
| 13 | Parse | automatic |  | Printer state | The message changes the printer state, for example after a finished job. |  |  | [`firmwareexe-cloud-command-surface.md:33`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-cloud-command-surface.md#L33) |
| 14 | Printer state | automatic |  | Listening | The print screen gets the requested state change. |  |  | [`app_client_w4.cpp:719`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L719) |
| 15 | Job control | automatic |  | Listening | The action goes on as text. This handler does not compare the job id with the running job. |  |  | [`app_client_w4.cpp:712`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L712) |
| 16 | Heaters | automatic |  | Listening | Targets of zero or more are sent to the heaters. Values for a left nozzle and the chamber are logged and ignored. | `bedTarget = bedArg >= 0 ? bedArg : bedTarget`<br>`nozzleTarget = nozzleArg >= 0 ? nozzleArg : nozzleTarget`<br>`freshStatus = 1` |  | [`app_client_w4.cpp:756`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L756) |
| 17 | Fans | automatic |  | Listening | The main window switches the fans. | `freshStatus = 1` |  | [`app_client_w4.cpp:726`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L726) |
| 18 | Print tuning | automatic | `printPageOpen` | Listening | The print screen applies the new values to the running job. | `freshStatus = 1` |  | [`app_client_w4.cpp:738`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L738) |
| 19 | Print tuning | automatic |  | Listening | No print screen is open, so the command is dropped without an answer from this handler. |  |  | [`app_client_w4.cpp:737`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L737) |
| 20 | Light | automatic | `open` | Listening | The chamber light turns on. | `light = 1`<br>`freshStatus = 1` |  | [`app_client_w4.cpp:778`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L778) |
| 21 | Light | automatic |  | Listening | The chamber light turns off. | `light = 0`<br>`freshStatus = 1` |  | [`app_client_w4.cpp:781`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L781) |
| 22 | Camera | automatic |  | Listening | The printer flushes its disk cache and opens or closes the video stream. |  | `rtmp-stream` | [`app_client_w4.cpp:801`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L801) |
| 23 | Auto power-off | automatic | `open` | Listening | Automatic power-off is stored together with its delay. | `autoOff = 1`<br>`freshStatus = 1` |  | [`app_client_w4.cpp:764`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L764) |
| 24 | Auto power-off | automatic |  | Listening | Automatic power-off is disabled. | `autoOff = 0`<br>`freshStatus = 1` |  | [`app_client_w4.cpp:767`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L767) |
| 25 | Rename | automatic |  | Listening | The new name is stored and shown on the screen. | `freshStatus = 1` |  | [`ff_batch8_ui_dialogs.cpp:1152`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L1152) |
| 26 | Calibration | automatic |  | Listening | The main window starts the requested calibration. | `freshStatus = 1` |  | [`app_client_w4.cpp:791`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L791) |
| 27 | Log request | automatic |  | Listening | A thread packs the log files and uploads them. |  | `log-upload` | [`app_client_w4.cpp:819`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L819) |
| 28 | Unregister | automatic |  | Listening | The printer closes its cloud links and leaves the account. |  | `app-unbind` | [`ff_batch8_ui_dialogs.cpp:1107`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L1107) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `mqtt-message` | MQTT message | A message arrives on one of the two subscribed topics. |
| `http-command` | HTTP command | The polling thread fetched a command. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `cmd` | input | int | 2 | 0 = stateCtrl_cmd, 1 = jobCtl_cmd, 2 = temperatureCtl_cmd, 3 = circulateCtl_cmd, 4 = printerCtl_cmd, 5 = lightControl_cmd, 6 = streamCtrl_cmd, 7 = delayClose_cmd, 8 = reName_cmd, 9 = calibration_cmd, 10 = upload_log_cmd, 11 = deviceUnregister_cmd | Command name in the message. |
| `open` | input | bool | 1 |  | The argument says open. Used by the light and auto power-off commands. |
| `bedArg` | input | int | 60 | -1 to 500 | Requested bed temperature in degrees C. A negative value means no change. |
| `nozzleArg` | input | int | 220 | -1 to 500 | Requested nozzle temperature in degrees C. A negative value means no change. |
| `printPageOpen` | input | bool | 0 |  | The print screen exists, which means a job is on. |
| `bedTarget` | output | int | 0 |  | Bed target passed to the motion system. |
| `nozzleTarget` | output | int | 0 |  | Nozzle target passed to the motion system. |
| `light` | output | bool | 0 |  | The chamber light is on. |
| `autoOff` | output | bool | 0 |  | Automatic power-off is enabled in the configuration. |
| `freshStatus` | output | bool | 0 |  | The last command asked for an immediate status upload. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `AppClient::slotMqttMsg` | `0x1c88ac` | code | [`ff_batch10_net_cloud.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_net_cloud.cpp) |
| `AppClient::slotHttpCmdMsg` | `0x1c89a0` | code | [`ff_batch10_net_cloud.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_net_cloud.cpp) |
| `AppClient::doStateControl` | `0x1bf534` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::doPrintAction` | `0x1bf2f8` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::doTemperatureControl` | `0x1bf9cc` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::doCircleFanControl` | `0x1bf694` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::doPrintSetControl` | `0x1bf7a8` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::doLightControl` | `0x1bfda0` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::doCameraControl` | `0x1c00ec` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::doPowerOff` | `0x1bfbec` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::doReName` | `0x1c0040` | code | [`ff_batch8_ui_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp) |
| `AppClient::doCalibration` | `0x1bff2c` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::createUploadLogPthread` | `0x1c4600` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::doRemoveFromServer` | `0x1b8fe0` | code | [`ff_batch8_ui_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp) |
| `Cloud command set` |  | verified notes | [`firmwareexe-cloud-command-surface.md`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-cloud-command-surface.md) |

## Findings

- The documented command path has no signature or permission check per command, and the MQTT link is not encrypted.
- The temperature handler checks only for negative values. Any upper limit must come from the layer below.

## Open questions and notes

- The parser body (AppClient::parseResponse) is not matched. The link from command name to handler comes from the documented command table.
- The table names other handlers for the temperature and print setting commands than the matched code suggests. This machine follows the arguments of the handlers and the LAN API notes.
- The table also lists commands for a new print job, the user profile, and a refresh of the device details. They are left out here.
