# Leaving a cloud account

Generated from [`data/cloud/app-unbind.json`](../../data/cloud/app-unbind.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Cloud services](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Cloud services](cloud-overview.md) / [Cloud registration](app-registration.md)

Removing the printer from its cloud account closes every link first. The printer then tries the server up to three times and waits up to five seconds for the messaging logout.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/app-unbind)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (component) | 7 | 9 |  |

![State diagram: Leaving a cloud account](../../svg/cloud/app-unbind.svg)

```mermaid
stateDiagram-v2
    state "Bound" as s0
    state "Closing links" as s1
    state "Asking server" as s2
    state "Waiting for logout" as s3
    state "Failed" as s4
    state "Left the account" as s5
    state "Registering again" as s6
    [*] --> s0
    s0 --> s1: remove
    s4 --> s1: remove
    s1 --> s2: one-second
    s2 --> s3: request-done [serverAnswers]
    s2 --> s2: request-done [triesLeft ＞ 1]
    s2 --> s4: request-done
    s3 --> s5: logout-seen
    s3 --> s3: one-second [waitLeft ＞ 1]
    s3 --> s6: one-second
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Bound |  | initial | The printer belongs to a cloud account. |  |
| Closing links |  | normal | NIM, MQTT and HTTP polling are stopped and the pages are told. |  |
| Asking server |  | normal | A request to remove this printer is on its way to the server. |  |
| Waiting for logout |  | normal | The server agreed. The printer waits for the messaging logout. |  |
| Failed |  | normal | The server did not answer three times, and the screen reports the failure. |  |
| Left the account |  | final | The messaging service confirmed the logout and the thread ends. |  |
| Registering again |  | final | No logout came in time. The printer acts as removed and registers anew. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Bound | remove |  | Closing links | All cloud links are stopped before the server is asked. |  |  | [`ff_batch8_ui_dialogs.cpp:1107`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L1107) |
| 1 | Failed | remove |  | Closing links | The user tries again. The links are stopped once more. |  |  | [`ff_batch8_ui_dialogs.cpp:1107`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L1107) |
| 2 | Closing links | one-second |  | Asking server | One second after the links closed, the removal request goes out. | `triesLeft = 3` |  | [`ff_batch8_ui_dialogs.cpp:1113`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L1113) |
| 3 | Asking server | request-done | `serverAnswers` | Waiting for logout | The server removed the printer from the account. | `waitLeft = 5` |  | [`small_fp_c_w32.cpp:332`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_fp_c_w32.cpp#L332) |
| 4 | Asking server | request-done | `triesLeft > 1` | Asking server | The request failed. The printer waits five seconds and tries again. | `triesLeft--` |  | [`small_fp_c_w32.cpp:334`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_fp_c_w32.cpp#L334) |
| 5 | Asking server | request-done |  | Failed | The third attempt failed. The screen says so, and the cloud links stay closed. | `triesLeft = 0` |  | [`small_fp_c_w32.cpp:338`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_fp_c_w32.cpp#L338) |
| 6 | Waiting for logout | logout-seen |  | Left the account | The logout flag is set, so the wait ends without further messages. |  |  | [`small_fp_c_w32.cpp:342`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_fp_c_w32.cpp#L342) |
| 7 | Waiting for logout | one-second | `waitLeft > 1` | Waiting for logout | The printer keeps waiting for the logout flag. | `waitLeft--` |  | [`small_fp_c_w32.cpp:343`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_fp_c_w32.cpp#L343) |
| 8 | Waiting for logout | one-second |  | Registering again | Five seconds passed without a logout. The printer reports the removal as done and registers again. | `waitLeft = 0` |  | [`small_fp_c_w32.cpp:350`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_fp_c_w32.cpp#L350) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `remove` | Remove | The owner removes the printer from the account. |
| `request-done` | Request done | The removal request returned with success or failure. |
| `one-second` | 1 s passes | One second passes, before the removal request or in the wait for the logout. |
| `logout-seen` | Logout seen | The messaging service confirms the logout. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `triesLeft` | internal | int | 3 | 0 to 3 | Attempts left to tell the server. |
| `serverAnswers` | input | bool | 1 |  | The server accepts the removal request. |
| `waitLeft` | internal | int | 0 | 0 to 5 | Seconds left to wait for the messaging logout. The code counts 50 steps of 100 ms. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `AppClient::doRemoveFromServer` | `0x1b8fe0` | code | [`ff_batch8_ui_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp) |
| `AppClient::doExistOut` | `0x1b97a4` | code | [`small_fp_c_w32.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_fp_c_w32.cpp) |
| `AppClient::existOut` | `0x1b9090` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::slotExistOutFinished` | `0x1bae1c` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::slotCheckExistFromServer` | `0x1bad50` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::doNimLogouted` | `0x1b99fc` | code | [`ff_batch8_ui_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp) |

## Findings

- After three failed attempts the account still holds the printer, but the printer has already closed its cloud links.

## Open questions and notes

- The request itself (appExistOut) is not matched, so its address and answer format are not described here.
- The matched code names the delayed call doExistOut() without the slot marker that Qt needs, and the slot table of AppClient does not list it. Whether the delay works as written is not verified.
- After a confirmed logout, slotCheckExistFromServer registers the printer again. The signal that calls it is not in the matched code.
