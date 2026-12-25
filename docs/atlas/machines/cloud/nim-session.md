# NIM messaging session

Generated from [`data/cloud/nim-session.json`](../../data/cloud/nim-session.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Cloud services](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Cloud services](cloud-overview.md)

A second message channel uses the NetEase IM service. NimManager starts the SDK once, logs in and watches whether the phone app or a slicer is online. It sends status only when one of them is.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/nim-session)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (feature) | 6 | 22 | `m_connected` |

![State diagram: NIM messaging session](../../svg/cloud/nim-session.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Logging in" as s1
    state "Online" as s2
    state "Login failed" as s3
    state "Offline" as s4
    state "Logging out" as s5
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: connect [!sdkReady && !sdkStarts]
    s3 --> s1: connect
    s4 --> s1: connect
    s0 --> s1: connect
    s1 --> s2: login-reply [loginCode == 20002]
    s1 --> s2: login-reply [loginCode == 200 && loginStep == 3]
    s1 --> s1: login-reply [loginCode == 200]
    s1 --> s3: login-reply
    s2 --> s2: app-presence [!app]
    s2 --> s2: app-presence
    s2 --> s2: slicer-presence [!slicer]
    s2 --> s2: slicer-presence
    s2 --> s2: status [!force && !app && !slicer]
    s2 --> s2: status
    any_state --> any_state: status
    s2 --> s2: direct-message
    s2 --> s2: receipt [awaitAck]
    s4 --> s2: relogin
    s2 --> s4: disconnect
    s2 --> s2: kicked
    s2 --> s5: logout
    s5 --> s0: logout-done
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No login is active. |  |
| Logging in |  | normal | The SDK works through its login steps. |  |
| Online | `m_connected = 1` | normal | The printer is logged in and watches who else is online. |  |
| Login failed |  | normal | The SDK rejected the login. |  |
| Offline |  | normal | The connection dropped. The SDK may log in again by itself. |  |
| Logging out |  | normal | A logout was requested from the SDK. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | connect | `!sdkReady && !sdkStarts` | Idle | The SDK did not start. The function only writes a warning. |  |  | [`nim_manager_w8.cpp:36`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager_w8.cpp#L36) |
| 1 | Login failed | connect |  | Logging in | The SDK is ready from the first attempt, so only the login is repeated. | `awaitAck = 0` |  | [`nim_manager_w8.cpp:40`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager_w8.cpp#L40) |
| 2 | Offline | connect |  | Logging in | The application logs in again. | `awaitAck = 0` |  | [`nim_manager_w8.cpp:40`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager_w8.cpp#L40) |
| 3 | Idle | connect |  | Logging in | The SDK is initialised if needed and the login starts. | `sdkReady = 1`<br>`awaitAck = 0` |  | [`nim_manager_w8.cpp:40`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager_w8.cpp#L40) |
| 4 | Logging in | login-reply | `loginCode == 20002` | Online | This code is handled like a success, whatever step it comes with. |  |  | [`nim_utils_w37.cpp:120`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_utils_w37.cpp#L120) |
| 5 | Logging in | login-reply | `loginCode == 200 && loginStep == 3` | Online | The last step succeeded. The printer subscribes to the presence of its owner for 15 days. |  |  | [`nim_utils_w37.cpp:123`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_utils_w37.cpp#L123) |
| 6 | Logging in | login-reply | `loginCode == 200` | Logging in | An earlier step succeeded, so the login goes on. |  |  | [`nim_utils_w37.cpp:122`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_utils_w37.cpp#L122) |
| 7 | Logging in | login-reply |  | Login failed | The login was refused and the application is told. |  |  | [`nim_utils_w37.cpp:127`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_utils_w37.cpp#L127) |
| 8 | Online | app-presence | `!app` | Online | The phone app came online. The printer sends a fresh status. | `app = 1` |  | [`nim_manager_w22.cpp:117`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager_w22.cpp#L117) |
| 9 | Online | app-presence |  | Online | The phone app went offline. | `app = 0` |  | [`nim_manager_w22.cpp:119`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager_w22.cpp#L119) |
| 10 | Online | slicer-presence | `!slicer` | Online | The slicer came online. The printer sends a fresh status. | `slicer = 1` |  | [`nim_manager_w22.cpp:124`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager_w22.cpp#L124) |
| 11 | Online | slicer-presence |  | Online | The slicer went offline. | `slicer = 0` |  | [`nim_manager_w22.cpp:126`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager_w22.cpp#L126) |
| 12 | Online | status | `!force && !app && !slicer` | Online | Nobody is listening, so the status is dropped. |  |  | [`nim_w25.cpp:134`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_w25.cpp#L134) |
| 13 | Online | status |  | Online | The status goes to the group of this printer. | `sent++` |  | [`nim_w25.cpp:136`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_w25.cpp#L136) |
| 14 | any state | status |  | same state | The printer is not logged in, so the status is dropped. |  |  | [`nim_w25.cpp:130`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_w25.cpp#L130) |
| 15 | Online | direct-message |  | Online | The message goes to both accounts. The printer waits for the receipt of the second one. | `awaitAck = 1` |  | [`ff_batch10_net_cloud.cpp:1029`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_net_cloud.cpp#L1029) |
| 16 | Online | receipt | `awaitAck` | Online | The awaited message is out, so the logout can go on. | `awaitAck = 0` |  | [`nim_manager_w22.cpp:97`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager_w22.cpp#L97) |
| 17 | Offline | relogin |  | Online | The SDK restored the session and the login handler runs again. | `awaitAck = 0` |  | [`nim_manager_w9.cpp:82`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager_w9.cpp#L82) |
| 18 | Online | disconnect |  | Offline | The application drops its registration and counts the lost session. |  | `app-registration` | [`nim_manager.cpp:231`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager.cpp#L231) |
| 19 | Online | kicked |  | Online | Only a flag is cleared. The rest of the application is not told by this callback. |  |  | [`free_nim_cb_w13.cpp:31`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/free_nim_cb_w13.cpp#L31) |
| 20 | Online | logout |  | Logging out | The printer asks the SDK to log out. |  |  | [`flashforge_app_extra.cpp:1053`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_app_extra.cpp#L1053) |
| 21 | Logging out | logout-done |  | Idle | The session is over. The cleanup function that runs next is empty, so the SDK stays loaded. | `awaitAck = 0` |  | [`nim_manager.cpp:266`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager.cpp#L266) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `connect` | Connect | The application starts the NIM connection. |
| `login-reply` | Login reply | The SDK reports one login step. |
| `app-presence` | Phone app on or off | The SDK reports that the phone app came online or went offline. |
| `slicer-presence` | Slicer on or off | The SDK reports that the slicer came online or went offline. |
| `status` | Send status | The application has a status message for the group. |
| `direct-message` | Direct message | The application sends a message to the phone app and the slicer accounts. |
| `receipt` | Receipt | The SDK reports that the awaited message was sent. |
| `relogin` | Automatic relogin | The SDK logged in again by itself. |
| `disconnect` | Disconnected | The SDK lost its connection. |
| `kicked` | Kicked out | Another login with the same account ended this one. |
| `logout` | Logout | The application closes its cloud links. |
| `logout-done` | Logout done | The SDK confirms the logout. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `sdkStarts` | input | bool | 1 |  | The SDK accepts its configuration. |
| `loginCode` | input | int | 200 | 200 = success, 20002 = also handled as success | Result code of the login callback. |
| `loginStep` | input | int | 3 | 0 to 3 | Login step reported with the code. Step 3 is the last one. |
| `force` | input | bool | 0 |  | The sender wants the message delivered even if nobody listens. |
| `sdkReady` | internal | bool | 0 |  | The SDK is initialised. |
| `app` | internal | bool | 0 |  | The phone app of the owner is online. |
| `slicer` | internal | bool | 0 |  | The slicer of the owner is online. |
| `awaitAck` | internal | bool | 0 |  | A direct message was sent and its receipt is awaited. |
| `sent` | output | int | 0 |  | Status messages sent to the group. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `NimManager::startConnectNim` | `0x25c584` | code | [`nim_manager_w8.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager_w8.cpp) |
| `NimLoginCB` | `0x257738` | code | [`nim_utils_w37.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_utils_w37.cpp) |
| `NimManager::dealSubscribeMsg` | `0x257224` | code | [`nim_manager_w22.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager_w22.cpp) |
| `NimManager::sendTeamDataMsg` | `0x25ad84` | code | [`nim_w25.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_w25.cpp) |
| `NimManager::sendP2PDataMsg` | `0x259fcc` | code | [`ff_batch10_net_cloud.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_net_cloud.cpp) |
| `NimManager::doNimSendMsgCB` | `0x255f48` | code | [`nim_manager_w22.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager_w22.cpp) |
| `NimManager::doRelogin` | `0x256820` | code | [`nim_manager_w9.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager_w9.cpp) |
| `NimManager::disconnectNim` | `0x255014` | code | [`nim_manager.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager.cpp) |
| `NimKickOutCB` | `0x2558c0` | code | [`free_nim_cb_w13.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/free_nim_cb_w13.cpp) |
| `NimManager::stopConnectNim` | `0x254f30` | code | [`flashforge_app_extra.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_app_extra.cpp) |
| `NimManager::nimLogoutSucess` | `0x2551b8` | code | [`nim_manager.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager.cpp) |
| `NimManager::nimCleanup` | `0x255000` | code | [`nim_manager.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager.cpp) |
| `NimManager::NimManager` | `0x255cc0` | code | [`nim_w27.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_w27.cpp) |
| `NimManager::nimInit` | `0x256cd8` | code | [`nim_w26.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_w26.cpp) |
| `NimManager::nimLogin` | `0x25820c` | code | [`nim_w27.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_w27.cpp) |
| `NimManager::nimLoginSucess` | `0x2564c8` | code | [`nim_w25.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_w25.cpp) |
| `NimAutoReloginCB` | `0x256a80` | code | [`small_fp_e_w32.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_fp_e_w32.cpp) |
| `NimDisconnectCB` | `0x2551b0` | code | [`nim_manager.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager.cpp) |
| `NimLogoutCB` | `0x255360` | code | [`nim_manager.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/nim_manager.cpp) |

## Findings

- The login writes the account and its token to the debug log.

## Open questions and notes

- NimManager marks its session with unnamed flags at 0x28 to 0x34. Their meaning here is read from the code that sets them.
- Code 20002 is the SDK value the callback tests for. Its official meaning is not in the repository.
