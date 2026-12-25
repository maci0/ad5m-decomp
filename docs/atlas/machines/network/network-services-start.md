# Start of network services

Generated from [`data/network/network-services-start.json`](../../data/network/network-services-start.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Local network and camera](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Network connection](network-overview.md)

Once a network has an address, the application starts the clock sync, the older FlashCloud client, Polar Cloud and the FlashForge cloud in this order. A failure in the second step skips the rest.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/network-services-start)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (feature) | 8 | 15 |  |

![State diagram: Start of network services](../../svg/network/network-services-start.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "FlashCloud step" as s1
    state "Polar Cloud step" as s2
    state "FlashForge cloud step" as s3
    state "Running" as s4
    state "Running, LAN only" as s5
    state "Cut short" as s6
    state "Deleted object used" as s7
    state "any state" as any_state
    [*] --> s0
    any_state --> any_state: network-up [!hasAddress]
    any_state --> s1: network-up
    s1 --> s7: [flashCloud && deletedClient]
    s1 --> s6: [flashCloud && !flashStarts]
    s1 --> s2: [flashCloud]
    s1 --> s2
    s2 --> s3: [polarCloud]
    s2 --> s3
    s3 --> s5: [lanMode]
    s3 --> s4
    any_state --> s0: network-down
    s0 --> s0: lan-mode-on
    any_state --> s5: lan-mode-on [!lanMode]
    s0 --> s0: lan-mode-off [lanMode]
    any_state --> s4: lan-mode-off [lanMode]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No cloud client runs. |  |
| FlashCloud step |  | choice | The older cloud client is started if it is enabled. |  |
| Polar Cloud step |  | choice | Polar Cloud is started if it is enabled. |  |
| FlashForge cloud step |  | choice | The FlashForge cloud is started unless LAN-only mode is on. |  |
| Running |  | normal | All enabled clients were started. |  |
| Running, LAN only |  | normal | The FlashForge cloud was left out. |  |
| Cut short |  | normal | The FlashCloud client failed, so the later steps never ran. |  |
| Deleted object used |  | final | The application calls a client that no longer exists. What follows is undefined. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | network-up | `!hasAddress` | same state | There is no address after all, so nothing starts. |  |  | [`main_window_methods_w4.cpp:855`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L855) |
| 1 | any state | network-up |  | FlashCloud step | The clock is set from the network, once per run of the application. | `clockSync = 1` |  | [`main_window_methods_w4.cpp:858`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L858) |
| 2 | FlashCloud step | automatic | `flashCloud && deletedClient` | Deleted object used | The client was deleted on an earlier attempt and is called again. |  |  | [`main_window_methods_w4.cpp:860`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L860) |
| 3 | FlashCloud step | automatic | `flashCloud && !flashStarts` | Cut short | The client failed and is deleted. Polar Cloud and the FlashForge cloud are not started. | `deletedClient = 1` |  | [`main_window_methods_w4.cpp:862`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L862) |
| 4 | FlashCloud step | automatic | `flashCloud` | Polar Cloud step | The FlashCloud client runs. |  | `flash-client-status` | [`main_window_methods_w4.cpp:860`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L860) |
| 5 | FlashCloud step | automatic |  | Polar Cloud step | FlashCloud is off and is skipped. |  |  | [`main_window_methods_w4.cpp:859`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L859) |
| 6 | Polar Cloud step | automatic | `polarCloud` | FlashForge cloud step | Polar Cloud starts, and seven of its signals are connected to the main window. | `signalSets = min(signalSets + 1, 99)` | `polar-connection` | [`main_window_methods_w4.cpp:867`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L867) |
| 7 | Polar Cloud step | automatic |  | FlashForge cloud step | Polar Cloud is off. Its signals are connected all the same. | `signalSets = min(signalSets + 1, 99)` |  | [`main_window_methods_w4.cpp:869`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L869) |
| 8 | FlashForge cloud step | automatic | `lanMode` | Running, LAN only | LAN-only mode is on, so the FlashForge cloud stays off. |  |  | [`main_window_methods_w4.cpp:876`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L876) |
| 9 | FlashForge cloud step | automatic |  | Running | The printer registers with the FlashForge cloud. |  | `app-registration` | [`main_window_methods_w4.cpp:884`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L884) |
| 10 | any state | network-down |  | Idle | The FlashForge cloud links are closed. This function does not stop the other two clients. |  |  | [`main_window_w13.cpp:221`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w13.cpp#L221) |
| 11 | Idle | lan-mode-on |  | Idle | The screen asks for a network connection. LAN-only mode stays off. |  |  | [`ui_methods_1k_w17.cpp:187`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ui_methods_1k_w17.cpp#L187) |
| 12 | any state | lan-mode-on | `!lanMode` | Running, LAN only | The FlashForge cloud links are closed and the LAN HTTP server restarts. | `lanMode = 1` | `orca-server` | [`ui_methods_1k_w17.cpp:197`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ui_methods_1k_w17.cpp#L197) |
| 13 | Idle | lan-mode-off | `lanMode` | Idle | The setting is changed. The cloud follows once a network is up. | `lanMode = 0` |  | [`ui_methods_1k_w17.cpp:178`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ui_methods_1k_w17.cpp#L178) |
| 14 | any state | lan-mode-off | `lanMode` | Running | The printer registers with the FlashForge cloud again. | `lanMode = 0` | `app-registration` | [`ui_methods_1k_w17.cpp:183`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ui_methods_1k_w17.cpp#L183) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `network-up` | Network up | An address was found and connectNetworkDo runs. |
| `network-down` | Network down | The printer address is cleared. |
| `lan-mode-on` | LAN-only on | The user turns on LAN-only mode. |
| `lan-mode-off` | LAN-only off | The user turns off LAN-only mode. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `hasAddress` | input | bool | 1 |  | The main window has a printer address. |
| `flashCloud` | input | bool | 1 |  | FlashCloud is enabled in the settings file. |
| `flashStarts` | input | bool | 1 |  | The FlashCloud client starts without an error. |
| `polarCloud` | input | bool | 0 |  | Polar Cloud is enabled in the settings file. |
| `lanMode` | internal | bool | 0 |  | LAN-only mode is on. |
| `clockSync` | output | bool | 0 |  | The clock was set from the network once in this run. |
| `deletedClient` | internal | bool | 0 |  | The FlashCloud client was deleted, but the pointer to it is still stored. |
| `signalSets` | output | int | 0 | 0 to 99 | Sets of Polar Cloud signals connected to the main window. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `MainWindow::connectNetworkDo` | `0x52d8c` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `MainWindow::setMainNetworkIp` | `0x50558` | code | [`main_window_w13.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w13.cpp) |
| `NetworkMode::on_switchMode_clicked` | `0x1e6540` | code | [`ui_methods_1k_w17.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ui_methods_1k_w17.cpp) |
| `MainWindow::startNtpSyncAfterNetwork` | `0x4f3cc` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::ensureAiliLiveStarted` | `0x4fad0` | code | [`main_window_dbg_w12.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w12.cpp) |
| `MainWindow::mainCloseAppClient` | `0x50468` | code | [`main_window_w8.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w8.cpp) |

## Findings

- After a failed start the pointer to the deleted FlashCloud client is used again on the next network start.
- The Polar Cloud signals are connected again on every network start and never disconnected here, so one signal can run its handler several times.

## Open questions and notes

- With LAN-only mode off and no network, the switch still asks for a registration. It has nothing to work with until an address exists.
