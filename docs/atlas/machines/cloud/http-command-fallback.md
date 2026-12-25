# HTTP command polling

Generated from [`data/cloud/http-command-fallback.json`](../../data/cloud/http-command-fallback.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Cloud services](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Cloud services](cloud-overview.md)

When the MQTT link drops, HttpCmdManager asks the cloud for commands over HTTP. The server sets the poll interval, and the thread stays alive after MQTT returns.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/http-command-fallback)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (feature) | 4 | 16 | `m_threadStarted, m_mqttOnline` |

![State diagram: HTTP command polling](../../svg/cloud/http-command-fallback.svg)

```mermaid
stateDiagram-v2
    state "Stopped" as s0
    state "Standby" as s1
    state "Polling" as s2
    state "Stopping" as s3
    [*] --> s0
    s0 --> s0: mqtt-up [!haveToken]
    s0 --> s0: mqtt-up [!threadStarts]
    s0 --> s1: mqtt-up
    s0 --> s0: mqtt-lost [!haveToken]
    s0 --> s0: mqtt-lost [!threadStarts]
    s0 --> s2: mqtt-lost
    s1 --> s2: mqtt-lost
    s2 --> s1: mqtt-up
    s1 --> s1: mqtt-up
    s2 --> s2: mqtt-lost
    s2 --> s2: heartbeat [!heartbeatOk]
    s2 --> s2: heartbeat [serverInterval ＜ 1 || serverInterval ＞ 600]
    s2 --> s2: heartbeat
    s1 --> s3: stop
    s2 --> s3: stop
    s3 --> s0: thread-ended
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Stopped |  | initial | No polling thread runs. |  |
| Standby |  | normal | The thread runs while MQTT delivers the commands. |  |
| Polling |  | normal | The thread is the only way for commands to reach the printer. |  |
| Stopping |  | normal | The caller waits for the thread to end. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Stopped | mqtt-up | `!haveToken` | Stopped | Without address or token the thread is not started. | `mqttOnline = 1` |  | [`httpcmd_start_w56.cpp:53`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/httpcmd_start_w56.cpp#L53) |
| 1 | Stopped | mqtt-up | `!threadStarts` | Stopped | The thread could not be created. | `mqttOnline = 1` |  | [`httpcmd_start_w56.cpp:94`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/httpcmd_start_w56.cpp#L94) |
| 2 | Stopped | mqtt-up |  | Standby | The thread starts although MQTT works, to deliver pending confirmations. | `mqttOnline = 1` |  | [`app_client_w11.cpp:456`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w11.cpp#L456) |
| 3 | Stopped | mqtt-lost | `!haveToken` | Stopped | Without address or token there is no fallback. | `mqttOnline = 0` |  | [`httpcmd_start_w56.cpp:53`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/httpcmd_start_w56.cpp#L53) |
| 4 | Stopped | mqtt-lost | `!threadStarts` | Stopped | The thread could not be created, so there is no fallback. | `mqttOnline = 0` |  | [`httpcmd_start_w56.cpp:94`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/httpcmd_start_w56.cpp#L94) |
| 5 | Stopped | mqtt-lost |  | Polling | The polling thread starts from the last known message number. | `mqttOnline = 0` |  | [`app_client_w4.cpp:629`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L629) |
| 6 | Standby | mqtt-lost |  | Polling | The time of the last poll is reset, so the next one is due at once. | `mqttOnline = 0` |  | [`http_cmd_manager.cpp:92`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/http_cmd_manager.cpp#L92) |
| 7 | Polling | mqtt-up |  | Standby | MQTT delivers commands again. The thread keeps running. | `mqttOnline = 1` |  | [`http_cmd_manager.cpp:90`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/http_cmd_manager.cpp#L90) |
| 8 | Standby | mqtt-up |  | Standby | The thread already runs, so only address and token are updated. |  |  | [`httpcmd_start_w56.cpp:67`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/httpcmd_start_w56.cpp#L67) |
| 9 | Polling | mqtt-lost |  | Polling | The thread already runs, so only address and token are updated. |  |  | [`httpcmd_start_w56.cpp:67`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/httpcmd_start_w56.cpp#L67) |
| 10 | Polling | heartbeat | `!heartbeatOk` | Polling | The request failed, and the old interval stays. | returns `false` |  | [`tu_http_cmd_w65.cpp:649`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_http_cmd_w65.cpp#L649) |
| 11 | Polling | heartbeat | `serverInterval < 1 \|\| serverInterval > 600` | Polling | The server sent an interval outside 1 to 600 seconds. The printer uses 3 seconds. | `interval = 3`<br>`commandDue = hasCommand`<br>returns `hasCommand` |  | [`tu_http_cmd_w65.cpp:688`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_http_cmd_w65.cpp#L688) |
| 12 | Polling | heartbeat |  | Polling | The printer takes over the interval and learns whether a command waits. | `interval = serverInterval`<br>`commandDue = hasCommand`<br>returns `hasCommand` |  | [`tu_http_cmd_w65.cpp:693`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_http_cmd_w65.cpp#L693) |
| 13 | Standby | stop |  | Stopping | The caller blocks until the thread ends. |  |  | [`http_cmd_manager.cpp:79`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/http_cmd_manager.cpp#L79) |
| 14 | Polling | stop |  | Stopping | The caller blocks until the thread ends, which can take as long as a running request. |  |  | [`http_cmd_manager.cpp:79`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/http_cmd_manager.cpp#L79) |
| 15 | Stopping | thread-ended |  | Stopped | The thread is gone and can be started again. |  |  | [`http_cmd_manager.cpp:82`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/http_cmd_manager.cpp#L82) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `mqtt-up` | MQTT up | The MQTT link is established. |
| `mqtt-lost` | MQTT lost | The MQTT link broke. |
| `heartbeat` | Heartbeat answer | The server answers the heartbeat, or the request fails. |
| `stop` | Stop | The application closes its cloud links. |
| `thread-ended` | Thread ended | The polling thread left its loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `haveToken` | input | bool | 1 |  | Service address and token are both present. |
| `threadStarts` | input | bool | 1 |  | The system can create the polling thread. |
| `heartbeatOk` | input | bool | 1 |  | The heartbeat got a valid answer with code 0. |
| `serverInterval` | input | int | 5 | -1 to 1000 | Poll interval in the heartbeat answer, in seconds. |
| `hasCommand` | input | bool | 0 |  | The heartbeat answer says a command is waiting. |
| `mqttOnline` | output | bool | 0 |  | The polling thread was told that MQTT works. |
| `commandDue` | output | bool | 0 |  | The last heartbeat said that a command is waiting on the server. |
| `interval` | output | int | 3 | 1 to 600 | Current poll interval in seconds. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `HttpCmdManager::start` | `0x1dada4` | code | [`httpcmd_start_w56.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/httpcmd_start_w56.cpp) |
| `AppClient::doNimConnected` | `0x1b84f4` | code | [`app_client_w11.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w11.cpp) |
| `AppClient::doConnectLost` | `0x1b9ba0` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `HttpCmdManager::setMqttOnline` | `0x1d7d28` | code | [`http_cmd_manager.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/http_cmd_manager.cpp) |
| `HttpCmdManager::doHeartbeat` | `0x1dc5d8` | code | [`tu_http_cmd_w65.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_http_cmd_w65.cpp) |
| `HttpCmdManager::stop` | `0x1d7884` | code | [`http_cmd_manager.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/http_cmd_manager.cpp) |
| `HttpCmdManager::HttpCmdManager` | `0x1d5a40` | code | [`http_cmd_manager.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/http_cmd_manager.cpp) |
| `HttpCmdManager::updateAuthToken` | `0x1d7fa0` | code | [`tu_http_cmd_w65.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_http_cmd_w65.cpp) |

## Findings

- Address and token changes are written to the debug log in clear text.

## Open questions and notes

- The thread loop and the function that fetches commands are not matched. Whether heartbeats also run in standby is open; the model shows them only while polling.
- The network object of this class is created with the argument 10. It is probably a time-out in seconds, which was not confirmed.
