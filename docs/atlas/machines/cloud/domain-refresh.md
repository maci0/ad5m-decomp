# Service address lookup

Generated from [`data/cloud/domain-refresh.json`](../../data/cloud/domain-refresh.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Cloud services](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Cloud services](cloud-overview.md)

A background thread keeps the cloud address of this region up to date. It asks every six hours, every 30 seconds while a sign-in code is on the screen, and faster again after errors.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/domain-refresh)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 3 | 17 | `m_nextRefreshMs, m_forceRefresh` |

![State diagram: Service address lookup](../../svg/cloud/domain-refresh.svg)

```mermaid
stateDiagram-v2
    state "Stopped" as s0
    state "Waiting" as s1
    state "Asking" as s2
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: start [!bootstrap]
    s0 --> s1: start
    s1 --> s2: [forced]
    s1 --> s2: due
    s1 --> s1: refresh-now
    s2 --> s2: refresh-now
    s2 --> s1: answer [keepAlive]
    s2 --> s1: answer
    s2 --> s1: no-data [emptyCount ≥ 1 && owner]
    s2 --> s1: no-data [emptyCount ≥ 1]
    s2 --> s1: no-data
    s2 --> s1: failure [netError || accelerate || keepAlive]
    s2 --> s1: failure
    any_state --> any_state: accelerate-on
    any_state --> any_state: keep-alive
    s1 --> s0: stop
    s2 --> s0: stop
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Stopped |  | initial | No lookup thread runs. |  |
| Waiting |  | normal | The thread checks twice a second whether a lookup is due. |  |
| Asking |  | normal | A lookup request is running. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Stopped | start | `!bootstrap` | Stopped | No lookup address is configured, so the thread is not started. |  |  | [`global_domain_manager_qt.cpp:236`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp#L236) |
| 1 | Stopped | start |  | Waiting | The first lookup is planned three seconds after the start. | `forced = 0`<br>`failCount = 0`<br>`emptyCount = 0`<br>`nextSeconds = 3` |  | [`global_domain_manager_qt.cpp:232`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp#L232) |
| 2 | Waiting | automatic | `forced` | Asking | The request is taken up within half a second. | `forced = 0` |  | [`global_domain_manager.cpp:321`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager.cpp#L321) |
| 3 | Waiting | due |  | Asking | The planned time is reached and the lookup starts. |  |  | [`global_domain_manager.cpp:327`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager.cpp#L327) |
| 4 | Waiting | refresh-now |  | Waiting | A lookup is requested. The thread sees it on its next check. | `forced = 1` |  | [`global_domain_manager_qt.cpp:137`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp#L137) |
| 5 | Asking | refresh-now |  | Asking | The request is kept for after the running lookup. | `forced = 1` |  | [`global_domain_manager_qt.cpp:137`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp#L137) |
| 6 | Asking | answer | `keepAlive` | Waiting | With a sign-in code on the screen the next lookup follows after 30 to 37.5 seconds. | `failCount = 0`<br>`emptyCount = 0`<br>`nextSeconds = 30` |  | [`ff_batch10_net_cloud.cpp:943`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_net_cloud.cpp#L943) |
| 7 | Asking | answer |  | Waiting | The next lookup follows after 6 to 6.5 hours. The random part keeps printers from asking at the same time. | `failCount = 0`<br>`emptyCount = 0`<br>`nextSeconds = 21600` |  | [`ff_batch10_net_cloud.cpp:945`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_net_cloud.cpp#L945) |
| 8 | Asking | no-data | `emptyCount >= 1 && owner` | Waiting | Two empty answers in a row mean the printer has no owner. The stored name and picture are deleted. | `owner = 0`<br>`emptyCount = 0` | `app-registration` | [`global_domain_manager_qt.cpp:214`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp#L214) |
| 9 | Asking | no-data | `emptyCount >= 1` | Waiting | No owner was stored, so nothing is deleted. | `emptyCount = 0` |  | [`global_domain_manager_qt.cpp:212`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp#L212) |
| 10 | Asking | no-data |  | Waiting | One empty answer is not enough to forget the owner. | `emptyCount++` |  | [`global_domain_manager_qt.cpp:205`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp#L205) |
| 11 | Asking | failure | `netError \|\| accelerate \|\| keepAlive` | Waiting | The next try follows after 3, 6, 12 and then always 15 seconds. | `nextSeconds = min(3 << min(failCount, 3), 15)`<br>`failCount = min(failCount + 1, 32)` |  | [`global_domain_manager_qt.cpp:169`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp#L169) |
| 12 | Asking | failure |  | Waiting | The answer was bad, but the network works. The next try follows after five minutes. | `nextSeconds = 300`<br>`failCount = 0` |  | [`global_domain_manager_qt.cpp:171`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp#L171) |
| 13 | any state | accelerate-on |  | same state | Failed lookups are now repeated within seconds. | `accelerate = 1` |  | [`global_domain_manager_qt.cpp:148`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp#L148) |
| 14 | any state | keep-alive |  | same state | The short interval is switched on or off. It counts from the next lookup. | `keepAlive = !keepAlive` |  | [`global_domain_manager_qt.cpp:159`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp#L159) |
| 15 | Waiting | stop |  | Stopped | The caller waits for the thread to end. |  |  | [`global_domain_manager_qt.cpp:126`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp#L126) |
| 16 | Asking | stop |  | Stopped | The caller waits until the running lookup returns. |  |  | [`global_domain_manager_qt.cpp:126`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp#L126) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `start` | Start | The application starts the lookup thread. |
| `due` | Time is up | The time for the next lookup is reached. |
| `refresh-now` | Refresh now | Some part of the application wants a lookup at once. |
| `answer` | Address received | The lookup returned a usable address. |
| `no-data` | Empty answer | The lookup returned code 0 without data. |
| `failure` | Lookup failed | The lookup failed or the answer was not usable. |
| `accelerate-on` | Fast retry on | Registration found no address, or the account was cleared. |
| `keep-alive` | Sign-in code shown or closed | The page with the sign-in code opens or closes. |
| `stop` | Stop | The application stops the thread. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `bootstrap` | input | bool | 1 |  | The settings file holds the address of the lookup service. |
| `netError` | input | bool | 1 |  | The failed lookup was a network error, not a bad answer. |
| `accelerate` | internal | bool | 0 |  | Registration needs an address soon. |
| `keepAlive` | internal | bool | 0 |  | A sign-in code is on the screen, so lookups run at the short interval. |
| `forced` | internal | bool | 0 |  | Another part of the application asked for a lookup now. |
| `failCount` | internal | int | 0 | 0 to 32 | Failed lookups in a row. |
| `emptyCount` | internal | int | 0 | 0 to 2 | Answers without data in a row. |
| `owner` | internal | bool | 1 |  | Name or picture of the account owner is stored on the printer. |
| `nextSeconds` | output | int | 0 | 0 to 21600 | Seconds until the next lookup, without the random part. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `GlobalDomainManager::start` | `0x1e1c4c` | code | [`global_domain_manager_qt.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp) |
| `GlobalDomainManager::isPullDue` | `0x1df064` | code | [`global_domain_manager.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager.cpp) |
| `GlobalDomainManager::requestRefreshNow` | `0x1dfe34` | code | [`global_domain_manager_qt.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp) |
| `GlobalDomainManager::calcNextRefreshMs` | `0x1df2a8` | code | [`ff_batch10_net_cloud.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_net_cloud.cpp) |
| `GlobalDomainManager::onEmptyDomainsData` | `0x1e10bc` | code | [`global_domain_manager_qt.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp) |
| `GlobalDomainManager::onPullFailed` | `0x1e0600` | code | [`global_domain_manager_qt.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp) |
| `GlobalDomainManager::setAccelerate` | `0x1e0068` | code | [`global_domain_manager_qt.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp) |
| `GlobalDomainManager::setKeepAlive` | `0x1e0334` | code | [`global_domain_manager_qt.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp) |
| `GlobalDomainManager::stop` | `0x1df960` | code | [`global_domain_manager_qt.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp) |
| `GlobalDomainManager::GlobalDomainManager` | `0x1dec3c` | code | [`global_domain_manager.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager.cpp) |
| `GlobalDomainManager::nextFailBackoffMs` | `0x1df3b8` | code | [`global_domain_manager.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager.cpp) |
| `GlobalDomainManager::sleepUntilDue` | `0x1df15c` | code | [`ff_batch11_serial_app.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_serial_app.cpp) |
| `GlobalDomainManager::parseDomainResponse` | `0x1df4a0` | code | [`cloud_net_w38.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/cloud_net_w38.cpp) |
| `GlobalDomainManager::resetEmptyDataCount` | `0x1df420` | code | [`ff_batch11_serial_app.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_serial_app.cpp) |
| `GlobalDomainManager::clearCachedAccountInfo` | `0x1e0b80` | code | [`global_domain_manager_qt.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/global_domain_manager_qt.cpp) |
| `GlobalDomainManager::applyExternalDomain` | `0x1e1334` | code | [`tu_global_domain_w65.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_global_domain_w65.cpp) |
| `GlobalDomainManager::threadLoop` | `0x1e4afc` | code | [`gdm_thread_w38.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/gdm_thread_w38.cpp) |

## Open questions and notes

- The function that sends the lookup (doPullOnce) is not matched. That a good answer uses calcNextRefreshMs and resets both counters is an assumption of this model.
- What delay follows an empty answer is open, so the model leaves nextSeconds unchanged there.
- The planned times use the wall clock although the helper is named monotonic. A clock correction moves the next lookup.
