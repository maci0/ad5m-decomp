# Ethernet connection

Generated from [`data/network/ethernet-connect.json`](../../data/network/ethernet-connect.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Local network and camera](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Network connection](network-overview.md)

After Ethernet is switched on, the application starts a DHCP client and checks the address once a second. It gives up after 49 checks. A cable check reads the link state every second.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ethernet-connect)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 6 | 14 | `m_wifiStatus, used as a counter` |

![State diagram: Ethernet connection](../../svg/network/ethernet-connect.svg)

```mermaid
stateDiagram-v2
    state "Off" as s0
    state "Check address" as s1
    state "Waiting" as s2
    state "Online" as s3
    state "No address" as s4
    state "Unplugged" as s5
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: switch
    any_state --> s0: switch
    s1 --> s4: [tries ≥ 50]
    s1 --> s2: [!hasIp]
    s1 --> s3
    s2 --> s1: one-second
    s2 --> s1: ten-seconds
    s2 --> s5: cable-out
    s3 --> s5: cable-out
    s4 --> s5: cable-out
    s0 --> s0: cable-out
    s5 --> s1: cable-in [dhcp]
    s5 --> s4: cable-in
    s0 --> s0: cable-in
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Off |  | initial | Ethernet is switched off. |  |
| Check address |  | choice | The application looks for an address on the wired interface. On entry: `tries++`. |  |
| Waiting |  | normal | The DHCP client has no address yet. The next check follows in a second. |  |
| Online |  | normal | The printer uses the wired address. |  |
| No address |  | normal | No address arrived in time, and nothing tries again. |  |
| Unplugged |  | normal | The cable is out, but Ethernet stays switched on. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Off | switch |  | Check address | Wi-Fi and hotspot are stopped, the DHCP client starts and the first check follows at once. | `enabled = 1`<br>`tries = 0` |  | [`ff_batch11_dialogs.cpp:1388`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L1388) |
| 1 | any state | switch |  | Off | The DHCP client is stopped and the wired address is dropped. | `enabled = 0`<br>`address = 0` |  | [`ff_batch11_dialogs.cpp:1372`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L1372) |
| 2 | Check address | automatic | `tries >= 50` | No address | The fiftieth check gives up without looking. The screen shows no connection. | `address = 0` |  | [`main_window_w27.cpp:531`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w27.cpp#L531) |
| 3 | Check address | automatic | `!hasIp` | Waiting | There is no address yet. The next check is planned. |  |  | [`main_window_w27.cpp:537`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w27.cpp#L537) |
| 4 | Check address | automatic |  | Online | The address is stored and the network services start. A manual address replaces the one from DHCP. | `tries = 0`<br>`address = 1` | `network-services-start` | [`main_window_w27.cpp:542`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w27.cpp#L542) |
| 5 | Waiting | one-second |  | Check address | The application looks again. |  |  | [`main_window_w27.cpp:535`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w27.cpp#L535) |
| 6 | Waiting | ten-seconds |  | Check address | Ten more checks pass and count towards the limit of 50. | `tries = min(tries + 9, 49)` |  | [`main_window_w27.cpp:530`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w27.cpp#L530) |
| 7 | Waiting | cable-out |  | Unplugged | The DHCP client is stopped because the cable is out. | `cable = 0` |  | [`main_window_dbg_w13.cpp:582`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w13.cpp#L582) |
| 8 | Online | cable-out |  | Unplugged | The address is cleared and the cloud links close. | `cable = 0`<br>`address = 0` |  | [`main_window_dbg_w13.cpp:584`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w13.cpp#L584) |
| 9 | No address | cable-out |  | Unplugged | The DHCP client is stopped because the cable is out. | `cable = 0` |  | [`main_window_dbg_w13.cpp:582`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w13.cpp#L582) |
| 10 | Off | cable-out |  | Off | Ethernet is off, but the address of the printer is cleared all the same. | `cable = 0` |  | [`main_window_dbg_w13.cpp:584`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w13.cpp#L584) |
| 11 | Unplugged | cable-in | `dhcp` | Check address | A new DHCP client starts and the checks begin again. | `cable = 1`<br>`tries = 0` |  | [`main_window_dbg_w13.cpp:576`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w13.cpp#L576) |
| 12 | Unplugged | cable-in |  | No address | DHCP is off, so this handler starts nothing. The old address is gone. | `cable = 1` |  | [`main_window_dbg_w13.cpp:573`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w13.cpp#L573) |
| 13 | Off | cable-in |  | Off | The application only notes that a cable is present. | `cable = 1` |  | [`main_window_dbg_w13.cpp:562`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w13.cpp#L562) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `switch` | Ethernet switch | The user taps the Ethernet switch. |
| `one-second` | 1 s passes | The pause between two address checks ends. |
| `ten-seconds` | 10 s pass | Ten address checks pass in one step, to save clicks in the simulator. |
| `cable-out` | Cable out | The link state changes from up to down. |
| `cable-in` | Cable in | The link state changes from down to up. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `hasIp` | input | bool | 1 |  | The wired interface has an address when the application looks. |
| `dhcp` | input | bool | 1 |  | The settings file selects DHCP for the wired interface. |
| `cable` | internal | bool | 1 |  | The kernel reports a link on the wired interface. |
| `enabled` | internal | bool | 0 |  | Ethernet is switched on in the settings file. |
| `tries` | internal | int | 0 | 0 to 50 | Address checks in this attempt. |
| `address` | output | bool | 0 |  | The main window stores the wired address. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `NetworkEth::on_switchEth_clicked` | `0x10ba64` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `MainWindow::connectEthSuccess` | `0x52fa8` | code | [`main_window_w27.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w27.cpp) |
| `MainWindow::slot_ethNotifyEvent` | `0x553a0` | code | [`main_window_dbg_w13.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w13.cpp) |
| `MainWindow::startConnectEth` | `0x531b8` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::checkEthHotPlug` | `0x55f5c` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `pthreadUpdateMainwindow` | `0x56464` | code | [`tu_mw_fin_w68.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_mw_fin_w68.cpp) |
| `NetworkEth::changeConnectedStatus` | `0x10b974` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `MainWindow::initClearEthStatus` | `0x4a884` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |

## Findings

- With a manual address, pulling and plugging the cable leaves the printer without an address until Ethernet is switched off and on.

## Open questions and notes

- The matched code names the same counter field m_wifiFailCount in one file and m_wifiStatus in another.
- Checks that are still planned when Ethernet is switched off go on until they reach 50. The model leaves them out.
