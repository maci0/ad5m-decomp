# Status upload thread

Generated from [`data/cloud/status-upload.json`](../../data/cloud/status-upload.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Cloud services](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Cloud services](cloud-overview.md) / [Cloud registration](app-registration.md)

A thread sends the printer status about every five seconds. A quick flag cuts the wait short, for example after a remote command, and a stop flag ends the thread.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/status-upload)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (component) | 4 | 17 | `m_quickPost, m_postStatusThreadExit` |

![State diagram: Status upload thread](../../svg/cloud/status-upload.svg)

```mermaid
stateDiagram-v2
    state "Stopped" as s0
    state "Uploading" as s1
    state "Waiting" as s2
    state "Check stop flag" as s3
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: start [handle]
    s0 --> s1: start
    any_state --> any_state: start [handle]
    any_state --> any_state: start
    s1 --> s1: upload-done [postResult ＜ 0 && threads ＞ 1]
    s1 --> s0: upload-done [postResult ＜ 0]
    s1 --> s1: upload-done [postResult == 1]
    s1 --> s2: upload-done
    s2 --> s3: one-second [quick]
    s2 --> s2: one-second [waitLeft ＞ 1]
    s2 --> s3: one-second
    s3 --> s1: [stopFlag && threads ＞ 1]
    s3 --> s0: [stopFlag]
    s3 --> s1
    any_state --> any_state: quick-request [!connected]
    any_state --> any_state: quick-request
    any_state --> any_state: stop
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Stopped |  | initial | No upload thread runs. |  |
| Uploading |  | normal | The thread builds the status and sends it to the cloud. |  |
| Waiting |  | normal | The thread waits up to five seconds before the next upload. |  |
| Check stop flag |  | choice | The thread looks at the stop flag after each wait. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Stopped | start | `handle` | Stopped | An old thread handle is still stored, so no new thread starts. |  |  | [`app_client_w4.cpp:542`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L542) |
| 1 | Stopped | start |  | Uploading | A new thread starts and uploads the first status. | `quick = 0`<br>`stopFlag = 0`<br>`handle = 1`<br>`threads = 1` |  | [`app_client_w4.cpp:552`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L552) |
| 2 | any state | start | `handle` | same state | The upload is already running. |  |  | [`app_client_w4.cpp:544`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L544) |
| 3 | any state | start |  | same state | The handle was cleared but the old thread has not ended. Clearing the stop flag keeps it alive beside the new one. | `quick = 0`<br>`stopFlag = 0`<br>`handle = 1`<br>`threads = min(threads + 1, 4)` |  | [`app_client_w4.cpp:552`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L552) |
| 4 | Uploading | upload-done | `postResult < 0 && threads > 1` | Uploading | One of two threads ends after a failed upload. The other one goes on. | `stopFlag = 0`<br>`threads--` |  | [`free_funcs_w13.cpp:471`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/free_funcs_w13.cpp#L471) |
| 5 | Uploading | upload-done | `postResult < 0` | Stopped | The thread ends. Its handle stays stored. | `stopFlag = 0`<br>`threads = 0` |  | [`free_funcs_w13.cpp:443`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/free_funcs_w13.cpp#L443) |
| 6 | Uploading | upload-done | `postResult == 1` | Uploading | The status was not sent. The thread tries again after half a second. |  |  | [`free_funcs_w13.cpp:445`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/free_funcs_w13.cpp#L445) |
| 7 | Uploading | upload-done |  | Waiting | The status is with the cloud. The thread waits before the next one. | `waitLeft = 5` |  | [`free_funcs_w13.cpp:448`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/free_funcs_w13.cpp#L448) |
| 8 | Waiting | one-second | `quick` | Check stop flag | A fresh upload was requested, so the wait ends early and the stored status text is cleared. | `quick = 0`<br>`waitLeft = 0` |  | [`free_funcs_w13.cpp:455`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/free_funcs_w13.cpp#L455) |
| 9 | Waiting | one-second | `waitLeft > 1` | Waiting | The thread keeps waiting. | `waitLeft--` |  | [`free_funcs_w13.cpp:461`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/free_funcs_w13.cpp#L461) |
| 10 | Waiting | one-second |  | Check stop flag | Five seconds have passed. | `waitLeft = 0` |  | [`free_funcs_w13.cpp:464`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/free_funcs_w13.cpp#L464) |
| 11 | Check stop flag | automatic | `stopFlag && threads > 1` | Uploading | One of two threads ends and clears the stop flag. The other one never sees it. | `stopFlag = 0`<br>`threads--` |  | [`free_funcs_w13.cpp:471`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/free_funcs_w13.cpp#L471) |
| 12 | Check stop flag | automatic | `stopFlag` | Stopped | The thread ends as requested. | `stopFlag = 0`<br>`threads = 0` |  | [`free_funcs_w13.cpp:466`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/free_funcs_w13.cpp#L466) |
| 13 | Check stop flag | automatic |  | Uploading | The next status upload starts. |  |  | [`free_funcs_w13.cpp:441`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/free_funcs_w13.cpp#L441) |
| 14 | any state | quick-request | `!connected` | same state | The link is down, so the request is ignored. |  |  | [`app_client.cpp:407`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client.cpp#L407) |
| 15 | any state | quick-request |  | same state | The current wait will end within 100 ms. | `quick = 1` |  | [`app_client.cpp:410`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client.cpp#L410) |
| 16 | any state | stop |  | same state | The thread is told to end and its handle is forgotten at once. With the link up the wait is also cut short. | `stopFlag = 1`<br>`handle = 0`<br>`quick = connected ? 1 : quick` |  | [`app_client_w4.cpp:447`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L447) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `start` | Start | The message link came up and the application starts the status upload. |
| `upload-done` | Upload done | One status upload returned. |
| `one-second` | 1 s passes | One second passes. |
| `quick-request` | Quick request | A command or a change on the printer asks for a fresh upload. |
| `stop` | Stop | The network goes down or the printer leaves its account. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `postResult` | input | int | 0 | 0 = sent, 1 = try again soon, -1 = stop | Result of the last upload. |
| `connected` | input | bool | 1 |  | The cloud message link is up. |
| `quick` | internal | bool | 0 |  | A fresh upload was requested. |
| `stopFlag` | internal | bool | 0 |  | The thread must end after this round. |
| `handle` | internal | bool | 0 |  | A thread handle is stored, which blocks a second start. |
| `waitLeft` | internal | int | 0 | 0 to 5 | Seconds left before the next upload. The code counts 50 steps of 100 ms. |
| `threads` | output | int | 0 | 0 to 4 | Upload threads that are alive. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `AppClient::startPostStatus` | `0x1b8394` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `appPostStatuThread` | `0x1c0f8c` | code | [`free_funcs_w13.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/free_funcs_w13.cpp) |
| `AppClient::appFastUpdateStatus` | `0x1b11a0` | code | [`app_client.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client.cpp) |
| `AppClient::existThread` | `0x1b6880` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |

## Findings

- A reconnect within five seconds of a stop can leave two upload threads running.
- When the thread ends by itself after a failed upload, the stored handle blocks a restart until the next stop.

## Open questions and notes

- The upload call itself (appStartPostStatus) is not matched. Its results -1, 0 and 1 are read from how the thread reacts.
