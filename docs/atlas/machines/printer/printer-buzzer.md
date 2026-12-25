# Buzzer

Generated from [`data/printer/printer-buzzer.json`](../../data/printer/printer-buzzer.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Printing and motion control](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Printer control](printer-overview.md)

One object plays tunes on the buzzer. Its thread takes tune numbers from a queue. A failed print starts the thread and queues the first tune.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/printer-buzzer)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (feature) | 3 | 15 |  |

![State diagram: Buzzer](../../svg/printer/printer-buzzer.svg)

```mermaid
stateDiagram-v2
    state "Not created" as s0
    state "Silent" as s1
    state "Player runs" as s2
    [*] --> s0
    s0 --> s1: get
    s1 --> s1: get
    s2 --> s2: get
    s0 --> s2: print-error [enabled && thread_ok]
    s1 --> s2: print-error [enabled && thread_ok]
    s2 --> s2: print-error [enabled]
    s0 --> s1: print-error [enabled]
    s1 --> s1: print-error [enabled]
    s1 --> s2: start [thread_ok]
    s1 --> s1: start
    s2 --> s2: start
    s1 --> s1: play
    s2 --> s2: play
    s2 --> s1: stop
    s1 --> s1: stop
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Not created |  | initial | Nobody has used the buzzer yet. |  |
| Silent |  | normal | The object exists, but no thread runs. Queued tunes wait. |  |
| Player runs |  | normal | The thread looks at the queue. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not created | get |  | Silent | The first caller decides which PWM output is used. | `output = requested` |  | [`buzzer_play_w13.cpp:34`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/buzzer_play_w13.cpp#L34) |
| 1 | Silent | get |  | Silent | The existing object is returned. The name of the output is ignored. |  |  | [`buzzer_play_w13.cpp:37`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/buzzer_play_w13.cpp#L37) |
| 2 | Player runs | get |  | Player runs | The existing object is returned. The name of the output is ignored. |  |  | [`buzzer_play_w13.cpp:37`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/buzzer_play_w13.cpp#L37) |
| 3 | Not created | print-error | `enabled && thread_ok` | Player runs | The object is created for pwm6, the thread starts and the first tune is queued. | `output = 6`<br>`queue += 1` |  | [`print_methods_w4.cpp:569`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L569) |
| 4 | Silent | print-error | `enabled && thread_ok` | Player runs | The thread starts and the first tune is queued. | `queue += 1` |  | [`print_methods_w4.cpp:569`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L569) |
| 5 | Player runs | print-error | `enabled` | Player runs | The thread runs already, so only the tune is queued. | `queue += 1` |  | [`print_methods_w4.cpp:569`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L569) |
| 6 | Not created | print-error | `enabled` | Silent | The object is created for pwm6 and the tune is queued, but no thread could be created. | `output = 6`<br>`queue += 1` |  | [`print_methods_w4.cpp:569`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L569) |
| 7 | Silent | print-error | `enabled` | Silent | The tune is queued, but no thread could be created. | `queue += 1` |  | [`print_methods_w4.cpp:569`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L569) |
| 8 | Silent | start | `thread_ok` | Player runs | The thread is created and the object counts as playing. | returns `true` |  | [`ff_batch9_app_o2.cpp:214`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch9_app_o2.cpp#L214) |
| 9 | Silent | start |  | Silent | No thread could be created. | returns `false` |  | [`ff_batch9_app_o2.cpp:213`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch9_app_o2.cpp#L213) |
| 10 | Player runs | start |  | Player runs | The thread runs already. | returns `true` |  | [`ff_batch9_app_o2.cpp:211`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch9_app_o2.cpp#L211) |
| 11 | Silent | play |  | Silent | The tune is queued although nothing plays it yet. | `queue += 1` |  | [`ff_batch10_ui_core.cpp:2366`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L2366) |
| 12 | Player runs | play |  | Player runs | The tune is queued. | `queue += 1` |  | [`ff_batch10_ui_core.cpp:2366`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L2366) |
| 13 | Player runs | stop |  | Silent | The queue is emptied, "0" is written to the enable file, and the thread is cancelled. | `queue = 0`<br>`open_files += 1`<br>returns `true` |  | [`ff_batch10_ui_core.cpp:2414`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L2414) |
| 14 | Silent | stop |  | Silent | Only the queue is emptied. | `queue = 0`<br>returns `true` |  | [`ff_batch10_ui_core.cpp:2411`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp#L2411) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `get` | Get the object | A caller asks for the buzzer and names a PWM output. |
| `print-error` | Print fails | The print page reports a failed print. |
| `start` | Start | The player thread is requested. |
| `play` | Play a tune | A tune is requested. |
| `stop` | Stop | The buzzer has to be silent. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `enabled` | input | bool | 1 |  | The buzzer setting of the user. |
| `thread_ok` | input | bool | 1 |  | The system can create a thread. |
| `requested` | input | int | 6 | 1 = pwm1, 2 = pwm2, 3 = pwm3, 6 = pwm6 | Number of the PWM output that the caller names. |
| `output` | internal | int | 0 |  | PWM output that the object uses. |
| `queue` | internal | int | 0 | 0 to  | Tunes that wait. |
| `open_files` | output | int | 0 | 0 to  | Descriptors opened by stop and not closed. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `buzzerPlay::getInstance` | `0x1a9458` | code | [`buzzer_play_w13.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/buzzer_play_w13.cpp) |
| `buzzerPlay::buzzerPlay` | `0x1a919c` | code | [`ff_batch10_ui_core.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp) |
| `buzzerPlay::start` | `0x1a8f04` | code | [`ff_batch9_app_o2.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch9_app_o2.cpp) |
| `buzzerPlay::play` | `0x1a8f30` | code | [`ff_batch10_ui_core.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp) |
| `buzzerPlay::stop` | `0x1a97f8` | code | [`ff_batch10_ui_core.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_ui_core.cpp) |
| `Print::homePrintHappendError` | `0x14182c` | code | [`print_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp) |

## Findings

- Every stop opens the enable file and leaves it open.
- Only the first caller can choose the PWM output. Later names are ignored without a message.

## Open questions and notes

- The player thread is not part of the matched functions, so the model does not take tunes from the queue. What happens if the PWM files cannot be opened is not shown.
