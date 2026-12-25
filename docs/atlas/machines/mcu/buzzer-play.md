# Start-up tune

Generated from [`data/mcu/buzzer-play.json`](../../data/mcu/buzzer-play.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Motion boards](mcu-overview.md)

The play tool sounds the start-up tune on a PWM buzzer: 16 entries that last 3.74 seconds. The program exits 4 seconds after it queued the tune.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/buzzer-play)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (feature) | 7 | 10 |  |

![State diagram: Start-up tune](../../svg/mcu/buzzer-play.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "Looking for a tune" as s1
    state "Next entry" as s2
    state "Tone" as s3
    state "Pause" as s4
    state "Thread ended" as s5
    state "Program ended" as s6
    state "any state" as any_state
    [*] --> s0
    s0 --> s5: start [!pwm_ok]
    s0 --> s1: start
    s1 --> s2: poll [queue ＞ 0]
    s1 --> s1: poll
    s2 --> s1: [note ≥ 16]
    s2 --> s3: [freq ＞ 0]
    s2 --> s4
    s3 --> s2: note-over
    s4 --> s2: note-over
    any_state --> s6: exit
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | The player exists, but its thread does not run yet. |  |
| Looking for a tune |  | normal | The thread sleeps 200 ms at a time between looks into the queue. |  |
| Next entry |  | choice | The next entry of the tune is read. On entry: `freq = note == 0 ? 1047 : note == 1 ? 1047 : note == 2 ? 0 : note == 3 ? 1319 : note == 4 ? 0 : note == 5 ? 1397 : note == 6 ? 0 : note == 7 ? 1568 : note == 8 ? 0 : note == 9 ? 1760 : note == 10 ? 0 : note == 11 ? 1568 : note == 12 ? 0 : note == 13 ? 1568 : note == 14 ? 0 : 2093`, `length = note == 0 ? 1000 : note == 1 ? 200 : note == 2 ? 220 : note == 3 ? 100 : note == 4 ? 120 : note == 5 ? 200 : note == 6 ? 220 : note == 7 ? 100 : note == 8 ? 120 : note == 9 ? 200 : note == 10 ? 220 : note == 11 ? 200 : note == 12 ? 220 : note == 13 ? 200 : note == 14 ? 220 : 200`. |  |
| Tone |  | normal | The buzzer sounds with equal on and off times. |  |
| Pause |  | normal | The buzzer is silent between two tones. |  |
| Thread ended |  | normal | A PWM file could not be opened. The thread ends and the program sits out its 4 seconds in silence. |  |
| Program ended |  | final | The process is gone. A tone that was sounding is not switched off by the program. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | start | `!pwm_ok` | Thread ended | The buzzer cannot be reached. | `queue = 1` |  | [`buzzer.cpp:151`](../../../../lab/tools-rebrew/play/buzzer.cpp#L151) |
| 1 | Created | start |  | Looking for a tune | The PWM channel is exported and its files are open. The tune waits in the queue. | `queue = 1` | `pthread_create`<br>`buzzerPlay::play` | [`buzzer.cpp:131`](../../../../lab/tools-rebrew/play/buzzer.cpp#L131) |
| 2 | Looking for a tune | poll | `queue > 0` | Next entry | The thread takes the tune from the queue. | `queue--`<br>`note = 0`<br>`elapsed += 200` |  | [`buzzer.cpp:183`](../../../../lab/tools-rebrew/play/buzzer.cpp#L183) |
| 3 | Looking for a tune | poll |  | Looking for a tune | The queue is empty. | `elapsed += 200` |  | [`buzzer.cpp:179`](../../../../lab/tools-rebrew/play/buzzer.cpp#L179) |
| 4 | Next entry | automatic | `note >= 16` | Looking for a tune | The end mark of the tune is reached. | `freq = 0`<br>`length = 0` |  | [`buzzer.cpp:186`](../../../../lab/tools-rebrew/play/buzzer.cpp#L186) |
| 5 | Next entry | automatic | `freq > 0` | Tone | The period and the on-time are written, and the buzzer is switched on. |  |  | [`buzzer.cpp:196`](../../../../lab/tools-rebrew/play/buzzer.cpp#L196) |
| 6 | Next entry | automatic |  | Pause | The entry has no tone. |  |  | [`buzzer.cpp:200`](../../../../lab/tools-rebrew/play/buzzer.cpp#L200) |
| 7 | Tone | note-over |  | Next entry | The buzzer is switched off. | `elapsed += length`<br>`note++` |  | [`buzzer.cpp:198`](../../../../lab/tools-rebrew/play/buzzer.cpp#L198) |
| 8 | Pause | note-over |  | Next entry | The pause is over. | `elapsed += length`<br>`note++` |  | [`buzzer.cpp:200`](../../../../lab/tools-rebrew/play/buzzer.cpp#L200) |
| 9 | any state | exit |  | Program ended | The program ends and takes the player thread with it, whether the tune is over or not. |  |  | [`main.cpp:11`](../../../../lab/tools-rebrew/play/main.cpp#L11) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `start` | Player thread starts | The main program creates the thread and queues the tune. |
| `poll` | 200 ms pass | The thread wakes up and looks into the queue. |
| `note-over` | Entry ends | The length of the current tone or pause is over. |
| `exit` | Main program exits | The 4 second sleep in main is over. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `pwm_ok` | input | bool | 1 |  | The three control files of PWM channel 6 can be opened. |
| `queue` | internal | int | 0 |  | Tunes waiting to be played. |
| `note` | internal | int | 0 |  | Position in the tune. |
| `freq` | output | int | 0 |  | Tone in hertz. 0 is silence. |
| `length` | internal | int | 0 |  | Length of the current entry in milliseconds. |
| `elapsed` | output | int | 0 |  | Milliseconds since the thread began, without the time the calls themselves take. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `main` |  | code | [`main.cpp`](../../../../lab/tools-rebrew/play/main.cpp) |
| `buzzerPlay::start` |  | code | [`buzzer.cpp`](../../../../lab/tools-rebrew/play/buzzer.cpp) |
| `buzzerPlay::play` |  | code | [`buzzer.cpp`](../../../../lab/tools-rebrew/play/buzzer.cpp) |
| `PlayerThreadHandler` |  | code | [`buzzer.cpp`](../../../../lab/tools-rebrew/play/buzzer.cpp) |
| `tune_sailfish_startup` |  | code | [`buzzer.cpp`](../../../../lab/tools-rebrew/play/buzzer.cpp) |

## Open questions and notes

- The buzzer class has eight tunes and a stop function. This tool uses one tune and never calls stop (main.cpp:9).
