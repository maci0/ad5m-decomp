# MQTT connection

Generated from [`data/cloud/mqtt-connection.json`](../../data/cloud/mqtt-connection.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Cloud services](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Cloud services](cloud-overview.md)

MqttManager wraps an MQTT client object. The object is created once credentials exist, subscribes again after every connect, and is stopped only when the client says it is connected.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/mqtt-connection)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (feature) | 5 | 12 | `m_client, m_stopConnect` |

![State diagram: MQTT connection](../../svg/cloud/mqtt-connection.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Connecting" as s1
    state "Online" as s2
    state "Lost" as s3
    state "Stopped" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: connect [!credentials]
    s0 --> s0: connect [!creates]
    s0 --> s1: connect
    s3 --> s1: connect [credentials && creates]
    s4 --> s1: connect [credentials && creates]
    s1 --> s2: connected
    s3 --> s2: connected
    s2 --> s2: message
    s2 --> s3: lost
    s2 --> s4: close
    any_state --> any_state: close
    any_state --> s4: region-switch
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No client object exists. |  |
| Connecting |  | normal | The client object exists and connects to the broker. |  |
| Online |  | normal | The topics are subscribed and commands can arrive. |  |
| Lost |  | normal | The connection broke. The client object still exists. |  |
| Stopped |  | normal | The application asked for a stop. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | connect | `!credentials` | Idle | Without broker address or client id nothing is created. | returns `-1` |  | [`mqtt_close_w35.cpp:235`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_close_w35.cpp#L235) |
| 1 | Idle | connect | `!creates` | Idle | Creating the client failed. The half-built objects are deleted. | returns `-1` |  | [`mqtt_close_w35.cpp:268`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_close_w35.cpp#L268) |
| 2 | Idle | connect |  | Connecting | A client is created that can hold 1000 messages while offline. | `client = 1`<br>`stopFlag = 0`<br>returns `1` |  | [`mqtt_close_w35.cpp:255`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_close_w35.cpp#L255) |
| 3 | Lost | connect | `credentials && creates` | Connecting | The old client is deleted and a new one takes its place. | `stopFlag = 0` |  | [`mqtt_close_w35.cpp:239`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_close_w35.cpp#L239) |
| 4 | Stopped | connect | `credentials && creates` | Connecting | The old client is deleted and a new one takes its place. | `stopFlag = 0` |  | [`mqtt_close_w35.cpp:239`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_close_w35.cpp#L239) |
| 5 | Connecting | connected |  | Online | The printer subscribes to its topics and tells the rest of the application. | `subscribed = 1` |  | [`mqtt_update_mgr.cpp:492`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_update_mgr.cpp#L492) |
| 6 | Lost | connected |  | Online | The library connected again. The same handler runs, so the topics are subscribed again. | `subscribed = 1` |  | [`other_w28.cpp:115`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/other_w28.cpp#L115) |
| 7 | Online | message |  | Online | Topic and text go on to the message handler. | `messages++` |  | [`mqtt_manager_w10.cpp:50`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_manager_w10.cpp#L50) |
| 8 | Online | lost |  | Lost | The cause is logged and the application switches to HTTP polling. | `subscribed = 0` | `http-command-fallback` | [`mqtt_manager_w8.cpp:33`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_manager_w8.cpp#L33) |
| 9 | Online | close |  | Stopped | The printer logs out from the broker. | `stopFlag = 1`<br>`subscribed = 0` |  | [`app_client.cpp:452`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client.cpp#L452) |
| 10 | any state | close |  | same state | The client is not connected, so it is left alone and gets no stop request. |  |  | [`app_client.cpp:451`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client.cpp#L451) |
| 11 | any state | region-switch |  | Stopped | The client is stopped whether or not it is connected, then the printer registers at the new address. | `stopFlag = 1`<br>`subscribed = 0` |  | [`app_client_w4.cpp:648`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L648) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `connect` | Connect | Registration delivered credentials and the connect thread runs. |
| `connected` | Connected | The client library reports an established connection. |
| `lost` | Connection lost | The client library reports a broken connection. |
| `message` | Message | The broker delivers a message. |
| `close` | Close links | The application closes its cloud links. |
| `region-switch` | Region switch | The cloud service address changed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `credentials` | input | bool | 1 |  | Broker address and client id are both present. |
| `creates` | input | bool | 1 |  | The client library can create the client object. |
| `client` | internal | bool | 0 |  | A client object exists. |
| `stopFlag` | internal | bool | 0 |  | MqttManager flag m_stopConnect: a stop was requested. |
| `subscribed` | output | bool | 0 |  | The device topics are subscribed on the current connection. |
| `messages` | output | int | 0 |  | Messages passed to the command parser. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `MqttManager::mqttInit` | `0x3f7d0` | code | [`mqtt_close_w35.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_close_w35.cpp) |
| `MqttManager::onReconnectedSuccess` | `0x40220` | code | [`mqtt_update_mgr.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_update_mgr.cpp) |
| `MqttManager::mqttInit` | `0x3fbe8` | code | [`other_w28.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/other_w28.cpp) |
| `MqttManager::MqttCallback::message_arrived` | `0x42bf0` | code | [`mqtt_manager_w10.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_manager_w10.cpp) |
| `MqttManager::MqttCallback::connection_lost` | `0x42a1c` | code | [`mqtt_manager_w8.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_manager_w8.cpp) |
| `AppClient::closeNim` | `0x1b11e8` | code | [`app_client.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client.cpp) |
| `AppClient::doRegionSwitchReconnect` | `0x1ba98c` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `MqttManager::MqttManager` | `0x3dcc4` | code | [`mqtt_manager_w9.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_manager_w9.cpp) |
| `MqttManager::getMqttCntStatus` | `0x3d660` | code | [`mqtt_update_mgr.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_update_mgr.cpp) |
| `MqttManager::stopConnectMqtt` | `0x42e40` | code | [`mqtt_manager.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_manager.cpp) |
| `MqttManager::connectMqttThreadFunc` | `0x412d4` | code | [`mqtt_update_mgr.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_update_mgr.cpp) |
| `AppClient::setMqttConnectInfo` | `0x1b70f4` | code | [`app_client_w7.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w7.cpp) |

## Findings

- Closing the cloud links while the connection is down sends no stop request to the existing client.

## Open questions and notes

- The connect thread (doConnectMqttInThread), the logout and the message handler are not matched. Retry times, and where m_stopConnect is cleared, are open. The model clears it on a new connect.
- That the library reconnects by itself is read from the log text of the connected handler.
