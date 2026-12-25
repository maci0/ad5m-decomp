# Connection to Klipper

Generated from [`data/printer/printer-connection.json`](../../data/printer/printer-connection.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Printing and motion control](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Printer control](printer-overview.md)

One object owns the socket to Klipper, /tmp/uds. It is created at the first use and retries once a second without a limit. Once connected, it asks for the temperatures every second.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/printer-connection)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (feature) | 6 | 11 |  |

![State diagram: Connection to Klipper](../../svg/printer/printer-connection.svg)

```mermaid
stateDiagram-v2
    state "No client" as s0
    state "Connecting" as s1
    state "Connected" as s2
    state "Listening" as s3
    state "Polling" as s4
    state "Closed" as s5
    [*] --> s0
    s0 --> s1: first-use
    s1 --> s1: try-connect [!klipper_up]
    s1 --> s2: try-connect
    s1 --> s0: socket-fails
    s2 --> s3: subscribe
    s3 --> s4: start-timer
    s4 --> s4: second
    s3 --> s5: close-client
    s4 --> s5: close-client
    s4 --> s4: reopen [fd_open]
    s5 --> s1: reopen
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| No client |  | initial | The shared object has no client yet. |  |
| Connecting |  | normal | connect() is repeated every second. The calling thread blocks here. |  |
| Connected |  | normal | The socket is open, but nothing listens to Klipper messages yet. |  |
| Listening |  | normal | Replies and status messages reach their handlers. | [Klipper messages](printer-messages.md) |
| Polling |  | normal | A thread asks for the temperatures every second while messages keep arriving. | [Klipper messages](printer-messages.md) |
| Closed |  | normal | The buffers are cleared and the descriptor is gone. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No client | first-use |  | Connecting | The first caller creates the client, which opens a socket. A lock keeps a second thread from doing the same. |  | `SerialObject::clientOpen`<br>`ClientAPI::startOpen` | [`serial_object_w10.cpp:67`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w10.cpp#L67) |
| 1 | Connecting | try-connect | `!klipper_up` | Connecting | Klipper does not answer yet. The thread sleeps one second and tries again. | `attempts += 1` |  | [`ff_batch7_net.cpp:738`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_net.cpp#L738) |
| 2 | Connecting | try-connect |  | Connected | Klipper accepted the connection and the descriptor is stored. | `fd_open = 1` |  | [`net_1800_w40.cpp:93`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/net_1800_w40.cpp#L93) |
| 3 | Connecting | socket-fails |  | No client | Opening failed, so the new client object is deleted. The next use starts over. |  |  | [`serial_object_w5.cpp:81`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w5.cpp#L81) |
| 4 | Connected | subscribe |  | Listening | The handlers for replies, status and delayed commands are connected and the first command goes out. |  | `SerialObject::connectRecv`<br>`SerialObject::sendGcodeCmd` | [`main_window_methods_w4.cpp:793`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L793) |
| 5 | Listening | start-timer |  | Polling | The main window starts the temperature thread. |  | `SerialObject::startM105` | [`main_window_methods_w4.cpp:779`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L779) |
| 6 | Polling | second |  | Polling | The thread asks for the temperatures and sleeps one second. | `polls += 1` |  | [`ff_batch9_free_funcs.cpp:234`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch9_free_funcs.cpp#L234) |
| 7 | Listening | close-client |  | Closed | The descriptor is closed and set to -1. | `fd_open = 0` |  | [`ff_batch7_net.cpp:679`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_net.cpp#L679) |
| 8 | Polling | close-client |  | Closed | The descriptor is closed and set to -1. The temperature thread keeps running. | `fd_open = 0` |  | [`ff_batch7_net.cpp:679`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_net.cpp#L679) |
| 9 | Polling | reopen | `fd_open` | Polling | The descriptor is still set, so the client reports success without contacting Klipper. | returns `0` |  | [`net_1800_w40.cpp:86`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/net_1800_w40.cpp#L86) |
| 10 | Closed | reopen |  | Connecting | No descriptor exists, so a new socket is opened. |  | `ClientAPI::startOpen` | [`net_1800_w40.cpp:88`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/net_1800_w40.cpp#L88) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `first-use` | First use | Any part of the application asks for the shared connection object. |
| `try-connect` | Next attempt | One second has passed and connect() is called again. |
| `socket-fails` | No socket | The system refuses to create a socket. |
| `subscribe` | Subscribe | The application connects its signals and sends an empty command of type 1. |
| `start-timer` | Start status timer | The main window starts its timers. |
| `second` | 1 s passes | The background thread wakes up. |
| `close-client` | Close | The socket is closed on purpose. |
| `reopen` | Reopen | The application asks for the connection again, for example after saving the Klipper config. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `klipper_up` | input | bool | 0 |  | Klipper listens on the socket. |
| `fd_open` | internal | bool | 0 |  | The client holds an open descriptor. The code tests m_clientFd >= 0. |
| `attempts` | internal | int | 0 | 0 to  | Failed connection attempts, one per second. |
| `polls` | output | int | 0 | 0 to  | Temperature requests started by the background thread. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `SerialObject::getInstance` | `0xb8d60` | code | [`serial_object_w10.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w10.cpp) |
| `SerialObject::clientOpen` | `0xb8b74` | code | [`serial_object_w5.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w5.cpp) |
| `ClientAPI::clientOpen` | `0x1525b4` | code | [`net_1800_w40.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/net_1800_w40.cpp) |
| `ClientAPI::startOpen` | `0x150d58` | code | [`ff_batch7_net.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_net.cpp) |
| `ClientAPI::clientClose` | `0x150994` | code | [`ff_batch7_net.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_net.cpp) |
| `SerialObject::apiClientOpen` | `0xb6750` | code | [`serial_object.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object.cpp) |
| `SerialObject::apiClientClose` | `0xb6748` | code | [`serial_object.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object.cpp) |
| `SerialObject::connectRecv` | `0xc21f8` | code | [`serial_object_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w4.cpp) |
| `MainWindow::initSerialObject` | `0x4a9b0` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `MainWindow::initTimer` | `0x4a540` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `pthreadM105` | `0xbd690` | code | [`ff_batch9_free_funcs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch9_free_funcs.cpp) |

## Machines inside this one

- [Klipper messages](printer-messages.md): Klipper sends JSON texts that end with the byte 0x03. The client collects bytes until it sees that byte and then sorts each message by its id: status, console text or reply to a command.

## Findings

- The connection loop has no limit and no way to cancel it. Without Klipper the application waits here until power off.
- SerialObject::serialClose, startRecvPthread and doApiAsyncRecv sound like part of this lifecycle. The first only writes a log line and the other two are empty.

## Open questions and notes

- sendGcodeCmd, startM105 and hostHeartCheckTemperature are not matched. What command type 1 sends is not shown; the local print API note lists a console subscription.
- No matched function calls apiClientClose.
- In the model the subscribe step is needed after every new connection.
