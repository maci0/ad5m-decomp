# Cloud registration

Generated from [`data/cloud/app-registration.json`](../../data/cloud/app-registration.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Cloud services](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Cloud services](cloud-overview.md)

AppClient registers the printer once. It then keeps a registered flag that blocks further attempts until the link is closed. A change of service address forces a new registration.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/app-registration)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 6 | 20 | `m_tidReg, m_isCnt` |

![State diagram: Cloud registration](../../svg/cloud/app-registration.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "No address" as s1
    state "Registering" as s2
    state "Accepted" as s3
    state "Registered" as s4
    state "Registered, LAN only" as s5
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: register [!addressKnown]
    s0 --> s0: register [!threadStarts]
    s0 --> s2: register
    s1 --> s1: register
    s2 --> s2: register
    s4 --> s4: register
    s5 --> s5: register
    any_state --> any_state: address-update [addressKnown && !addressChanged]
    s0 --> s2: address-update
    s1 --> s2: address-update
    any_state --> s2: address-update
    s2 --> s3: success
    s3 --> s5: [lanMode]
    s3 --> s4
    s2 --> s2: timeout
    s4 --> s4: login-failed [reconnectOnce]
    s4 --> s4: login-failed
    s4 --> s0: session-lost
    any_state --> any_state: account-gone
    any_state --> s0: stop
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Idle | `m_tidReg = 0, m_isCnt = 0` | initial | No registration is held and no thread runs. |  |
| No address |  | normal | Registration waits for a service address. |  |
| Registering | `m_tidReg != 0` | normal | The registration thread is running. |  |
| Accepted |  | choice | The cloud accepted the printer and the application decides what to start. |  |
| Registered | `m_isCnt = 1` | normal | The printer holds a token and passed the message credentials to MQTT. |  |
| Registered, LAN only | `m_isCnt = 1` | normal | The cloud accepted the printer, but nothing further is started. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | register | `!addressKnown` | No address | No address is stored. The printer asks for one in fast mode and does not register. | `fastLookup = 1`<br>returns `0` |  | [`app_client_w23.cpp:532`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w23.cpp#L532) |
| 1 | Idle | register | `!threadStarts` | Idle | The thread could not be created. Nothing retries at this point. | `registered = 0`<br>`againFlag = 0`<br>returns `-1` |  | [`app_client_w23.cpp:558`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w23.cpp#L558) |
| 2 | Idle | register |  | Registering | The old token is cleared and a new registration thread starts. | `registered = 0`<br>`againFlag = 0`<br>returns `0` |  | [`app_client_w23.cpp:555`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w23.cpp#L555) |
| 3 | No address | register |  | No address | There is still no address, so the printer asks for one again. | returns `0` |  | [`app_client_w23.cpp:533`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w23.cpp#L533) |
| 4 | Registering | register |  | Registering | A registration is already running. The call only leaves a flag. | `againFlag = 1`<br>returns `0` |  | [`app_client_w23.cpp:538`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w23.cpp#L538) |
| 5 | Registered | register |  | Registered | The printer already counts as registered. The call only leaves a flag. | `againFlag = 1`<br>returns `0` |  | [`app_client_w23.cpp:538`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w23.cpp#L538) |
| 6 | Registered, LAN only | register |  | Registered, LAN only | The printer already counts as registered. The call only leaves a flag. | `againFlag = 1`<br>returns `0` |  | [`app_client_w23.cpp:538`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w23.cpp#L538) |
| 7 | any state | address-update | `addressKnown && !addressChanged` | same state | The address is the one already in use, so nothing changes. |  |  | [`app_client_w4.cpp:671`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L671) |
| 8 | Idle | address-update |  | Registering | The new address is stored and registration starts. | `addressKnown = 1`<br>`againFlag = 0` |  | [`app_client_w4.cpp:678`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L678) |
| 9 | No address | address-update |  | Registering | The first address arrived and registration starts. | `addressKnown = 1`<br>`againFlag = 0` |  | [`app_client_w4.cpp:678`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L678) |
| 10 | any state | address-update |  | Registering | The service moved to another address. MQTT is dropped, the old thread gets one second to end, and the printer registers again. | `registered = 0`<br>`againFlag = 0` | `mqtt-connection` | [`app_client_w4.cpp:676`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L676) |
| 11 | Registering | success |  | Accepted | The printer counts as registered and address lookups return to the slow pace. | `registered = 1`<br>`fastLookup = 0` |  | [`app_client_w7.cpp:448`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w7.cpp#L448) |
| 12 | Accepted | automatic | `lanMode` | Registered, LAN only | LAN-only mode is on, so no message link is started. |  |  | [`appclient_reg_w49.cpp:182`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/appclient_reg_w49.cpp#L182) |
| 13 | Accepted | automatic |  | Registered | The file list is sent to the cloud and MQTT gets its credentials. | `retryTimes = 0` | `mqtt-connection` | [`appclient_reg_w49.cpp:199`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/appclient_reg_w49.cpp#L199) |
| 14 | Registering | timeout |  | Registering | The pages that wait for a cloud code show a time-out, and the printer looks up its service address again. | `reconnectOnce = 0` |  | [`ff_batch8_ui_dialogs.cpp:1087`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L1087) |
| 15 | Registered | login-failed | `reconnectOnce` | Registered | The main window asks for a new registration once. AppClient still counts as registered, so the request ends as a flag. | `reconnectOnce = 0`<br>`againFlag = 1` |  | [`ff_batch11_mainwindow.cpp:1415`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1415) |
| 16 | Registered | login-failed |  | Registered | The printer only looks up its service address again. |  |  | [`app_client.cpp:464`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client.cpp#L464) |
| 17 | Registered | session-lost |  | Idle | The registration is dropped and the lost session is counted. | `registered = 0`<br>`retryTimes++` |  | [`ff_batch8_ui_dialogs.cpp:1142`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L1142) |
| 18 | any state | account-gone |  | same state | The pages are told that the printer has no owner any more, and address lookups speed up. | `againFlag = 1`<br>`fastLookup = 1` |  | [`app_client_w7.cpp:437`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w7.cpp#L437) |
| 19 | any state | stop |  | Idle | The registration is dropped. A running thread is asked to stop and gets up to one second. | `registered = 0` |  | [`app_client_w4.cpp:437`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L437) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `register` | Register | Some part of the application calls appStartRegister. |
| `success` | Success reply | The registration thread reports success. |
| `timeout` | Time-out | The registration thread reports that no usable answer came. |
| `address-update` | Address update | The domain manager reports a service address. |
| `login-failed` | Login failed | The messaging service rejects the credentials from registration. |
| `session-lost` | Session lost | The messaging session ends. |
| `account-gone` | Account gone | The domain manager finds that the printer has no owner any more. |
| `stop` | Stop | The network goes down, LAN-only mode starts or the printer is removed from the account. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `addressKnown` | internal | bool | 0 |  | A cloud service address is stored. |
| `addressChanged` | input | bool | 1 |  | The address in the update differs from the stored one. |
| `lanMode` | input | bool | 0 |  | LAN-only mode is on. |
| `threadStarts` | input | bool | 1 |  | The system can create the registration thread. |
| `reconnectOnce` | internal | bool | 1 |  | MainWindow flag m_appOpen. It allows one new registration after a failed login. |
| `registered` | output | bool | 0 |  | AppClient flag m_isCnt: the cloud accepted this printer. |
| `fastLookup` | output | bool | 0 |  | The domain manager retries every few seconds instead of every five minutes. |
| `againFlag` | output | bool | 0 |  | AppClient flag m_accountCleared. Its reader is not in the matched code. |
| `retryTimes` | output | int | 0 | 0 to  | Counter of lost sessions, shown to the user interface. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `AppClient::appStartRegister` | `0x1ba664` | code | [`app_client_w23.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w23.cpp) |
| `AppClient::slotDomainChanged` | `0x1bab04` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::emitRegisterSuccess` | `0x1b6e8c` | code | [`app_client_w7.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w7.cpp) |
| `AppClient::doRegSuccess` | `0x1b7270` | code | [`appclient_reg_w49.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/appclient_reg_w49.cpp) |
| `AppClient::registerTimeOut` | `0x1b67a4` | code | [`ff_batch8_ui_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp) |
| `MainWindow::doMainNimLoginFailed` | `0x4e12c` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `AppClient::doNimLoginFailed` | `0x1b1220` | code | [`app_client.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client.cpp) |
| `AppClient::doNimDisconnected` | `0x1b9ae4` | code | [`ff_batch8_ui_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp) |
| `AppClient::slotAccountCleared` | `0x1b66b8` | code | [`app_client_w7.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w7.cpp) |
| `AppClient::existThread` | `0x1b6880` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `MainWindow::doRegTimeOut` | `0x4daa8` | code | [`ff_batch11_mainwindow.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp) |
| `AppClient::doRegionSwitchReconnect` | `0x1ba98c` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::appNimStop` | `0x1b8e58` | code | [`ff_batch8_ui_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp) |

## Machines inside this one

- [Leaving a cloud account](app-unbind.md): A printer can leave its cloud account from either side. On the printer, a thread asks the server up to three times and waits up to five seconds for the messaging logout. If the server removes the printer, it closes its links and registers again one second later.
- [Status upload thread](status-upload.md): A thread sends the printer status about every five seconds. A quick flag cuts the wait short, for example after a remote command, and a stop flag ends the thread.

## Findings

- After a failed login the request to register again has no direct effect, because doNimLoginFailed leaves m_isCnt set.

## Open questions and notes

- The body of the registration thread (appRegThread) is not matched. What it sends, how often it retries and when it reads the m_accountCleared flag are open.
- What starts a new registration after a lost session is not in the matched code. The same is true for the place that sets m_appOpen; the model starts with it set.
