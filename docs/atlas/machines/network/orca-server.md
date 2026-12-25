# LAN HTTP server

Generated from [`data/network/orca-server.json`](../../data/network/orca-server.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Local network and camera](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Network connection](network-overview.md)

OrcaSlicer controls the printer through an HTTP server inside the application. The server restarts one second after every address change. It accepts requests only in LAN-only mode, with serial number and access code.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/orca-server)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (feature) | 4 | 19 | `m_orcaServer` |

![State diagram: LAN HTTP server](../../svg/network/orca-server.svg)

```mermaid
stateDiagram-v2
    state "Down" as s0
    state "Restarting" as s1
    state "Listening" as s2
    state "Check request" as s3
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: address
    s1 --> s1: address
    s2 --> s1: address
    s0 --> s1: lan-mode-on
    s1 --> s1: lan-mode-on
    s2 --> s1: lan-mode-on
    s1 --> s2: one-second [hasAddress]
    s1 --> s1: one-second [planned ＞ 1]
    s1 --> s0: one-second
    s2 --> s2: one-second [planned ＞ 0 && hasAddress]
    s2 --> s2: one-second [planned ＞ 0]
    s2 --> s3: request
    s3 --> s2: [!lanMode]
    s3 --> s2: [!jsonOk]
    s3 --> s2: [!serialOk]
    s3 --> s2: [!codeOk]
    s3 --> s2
    s2 --> s2: lan-mode-off
    any_state --> any_state: lan-mode-off
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Down |  | initial | No server runs. |  |
| Restarting |  | normal | The old server is gone and a new one follows within a second. |  |
| Listening |  | normal | The server waits for requests from the local network. |  |
| Check request |  | choice | The server checks the request before it answers. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Down | address |  | Restarting | A server start is planned. | `planned = min(planned + 1, 9)` |  | [`ff_batch11_mainwindow.cpp:1391`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1391) |
| 1 | Restarting | address |  | Restarting | No server exists yet, so a second start is planned beside the first. | `planned = min(planned + 1, 9)` |  | [`ff_batch11_mainwindow.cpp:1391`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1391) |
| 2 | Listening | address |  | Restarting | The server is stopped and deleted, even if the address is the same as before. | `servers--`<br>`planned = min(planned + 1, 9)` |  | [`ff_batch11_mainwindow.cpp:1386`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1386) |
| 3 | Down | lan-mode-on |  | Restarting | A server start is planned. | `lanMode = 1`<br>`planned = min(planned + 1, 9)` |  | [`ui_methods_1k_w17.cpp:198`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ui_methods_1k_w17.cpp#L198) |
| 4 | Restarting | lan-mode-on |  | Restarting | Another server start is planned. | `lanMode = 1`<br>`planned = min(planned + 1, 9)` |  | [`ui_methods_1k_w17.cpp:198`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ui_methods_1k_w17.cpp#L198) |
| 5 | Listening | lan-mode-on |  | Restarting | The server is replaced by one that accepts requests. | `lanMode = 1`<br>`servers--`<br>`planned = min(planned + 1, 9)` |  | [`ff_batch11_mainwindow.cpp:1386`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1386) |
| 6 | Restarting | one-second | `hasAddress` | Listening | A new server object is created and its thread starts to listen. | `planned--`<br>`servers = min(servers + 1, 9)` |  | [`main_window_w23.cpp:224`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w23.cpp#L224) |
| 7 | Restarting | one-second | `planned > 1` | Restarting | The address is gone, so this start does nothing. Another one is still planned. | `planned--` |  | [`main_window_w23.cpp:219`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w23.cpp#L219) |
| 8 | Restarting | one-second |  | Down | The address is gone, so no server is created. | `planned--` |  | [`main_window_w23.cpp:219`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w23.cpp#L219) |
| 9 | Listening | one-second | `planned > 0 && hasAddress` | Listening | A second planned start runs. Its server replaces the pointer to the first one, which is never deleted. | `planned--`<br>`servers = min(servers + 1, 9)` |  | [`main_window_w23.cpp:220`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w23.cpp#L220) |
| 10 | Listening | one-second | `planned > 0` | Listening | The address is gone, so this start does nothing. | `planned--` |  | [`main_window_w23.cpp:219`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w23.cpp#L219) |
| 11 | Listening | request |  | Check request | The request is checked first. |  |  | [`orca_server_w4.cpp:531`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/orca_server_w4.cpp#L531) |
| 12 | Check request | automatic | `!lanMode` | Listening | LAN-only mode is off. The server refuses all such requests. | `answer = 2` |  | [`firmwareexe-orcaserver-lan-api.md:33`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-orcaserver-lan-api.md#L33) |
| 13 | Check request | automatic | `!jsonOk` | Listening | The body cannot be read, so the slicer gets an error. | `answer = 3` |  | [`firmwareexe-orcaserver-lan-api.md:34`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-orcaserver-lan-api.md#L34) |
| 14 | Check request | automatic | `!serialOk` | Listening | The serial number belongs to another printer. | `answer = 4` |  | [`firmwareexe-orcaserver-lan-api.md:35`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-orcaserver-lan-api.md#L35) |
| 15 | Check request | automatic | `!codeOk` | Listening | The access code is wrong. | `answer = 5` |  | [`firmwareexe-orcaserver-lan-api.md:37`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-orcaserver-lan-api.md#L37) |
| 16 | Check request | automatic |  | Listening | The slicer learns that nozzle, bed, light and fans can be controlled, but the chamber heater cannot. | `answer = 1` |  | [`orca_server_w4.cpp:552`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/orca_server_w4.cpp#L552) |
| 17 | Listening | lan-mode-off |  | Listening | The server keeps running and answers with an error from now on. | `lanMode = 0` |  | [`ff_batch11_mainwindow.cpp:1441`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1441) |
| 18 | any state | lan-mode-off |  | same state | No server object exists. Only the setting changes. | `lanMode = 0` |  | [`ff_batch11_mainwindow.cpp:1443`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1443) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `address` | Address set | The main window stores a printer address, new or unchanged. |
| `one-second` | 1 s passes | The delay of one planned start ends. |
| `request` | Capability request | A slicer asks what this printer can control. |
| `lan-mode-on` | LAN-only on | The user turns on LAN-only mode while a network is up. |
| `lan-mode-off` | LAN-only off | The user turns off LAN-only mode. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `hasAddress` | input | bool | 1 |  | The printer still has an address when the delayed start runs. |
| `jsonOk` | input | bool | 1 |  | The request body is valid JSON. |
| `serialOk` | input | bool | 1 |  | The request carries the serial number of this printer. |
| `codeOk` | input | bool | 1 |  | The request carries the LAN access code. |
| `lanMode` | internal | bool | 0 |  | LAN-only mode is on. |
| `planned` | internal | int | 0 | 0 to 9 | Delayed starts that have not run yet. |
| `servers` | output | int | 0 | 0 to 9 | Server objects that exist. |
| `answer` | output | int | 0 | 0 = none, 1 = Success, 2 = Lan mode error, 3 = unreadable request, 4 = SN is different, 5 = Access code is different | Answer to the last request. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `MainWindow::startOrcaServerAlwayOpen` | `0x4dd30` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `NetworkMode::on_switchMode_clicked` | `0x1e6540` | code | [`ui_methods_1k_w17.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ui_methods_1k_w17.cpp) |
| `MainWindow::doStartOrcaServer` | `0x4e2b0` | code | [`main_window_w23.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w23.cpp) |
| `OrcaServer::request_product` | `0x1ec3b0` | code | [`orca_server_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/orca_server_w4.cpp) |
| `MainWindow::stopOrcaServer` | `0x4e5c8` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `OrcaServer::stopServer` | `0x1e8d54` | code | [`orca_server_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/orca_server_w4.cpp) |
| `OrcaServer::startOrcaServer` | `0x1e8e88` | code | [`orca_server_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/orca_server_w4.cpp) |
| `orcaListenThread` | `0x1e9944` | code | [`orca_server_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/orca_server_w4.cpp) |
| `MainWindow::setMainNetworkIp` | `0x50558` | code | [`main_window_w13.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w13.cpp) |
| `OrcaServer LAN API` |  | verified notes | [`firmwareexe-orcaserver-lan-api.md`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-orcaserver-lan-api.md) |

## Findings

- The function named stopOrcaServer does not stop the server.
- Serial number and access code are the only protection, and the connection is not encrypted.

## Open questions and notes

- The function that checks requests (check_sn_access) is not matched. Its steps come from the documented API. The exact answer to unreadable JSON is not documented.
- The capability request stands for all requests that use this check.
- Whether two server objects can listen on the same port at once was not tested.
