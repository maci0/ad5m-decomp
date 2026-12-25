# Cloud slicing dialogs

Generated from [`data/cloud/cloud-slicing.json`](../../data/cloud/cloud-slicing.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Cloud services](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Cloud services](cloud-overview.md)

A model can be sliced in the cloud and printed from there. The main window shows a queue dialog, a progress dialog and a loading dialog in turn, and marks the machine as occupied.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/cloud-slicing)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 6 | 21 | `machine status` |

![State diagram: Cloud slicing dialogs](../../svg/cloud/cloud-slicing.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "In queue" as s1
    state "Slicing" as s2
    state "Loading" as s3
    state "Downloading" as s4
    state "Dialogs closed, status kept" as s5
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: queued
    s1 --> s1: queued
    s2 --> s1: queued
    s3 --> s3: queued
    s5 --> s1: queued [status == 15]
    s5 --> s5: queued
    s1 --> s1: queue-moved
    s1 --> s2: slicing-started
    s2 --> s2: progress
    s1 --> s3: sliced
    s2 --> s3: sliced
    any_state --> s0: ended
    s1 --> s1: cancel [!confirm]
    s1 --> s0: cancel
    s2 --> s2: cancel [!confirm]
    s2 --> s0: cancel
    s3 --> s4: download [networkUp]
    s3 --> s5: download
    s4 --> s5: download-closed
    s0 --> s0: disconnected
    any_state --> s5: disconnected
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Idle | `0` | initial | No slicing dialog is open. |  |
| In queue | `15` | normal | The dialog shows the place in the queue. |  |
| Slicing | `15` | normal | The dialog shows the slicing progress. |  |
| Loading | `16` | normal | Slicing is done. The dialog waits for the file. |  |
| Downloading |  | normal | The download dialog shows the progress of the file. |  |
| Dialogs closed, status kept | `15 or 16` | normal | The dialogs are gone, but the machine status still says cloud slicing or loading. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | queued |  | In queue | The queue dialog opens and the printer counts as occupied. | `status = 15`<br>`queuePlace = queueArg` |  | [`main_window_dbg_w12.cpp:374`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w12.cpp#L374) |
| 1 | In queue | queued |  | In queue | The dialog is already open and keeps its old number. |  |  | [`main_window_dbg_w12.cpp:373`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w12.cpp#L373) |
| 2 | Slicing | queued |  | In queue | The progress dialog closes and the queue dialog opens for the new job. | `status = 15`<br>`queuePlace = queueArg`<br>`percent = 0` |  | [`main_window_dbg_w12.cpp:365`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w12.cpp#L365) |
| 3 | Loading | queued |  | Loading | The printer is not idle, so the new job gets no dialog. |  |  | [`main_window_dbg_w12.cpp:372`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w12.cpp#L372) |
| 4 | Dialogs closed, status kept | queued | `status == 15` | In queue | The old slicing status is reset and the queue dialog opens. | `status = 15`<br>`queuePlace = queueArg` |  | [`main_window_dbg_w12.cpp:370`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w12.cpp#L370) |
| 5 | Dialogs closed, status kept | queued |  | Dialogs closed, status kept | The status still says loading, so the new job gets no dialog. |  |  | [`main_window_dbg_w12.cpp:372`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w12.cpp#L372) |
| 6 | In queue | queue-moved |  | In queue | The dialog shows the new place. | `queuePlace = queueArg` |  | [`ff_batch11_mainwindow.cpp:2088`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L2088) |
| 7 | In queue | slicing-started |  | Slicing | The progress dialog takes over. | `percent = 0` |  | [`moc_main_window_metacall.cpp:225`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_main_window_metacall.cpp#L225) |
| 8 | Slicing | progress |  | Slicing | The bar shows the progress, limited to 0 to 100 percent. | `percent = max(0, min(percentArg, 100))` |  | [`ff_batch11_dialogs.cpp:2402`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L2402) |
| 9 | In queue | sliced |  | Loading | The loading dialog replaces the queue dialog. | `status = 16` |  | [`ff_batch11_mainwindow.cpp:2161`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L2161) |
| 10 | Slicing | sliced |  | Loading | The loading dialog replaces the progress dialog. | `status = 16` |  | [`ff_batch11_mainwindow.cpp:2161`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L2161) |
| 11 | any state | ended |  | Idle | All dialogs close and the printer is free again. | `status = 0` |  | [`ff_batch11_mainwindow.cpp:2140`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L2140) |
| 12 | In queue | cancel | `!confirm` | In queue | The user answered No, or the dialog closed meanwhile. |  |  | [`ff_batch11_dialogs.cpp:2388`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L2388) |
| 13 | In queue | cancel |  | Idle | The cloud is told to cancel the job and the printer is free again. | `status = 0` |  | [`ff_batch11_mainwindow.cpp:2119`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L2119) |
| 14 | Slicing | cancel | `!confirm` | Slicing | The user answered No, or slicing finished meanwhile. |  |  | [`ff_batch11_dialogs.cpp:2414`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L2414) |
| 15 | Slicing | cancel |  | Idle | The cloud is told to cancel the job and the printer is free again. | `status = 0` |  | [`ff_batch11_mainwindow.cpp:2119`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L2119) |
| 16 | Loading | download | `networkUp` | Downloading | The loading dialog closes and the download dialog opens. |  |  | [`main_window_dbg_w12.cpp:285`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w12.cpp#L285) |
| 17 | Loading | download |  | Dialogs closed, status kept | The loading dialog closes. Without a network no download dialog opens. |  |  | [`main_window_dbg_w12.cpp:282`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w12.cpp#L282) |
| 18 | Downloading | download-closed |  | Dialogs closed, status kept | The download dialog closes. This function does not touch the machine status. |  |  | [`ff_batch11_mainwindow.cpp:1668`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1668) |
| 19 | Idle | disconnected |  | Idle | No slicing dialog is open, so nothing changes here. |  |  | [`ff_batch11_mainwindow.cpp:1535`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1535) |
| 20 | any state | disconnected |  | Dialogs closed, status kept | All dialogs close. This function does not reset the machine status. |  |  | [`ff_batch11_mainwindow.cpp:1530`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1530) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `queued` | Queued | The cloud put the slicing job into its queue. |
| `queue-moved` | Queue moved | The cloud reports a new queue position. |
| `slicing-started` | Slicing started | The cloud starts to slice the model. |
| `progress` | Progress | The cloud reports slicing progress. |
| `sliced` | Sliced | The cloud finished slicing. |
| `ended` | Ended | The cloud ends the slicing job without a result. |
| `cancel` | Cancel button | The user presses the cancel button of the open dialog. |
| `download` | Download starts | The application starts to download the print file. |
| `download-closed` | Download closed | The download ended or failed. |
| `disconnected` | Account disconnected | The printer leaves the cloud account. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `queueArg` | input | int | 4 | 0 to  | Queue position in the message from the cloud. |
| `percentArg` | input | int | 40 | -20 to 200 | Progress in the message from the cloud. |
| `confirm` | input | bool | 1 |  | The user answers Yes to the question whether to cancel. |
| `networkUp` | input | bool | 1 |  | The printer has a network address. |
| `status` | output | int | 0 | 0 = idle, 15 = cloud slicing, 16 = cloud loading | Machine status kept by the main window. |
| `queuePlace` | output | int | 0 |  | Queue position on the screen. |
| `percent` | output | int | 0 | 0 to 100 | Progress on the screen. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `MainWindow::doCloudSliceQueueStart` | `0x5ae38` | code | [`main_window_dbg_w12.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w12.cpp) |
| `MainWindow::doCloudSliceQueueUpdate` | `0x5b284` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::qt_static_metacall` | `0x266894` | code | [`moc_main_window_metacall.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_main_window_metacall.cpp) |
| `CloudSliceProgressDialog::setProgressValue` | `0x2648a8` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `MainWindow::doCloudSliceCompleted` | `0x5b82c` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::doCloudSliceEnd` | `0x5b760` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `CloudSliceQueueDialog::on_btn_cancel_clicked` | `0x263be0` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `MainWindow::doDeviceCancelSlice` | `0x5b6a0` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `CloudSliceProgressDialog::on_btn_cancel_clicked` | `0x26494c` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `MainWindow::cloudProgressShow` | `0x53874` | code | [`main_window_dbg_w12.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_dbg_w12.cpp) |
| `MainWindow::cloudProgressClose` | `0x53bfc` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::doMainAppDisconnect` | `0x514b4` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `MainWindow::doCloudSliceProgressUpdate` | `0x5b33c` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `CloudSliceQueueDialog::closeEvent` | `0x264230` | code | [`ff_batch7_ui2.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui2.cpp) |
| `AppClient::doDeviceSliceCancel` | `0x1c9ed4` | code | [`appclient_w48.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/appclient_w48.cpp) |
| `MainWindow::closeCloudSliceWidget` | `0x5a414` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |

## Findings

- A second queue message leaves the old number on the screen, because the number is set only when the dialog is created.

## Open questions and notes

- The handler for the start of slicing (doCloudSliceStart) exists in the slot table but its body is not matched. That it opens the progress dialog is read from the update handler.
- Other code may reset the machine status after a disconnect or a download, for example when a print starts. No such code was looked at here.
