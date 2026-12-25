# Internet check on Wi-Fi

Generated from [`data/network/wifi-internet-monitor.json`](../../data/network/wifi-internet-monitor.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Local network and camera](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Network connection](network-overview.md) / [Wi-Fi radio mode](wifi-radio-mode.md)

While Wi-Fi is on, a thread sends two pings every ten seconds and tells the screen when internet access changes. After the first success it also adapts the radio region to the country of the printer.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/wifi-internet-monitor)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (component) | 5 | 14 | `m_44, m_45, m_46` |

![State diagram: Internet check on Wi-Fi](../../svg/network/wifi-internet-monitor.svg)

```mermaid
stateDiagram-v2
    state "Not started" as s0
    state "Look at Wi-Fi" as s1
    state "Compare result" as s2
    state "Region check" as s3
    state "Sleeping" as s4
    [*] --> s0
    s0 --> s0: start [!threadStarts]
    s0 --> s1: start
    s4 --> s4: start
    s4 --> s1: ten-seconds
    s1 --> s4: [!stationOn]
    s1 --> s4: [!joined]
    s1 --> s2
    s2 --> s3: [firstRound || noNetIcon == online]
    s2 --> s3
    s3 --> s4: [!online || countryDone]
    s3 --> s4: [lookup == 0]
    s3 --> s4: [lookup == 1]
    s3 --> s4: [regionSet]
    s3 --> s4
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Not started |  | initial | The monitor thread does not exist. |  |
| Look at Wi-Fi |  | choice | The thread checks whether there is a connection to test. |  |
| Compare result |  | choice | The thread compares this result with the last one. |  |
| Region check |  | choice | The thread decides whether the radio region needs a look. |  |
| Sleeping |  | normal | The thread waits ten seconds. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not started | start | `!threadStarts` | Not started | The thread could not be created. The next start request tries again. |  |  | [`wifi_ns_w4.cpp:501`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L501) |
| 1 | Not started | start |  | Look at Wi-Fi | The thread starts and stays for the life of the application. |  |  | [`wifi_ns_w4.cpp:503`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L503) |
| 2 | Sleeping | start |  | Sleeping | The thread already runs, so the request is ignored. |  |  | [`wifi_ns_w4.cpp:494`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L494) |
| 3 | Sleeping | ten-seconds |  | Look at Wi-Fi | The next round begins. |  |  | [`wifi_ns_w4.cpp:512`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L512) |
| 4 | Look at Wi-Fi | automatic | `!stationOn` | Sleeping | Wi-Fi is off, so nothing is tested and the icon stays as it was. |  |  | [`wifi_ns_w4.cpp:514`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L514) |
| 5 | Look at Wi-Fi | automatic | `!joined` | Sleeping | The printer is in no network, so nothing is tested. |  |  | [`wifi_ns_w4.cpp:519`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L519) |
| 6 | Look at Wi-Fi | automatic |  | Compare result | Two pings go to a public address. One answer is enough to count as online. | `online = replies > 0` |  | [`wifi_ns_w4.cpp:523`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L523) |
| 7 | Compare result | automatic | `firstRound \|\| noNetIcon == online` | Region check | The result is new, so the status bar is updated. | `firstRound = 0`<br>`noNetIcon = !online` |  | [`wifi_ns_w4.cpp:528`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L528) |
| 8 | Compare result | automatic |  | Region check | The result is the same as before. The screen is left alone. |  |  | [`wifi_ns_w4.cpp:525`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L525) |
| 9 | Region check | automatic | `!online \|\| countryDone` | Sleeping | There is no internet, or the region was already checked. |  |  | [`wifi_ns_w4.cpp:531`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L531) |
| 10 | Region check | automatic | `lookup == 0` | Sleeping | The web service gave no usable country. The next round asks again. |  |  | [`wifi_ns_w4.cpp:535`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L535) |
| 11 | Region check | automatic | `lookup == 1` | Sleeping | The radio region already fits and is not checked again. | `countryDone = 1` |  | [`wifi_ns_w4.cpp:547`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L547) |
| 12 | Region check | automatic | `regionSet` | Sleeping | The radio region is changed to the country of the internet address. | `countryDone = 1` |  | [`wifi_ns_w4.cpp:541`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L541) |
| 13 | Region check | automatic |  | Sleeping | The region could not be stored. The next round tries again. |  |  | [`wifi_ns_w4.cpp:543`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp#L543) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `start` | Start | The Wi-Fi code starts the monitor. |
| `ten-seconds` | 10 s pass | The pause between two rounds ends. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `threadStarts` | input | bool | 1 |  | The system can create the monitor thread. |
| `stationOn` | input | bool | 1 |  | The radio runs as a station. |
| `joined` | input | bool | 1 |  | The printer is part of a Wi-Fi network. |
| `replies` | input | int | 2 | 0 to 2 | Answers to the two pings. |
| `lookup` | input | int | 2 | 0 = no usable answer, 1 = same as the radio region, 2 = another country | Answer of the web service that names the country. |
| `regionSet` | input | bool | 1 |  | wpa_cli accepts the new radio region. |
| `firstRound` | internal | bool | 1 |  | No result was reported yet. |
| `online` | internal | bool | 0 |  | Result of the last ping round. |
| `countryDone` | internal | bool | 0 |  | The radio region was checked and needs no further look. |
| `noNetIcon` | output | bool | 0 |  | The status bar shows Wi-Fi without internet. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `WIFINAMESPACE::Wifi::startWifiNoNetMonitor` | `0xd8908` | code | [`wifi_ns_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp) |
| `WIFINAMESPACE::Wifi::doWifiNoNetMonitor` | `0xd8acc` | code | [`wifi_ns_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp) |
| `WIFINAMESPACE::Wifi::ping_net_address` | `0xd736c` | code | [`wifi_ns_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp) |
| `WIFINAMESPACE::Wifi::setCountry` | `0xd74a8` | code | [`wifi_ns_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp) |
| `WIFINAMESPACE::Wifi::getUrlCountry` | `0xd855c` | code | [`wifi_ns_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/wifi_ns_w4.cpp) |
| `MainWindow::slotWifiNoNet` | `0x56d14` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |

## Findings

- The country comes from an outside web service, and the certificate of that service is not checked.
- A round with one lost ping still counts as online.
