# LAN control session

Generated from [`data/network/lan-tcp-control.json`](../../data/network/lan-tcp-control.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Local network and camera](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Network connection](network-overview.md)

FlashPrint and older tools talk to the printer over plain TCP with G and M codes. M601 takes control, M602 releases it, and 12 seconds without a command end the session.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/lan-tcp-control)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 2 | 10 | `m_flag110` |

![State diagram: LAN control session](../../svg/network/lan-tcp-control.svg)

```mermaid
stateDiagram-v2
    state "Free" as s0
    state "Controlled" as s1
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: m601
    s1 --> s1: m601
    s1 --> s0: m602
    s0 --> s0: m602
    s0 --> s0: code
    s1 --> s1: code
    any_state --> any_state: one-second [watch && active]
    s1 --> s0: one-second [watch && silent ≥ 11]
    s0 --> s0: one-second [watch && silent ≥ 11]
    any_state --> any_state: one-second [watch]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Free | `m_flag110 = 0` | initial | No program holds the control session. |  |
| Controlled | `m_flag110 = 1` | normal | A program holds the control session. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Free | m601 |  | Controlled | The program gets a success message, and discovery announces the printer as connected. | `status = link == 1 ? 2 : (link == 2 ? 3 : 0)`<br>`active = 0`<br>`silent = 0`<br>`watch = 1`<br>returns `0` |  | [`server_listener_w4.cpp:685`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp#L685) |
| 1 | Controlled | m601 |  | Controlled | Another session is active. The request is refused, but it counts as activity. | `active = 1`<br>returns `0` |  | [`server_listener_w4.cpp:660`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp#L660) |
| 2 | Controlled | m602 |  | Free | The session ends. The printer does not check who sent the release. | `status = 0`<br>`active = 0`<br>`silent = 0`<br>`watch = 0`<br>returns `0` |  | [`server_listener_w4.cpp:708`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp#L708) |
| 3 | Free | m602 |  | Free | Nobody holds control. The release is confirmed and the watch timer stops. | `status = 0`<br>`active = 0`<br>`silent = 0`<br>`watch = 0`<br>returns `0` |  | [`server_listener_w4.cpp:712`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp#L712) |
| 4 | Free | code |  | Free | The code is carried out although nobody took control. The dispatcher does not check for a session. | `active = 1`<br>`codesRun++` |  | [`server_listener_w4.cpp:851`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp#L851) |
| 5 | Controlled | code |  | Controlled | The code is carried out, whichever program sent it, and keeps the session alive. | `active = 1`<br>`codesRun++` |  | [`server_listener_w4.cpp:851`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp#L851) |
| 6 | any state | one-second | `watch && active` | same state | There was a command since the last check, so the count starts over. | `active = 0`<br>`silent = 0` |  | [`server_listener_w7.cpp:214`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w7.cpp#L214) |
| 7 | Controlled | one-second | `watch && silent >= 11` | Free | Twelve checks passed without a command. The session ends as if M602 had arrived. | `status = 0`<br>`silent = 0`<br>`watch = 0` |  | [`server_listener_w7.cpp:229`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w7.cpp#L229) |
| 8 | Free | one-second | `watch && silent >= 11` | Free | The time-out runs although nobody holds control. It happens once after each start of the application. | `status = 0`<br>`silent = 0`<br>`watch = 0` |  | [`server_listener_w7.cpp:228`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w7.cpp#L228) |
| 9 | any state | one-second | `watch` | same state | No command arrived in the last second. | `silent++` |  | [`server_listener_w7.cpp:216`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w7.cpp#L216) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `m601` | M601 | A program on the network asks for control. |
| `m602` | M602 | A program on the network releases control. |
| `code` | Other code | Any other G or M code arrives, for example a movement or a temperature. |
| `one-second` | 1 s passes | The watch timer fires. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `link` | input | int | 1 | 0 = none, 1 = Wi-Fi, 2 = Ethernet | Interface that LAN discovery uses. |
| `active` | internal | bool | 0 |  | A command or file data arrived since the last check. |
| `silent` | internal | int | 0 | 0 to 12 | Checks in a row without a command. |
| `watch` | internal | bool | 1 |  | The one-second watch timer runs. It starts together with the application. |
| `status` | output | int | 0 | 0 = not connected, 2 = controlled over Wi-Fi, 3 = controlled over Ethernet | Connection status that LAN discovery announces. |
| `codesRun` | output | int | 0 | 0 to  | Other G and M codes that were carried out. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `ServerListener::cmd_M601` | `0xfdbf4` | code | [`server_listener_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp) |
| `ServerListener::cmd_M602` | `0xfde24` | code | [`server_listener_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp) |
| `ServerListener::cmdReceived` | `0x101d04` | code | [`server_listener_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp) |
| `ServerListener::slot_checkHeartBeat` | `0xfab5c` | code | [`server_listener_w7.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w7.cpp) |
| `ServerListener::setHeatBeatValue` | `0xf9a48` | code | [`polar_flash_client.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_flash_client.cpp) |
| `ServerListener::ServerListener` | `0xfa7e4` | code | [`tu_server_listener_w65.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_server_listener_w65.cpp) |
| `LAN protocol and discovery` |  | verified notes | [`firmwareexe-lan-protocol-and-crypto.md`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-lan-protocol-and-crypto.md) |

## Machines inside this one

- [LAN file upload](lan-file-upload.md): M28 starts a file transfer over the LAN control port, raw data follows, and M29 ends it and checks the size. Any other command in between closes the file.

## Findings

- The control flag only decides the answer to M601. All other codes work without it.

## Open questions and notes

- The documented protocol lists no password or other sign-in for this port.
