# FlashCloud print status

Generated from [`data/cloud/flash-client-status.json`](../../data/cloud/flash-client-status.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Cloud services](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Cloud services](cloud-overview.md)

The older FlashCloud client keeps a printer status and a job status. Every change is sent two seconds later. What is sent is the status at that moment, not the one that caused the message.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/flash-client-status)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 6 | 18 | `PrinterStatus.status, detail.jobStatus` |

![State diagram: FlashCloud print status](../../svg/cloud/flash-client-status.svg)

```mermaid
stateDiagram-v2
    state "Stopped" as s0
    state "Ready" as s1
    state "Busy" as s2
    state "Printing" as s3
    state "Paused" as s4
    state "Completed" as s5
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: network-ready [!startOk]
    s0 --> s1: network-ready
    s1 --> s2: busy
    s2 --> s1: free
    s1 --> s3: print
    s2 --> s3: print
    s3 --> s4: pause
    s4 --> s3: resume
    s3 --> s3: resume
    s3 --> s1: cancel
    s4 --> s1: cancel
    s3 --> s5: complete
    s5 --> s1: idle
    s5 --> s3: print
    s0 --> s0: error
    any_state --> s1: error
    any_state --> any_state: two-seconds [pending ＞ 0]
    any_state --> s0: stop
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Stopped | `m_isStart = 0` | initial | The FlashCloud client does not run and ignores status changes. |  |
| Ready | `status = ready` | normal | The printer can take a job. |  |
| Busy | `status = busy` | normal | The printer is occupied without a cloud job. |  |
| Printing | `jobStatus = printing` | normal | A job is running. |  |
| Paused | `jobStatus = paused` | normal | The job is paused. |  |
| Completed | `jobStatus = completed` | normal | The job is finished and still shown. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Stopped | network-ready | `!startOk` | Stopped | The client did not start. It is deleted, and the other cloud clients are not started either. |  |  | [`main_window_methods_w4.cpp:863`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L863) |
| 1 | Stopped | network-ready |  | Ready | The client runs and reports the printer status. |  |  | [`main_window_methods_w4.cpp:860`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L860) |
| 2 | Ready | busy |  | Busy | The cloud will see the printer as busy. | `pending++` |  | [`flash_client_w4.cpp:213`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w4.cpp#L213) |
| 3 | Busy | free |  | Ready | The printer can take jobs again. | `pending++` |  | [`flash_client_w4.cpp:228`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w4.cpp#L228) |
| 4 | Ready | print |  | Printing | The job and its file name are stored for the next status message. | `job = 1`<br>`pending++` |  | [`tu_flash_client_w66.cpp:656`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_flash_client_w66.cpp#L656) |
| 5 | Busy | print |  | Printing | The job and its file name are stored for the next status message. | `job = 1`<br>`pending++` |  | [`tu_flash_client_w66.cpp:656`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_flash_client_w66.cpp#L656) |
| 6 | Printing | pause |  | Paused | The job is reported as paused. | `job = 2`<br>`pending++` |  | [`flash_client_w4.cpp:243`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w4.cpp#L243) |
| 7 | Paused | resume |  | Printing | The job is reported as printing again. | `job = 1`<br>`pending++` |  | [`flash_client_w4.cpp:285`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w4.cpp#L285) |
| 8 | Printing | resume |  | Printing | The job is not paused, so the request is ignored. |  |  | [`flash_client_w4.cpp:283`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w4.cpp#L283) |
| 9 | Printing | cancel |  | Ready | The status becomes canceled and is cleared again in the same call, before anything is sent. | `job = 0`<br>`pending += 2` |  | [`flash_client_w4.cpp:304`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w4.cpp#L304) |
| 10 | Paused | cancel |  | Ready | The status becomes canceled and is cleared again in the same call, before anything is sent. | `job = 0`<br>`pending += 2` |  | [`flash_client_w4.cpp:304`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w4.cpp#L304) |
| 11 | Printing | complete |  | Completed | The job is reported as completed, twice. | `job = 3`<br>`pending += 2` |  | [`flash_client_w4.cpp:268`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w4.cpp#L268) |
| 12 | Completed | idle |  | Ready | All job data is cleared and the idle status is sent twice. | `job = 0`<br>`pending += 2` |  | [`flash_client_w4.cpp:365`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w4.cpp#L365) |
| 13 | Completed | print |  | Printing | The next job starts. | `job = 1`<br>`pending++` |  | [`tu_flash_client_w66.cpp:656`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_flash_client_w66.cpp#L656) |
| 14 | Stopped | error |  | Stopped | The client does not run, so the error is not stored. |  |  | [`flash_client_w7.cpp:75`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w7.cpp#L75) |
| 15 | any state | error |  | Ready | The error and its text are stored and cleared again in the same call, before anything is sent. | `job = 0`<br>`pending += 2` |  | [`flash_client_w7.cpp:98`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w7.cpp#L98) |
| 16 | any state | two-seconds | `pending > 0` | same state | The status stored at this moment goes to the cloud client. | `pending--`<br>`sentJob = job` |  | [`flash_client_w4.cpp:169`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w4.cpp#L169) |
| 17 | any state | stop |  | Stopped | The client stops and the cloud symbol goes off. | `job = 0`<br>`pending = 0` |  | [`tu_flash_client_w66.cpp:779`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_flash_client_w66.cpp#L779) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `network-ready` | Network ready | The network is up and FlashCloud is enabled. |
| `busy` | Printer busy | The printer starts an operation that is not a cloud job. |
| `free` | Printer free | That operation ended. |
| `print` | Print starts | A print job starts. |
| `pause` | Pause | The job is paused. |
| `resume` | Resume | The job is resumed. |
| `cancel` | Cancel | The job is cancelled. |
| `complete` | Complete | The job is finished. |
| `idle` | Back to idle | The user closes the print page. |
| `error` | Error | The job fails before or during the start. |
| `two-seconds` | 2 s pass | The delay of one waiting status message ends. |
| `stop` | Stop | The FlashCloud client is stopped. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `startOk` | input | bool | 1 |  | FlashClient::start returns zero or more. |
| `job` | internal | int | 0 | 0 = none, 1 = printing, 2 = paused, 3 = completed, 4 = canceled, 5 = error | Job status on the printer. |
| `pending` | internal | int | 0 | 0 to  | Status messages waiting for their two-second delay. |
| `sentJob` | output | int | 0 | 0 = none, 1 = printing, 2 = paused, 3 = completed, 4 = canceled, 5 = error | Job status the cloud received last. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `MainWindow::connectNetworkDo` | `0x52d8c` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `FlashClient::setPrinterBusy` | `0x105868` | code | [`flash_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w4.cpp) |
| `FlashClient::setPrinterReady` | `0x105a34` | code | [`flash_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w4.cpp) |
| `FlashClient::startPrint` | `0x106fa4` | code | [`tu_flash_client_w66.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_flash_client_w66.cpp) |
| `FlashClient::doCmdPause` | `0x106184` | code | [`flash_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w4.cpp) |
| `FlashClient::doCmdResume` | `0x106dc0` | code | [`flash_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w4.cpp) |
| `FlashClient::doCmdCancel` | `0x107258` | code | [`flash_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w4.cpp) |
| `FlashClient::completePrint` | `0x106c00` | code | [`flash_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w4.cpp) |
| `FlashClient::idlePrint` | `0x1089a0` | code | [`flash_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w4.cpp) |
| `FlashClient::handleError` | `0x1090f8` | code | [`flash_client_w7.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w7.cpp) |
| `FlashClient::delaySetStatus` | `0x102140` | code | [`flash_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w4.cpp) |
| `FlashClient::clouldStop` | `0x108ec0` | code | [`tu_flash_client_w66.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_flash_client_w66.cpp) |
| `FlashClient::setStatus` | `0x105528` | code | [`flash_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w4.cpp) |
| `FlashClient::cancelthreadPrint` | `0x108bd8` | code | [`flash_client_w14.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flash_client_w14.cpp) |
| `FlashClient::machineStatusMonitor` | `0x104858` | code | [`flashclient_w47.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashclient_w47.cpp) |
| `threadPrint` | `0x105f98` | code | [`thread_print_w63.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/thread_print_w63.cpp) |
| `threadStatus` | `0x2c9cb4` | code | [`ffup_o0_w18.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ffup_o0_w18.cpp) |

## Findings

- The states canceled and error are overwritten before their status message is sent.

## Open questions and notes

- FlashClient::start is not matched. Its return value is read from the caller.
- A separate thread sends the stored status at a fixed interval as well. A status that lives only inside one call can reach the cloud only if that thread copies it in the same instant.
