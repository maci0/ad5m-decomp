# Camera on and off

Generated from [`data/network/camera-pipeline.json`](../../data/network/camera-pipeline.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Local network and camera](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Network connection](network-overview.md)

Opening and closing the camera runs in a separate thread. Every five seconds the application takes a still picture, and ten failures in a row make it close and open the camera again.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/camera-pipeline)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 6 | 18 | `m_cameraOpBusy, m_cameraRunning` |

![State diagram: Camera on and off](../../svg/network/camera-pipeline.svg)

```mermaid
stateDiagram-v2
    state "Closed" as s0
    state "Opening" as s1
    state "Open result" as s2
    state "Running" as s3
    state "Closing" as s4
    state "Reopening" as s5
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: switch
    s1 --> s1: switch
    s4 --> s4: switch
    s1 --> s2: done
    s5 --> s2: done
    s2 --> s0: [!found]
    s2 --> s0: [!opens]
    s2 --> s3
    s3 --> s3: switch [!threadStarts]
    s3 --> s4: switch
    s4 --> s0: done
    s3 --> s5: five-seconds [!pictureOk && failures ≥ 9]
    s3 --> s3: five-seconds [!pictureOk]
    s3 --> s3: five-seconds
    any_state --> any_state: five-seconds
    s5 --> s1: switch
    any_state --> any_state: plugged-in
    any_state --> any_state: unplugged
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Closed |  | initial | The camera is off. |  |
| Opening |  | normal | A worker thread opens the camera. |  |
| Open result |  | choice | The worker checks for a device and opens it. |  |
| Running |  | normal | The camera delivers pictures for the screen, the slicer and the cloud. | [Camera capture thread](camera-capture.md) |
| Closing |  | normal | A worker thread closes the camera. |  |
| Reopening |  | normal | The camera is closed, and after one second it is opened again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Closed | switch |  | Opening | The switch is locked, a wait message appears and a worker thread starts. |  |  | [`tu_settings_w66.cpp:1133`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_settings_w66.cpp#L1133) |
| 1 | Opening | switch |  | Opening | The worker is still busy, so the press is ignored. |  |  | [`tu_settings_w66.cpp:1110`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_settings_w66.cpp#L1110) |
| 2 | Closing | switch |  | Closing | The worker is still busy, so the press is ignored. |  |  | [`tu_settings_w66.cpp:1110`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_settings_w66.cpp#L1110) |
| 3 | Opening | done |  | Open result | The worker looks for the camera and opens it. |  |  | [`ff_batch7_extra.cpp:761`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_extra.cpp#L761) |
| 4 | Reopening | done |  | Open result | The camera was closed and is opened again. |  |  | [`rodata_dbg_free_w15.cpp:159`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/rodata_dbg_free_w15.cpp#L159) |
| 5 | Open result | automatic | `!found` | Closed | No video device was found. The camera setting is turned off and an error appears. |  |  | [`main_window_w20.cpp:158`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w20.cpp#L158) |
| 6 | Open result | automatic | `!opens` | Closed | The device could not be opened. Still pictures stop. |  |  | [`camera_ui.cpp:1157`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp#L1157) |
| 7 | Open result | automatic |  | Running | The camera runs, and the setting is stored for the next start. | `cameraOn = 1`<br>`failures = 0` | `camera-capture` | [`camera_ui.cpp:1183`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp#L1183) |
| 8 | Running | switch | `!threadStarts` | Running | The worker thread could not be created. The camera keeps running. |  |  | [`main_window_methods_w4.cpp:842`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L842) |
| 9 | Running | switch |  | Closing | The switch is locked and a worker thread closes the camera. |  |  | [`tu_settings_w66.cpp:1123`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_settings_w66.cpp#L1123) |
| 10 | Closing | done |  | Closed | The camera is off. The video setting is turned off as well. | `cameraOn = 0` |  | [`camera_ui.cpp:1196`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp#L1196) |
| 11 | Running | five-seconds | `!pictureOk && failures >= 9` | Reopening | The tenth picture in a row failed. The camera is closed and opened again. | `failures = 0`<br>`cameraOn = 0` |  | [`camera_facade.cpp:162`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_facade.cpp#L162) |
| 12 | Running | five-seconds | `!pictureOk` | Running | The picture failed. The camera stays on for now. | `failures++` |  | [`camera_facade.cpp:159`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_facade.cpp#L159) |
| 13 | Running | five-seconds |  | Running | The picture is stored and the count of failures starts over. | `failures = 0` |  | [`camera_facade.cpp:165`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_facade.cpp#L165) |
| 14 | any state | five-seconds |  | same state | The camera is not running, so no picture is taken. |  |  | [`camera_facade.cpp:157`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_facade.cpp#L157) |
| 15 | Reopening | switch |  | Opening | The reopening does not count as busy, so a second worker starts beside it. |  |  | [`tu_settings_w66.cpp:1110`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_settings_w66.cpp#L1110) |
| 16 | any state | plugged-in |  | same state | The settings page offers the camera. This handler does not open it. | `plugged = 1` |  | [`ff_batch11_mainwindow.cpp:1731`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1731) |
| 17 | any state | unplugged |  | same state | The settings page hides the camera. A running camera is not closed here, so the failing pictures end it. | `plugged = 0` |  | [`ff_batch11_mainwindow.cpp:1734`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1734) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `switch` | Camera switch | The user presses the camera switch in the settings. |
| `done` | Worker done | The worker thread finished opening or closing. |
| `five-seconds` | 5 s | The picture thread wakes up. |
| `plugged-in` | Camera plugged in | The application is told that a camera was connected. |
| `unplugged` | Camera unplugged | The application is told that the camera was removed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `found` | input | bool | 1 |  | The camera check finds a video device. |
| `opens` | input | bool | 1 |  | The camera can be opened and delivers pictures. |
| `pictureOk` | input | bool | 1 |  | The next still picture succeeds. |
| `threadStarts` | input | bool | 1 |  | The system can create the worker thread for closing. |
| `failures` | internal | int | 0 | 0 to 10 | Failed still pictures in a row. |
| `plugged` | output | bool | 1 |  | The last camera notification said that a camera is connected. |
| `cameraOn` | output | bool | 0 |  | The rest of the application sees the camera as running. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `Settings::on_camera_clicked` | `0x78980` | code | [`tu_settings_w66.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_settings_w66.cpp) |
| `cameraOpThread` | `0x524ac` | code | [`ff_batch7_extra.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_extra.cpp) |
| `cameraHappendError` | `0x524fc` | code | [`rodata_dbg_free_w15.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/rodata_dbg_free_w15.cpp) |
| `MainWindow::doOpenCameraSync` | `0x51ef4` | code | [`main_window_w20.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w20.cpp) |
| `CameraFacade::openCamera` | `0x231324` | code | [`camera_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp) |
| `CameraFacade::emitSigOpenCamera` | `0x23115c` | code | [`camera_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp) |
| `MainWindow::closeCamera` | `0x51d48` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `CameraFacade::closeCamera` | `0x231364` | code | [`camera_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp) |
| `snapthreadShotPicture` | `0x23252c` | code | [`camera_facade.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_facade.cpp) |
| `MainWindow::slot_cameraNotifyEvent` | `0x55618` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `CameraFacade::emitSigOpenError` | `0x230f20` | code | [`camera_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp) |
| `MainWindow::doCloseCameraSync` | `0x522d8` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::doSetCameraStatus` | `0x51974` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::doCameraErrorReopen` | `0x5183c` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::startCamera` | `0x55754` | code | [`ff_batch8_singletons.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_singletons.cpp) |
| `CameraFacade::startShotPictureThread` | `0x231a08` | code | [`camera_facade.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_facade.cpp) |
| `CameraFacade::emitSigCloseCamera` | `0x230fb4` | code | [`camera_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp) |

## Machines inside this one

- [Camera capture thread](camera-capture.md): CameraControl creates one object that reads the camera and one that serves the pictures over HTTP. Closing waits two seconds for the capture thread, cancels it, waits one more second, and then goes on in any case.
- [Live video stream](rtmp-stream.md): For remote viewing the application encodes camera pictures as H.264 and pushes them to an RTMP server. One failed picture pauses the stream, and closing it takes about five seconds.

## Findings

- If the camera cannot be opened again after an error, nothing tries a second time.

## Open questions and notes

- MainWindow::openCamera is not matched. It is taken to work like closeCamera, which takes the busy flag and starts the worker thread.
- That the picture error signal leads to doCameraErrorReopen is read from the names. The connection is not in the matched code.
