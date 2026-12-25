# ffstartup

Generated from [`data/mcu/ffstartup.json`](../../data/mcu/ffstartup.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Motion boards](mcu-overview.md)

The stock tool that starts the newest version of the touchscreen application and falls back to one older version if it fails. Once a version has run for 30 seconds, the tool deletes the other one.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ffstartup)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (feature) | 5 | 14 |  |

![State diagram: ffstartup](../../svg/mcu/ffstartup.svg)

```mermaid
stateDiagram-v2
    state "Looking for versions" as s0
    state "Newest version runs" as s1
    state "Fallback version runs" as s2
    state "Ended normally" as s3
    state "Failed" as s4
    [*] --> s0
    s0 --> s4: scan [!folders_ok]
    s0 --> s1: scan [cleanup]
    s0 --> s1: scan
    s1 --> s1: time [!watched && alive + seconds ＞ 30 && cleanup && …]
    s1 --> s1: time
    s2 --> s2: time [!watched && alive + seconds ＞ 30 && cleanup]
    s2 --> s2: time
    s1 --> s3: exit [exit_ok]
    s1 --> s2: exit [fallback]
    s1 --> s4: exit
    s1 --> s2: cannot-start [alive == 0 && fallback]
    s1 --> s4: cannot-start [alive == 0]
    s2 --> s3: exit [exit_ok]
    s2 --> s4: exit
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Looking for versions |  | initial | Folder names made of numbers and dots are sorted into newest, fallback and old. |  |
| Newest version runs |  | normal | The printer runs the latest version of the application. |  |
| Fallback version runs |  | normal | The printer runs the older version of the application. |  |
| Ended normally |  | final | The application ended with code 0, and the tool ends too. It does not start the application again. |  |
| Failed |  | final | No version could be kept running. The tool ends, and the printer has no user interface. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Looking for versions | scan | `!folders_ok` | Failed | A folder or a version is missing, so nothing is started. | returns `false` |  | [`startup.go:20`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L20) |
| 1 | Looking for versions | scan | `cleanup` | Newest version runs | One older version is kept as fallback. The others and the temp folder are deleted before anything runs. | `fallback = old_versions > 0`<br>`deleted = max(old_versions - 1, 0)` | `removeTempFolder`<br>`removeOldVersions`<br>`tryVersion` | [`startup.go:39`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L39) |
| 2 | Looking for versions | scan |  | Newest version runs | Nothing is deleted. The newest version starts. | `fallback = old_versions > 0` | `tryVersion` | [`startup.go:42`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L42) |
| 3 | Newest version runs | time | `!watched && alive + seconds > 30 && cleanup && fallback` | Newest version runs | The newest version has proved itself. The fallback is deleted, so a later crash has nothing to fall back to. | `alive += seconds`<br>`watched = 1`<br>`fallback = 0`<br>`deleted++` | `removeVersions` | [`startup.go:325`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L325) |
| 4 | Newest version runs | time |  | Newest version runs | The application runs on. | `alive += seconds`<br>`watched = alive > 30` |  | [`startup.go:329`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L329) |
| 5 | Fallback version runs | time | `!watched && alive + seconds > 30 && cleanup` | Fallback version runs | The fallback has proved itself. The newest version is deleted, so the update is undone for good. | `alive += seconds`<br>`watched = 1`<br>`deleted++` | `removeVersions` | [`startup.go:325`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L325) |
| 6 | Fallback version runs | time |  | Fallback version runs | The application runs on. | `alive += seconds`<br>`watched = alive > 30` |  | [`startup.go:329`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L329) |
| 7 | Newest version runs | exit | `exit_ok` | Ended normally | The application ended on purpose. | returns `true` |  | [`startup.go:311`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L311) |
| 8 | Newest version runs | exit | `fallback` | Fallback version runs | The newest version crashed while the older one is still there, so the older one starts. | `alive = 0`<br>`watched = 0` | `tryVersion` | [`startup.go:49`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L49) |
| 9 | Newest version runs | exit |  | Failed | The application crashed, and there is no other version. | returns `false` |  | [`startup.go:46`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L46) |
| 10 | Newest version runs | cannot-start | `alive == 0 && fallback` | Fallback version runs | The newest version cannot be started, so the older one is tried. | `alive = 0`<br>`watched = 0` | `tryVersion` | [`startup.go:282`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L282) |
| 11 | Newest version runs | cannot-start | `alive == 0` | Failed | The only version cannot be started. | returns `false` |  | [`startup.go:282`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L282) |
| 12 | Fallback version runs | exit | `exit_ok` | Ended normally | The older version ended on purpose. | returns `true` |  | [`startup.go:51`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L51) |
| 13 | Fallback version runs | exit |  | Failed | Both versions crashed. | returns `false` |  | [`startup.go:53`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L53) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `scan` | Scan folders | The tool reads the kernel, control, library and software folders. |
| `time` | Time passes | The application keeps running. |
| `exit` | Application ends | The application ends by itself or crashes. |
| `cannot-start` | Cannot be started | The application file is missing or is not a program. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `folders_ok` | input | bool | 1 |  | Every configured folder exists and holds at least one version. |
| `old_versions` | input | int | 2 | 0 to 10 | Version folders besides the newest one. |
| `cleanup` | input | bool | 1 |  | The tool may delete versions. This is the default. |
| `exit_ok` | input | bool | 0 |  | The application ends with exit code 0. |
| `seconds` | input | int | 10 | 1 to 60 | Seconds that pass at the next time step. |
| `alive` | internal | int | 0 |  | Seconds the application has been running. |
| `fallback` | internal | bool | 0 |  | An older version is there to fall back to. |
| `watched` | internal | bool | 0 |  | The 30 second watch is over. |
| `deleted` | output | int | 0 |  | Version folders deleted. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `Startup` |  | code | [`startup.go`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go) |
| `initVersion` |  | code | [`startup.go`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go) |
| `runApplication` |  | code | [`startup.go`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go) |
| `testApplication` |  | code | [`startup.go`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go) |
| `removeVersions` |  | code | [`startup.go`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go) |
| `removeOldVersions` |  | code | [`startup.go`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go) |
| `startupCfg` |  | code | [`ffstartup.go`](../../../../lab/tools-rebrew/ffstartup-arm/src/ffstartup.go) |

## Open questions and notes

- The library and software folders have their own fallback versions. The model uses one count for both.
- This page belongs to the tools of this slice. ffstartup runs on the Linux side and does not talk to the motion boards.
