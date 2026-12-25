# LAN discovery

Generated from [`data/network/lan-discovery.json`](../../data/network/lan-discovery.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Local network and camera](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Network connection](network-overview.md)

The printer answers search requests from slicers on the local network. The service opens a multicast and a broadcast socket and runs one thread, and a failed start can block the next one.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/lan-discovery)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (feature) | 3 | 11 | `m_mcSock1, m_threadId` |

![State diagram: LAN discovery](../../svg/network/lan-discovery.svg)

```mermaid
stateDiagram-v2
    state "Stopped" as s0
    state "Running" as s1
    state "Half open" as s2
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: start [!interface]
    s0 --> s0: start [!multicastOk]
    s0 --> s2: start [!broadcastOk]
    s0 --> s2: start [!threadStarts]
    s0 --> s1: start
    s1 --> s1: start
    s2 --> s2: start
    s1 --> s0: stop [marked]
    s2 --> s0: stop [marked]
    any_state --> any_state: stop
    any_state --> any_state: mode-change
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Stopped |  | initial | No socket is open. Slicers cannot find the printer. |  |
| Running |  | normal | The printer answers searches with its name, serial number and address. |  |
| Half open |  | normal | A socket is open, but no thread answers. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Stopped | start | `!interface` | Stopped | No interface was named, so nothing starts. | returns `-1` |  | [`orca_multicast.cpp:261`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/orca_multicast.cpp#L261) |
| 1 | Stopped | start | `!multicastOk` | Stopped | The multicast socket could not be opened. | returns `-1` |  | [`orca_multicast.cpp:279`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/orca_multicast.cpp#L279) |
| 2 | Stopped | start | `!broadcastOk` | Half open | The broadcast socket could not be opened. The multicast socket stays open. | `sockets = 1`<br>returns `-1` |  | [`orca_multicast.cpp:284`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/orca_multicast.cpp#L284) |
| 3 | Stopped | start | `!threadStarts` | Half open | Both sockets are open, but the thread could not be created. | `sockets = 2`<br>returns `-1` |  | [`orca_multicast.cpp:303`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/orca_multicast.cpp#L303) |
| 4 | Stopped | start |  | Running | The printer can be found on the local network. | `sockets = 2`<br>returns `0` |  | [`orca_multicast.cpp:305`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/orca_multicast.cpp#L305) |
| 5 | Running | start |  | Running | The service runs already and keeps its old interface. | returns `-1` |  | [`orca_multicast.cpp:269`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/orca_multicast.cpp#L269) |
| 6 | Half open | start |  | Half open | The open socket makes the service look active, so the start is refused. | returns `-1` |  | [`orca_multicast.cpp:269`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/orca_multicast.cpp#L269) |
| 7 | Running | stop | `marked` | Stopped | The thread ends and the sockets are closed. | `sockets = 0` |  | [`server_listener_w4.cpp:793`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp#L793) |
| 8 | Half open | stop | `marked` | Stopped | The leftover socket is closed, so the next start can work. | `sockets = 0` |  | [`server_listener_w4.cpp:793`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp#L793) |
| 9 | any state | stop |  | same state | Discovery is not marked as running, so nothing is stopped. |  |  | [`server_listener_w4.cpp:791`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp#L791) |
| 10 | any state | mode-change |  | same state | The next answers carry the new mode. | `connectMode = 1 - connectMode` |  | [`ff_batch7_net.cpp:1009`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_net.cpp#L1009) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `start` | Start | The main window has a new address and starts discovery on that interface. |
| `stop` | Stop | The main window has no network any more, or the printer gets a new name. |
| `mode-change` | LAN mode switch | The user changes LAN-only mode. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `interface` | input | bool | 1 |  | The caller names a network interface. |
| `multicastOk` | input | bool | 1 |  | The multicast socket can be opened. |
| `broadcastOk` | input | bool | 1 |  | The broadcast socket can be opened. |
| `threadStarts` | input | bool | 1 |  | The system can create the discovery thread. |
| `marked` | input | bool | 1 |  | The listener has marked discovery as running. The code that sets the mark is not matched. |
| `connectMode` | output | int | 1 | 0 = LAN only, 1 = cloud | Mode announced to slicers. |
| `sockets` | output | int | 0 | 0 to 2 | Open sockets of the service. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `OrcaMulticast::start` | `0x2164b0` | code | [`orca_multicast.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/orca_multicast.cpp) |
| `ServerListener::stopMultiCase` | `0xff2f8` | code | [`server_listener_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp) |
| `OrcaMulticast::setConnectMode` | `0x21032c` | code | [`ff_batch7_net.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_net.cpp) |
| `OrcaMulticast::stop` | `0x20ff48` | code | [`ff_batch8_final_o2.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_final_o2.cpp) |
| `ServerListener::initOrcaMulticast` | `0xf989c` | code | [`server_listener_w7.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w7.cpp) |
| `OrcaMulticast::setStatus` | `0x20fef4` | code | [`ff_batch7_net.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_net.cpp) |
| `OrcaMulticast::setBindStatus` | `0x210118` | code | [`ff_batch7_net.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_net.cpp) |
| `ServerListener::setBindStatus` | `0xfa7d8` | code | [`polar_flash_client.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_flash_client.cpp) |
| `MainWindow::setMainNetworkIp` | `0x50558` | code | [`main_window_w13.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w13.cpp) |
| `LAN protocol and discovery` |  | verified notes | [`firmwareexe-lan-protocol-and-crypto.md`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-lan-protocol-and-crypto.md) |

## Findings

- The answers carry the serial number and the cloud binding state in clear text, according to the protocol notes.

## Open questions and notes

- ServerListener::startMultiCase calls the start and is not matched. It may stop an old service before it starts a new one, and it decides when the running mark is set.
- Only the first interface is shown. The service can open a second pair of sockets for another interface.
