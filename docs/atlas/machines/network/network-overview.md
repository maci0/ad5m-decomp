# Network connection

Generated from [`data/network/network-overview.json`](../../data/network/network-overview.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Local network and camera](README.md) / [Adventurer 5M firmware](../root/ad5m.md)

The touchscreen application uses one network at a time: Wi-Fi, Ethernet or its own hotspot. The stored printer address decides whether LAN discovery, the LAN server and the cloud clients run.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/network-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 1 (overview) | 7 | 26 | `m_wifiVal, the network type of the main window` |

![State diagram: Network connection](../../svg/network/network-overview.svg)

```mermaid
stateDiagram-v2
    state "No network" as s0
    state "Joining Wi-Fi" as s1
    state "Wi-Fi" as s2
    state "Waiting for Ethernet" as s3
    state "Ethernet" as s4
    state "Starting hotspot" as s5
    state "Hotspot" as s6
    [*] --> s0
    s0 --> s1: wifi-on
    s3 --> s1: wifi-on
    s4 --> s1: wifi-on
    s6 --> s1: wifi-on
    s1 --> s0: wifi-off
    s2 --> s0: wifi-off
    s1 --> s2: wifi-connected
    s1 --> s1: wifi-failed
    s2 --> s1: wifi-lost
    s0 --> s3: ethernet-on
    s1 --> s3: ethernet-on
    s2 --> s3: ethernet-on
    s6 --> s3: ethernet-on
    s3 --> s4: ethernet-address
    s3 --> s0: ethernet-off
    s4 --> s0: ethernet-off
    s4 --> s3: cable-out
    s2 --> s2: cable-out
    s0 --> s5: hotspot-on
    s1 --> s5: hotspot-on
    s2 --> s5: hotspot-on
    s4 --> s5: hotspot-on
    s3 --> s5: hotspot-on
    s5 --> s6: hotspot-up
    s6 --> s0: hotspot-off
    s5 --> s0: hotspot-off
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| No network | `0` | initial | No interface is in use and the address is empty. |  |
| Joining Wi-Fi | `0` | normal | The radio runs as a station and looks for a known network. | [Wi-Fi radio mode](wifi-radio-mode.md) |
| Wi-Fi | `1` | normal | The printer is part of a Wi-Fi network. | [Internet check on Wi-Fi](wifi-internet-monitor.md) |
| Waiting for Ethernet | `0 or 2` | normal | The printer asks for an address on the wired interface. | [Ethernet connection](ethernet-connect.md) |
| Ethernet | `2` | normal | The wired interface has an address and the network services run. | [Start of network services](network-services-start.md) |
| Starting hotspot |  | normal | A thread turns the radio into an access point. |  |
| Hotspot | `3` | normal | Other devices connect straight to the printer. There is no internet. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No network | wifi-on |  | Joining Wi-Fi | Hotspot and Ethernet are switched off in the settings and the radio starts. | `netType = 0`<br>`hasAddress = 0`<br>`cloudAllowed = 0` |  | [`guider_wifi_w4.cpp:388`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp#L388) |
| 1 | Waiting for Ethernet | wifi-on |  | Joining Wi-Fi | Ethernet is switched off in the settings and the radio starts. | `netType = 0`<br>`hasAddress = 0`<br>`cloudAllowed = 0` |  | [`guider_wifi_w4.cpp:388`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp#L388) |
| 2 | Ethernet | wifi-on |  | Joining Wi-Fi | Ethernet is switched off in the settings, its address is dropped and the radio starts. | `netType = 0`<br>`hasAddress = 0`<br>`cloudAllowed = 0` |  | [`guider_wifi_w4.cpp:388`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp#L388) |
| 3 | Hotspot | wifi-on |  | Joining Wi-Fi | The hotspot ends and the radio starts as a station. | `netType = 0`<br>`hasAddress = 0`<br>`cloudAllowed = 0` |  | [`guider_wifi_w4.cpp:388`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp#L388) |
| 4 | Joining Wi-Fi | wifi-off |  | No network | The radio stops and the list of networks disappears. |  |  | [`guider_wifi_w4.cpp:368`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp#L368) |
| 5 | Wi-Fi | wifi-off |  | No network | The address is cleared, which also closes the cloud links, and the radio stops. | `netType = 0`<br>`hasAddress = 0`<br>`cloudAllowed = 0` |  | [`guider_wifi_w4.cpp:368`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp#L368) |
| 6 | Joining Wi-Fi | wifi-connected |  | Wi-Fi | Three seconds after the radio joined, the application learns about it. | `netType = 1`<br>`hasAddress = 1`<br>`cloudAllowed = 1` |  | [`wifi_ns_w12.cpp:174`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w12.cpp#L174) |
| 7 | Joining Wi-Fi | wifi-failed |  | Joining Wi-Fi | The screen shows that the printer could not join. The radio keeps running. |  |  | [`small_fp_b_w31.cpp:299`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_fp_b_w31.cpp#L299) |
| 8 | Wi-Fi | wifi-lost |  | Joining Wi-Fi | The address is cleared and the services stop. The screen shows no connection. | `netType = 0`<br>`hasAddress = 0`<br>`cloudAllowed = 0` |  | [`main_window_dbg_w12.cpp:262`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w12.cpp#L262) |
| 9 | No network | ethernet-on |  | Waiting for Ethernet | Wi-Fi and hotspot are stopped and the printer asks for a wired address. |  |  | [`ff_batch11_dialogs.cpp:1388`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L1388) |
| 10 | Joining Wi-Fi | ethernet-on |  | Waiting for Ethernet | Wi-Fi is stopped and the printer asks for a wired address. |  |  | [`ff_batch11_dialogs.cpp:1388`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L1388) |
| 11 | Wi-Fi | ethernet-on |  | Waiting for Ethernet | Wi-Fi is stopped, its address is dropped and the printer asks for a wired one. | `netType = 0`<br>`hasAddress = 0`<br>`cloudAllowed = 0` |  | [`ff_batch11_dialogs.cpp:1388`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L1388) |
| 12 | Hotspot | ethernet-on |  | Waiting for Ethernet | The hotspot is stopped and the printer asks for a wired address. | `netType = 0`<br>`hasAddress = 0`<br>`cloudAllowed = 0` |  | [`ff_batch11_dialogs.cpp:1388`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L1388) |
| 13 | Waiting for Ethernet | ethernet-address |  | Ethernet | The wired interface has an address. LAN and cloud services start. | `netType = 2`<br>`hasAddress = 1`<br>`cloudAllowed = 1` | `network-services-start` | [`main_window_w27.cpp:542`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w27.cpp#L542) |
| 14 | Waiting for Ethernet | ethernet-off |  | No network | The request for an address is stopped. | `netType = 0`<br>`hasAddress = 0` |  | [`ff_batch11_dialogs.cpp:1371`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L1371) |
| 15 | Ethernet | ethernet-off |  | No network | The wired address is dropped and the services stop. | `netType = 0`<br>`hasAddress = 0`<br>`cloudAllowed = 0` |  | [`ff_batch11_dialogs.cpp:1371`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L1371) |
| 16 | Ethernet | cable-out |  | Waiting for Ethernet | The address is cleared. The network type stays Ethernet, so discovery starts again instead of stopping. | `hasAddress = 0`<br>`cloudAllowed = 0` | `lan-discovery` | [`main_window_dbg_w13.cpp:584`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w13.cpp#L584) |
| 17 | Wi-Fi | cable-out |  | Wi-Fi | The printer clears its address although it uses Wi-Fi. The cloud links close, and the radio stays connected. | `hasAddress = 0`<br>`cloudAllowed = 0` |  | [`main_window_dbg_w13.cpp:584`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w13.cpp#L584) |
| 18 | No network | hotspot-on |  | Starting hotspot | A thread starts the access point. The settings page locks its input fields. |  |  | [`network_hot_w50.cpp:161`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/network_hot_w50.cpp#L161) |
| 19 | Joining Wi-Fi | hotspot-on |  | Starting hotspot | The radio changes from station to access point. |  |  | [`network_hot_w50.cpp:161`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/network_hot_w50.cpp#L161) |
| 20 | Wi-Fi | hotspot-on |  | Starting hotspot | The printer leaves its Wi-Fi network and opens its own. | `netType = 0`<br>`hasAddress = 0`<br>`cloudAllowed = 0` |  | [`network_hot_w50.cpp:161`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/network_hot_w50.cpp#L161) |
| 21 | Ethernet | hotspot-on |  | Starting hotspot | The printer stops using Ethernet and opens its own network. | `netType = 0`<br>`hasAddress = 0`<br>`cloudAllowed = 0` |  | [`network_hot_w50.cpp:161`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/network_hot_w50.cpp#L161) |
| 22 | Waiting for Ethernet | hotspot-on |  | Starting hotspot | The printer stops waiting for Ethernet and opens its own network. | `netType = 0` |  | [`network_hot_w50.cpp:161`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/network_hot_w50.cpp#L161) |
| 23 | Starting hotspot | hotspot-up |  | Hotspot | The printer has its fixed hotspot address. The LAN server starts and the cloud links stay closed. | `netType = 3`<br>`hasAddress = 1`<br>`cloudAllowed = 0` |  | [`network_hot_w5.cpp:158`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/network_hot_w5.cpp#L158) |
| 24 | Hotspot | hotspot-off |  | No network | The access point stops and the address is cleared. | `netType = 0`<br>`hasAddress = 0` |  | [`network_hot_w5.cpp:168`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/network_hot_w5.cpp#L168) |
| 25 | Starting hotspot | hotspot-off |  | No network | The start thread is stopped, then the access point. |  |  | [`network_hot_w5.cpp:174`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/network_hot_w5.cpp#L174) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `wifi-on` | Wi-Fi on | The user turns on Wi-Fi. |
| `wifi-off` | Wi-Fi off | The user turns off Wi-Fi. |
| `wifi-connected` | Wi-Fi connected | The Wi-Fi code reports that it joined a network. |
| `wifi-failed` | Join failed | The Wi-Fi code reports that it could not join the network. |
| `wifi-lost` | Wi-Fi lost | The Wi-Fi code reports that the connection ended. |
| `ethernet-on` | Ethernet on | The user turns on Ethernet. |
| `ethernet-off` | Ethernet off | The user turns off Ethernet. |
| `ethernet-address` | Ethernet address | The wired interface got an address. |
| `cable-out` | Cable out | The network cable is pulled. |
| `hotspot-on` | Hotspot on | The user turns on the printer hotspot. |
| `hotspot-up` | Hotspot up | The thread that starts the hotspot has finished. |
| `hotspot-off` | Hotspot off | The user turns off the printer hotspot. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `netType` | output | int | 0 | 0 = none, 1 = Wi-Fi, 2 = Ethernet, 3 = hotspot, 4 = also treated as Ethernet, setter not found | Network type kept by the main window. |
| `hasAddress` | output | bool | 0 |  | The main window stores an address. The LAN server needs one. |
| `cloudAllowed` | output | bool | 0 |  | The address belongs to a network with a way out, so the cloud links may run. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `GuiderWifi::on_switchWifi_clicked` | `0x23883c` | code | [`guider_wifi_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/guider_wifi_w4.cpp) |
| `WIFINAMESPACE::Wifi::send_evt_wificonnect_success` | `0xd5fcc` | code | [`wifi_ns_w12.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w12.cpp) |
| `MainWindow::connectWifiFailed` | `0x4bb60` | code | [`small_fp_b_w31.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_fp_b_w31.cpp) |
| `MainWindow::connectWifiDisconnect` | `0x51358` | code | [`main_window_dbg_w12.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w12.cpp) |
| `NetworkEth::on_switchEth_clicked` | `0x10ba64` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `MainWindow::connectEthSuccess` | `0x52fa8` | code | [`main_window_w27.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w27.cpp) |
| `MainWindow::slot_ethNotifyEvent` | `0x553a0` | code | [`main_window_dbg_w13.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w13.cpp) |
| `NetworkHot::on_switchHot_clicked` | `0x10f7c8` | code | [`network_hot_w50.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/network_hot_w50.cpp) |
| `NetworkHot::doApThreadEnd` | `0x10d9a0` | code | [`network_hot_w5.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/network_hot_w5.cpp) |
| `NetworkHot::closeHotspot` | `0x10e8d4` | code | [`network_hot_w5.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/network_hot_w5.cpp) |
| `MainWindow::setMainNetworkIp` | `0x50558` | code | [`main_window_w13.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w13.cpp) |
| `MainWindow::setNetworkType` | `0x461ac` | code | [`main_window.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window.cpp) |
| `NetworkStatic::doCloseStaticSetting` | `0x112ff4` | code | [`netstatic_guider_w52.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/netstatic_guider_w52.cpp) |
| `-` | `0x10d5c8` | code | [`ff_batch7_controllers.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_controllers.cpp) |

