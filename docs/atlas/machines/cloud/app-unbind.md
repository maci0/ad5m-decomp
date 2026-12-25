# Leaving a cloud account

Generated from [`data/cloud/app-unbind.json`](../../data/cloud/app-unbind.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Cloud services](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Cloud services](cloud-overview.md) / [Cloud registration](app-registration.md)

A printer can leave its cloud account from either side. On the printer, a thread asks the server up to three times and waits up to five seconds for the messaging logout. If the server removes the printer, it closes its links and registers again one second later.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/app-unbind)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (component) | 7 | 11 |  |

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
    s0 --> s2: remove-here
    s4 --> s2: remove-here
    s0 --> s1: remove-there
    s4 --> s1: remove-there
    s1 --> s6: one-second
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
| Closing links |  | normal | The server removed the printer. Its messaging session and HTTP polling stop, and the pages are told. |  |
| Asking server |  | normal | A request to remove this printer is on its way to the server. |  |
| Waiting for logout |  | normal | The server agreed. The printer waits for the messaging logout. |  |
| Failed |  | normal | The server did not answer three times, and the screen reports the failure. |  |
| Left the account |  | final | The messaging service confirmed the logout and the thread ends. |  |
| Registering again |  | final | The screen shows the printer as removed, and the printer registers anew. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Bound | remove-here |  | Asking server | A thread starts and asks the server to remove this printer. | `triesLeft = 3` |  | [`main_window.cpp:931`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window.cpp#L931) |
| 1 | Failed | remove-here |  | Asking server | The user tries again. | `triesLeft = 3` |  | [`main_window.cpp:931`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window.cpp#L931) |
| 2 | Bound | remove-there |  | Closing links | The printer stops its messaging session and tells the screen. |  |  | [`ff_batch8_ui_dialogs.cpp:1107`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L1107) |
| 3 | Failed | remove-there |  | Closing links | The server removed the printer after all. |  |  | [`ff_batch8_ui_dialogs.cpp:1107`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L1107) |
| 4 | Closing links | one-second |  | Registering again | One second after the links closed, the printer reports the removal as done and registers again. |  |  | [`ff_batch8_ui_dialogs.cpp:1113`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L1113) |
| 5 | Asking server | request-done | `serverAnswers` | Waiting for logout | The server removed the printer from the account. | `waitLeft = 5` |  | [`small_fp_c_w32.cpp:332`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_fp_c_w32.cpp#L332) |
| 6 | Asking server | request-done | `triesLeft > 1` | Asking server | The request failed. The printer waits five seconds and tries again. | `triesLeft--` |  | [`small_fp_c_w32.cpp:334`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_fp_c_w32.cpp#L334) |
| 7 | Asking server | request-done |  | Failed | The third attempt failed, and the screen says so. | `triesLeft = 0` |  | [`small_fp_c_w32.cpp:338`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_fp_c_w32.cpp#L338) |
| 8 | Waiting for logout | logout-seen |  | Left the account | The logout flag is set, so the wait ends without further messages. |  |  | [`small_fp_c_w32.cpp:342`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_fp_c_w32.cpp#L342) |
| 9 | Waiting for logout | one-second | `waitLeft > 1` | Waiting for logout | The printer keeps waiting for the logout flag. | `waitLeft--` |  | [`small_fp_c_w32.cpp:343`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_fp_c_w32.cpp#L343) |
| 10 | Waiting for logout | one-second |  | Registering again | Five seconds passed without a logout. The printer reports the removal as done and registers again. | `waitLeft = 0` |  | [`small_fp_c_w32.cpp:350`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_fp_c_w32.cpp#L350) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `remove-here` | Unbind on the printer | The user confirms on the screen that the printer should leave the account. |
| `remove-there` | Removed by the server | The cloud tells the printer that it no longer belongs to the account. |
| `request-done` | Request done | The removal request returned with success or failure. |
| `one-second` | 1 s passes | One second passes, after the links closed or in the wait for the logout. |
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
| `MainWindow::mainAppCloseFromQrencode` | `0x45628` | code | [`main_window.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window.cpp) |
| `AppClient::doRemoveFromServer` | `0x1b8fe0` | code | [`ff_batch8_ui_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp) |
| `AppClient::doExistOut` | `0x1b97a4` | code | [`small_fp_c_w32.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/small_fp_c_w32.cpp) |
| `AppClient::existOut` | `0x1b9090` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::slotExistOutFinished` | `0x1bae1c` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::slotCheckExistFromServer` | `0x1bad50` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::doNimLogouted` | `0x1b99fc` | code | [`ff_batch8_ui_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp) |

## Findings

- After three failed attempts the account still holds the printer. This function closes no cloud link before it asks.

## Open questions and notes

- The request itself (appExistOut) is not matched, so its address and answer format are not described here.
- When the logout is confirmed in time, doExistOut returns without a signal and without a new registration. What follows is not in the matched code.
