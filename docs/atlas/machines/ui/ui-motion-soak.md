# XY endurance test

Generated from [`data/ui/ui-motion-soak.json`](../../data/ui/ui-motion-soak.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Touchscreen](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Touchscreen application](ui-overview.md) / [Information page and engineering console](ui-info-page.md)

Two timers start each other to repeat eight long moves. A tap on Stop counts only while the first timer runs, because Start clears the stop flag at the beginning of every round.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-motion-soak)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (component) | 3 | 7 | `m_xyStop` |

![State diagram: XY endurance test](../../svg/ui/ui-motion-soak.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Round sent" as s1
    state "Gap between rounds" as s2
    [*] --> s0
    s0 --> s1: tap-start
    s1 --> s1: tap-stop
    s1 --> s0: timer [stopFlag]
    s1 --> s2: timer
    s2 --> s2: tap-stop
    s2 --> s1: timer
    s0 --> s0: tap-stop
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No timer runs. |  |
| Round sent |  | normal | Eight moves between the corners of a 210 mm square are queued. A 1000 ms timer runs. |  |
| Gap between rounds |  | normal | M400 has been answered and the counter is up by one. A 100 ms timer runs. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | tap-start |  | Round sent | Eight moves go out at the speed in the field and the first timer starts. | `stopFlag = 0`<br>`moves += 8` | `sendGcodeCmd` | [`ff_batch10_ui_core.cpp:2159`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L2159) |
| 1 | Round sent | tap-stop |  | Round sent | The flag is set. The moves already sent still run. | `stopFlag = 1` |  | [`flashforge_ui.cpp:623`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_ui.cpp#L623) |
| 2 | Round sent | timer | `stopFlag` | Idle | The flag is set, so the test ends. |  |  | [`ff_batch11_moreinfo.cpp:840`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_moreinfo.cpp#L840) |
| 3 | Round sent | timer |  | Gap between rounds | The application waits for the end of the moves, counts the round and arms the short timer. | `rounds += 1` | `M400`<br>`QTimer::singleShot 100` | [`ff_batch11_moreinfo.cpp:844`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_moreinfo.cpp#L844) |
| 4 | Gap between rounds | tap-stop |  | Gap between rounds | The flag is set, but nothing reads it before the next round. | `stopFlag = 1` |  | [`flashforge_ui.cpp:623`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_ui.cpp#L623) |
| 5 | Gap between rounds | timer |  | Round sent | The timer calls the Start function. It clears the flag first, so a Stop from the gap is lost. | `lostStops += stopFlag`<br>`stopFlag = 0`<br>`moves += 8` | `on_xyStart_clicked` | [`ff_batch10_ui_core.cpp:2150`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L2150) |
| 6 | Idle | tap-stop |  | Idle | The flag is set without effect, since the next Start clears it. | `stopFlag = 1` |  | [`flashforge_ui.cpp:623`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_ui.cpp#L623) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `tap-start` | Start | The Start button of the XY test. |
| `tap-stop` | Stop | The Stop button of the XY test. |
| `timer` | Timer runs out | The one-shot timer of the current phase ends. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `stopFlag` | internal | bool | 0 |  | Set by Stop, cleared by every start of a round. |
| `rounds` | output | int | 0 |  | Number in the counter field. |
| `moves` | output | int | 0 |  | Move commands sent so far. |
| `lostStops` | output | int | 0 |  | Stop taps that had no effect. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `MoreInfo::on_xyStart_clicked` | `0x8f258` | code | [`ff_batch10_ui_core.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp) |
| `MoreInfo::slot_xyTest` | `0x8f530` | code | [`ff_batch11_moreinfo.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_moreinfo.cpp) |
| `MoreInfo::on_xyStop_clicked` | `0x8f528` | code | [`flashforge_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_ui.cpp) |

## Open questions and notes

- The Z test (0 to 220 mm) has the same two timers and the same flaw: ff_batch9_final_o2.cpp:773 and ff_batch11_moreinfo.cpp:873.
- slot_xyTest runs on the interface thread. If the M400 call waits for the end of all moves, taps made meanwhile are handled only afterwards, which is the gap. This was not measured.
- A second tap on Start while the test runs arms another timer pair. The model leaves that out.
