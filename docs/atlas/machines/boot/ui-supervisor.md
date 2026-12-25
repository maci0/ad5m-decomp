# Application supervisor

Generated from [`data/boot/ui-supervisor.json`](../../data/boot/ui-supervisor.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Boot, system start and recovery](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Boot chain](boot-overview.md) / [Linux init](linux-init.md)

The stock supervisor starts the newest installed version of the touchscreen application. If it fails, the supervisor tries the version before it. Once a version has run for 30 seconds, the other one is deleted, and with it the way back.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-supervisor)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (component) | 7 | 16 |  |

![State diagram: Application supervisor](../../svg/boot/ui-supervisor.svg)

```mermaid
stateDiagram-v2
    state "Read versions" as s0
    state "Start newest" as s1
    state "Newest runs" as s2
    state "Start previous" as s3
    state "Previous runs" as s4
    state "Supervisor ends" as s5
    state "Supervisor gives up" as s6
    [*] --> s0
    s0 --> s6: step [!versions_found]
    s0 --> s1: step
    s1 --> s2: step [newest_starts]
    s1 --> s3: step [previous_kept]
    s1 --> s6: step
    s2 --> s2: ten-seconds [uptime_s ≥ 30 && previous_kept]
    s2 --> s2: ten-seconds
    s2 --> s3: app-crash [previous_kept]
    s2 --> s6: app-crash
    s2 --> s5: app-exit
    s3 --> s4: step [previous_starts]
    s3 --> s6: step
    s4 --> s4: ten-seconds [uptime_s ≥ 30 && newest_kept]
    s4 --> s4: ten-seconds
    s4 --> s6: app-crash
    s4 --> s5: app-exit
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Read versions |  | initial | The program folders are searched for version numbers. |  |
| Start newest |  | normal | Leftovers and all versions except the newest and one fallback are deleted, then the newest is started. |  |
| Newest runs |  | normal | The newest application is on the screen. A second thread watches it. |  |
| Start previous |  | normal | The newest version failed, and the one before it is started. |  |
| Previous runs |  | normal | The older application is on the screen. |  |
| Supervisor ends |  | final | The application ended without an error, and so does the supervisor. |  |
| Supervisor gives up |  | final | An error goes to the log. Nothing starts the application again before the next reboot. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Read versions | step | `!versions_found` | Supervisor gives up | Without a numbered folder there is nothing to start. |  |  | [`startup.go:34`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L34) |
| 1 | Read versions | step |  | Start newest | Every version except the newest and one fallback is removed. With three or more installed, a faulty comparison makes the first old one found the fallback, not the second newest. | `previous_kept = previous_installed` | `removeTempFolder`<br>`removeOldVersions` | [`startup.go:39`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L39) |
| 2 | Start newest | step | `newest_starts` | Newest runs | The application process exists, and the 30 second watch begins. | `uptime_s = 0` |  | [`startup.go:287`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L287) |
| 3 | Start newest | step | `previous_kept` | Start previous | The newest program file cannot be started. |  |  | [`startup.go:49`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L49) |
| 4 | Start newest | step |  | Supervisor gives up | The newest version cannot be started, and there is no other. |  |  | [`startup.go:57`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L57) |
| 5 | Newest runs | ten-seconds | `uptime_s >= 30 && previous_kept` | Newest runs | The newest version counts as good. The previous version is deleted from the eMMC. | `previous_kept = 0` | `removeVersions` | [`startup.go:348`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L348) |
| 6 | Newest runs | ten-seconds |  | Newest runs | The application is still alive. | `uptime_s = min(uptime_s + 10, 40)` |  | [`startup.go:329`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L329) |
| 7 | Newest runs | app-crash | `previous_kept` | Start previous | An early crash leads back to the previous version. |  |  | [`startup.go:296`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L296) |
| 8 | Newest runs | app-crash |  | Supervisor gives up | No previous version is left. Nothing starts the application again until the printer is restarted. |  |  | [`startup.go:296`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L296) |
| 9 | Newest runs | app-exit |  | Supervisor ends | A normal end is not treated as a failure. |  |  | [`startup.go:311`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L311) |
| 10 | Start previous | step | `previous_starts` | Previous runs | The older application takes the screen. | `uptime_s = 0` |  | [`startup.go:287`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L287) |
| 11 | Start previous | step |  | Supervisor gives up | Neither version can be started. |  |  | [`startup.go:53`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L53) |
| 12 | Previous runs | ten-seconds | `uptime_s >= 30 && newest_kept` | Previous runs | The older version counts as good, so the newer one is deleted. This is an automatic downgrade. | `newest_kept = 0` | `removeVersions` | [`startup.go:344`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L344) |
| 13 | Previous runs | ten-seconds |  | Previous runs | The application is still alive. | `uptime_s = min(uptime_s + 10, 40)` |  | [`startup.go:329`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L329) |
| 14 | Previous runs | app-crash |  | Supervisor gives up | There is no third version to try. |  |  | [`startup.go:53`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L53) |
| 15 | Previous runs | app-exit |  | Supervisor ends | A normal end is not treated as a failure. |  |  | [`startup.go:311`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L311) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `step` | Step | The current action finishes. |
| `ten-seconds` | 10 s pass | The watcher sees the application alive for ten more seconds. |
| `app-crash` | Application fails | The application ends with an error or a signal. |
| `app-exit` | Application ends | The application ends normally. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `versions_found` | input | bool | 1 |  | The library and software folders contain at least one numbered version. |
| `newest_starts` | input | bool | 1 |  | The program file of the newest version can be started. |
| `previous_starts` | input | bool | 1 |  | The program file of the previous version can be started. |
| `previous_installed` | input | bool | 1 |  | A version before the newest one is installed when the supervisor starts. |
| `previous_kept` | internal | bool | 1 |  | The previous version is still on the eMMC. |
| `newest_kept` | internal | bool | 1 |  | The newest version is still on the eMMC. |
| `uptime_s` | internal | int | 0 |  | Seconds since the application was started. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `Startup` |  | code | [`startup.go`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go) |
| `runApplication` |  | code | [`startup.go`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go) |
| `testApplication` |  | code | [`startup.go`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go) |
| `removeVersions` |  | code | [`startup.go`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go) |
| `Duration` |  | code | [`ffstartup.cfg`](../../../../br-external/board/ad5m/stock/stock-program-configs/ffstartup.cfg) |

## Open questions and notes

- Kernel, motion board and library folders follow the same rule: their older versions are deleted together with the older application.
- The open replacement supervisor works differently. It restarts a crashed application after a pause of one second and keeps no second version.
