# Cloud services

Generated from [`data/cloud/cloud-overview.json`](../../data/cloud/cloud-overview.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Cloud services](README.md) / [Adventurer 5M firmware](../root/ad5m.md)

How the touchscreen application joins the FlashForge cloud: it finds the service address, registers the printer, opens a message link, and falls back to HTTP polling when that link drops. LAN-only mode keeps all of it off.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/cloud-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 1 (overview) | 9 | 16 |  |

![State diagram: Cloud services](../../svg/cloud/cloud-overview.svg)

```mermaid
stateDiagram-v2
    state "No network" as s0
    state "Start" as s1
    state "LAN only" as s2
    state "Finding address" as s3
    state "Registering" as s4
    state "Connecting" as s5
    state "Online" as s6
    state "HTTP fallback" as s7
    state "Removing" as s8
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: network-ready
    s1 --> s2: [lanOnly]
    s1 --> s3: [!addressKnown]
    s1 --> s4
    s3 --> s4: address-found
    s4 --> s5: registered
    s5 --> s6: link-up
    s6 --> s7: link-lost
    s7 --> s6: link-up
    s6 --> s8: account-removed
    s7 --> s8: account-removed
    s8 --> s4: removal-done
    s0 --> s0: lan-mode-on
    any_state --> s2: lan-mode-on
    s2 --> s1: lan-mode-off
    any_state --> s0: network-lost
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| No network |  | initial | The printer has no usable address, so no cloud client runs. |  |
| Start |  | choice | The application checks LAN-only mode and the stored service address. |  |
| LAN only |  | normal | Cloud messaging stays off. The printer is reached over the local network only. |  |
| Finding address |  | normal | The domain manager asks for the service address of this region. | [Service address lookup](domain-refresh.md) |
| Registering |  | normal | A thread sends the printer identity to the cloud and waits for a token. | [Cloud registration](app-registration.md) |
| Connecting |  | normal | Registration delivered message credentials and MQTT is connecting. | [MQTT connection](mqtt-connection.md) |
| Online |  | normal | Status goes up and commands come down over the message link. | [Remote command dispatch](app-command-dispatch.md) |
| HTTP fallback |  | normal | The message link is down, so the printer polls for commands over HTTP. | [HTTP command polling](http-command-fallback.md) |
| Removing |  | normal | The printer leaves its cloud account, because the user unbinds it on the screen or the server removed it. | [Leaving a cloud account](app-unbind.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No network | network-ready |  | Start | The printer has an address. It starts the clock sync and goes on to the cloud clients. |  |  | [`main_window_methods_w4.cpp:858`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L858) |
| 1 | Start | automatic | `lanOnly` | LAN only | LAN-only mode is on, so the application skips the FlashForge cloud. |  |  | [`main_window_methods_w4.cpp:876`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L876) |
| 2 | Start | automatic | `!addressKnown` | Finding address | No service address is stored yet. The printer asks for one and does not register. |  |  | [`app_client_w23.cpp:533`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w23.cpp#L533) |
| 3 | Start | automatic |  | Registering | A registration thread starts and sends the printer identity to the cloud. |  |  | [`app_client_w23.cpp:555`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w23.cpp#L555) |
| 4 | Finding address | address-found |  | Registering | The new address is stored and registration starts with it. | `addressKnown = 1` |  | [`app_client_w4.cpp:678`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L678) |
| 5 | Registering | registered |  | Connecting | The token and message credentials go to the MQTT client, which starts connecting. |  |  | [`appclient_reg_w49.cpp:199`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/appclient_reg_w49.cpp#L199) |
| 6 | Connecting | link-up |  | Online | The printer counts itself online and starts to upload its status. | `online = 1` |  | [`app_client_w11.cpp:443`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w11.cpp#L443) |
| 7 | Online | link-lost |  | HTTP fallback | The printer switches to polling for commands over HTTP. | `online = 0` |  | [`app_client_w4.cpp:628`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L628) |
| 8 | HTTP fallback | link-up |  | Online | The message link is back and the polling thread is told so. | `online = 1` |  | [`app_client_w11.cpp:455`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w11.cpp#L455) |
| 9 | Online | account-removed |  | Removing | The printer stops its message links before it leaves the account. | `online = 0` |  | [`ff_batch8_ui_dialogs.cpp:1107`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L1107) |
| 10 | HTTP fallback | account-removed |  | Removing | The printer stops polling and its message links before it leaves the account. |  |  | [`ff_batch8_ui_dialogs.cpp:1107`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L1107) |
| 11 | Removing | removal-done |  | Registering | The printer registers again, now without an owner. |  |  | [`app_client_w4.cpp:694`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L694) |
| 12 | No network | lan-mode-on |  | No network | The screen asks the user to connect to a network first. The switch stays off. |  |  | [`ui_methods_1k_w17.cpp:185`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ui_methods_1k_w17.cpp#L185) |
| 13 | any state | lan-mode-on |  | LAN only | The application closes the cloud links and restarts the LAN HTTP server. | `lanOnly = 1`<br>`online = 0` |  | [`ui_methods_1k_w17.cpp:197`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ui_methods_1k_w17.cpp#L197) |
| 14 | LAN only | lan-mode-off |  | Start | The application registers with the cloud again. | `lanOnly = 0` |  | [`main_window_dbg_w12.cpp:352`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w12.cpp#L352) |
| 15 | any state | network-lost |  | No network | The cloud links are closed. The same happens when the printer runs its own hotspot. | `online = 0` |  | [`main_window_w13.cpp:221`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w13.cpp#L221) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `network-ready` | Network ready | Wi-Fi or Ethernet got an address and the application starts its network services. |
| `address-found` | Address found | The region lookup delivered a cloud service address that differs from the stored one. |
| `registered` | Registered | The registration thread reports that the cloud accepted the printer. |
| `link-up` | Link up | The message connection to the cloud is established. |
| `link-lost` | Link lost | The MQTT client reports a broken connection. |
| `account-removed` | Account removed | The owner removes the printer from the cloud account. |
| `removal-done` | Removal done | The removal thread finished talking to the server. |
| `lan-mode-on` | LAN-only on | The LAN-only switch in the network settings is turned on. |
| `lan-mode-off` | LAN-only off | The LAN-only switch is turned off again. |
| `network-lost` | Network lost | The main window clears the printer address, or only the hotspot is up. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `lanOnly` | internal | bool | 0 |  | LAN-only mode is switched on in the network settings. |
| `addressKnown` | internal | bool | 0 |  | A cloud service address is stored, so registration has somewhere to go. |
| `online` | output | bool | 0 |  | The cloud can reach the printer through the message link. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `MainWindow::connectNetworkDo` | `0x52d8c` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `AppClient::appStartRegister` | `0x1ba664` | code | [`app_client_w23.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w23.cpp) |
| `AppClient::slotDomainChanged` | `0x1bab04` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::doRegSuccess` | `0x1b7270` | code | [`appclient_reg_w49.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/appclient_reg_w49.cpp) |
| `AppClient::doNimConnected` | `0x1b84f4` | code | [`app_client_w11.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w11.cpp) |
| `AppClient::doConnectLost` | `0x1b9ba0` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::doRemoveFromServer` | `0x1b8fe0` | code | [`ff_batch8_ui_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp) |
| `AppClient::slotExistOutFinished` | `0x1bae1c` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `NetworkMode::on_switchMode_clicked` | `0x1e6540` | code | [`ui_methods_1k_w17.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ui_methods_1k_w17.cpp) |
| `MainWindow::ensureAiliLiveStarted` | `0x4fad0` | code | [`main_window_dbg_w12.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w12.cpp) |
| `MainWindow::setMainNetworkIp` | `0x50558` | code | [`main_window_w13.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w13.cpp) |
| `AppClient::emitRegisterSuccess` | `0x1b6e8c` | code | [`app_client_w7.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w7.cpp) |

## Machines inside this one

- [Cloud registration](app-registration.md): AppClient registers the printer once. It then keeps a registered flag that blocks further attempts until the link is closed. A change of service address forces a new registration.
- [Cloud slicing dialogs](cloud-slicing.md): A model can be sliced in the cloud and printed from there. The main window shows a queue dialog, a progress dialog and a loading dialog in turn, and marks the machine as occupied.
- [Firmware update](update-process.md): UpdateManager checks for new packages, downloads them, compares MD5 sums and runs an install script per package. After two of the errors it keeps waiting until the application restarts.
- [FlashCloud print status](flash-client-status.md): The older FlashCloud client keeps a printer status and a job status. Every change is sent two seconds later. What is sent is the status at that moment, not the one that caused the message.
- [HTTP command polling](http-command-fallback.md): When the MQTT link drops, HttpCmdManager asks the cloud for commands over HTTP. The server sets the poll interval, and the thread stays alive after MQTT returns.
- [Log upload](log-upload.md): On request the printer packs its log files, asks the cloud for a storage address with a signed request, uploads the archive and reports the result.
- [MQTT connection](mqtt-connection.md): MqttManager wraps an MQTT client object. The object is created once credentials exist, subscribes again after every connect, and is stopped only when the client says it is connected.
- [NIM messaging session](nim-session.md): A second message channel uses the NetEase IM service. NimManager starts the SDK once, logs in and watches whether the phone app or a slicer is online. It sends status only when one of them is.
- [Polar Cloud connection](polar-connection.md): The optional Polar Cloud client opens a socket.io connection three seconds after it is asked to. If an old socket does not close, it gives up without a message. After a drop it starts over by itself.
- [Remote command dispatch](app-command-dispatch.md): Commands from the phone app, the slicer or the web arrive as JSON over MQTT or HTTP polling. One parser handles both: each command name leads to one handler, and most handlers end with a fresh status upload.
- [Service address lookup](domain-refresh.md): A background thread keeps the cloud address of this region up to date. It asks every six hours, every 30 seconds while a sign-in code is on the screen, and faster again after errors.

## Open questions and notes

- The older FlashCloud and Polar Cloud clients run beside this path. See flash-client-status and polar-connection.
- AppClient connects its signals in code that is not matched yet. That MQTT and NIM events reach doNimConnected and doConnectLost is read from the handler names and their log texts.