## Machines inside this one

- [Camera on and off](camera-pipeline.md): Opening and closing the camera runs in a separate thread. Every five seconds the application takes a still picture, and ten failures in a row make it close and open the camera again.
- [Ethernet connection](ethernet-connect.md): After Ethernet is switched on, the application starts a DHCP client and checks the address once a second. It gives up after 49 checks. A cable check reads the link state every second.
- [LAN HTTP server](orca-server.md): OrcaSlicer controls the printer through an HTTP server inside the application. It restarts one second after every address change and accepts requests only in LAN-only mode, with serial number and access code.
- [LAN control session](lan-tcp-control.md): FlashPrint and older tools talk to the printer over plain TCP with G and M codes. M601 takes control, M602 releases it, and 12 seconds without a command end the session.
- [LAN discovery](lan-discovery.md): The printer answers search requests from slicers on the local network. The service opens a multicast and a broadcast socket and runs one thread, and a failed start can block the next one.
- [Start of network services](network-services-start.md): Once a network has an address, the application starts the clock sync, the older FlashCloud client, Polar Cloud and the FlashForge cloud in this order. A failure in the second step skips the rest.
- [Wi-Fi radio mode](wifi-radio-mode.md): The Wifi class runs the radio either as a station or as an access point. It does so by calling shell commands, and it remembers the mode in two flags.

## Findings

- Pulling an unused Ethernet cable clears the printer address even while Wi-Fi is in use, because the cable check runs every second and does not look at the network type.

## Open questions and notes

- The handlers for a joined Wi-Fi network (connectWifiSuccess) and for opening the hotspot (openHotspot) are not matched. That they set type 1 and drop the old address is read from the code around them.
- The Wi-Fi switch is taken from the first-start guide. The switch in the network settings has no matched body yet.
