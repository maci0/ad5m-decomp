# Wi-Fi radio mode

Generated from [`data/network/wifi-radio-mode.json`](../../data/network/wifi-radio-mode.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Local network and camera](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Network connection](network-overview.md)

The Wifi class runs the radio either as a station or as an access point. It does so by calling shell commands, and it remembers the mode in two flags.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/wifi-radio-mode)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 3 | 16 | `m_wifiStaRunning, m_wifiApRunning` |

![State diagram: Wi-Fi radio mode](../../svg/network/wifi-radio-mode.svg)

```mermaid
stateDiagram-v2
    state "Off" as s0
    state "Station" as s1
    state "Access point" as s2
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: station [!threadStarts]
    s0 --> s1: station
    s1 --> s1: station
    s2 --> s0: station [!threadStarts]
    s2 --> s1: station
    s0 --> s2: access-point
    s1 --> s2: access-point
    s2 --> s2: access-point
    s1 --> s0: stop
    any_state --> any_state: stop
    s2 --> s0: hotspot-stop
    any_state --> any_state: scan [!scanOk]
    any_state --> any_state: scan [!supplicant]
    any_state --> any_state: scan
    s1 --> s1: dhcp-start
    any_state --> any_state: thirty-seconds [dhcpWatch]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Off | `m_wifiStaRunning = 0, m_wifiApRunning = 0` | initial | Neither mode is active. |  |
| Station | `m_wifiStaRunning = 1` | normal | The radio looks for networks and joins them. |  |
| Access point | `m_wifiApRunning = 1` | normal | The radio offers its own network. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Off | station | `!threadStarts` | Off | The monitor thread could not be created. wpa_supplicant runs, but the radio still counts as off. | `supplicant = 1`<br>returns `false` |  | [`wifi_ns_w4.cpp:438`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L438) |
| 1 | Off | station |  | Station | The wired address is dropped, wpa_supplicant starts and a monitor thread watches the connection. | `supplicant = 1`<br>returns `true` |  | [`wifi_ns_w4.cpp:445`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L445) |
| 2 | Station | station |  | Station | The radio already runs as a station, so nothing happens. | returns `true` |  | [`wifi_ns_w4.cpp:415`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L415) |
| 3 | Access point | station | `!threadStarts` | Off | The hotspot is closed, but the monitor thread could not be created. | `supplicant = 1`<br>returns `false` |  | [`wifi_ns_w4.cpp:438`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L438) |
| 4 | Access point | station |  | Station | The hotspot is closed first, then the radio starts as a station. | `supplicant = 1`<br>returns `true` |  | [`wifi_ns_w4.cpp:418`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L418) |
| 5 | Off | access-point |  | Access point | The printer gives itself a fixed address and starts a DHCP server and the access point. | returns `true` |  | [`wifi_ns_w4.cpp:252`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L252) |
| 6 | Station | access-point |  | Access point | The station mode is stopped first, then the access point starts. | `supplicant = 0`<br>returns `true` |  | [`wifi_ns_w4.cpp:238`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L238) |
| 7 | Access point | access-point |  | Access point | The access point already runs, so nothing happens. | returns `true` |  | [`wifi_ns_w4.cpp:236`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L236) |
| 8 | Station | stop |  | Off | The monitor thread and the Wi-Fi processes are ended. | `supplicant = 0`<br>returns `true` |  | [`wifi_stastop_w47.cpp:77`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_stastop_w47.cpp#L77) |
| 9 | any state | stop |  | same state | The station mode is not active, so nothing is stopped. | returns `true` |  | [`wifi_stastop_w47.cpp:66`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_stastop_w47.cpp#L66) |
| 10 | Access point | hotspot-stop |  | Off | The hotspot page closes the access point. |  |  | [`network_hot_w5.cpp:175`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/network_hot_w5.cpp#L175) |
| 11 | any state | scan | `!scanOk` | same state | The scan failed. The page gets -1 and shows no networks. | `supplicant = 1`<br>returns `-1` |  | [`wifi_ns_w4.cpp:595`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L595) |
| 12 | any state | scan | `!supplicant` | same state | wpa_supplicant does not run, so the scan starts it. The mode flags stay as they are. | `supplicant = 1`<br>returns `0` |  | [`wifi_ns_w4.cpp:589`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L589) |
| 13 | any state | scan |  | same state | The page gets the number of networks and fills its list. | returns `0` |  | [`wifi_ns_w4.cpp:598`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L598) |
| 14 | Station | dhcp-start |  | Station | The 30-second watch starts beside the address request. | `dhcpWatch = 1` |  | [`wifi_ns_w12.cpp:131`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w12.cpp#L131) |
| 15 | any state | thirty-seconds | `dhcpWatch` | same state | The watch ends every running address request, on Wi-Fi and Ethernet alike. | `dhcpWatch = 0` |  | [`wifi_ns_w12.cpp:140`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w12.cpp#L140) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `station` | Station mode | The application wants to join Wi-Fi networks. |
| `access-point` | Access point | The application wants to open the printer hotspot. |
| `stop` | Wi-Fi stop | The application turns the station mode off. |
| `hotspot-stop` | Hotspot stop | The application closes the hotspot. |
| `scan` | Scan | A settings page asks for the list of networks. |
| `dhcp-start` | Address request | The Wi-Fi code asks the network for an address. |
| `thirty-seconds` | 30 s | The time limit for the address request passes. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `threadStarts` | input | bool | 1 |  | The system can create the Wi-Fi monitor thread. |
| `scanOk` | input | bool | 1 |  | The scan returns a list of networks. |
| `supplicant` | internal | bool | 0 |  | The process wpa_supplicant runs. |
| `dhcpWatch` | internal | bool | 0 |  | The 30-second watch over the address request is running. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `WIFINAMESPACE::Wifi::wifiStaStart` | `0xd81c4` | code | [`wifi_ns_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp) |
| `WIFINAMESPACE::Wifi::wifiApStart` | `0xd472c` | code | [`wifi_ns_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp) |
| `WIFINAMESPACE::Wifi::wifiStaStop` | `0xd453c` | code | [`wifi_stastop_w47.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_stastop_w47.cpp) |
| `NetworkHot::closeHotspot` | `0x10e8d4` | code | [`network_hot_w5.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/network_hot_w5.cpp) |
| `WIFINAMESPACE::Wifi::scan` | `0xdb41c` | code | [`wifi_ns_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp) |
| `WIFINAMESPACE::Wifi::send_evt_delay_start` | `0xd628c` | code | [`wifi_ns_w12.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w12.cpp) |
| `WIFINAMESPACE::Wifi::slt_dhcp_check` | `0xd3fe4` | code | [`wifi_ns_w12.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w12.cpp) |
| `WIFINAMESPACE::Wifi::Wifi` | `0xd3d9c` | code | [`wifi_ns_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp) |
| `WIFINAMESPACE::Wifi::wifiAutoConnect` | `0xd7060` | code | [`wifi_ns_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp) |

## Machines inside this one

- [Internet check on Wi-Fi](wifi-internet-monitor.md): While Wi-Fi is on, a thread sends two pings every ten seconds and tells the screen when internet access changes. After the first success it also adapts the radio region to the country of the printer.

## Findings

- The monitor thread is detached when it starts and joined when it stops, which POSIX leaves undefined.
- The scan starts wpa_supplicant even while the hotspot uses the radio.

## Open questions and notes

- The code that joins a chosen network and starts the address request is not matched. It may stop the 30-second watch once an address arrived.
- wifiApStop is not matched either, so its commands are not described.
