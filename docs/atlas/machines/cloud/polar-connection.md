# Polar Cloud connection

Generated from [`data/cloud/polar-connection.json`](../../data/cloud/polar-connection.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Cloud services](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Cloud services](cloud-overview.md)

The optional Polar Cloud client opens a socket.io connection three seconds after it is asked to. If an old socket does not close, it gives up without a message. After a drop it starts over by itself.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/polar-connection)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (feature) | 7 | 21 | `m_stopFlag, m_cloudStarted` |

![State diagram: Polar Cloud connection](../../svg/cloud/polar-connection.svg)

```mermaid
stateDiagram-v2
    state "Off" as s0
    state "Waiting for old socket" as s1
    state "Delay" as s2
    state "Connecting" as s3
    state "Open" as s4
    state "Closing" as s5
    state "Unlinking" as s6
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: start [socketOpen]
    s0 --> s2: start
    s5 --> s1: start [socketOpen]
    s5 --> s2: start
    s1 --> s2: one-second [!socketOpen]
    s1 --> s1: one-second [tries ＜ 4]
    s1 --> s0: one-second
    s2 --> s3: three-seconds
    s3 --> s4: socket-opened
    s3 --> s3: connect-failed
    s4 --> s3: reconnected [statusThread]
    s4 --> s4: reconnected
    s4 --> s1: closed [accepted]
    s4 --> s0: closed
    s4 --> s5: delete-command
    s4 --> s6: unregister
    s6 --> s5: unregister-reply
    s4 --> s5: stop
    s5 --> s1: closed [accepted]
    s5 --> s0: closed
    any_state --> any_state: socket-closed [socketOpen]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Off |  | initial | No connection exists. |  |
| Waiting for old socket |  | normal | A previous socket is still open. The client checks once a second. |  |
| Delay |  | normal | The client waits three seconds before it connects. |  |
| Connecting |  | normal | The library tries to reach the Polar Cloud server. |  |
| Open |  | normal | The socket is open and messages are handled. |  |
| Closing |  | normal | The client asked the library to close the connection. |  |
| Unlinking |  | normal | The unlink request was sent and the answer is awaited. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Off | start | `socketOpen` | Waiting for old socket | The old socket is still marked open, so the client waits for it. | `tries = 0` |  | [`polar_client_w4.cpp:498`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L498) |
| 1 | Off | start |  | Delay | Account data is read from the settings file and the connection is planned. |  |  | [`polar_client_w4.cpp:511`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L511) |
| 2 | Closing | start | `socketOpen` | Waiting for old socket | The old socket is still closing, so the client waits for it. | `tries = 0` |  | [`polar_client_w4.cpp:498`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L498) |
| 3 | Closing | start |  | Delay | The old socket is already closed and the connection is planned. |  |  | [`polar_client_w4.cpp:511`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L511) |
| 4 | Waiting for old socket | one-second | `!socketOpen` | Delay | The old socket is gone and the connection is planned. |  |  | [`polar_client_w4.cpp:500`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L500) |
| 5 | Waiting for old socket | one-second | `tries < 4` | Waiting for old socket | The old socket is still open. | `tries++` |  | [`polar_client_w4.cpp:515`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L515) |
| 6 | Waiting for old socket | one-second |  | Off | After five checks the client gives up. No message is shown. | `tries = 5` |  | [`polar_client_w4.cpp:498`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L498) |
| 7 | Delay | three-seconds |  | Connecting | The client registers for 16 message names and connects. |  |  | [`polar_client_w4.cpp:587`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L587) |
| 8 | Connecting | socket-opened |  | Open | The socket is open. | `socketOpen = 1` |  | [`polar_client_w4.cpp:833`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L833) |
| 9 | Connecting | connect-failed |  | Connecting | The failure is written to the log. The user gets no message from this handler. |  |  | [`polar_flash_client.cpp:1579`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_flash_client.cpp#L1579) |
| 10 | Open | reconnected | `statusThread` | Connecting | The progress thread is stopped and the socket counts as closed until it opens again. | `socketOpen = 0` |  | [`polar_client_w4.cpp:809`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L809) |
| 11 | Open | reconnected |  | Open | No progress thread runs, so nothing is reset. |  |  | [`polar_client_w4.cpp:806`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L806) |
| 12 | Open | closed | `accepted` | Waiting for old socket | The account was active, so the client starts over by itself. | `tries = 0` |  | [`polar_client_w4.cpp:824`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L824) |
| 13 | Open | closed |  | Off | The handshake never finished, so the client stays off. |  |  | [`polar_client_w4.cpp:822`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L822) |
| 14 | Open | delete-command |  | Closing | The serial number is deleted and Polar Cloud is disabled on the printer. | `linked = 0` |  | [`polar_client_w4.cpp:717`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L717) |
| 15 | Open | unregister |  | Unlinking | The printer asks Polar Cloud to forget it. |  |  | [`polar_client_w4.cpp:791`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L791) |
| 16 | Unlinking | unregister-reply |  | Closing | The printer forgets its Polar serial number. The status in the answer is logged but not checked. | `linked = 0` |  | [`polar_client_w4.cpp:737`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L737) |
| 17 | Open | stop |  | Closing | The progress thread is stopped and the connection is closed. |  |  | [`polar_client_w4.cpp:613`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L613) |
| 18 | Closing | closed | `accepted` | Waiting for old socket | The account flag is still set, so the client starts over although it was closed on purpose. | `tries = 0` |  | [`polar_client_w4.cpp:824`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L824) |
| 19 | Closing | closed |  | Off | The connection is gone and the client stays off. |  |  | [`polar_client_w4.cpp:822`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L822) |
| 20 | any state | socket-closed | `socketOpen` | same state | The socket is closed and the cloud symbol goes off. | `socketOpen = 0` |  | [`polar_client_w4.cpp:859`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp#L859) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `start` | Start | The network is ready and Polar Cloud is enabled, or the user links an account. |
| `one-second` | 1 s passes | One second of the wait for the old socket passes. |
| `three-seconds` | 3 s pass | The delay before the connection attempt ends. |
| `socket-opened` | Socket opened | The connection is established. |
| `connect-failed` | Connect failed | The library reports a failed connection. |
| `socket-closed` | Socket closed | The library reports that the socket is closed. |
| `closed` | Connection closed | The library reports the end of the whole connection. |
| `reconnected` | Reconnected | The library restored the connection by itself. |
| `delete-command` | Delete command | Polar Cloud deletes this printer from the account. |
| `unregister` | Unregister | The user unlinks the printer on the screen. |
| `unregister-reply` | Unregister reply | Polar Cloud answers the unlink request. |
| `stop` | Stop | The application closes the Polar Cloud client. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `accepted` | input | bool | 0 |  | PolarClient flag m_cloudStarted: the account handshake finished. |
| `statusThread` | input | bool | 1 |  | The thread that reports print progress is running. |
| `socketOpen` | internal | bool | 0 |  | PolarClient flag m_stopFlag. Despite its name it is true while the socket is open. |
| `tries` | internal | int | 0 | 0 to 5 | Checks of the old socket so far. |
| `linked` | output | bool | 1 |  | Polar Cloud is enabled and has a serial number in the settings file. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `PolarClient::polarCloudStart` | `0x15fc04` | code | [`polar_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp) |
| `PolarClient::slot_connect_cloud` | `0x160548` | code | [`polar_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp) |
| `PolarClient::OnSocketOpened` | `0x164f88` | code | [`polar_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp) |
| `PolarClient::OnFailed` | `0x164bec` | code | [`polar_flash_client.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_flash_client.cpp) |
| `PolarClient::OnReconnected` | `0x164d2c` | code | [`polar_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp) |
| `PolarClient::OnClosed` | `0x164e0c` | code | [`polar_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp) |
| `PolarClient::handleCmdDelete` | `0x161f10` | code | [`polar_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp) |
| `PolarClient::unregister` | `0x16482c` | code | [`polar_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp) |
| `PolarClient::handleCmdUnregisterResponse` | `0x162140` | code | [`polar_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp) |
| `PolarClient::polarCloudStop` | `0x160f04` | code | [`polar_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp) |
| `PolarClient::OnSocketClosed` | `0x165208` | code | [`polar_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp) |
| `PolarClient::PolarClient` | `0x15f36c` | code | [`core_ctors_w19.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/core_ctors_w19.cpp) |
| `PolarClient::mustStopConnect` | `0x15fdfc` | code | [`polar_flash_client.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_flash_client.cpp) |
| `PolarClient::cancelStatusUpdate` | `0x160e48` | code | [`polar_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp) |
| `PolarClient::OnNewMessage` | `0x169e04` | code | [`polar_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/polar_client_w4.cpp) |

## Findings

- The close handler starts the client again whenever the account flag is set, also after a close on purpose.
- A cancel or resume message is carried out even if its serial number does not match this printer.

## Open questions and notes

- The handlers for the welcome, register and hello messages are not matched. They finish the handshake and set m_cloudStarted, so that flag is an input here.
