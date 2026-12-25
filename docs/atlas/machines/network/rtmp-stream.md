# Live video stream

Generated from [`data/network/rtmp-stream.json`](../../data/network/rtmp-stream.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Local network and camera](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Network connection](network-overview.md) / [Camera on and off](camera-pipeline.md)

For remote viewing the application encodes camera pictures as H.264 and pushes them to an RTMP server. One failed picture pauses the stream, and closing it takes about five seconds.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/rtmp-stream)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (component) | 6 | 16 | `m_videoOpen, m_canSendFrame` |

![State diagram: Live video stream](../../svg/network/rtmp-stream.svg)

```mermaid
stateDiagram-v2
    state "Closed" as s0
    state "Opening" as s1
    state "Streaming" as s2
    state "Paused after error" as s3
    state "Draining" as s4
    state "Settling" as s5
    [*] --> s0
    s0 --> s1: open
    s2 --> s2: open
    s3 --> s3: open
    s1 --> s0: opened [!connectOk]
    s1 --> s2: opened
    s2 --> s2: frame [!network]
    s2 --> s3: frame [!serverUp]
    s2 --> s2: frame
    s3 --> s3: frame
    s0 --> s0: close
    s2 --> s4: close
    s3 --> s4: close
    s2 --> s4: cloud-gone
    s3 --> s4: cloud-gone
    s4 --> s5: three-seconds
    s5 --> s0: two-seconds
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Closed |  | initial | No stream exists. |  |
| Opening |  | normal | A thread connects to the stream server. |  |
| Streaming |  | normal | Every camera picture is encoded and sent. |  |
| Paused after error |  | normal | Sending failed. The stream still counts as open, but no picture is sent. |  |
| Draining |  | normal | Sending is switched off and the last picture may finish. |  |
| Settling |  | normal | The stream object is deleted and memory caches are dropped. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Closed | open |  | Opening | A thread connects to the stream server. |  |  | [`main_window.cpp:1175`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window.cpp#L1175) |
| 1 | Streaming | open |  | Streaming | The stream is already open, so the command is ignored. |  |  | [`main_window.cpp:1174`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window.cpp#L1174) |
| 2 | Paused after error | open |  | Paused after error | The stream still counts as open, so the command does not revive it. |  |  | [`main_window.cpp:1174`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window.cpp#L1174) |
| 3 | Opening | opened | `!connectOk` | Closed | The connection failed and the stream timer stays off. | `watchTimer = 0` |  | [`ff_batch11_mainwindow.cpp:1488`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1488) |
| 4 | Opening | opened |  | Streaming | The connection works and a one-second timer starts to watch the stream. | `watchTimer = 1`<br>`sending = 1` |  | [`ff_batch11_mainwindow.cpp:1491`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1491) |
| 5 | Streaming | frame | `!network` | Streaming | The printer has no network, so the picture is dropped. | `dropped++` |  | [`camera_ui.cpp:831`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp#L831) |
| 6 | Streaming | frame | `!serverUp` | Paused after error | The picture could not be sent. The capture thread stops sending and pauses for three seconds. | `sending = 0`<br>`dropped++` |  | [`camera_ui.cpp:833`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp#L833) |
| 7 | Streaming | frame |  | Streaming | The picture is encoded and sent. | `frames++` |  | [`camera_ui.cpp:832`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp#L832) |
| 8 | Paused after error | frame |  | Paused after error | Sending is switched off, so the picture is dropped. | `dropped++` |  | [`camera_ui.cpp:831`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp#L831) |
| 9 | Closed | close |  | Closed | No stream is open, so nothing is closed. |  |  | [`ff_batch11_mainwindow.cpp:1544`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1544) |
| 10 | Streaming | close |  | Draining | The stream timer stops and no further picture is sent. | `sending = 0`<br>`watchTimer = 0` |  | [`ff_batch11_mainwindow.cpp:1551`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1551) |
| 11 | Paused after error | close |  | Draining | The stream timer stops and the stream is taken down. | `watchTimer = 0` |  | [`ff_batch11_mainwindow.cpp:1551`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1551) |
| 12 | Streaming | cloud-gone |  | Draining | The stream closes together with the cloud account. | `sending = 0`<br>`watchTimer = 0` |  | [`ff_batch11_mainwindow.cpp:1521`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1521) |
| 13 | Paused after error | cloud-gone |  | Draining | The stream closes together with the cloud account. | `watchTimer = 0` |  | [`ff_batch11_mainwindow.cpp:1521`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1521) |
| 14 | Draining | three-seconds |  | Settling | The connection to the stream server and the encoder are released. |  |  | [`ff_batch11_mainwindow.cpp:1555`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1555) |
| 15 | Settling | two-seconds |  | Closed | The next stream can start. |  |  | [`ff_batch11_mainwindow.cpp:1563`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1563) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `open` | Open command | The cloud asks for the live picture. |
| `opened` | Open finished | The thread that connects to the stream server is done. |
| `frame` | Camera picture | The capture thread has a new picture. |
| `close` | Close command | The cloud closes the live picture. |
| `cloud-gone` | Cloud disconnected | The printer leaves its cloud account. |
| `three-seconds` | 3 s pass | The wait for the last picture ends. |
| `two-seconds` | 2 s pass | The wait after closing ends. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `connectOk` | input | bool | 1 |  | The stream server accepts the connection. |
| `serverUp` | input | bool | 1 |  | The connection to the stream server still works. |
| `network` | input | bool | 1 |  | The main window reports a network connection. |
| `sending` | internal | bool | 0 |  | Camera pictures are passed to the encoder. |
| `watchTimer` | internal | bool | 0 |  | The one-second stream timer runs. |
| `frames` | output | int | 0 | 0 to  | Pictures sent to the stream server. |
| `dropped` | output | int | 0 | 0 to  | Pictures not sent. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `MainWindow::actionVideoStream` | `0x50424` | code | [`main_window.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window.cpp) |
| `MainWindow::slotFacadeOpenFinish` | `0x4fd50` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `InputCamera::sendFrame` | `0x21e8c8` | code | [`camera_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp) |
| `MainWindow::doFacadeStopStreamer` | `0x515d0` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::doMainAppDisconnect` | `0x514b4` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::openVideoStream` | `0x4fc84` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `facadeOpenStreamer` | `0x502d4` | code | [`ff_batch7_controllers.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_controllers.cpp) |
| `MainWindow::closeVideoStream` | `0x502e0` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `facadeStopStreamer` | `0x51830` | code | [`ff_batch7_controllers.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_controllers.cpp) |
| `MainWindow::sendRtmpH264Frame` | `0x45768` | code | [`main_window.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window.cpp) |
| `RTMPControl::sendVideoByRtmp` | `0x229194` | code | [`rtmp_control_w21.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/rtmp_control_w21.cpp) |
| `RTMPControl::RTMPSendPacket` | `0x227c18` | code | [`rtmp_control_w21.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/rtmp_control_w21.cpp) |
| `InputCamera::setRtmpStreamStatus` | `0x21e930` | code | [`camera_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp) |
| `InputCamera::sendVideoStreamError` | `0x21e690` | code | [`camera_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp) |
| `MainWindow::mainCloseAppClient` | `0x50468` | code | [`main_window_w8.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w8.cpp) |

## Findings

- After one failed picture nothing in the matched code turns sending on again except a new start of the stream.

## Open questions and notes

- The function that opens the stream (doFacadeOpenStreamer) and the handler of the one-second timer are not matched. The timer may bring a paused stream back.
