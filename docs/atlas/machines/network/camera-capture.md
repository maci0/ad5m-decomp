# Camera capture thread

Generated from [`data/network/camera-capture.json`](../../data/network/camera-capture.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Local network and camera](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Network connection](network-overview.md) / [Camera on and off](camera-pipeline.md)

CameraControl creates one object that reads the camera and one that serves the pictures over HTTP. Closing waits two seconds for the capture thread, cancels it, waits one more second, and then goes on in any case.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/camera-capture)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (component) | 6 | 15 | `m_inputCamera, m_thread, m_cameraOpenStatus` |

![State diagram: Camera capture thread](../../svg/network/camera-capture.svg)

```mermaid
stateDiagram-v2
    state "No camera objects" as s0
    state "Starting" as s1
    state "Streaming" as s2
    state "Stale" as s3
    state "Stopping" as s4
    state "Cancelling" as s5
    [*] --> s0
    s0 --> s1: open
    s2 --> s2: open
    s3 --> s1: open
    s1 --> s0: [!starts]
    s1 --> s2
    s2 --> s3: capture-error
    s2 --> s4: close
    s3 --> s4: close
    s0 --> s0: close
    s4 --> s0: pause-over [stopsByItself]
    s4 --> s4: pause-over [waits ＞ 1]
    s4 --> s5: pause-over
    s5 --> s0: pause-over [cancelWorks]
    s5 --> s5: pause-over [waits ＞ 1]
    s5 --> s0: pause-over
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| No camera objects |  | initial | Nothing is allocated. |  |
| Starting |  | choice | Both objects are created and the camera is started. |  |
| Streaming |  | normal | The capture thread reads pictures and the HTTP server offers them. |  |
| Stale |  | normal | The device is closed after an error, but the objects still exist. |  |
| Stopping |  | normal | The thread was asked to end and gets two seconds. |  |
| Cancelling |  | normal | The thread was cancelled and gets one more second. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No camera objects | open |  | Starting | Both camera objects are created. | `objects = 1` |  | [`camctrl_open_w61.cpp:78`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camctrl_open_w61.cpp#L78) |
| 1 | Streaming | open |  | Streaming | The camera is already open, so nothing changes. | returns `0` |  | [`camctrl_open_w61.cpp:71`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camctrl_open_w61.cpp#L71) |
| 2 | Stale | open |  | Starting | The leftover objects are deleted and created again. |  |  | [`camctrl_open_w61.cpp:75`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camctrl_open_w61.cpp#L75) |
| 3 | Starting | automatic | `!starts` | No camera objects | The camera did not start, so both objects are deleted. | `objects = 0`<br>returns `-1` |  | [`camctrl_open_w61.cpp:81`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camctrl_open_w61.cpp#L81) |
| 4 | Starting | automatic |  | Streaming | The camera delivers pictures and the HTTP server starts. | returns `0` |  | [`camctrl_open_w61.cpp:83`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camctrl_open_w61.cpp#L83) |
| 5 | Streaming | capture-error |  | Stale | The stream is stopped, the buffers are released and the device is closed. |  |  | [`input_camera.cpp:237`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/input_camera.cpp#L237) |
| 6 | Streaming | close |  | Stopping | The HTTP server is stopped and the capture thread is asked to end. | `waits = 10` |  | [`camera_ui.cpp:1014`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp#L1014) |
| 7 | Stale | close |  | Stopping | The HTTP server is stopped and the capture thread is asked to end. | `waits = 10` |  | [`camera_ui.cpp:1014`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp#L1014) |
| 8 | No camera objects | close |  | No camera objects | There is nothing to close. | returns `0` |  | [`camera_ui.cpp:1012`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp#L1012) |
| 9 | Stopping | pause-over | `stopsByItself` | No camera objects | The thread has ended. Buffers and objects are released. | `waits = 0`<br>`objects = 0` |  | [`input_camera.cpp:418`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/input_camera.cpp#L418) |
| 10 | Stopping | pause-over | `waits > 1` | Stopping | The thread is still busy, for example with a picture that does not arrive. | `waits--` |  | [`input_camera.cpp:403`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/input_camera.cpp#L403) |
| 11 | Stopping | pause-over |  | Cancelling | Two seconds passed, so the thread is cancelled. | `waits = 5` |  | [`input_camera.cpp:406`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/input_camera.cpp#L406) |
| 12 | Cancelling | pause-over | `cancelWorks` | No camera objects | The cancelled thread has ended. Buffers and objects are released. | `waits = 0`<br>`objects = 0` |  | [`input_camera.cpp:418`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/input_camera.cpp#L418) |
| 13 | Cancelling | pause-over | `waits > 1` | Cancelling | The cancelled thread has not ended yet. | `waits--` |  | [`input_camera.cpp:412`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/input_camera.cpp#L412) |
| 14 | Cancelling | pause-over |  | No camera objects | The thread is still alive. Its buffers are left alone, but the objects it uses are deleted. | `waits = 0`<br>`objects = 0`<br>`lostBuffers++` |  | [`input_camera.cpp:508`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/input_camera.cpp#L508) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `open` | Open | The camera is to be opened. |
| `capture-error` | Capture error | Reading from the camera failed. |
| `close` | Close | The camera is to be closed. |
| `pause-over` | 200 ms pass | One pause in the wait for the thread ends. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `starts` | input | bool | 1 |  | The camera accepts the settings and starts to deliver pictures. |
| `stopsByItself` | input | bool | 1 |  | The capture thread notices the stop flag and ends. |
| `cancelWorks` | input | bool | 1 |  | The capture thread ends after it was cancelled. |
| `waits` | internal | int | 0 | 0 to 10 | Pauses of 200 ms left in this wait. |
| `objects` | output | bool | 0 |  | The reading and the serving object exist. |
| `lostBuffers` | output | int | 0 | 0 to  | Times the picture buffers were left behind. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `CameraControl::openCamera` | `0x230798` | code | [`camctrl_open_w61.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camctrl_open_w61.cpp) |
| `InputCamera::startCaptureImageError` | `0x21f4a8` | code | [`input_camera.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/input_camera.cpp) |
| `CameraControl::closeCamera` | `0x22fb14` | code | [`camera_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp) |
| `InputCamera::stopCameraThreadAndWait` | `0x221754` | code | [`input_camera.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/input_camera.cpp) |
| `InputCamera::stopCaptureImage` | `0x222308` | code | [`input_camera.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/input_camera.cpp) |
| `InputCamera::stopCamera` | `0x2231fc` | code | [`input_camera.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/input_camera.cpp) |
| `InputCamera::startCaptureImage` | `0x22369c` | code | [`input_camera.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/input_camera.cpp) |
| `InputCamera::~InputCamera` | `0x221dd8` | code | [`input_camera.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/input_camera.cpp) |
| `InputCamera::closeCameraDevice` | `0x21ee78` | code | [`input_camera.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/input_camera.cpp) |
| `CameraControl::destroyInputAndOutputClass` | `0x22f964` | code | [`camctrl_destroy_w62.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camctrl_destroy_w62.cpp) |
| `OutputHttp::startHttpServerPthread` | `0x22c704` | code | [`outputhttp_start_w61.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/outputhttp_start_w61.cpp) |

## Findings

- A capture thread that survives the cancel goes on with an object that no longer exists.

## Open questions and notes

- The setup of the camera (runCamera) and the capture loop (camera_thread) are not matched, so the reasons for a failed start or a capture error are not listed.
