# Manual axis moves

Generated from [`data/ui/ui-jog.json`](../../data/ui/ui-jog.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Touchscreen](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Touchscreen application](ui-overview.md) / [Settings page](ui-settings.md)

Each arrow button sends one absolute move. The page keeps its own copy of the position. A step that would cross the limit is refused, not shortened.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-jog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (component) | 2 | 23 |  |

![State diagram: Manual axis moves](../../svg/ui/ui-jog.svg)

```mermaid
stateDiagram-v2
    state "Not homed" as s0
    state "Homed" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> any_state: step-1
    any_state --> any_state: step-10
    any_state --> any_state: step-50
    any_state --> any_state: step-100
    any_state --> any_state: x-left [printing]
    any_state --> any_state: x-right [printing]
    any_state --> any_state: z-up [printing]
    any_state --> any_state: z-down [printing]
    any_state --> any_state: motors-off [printing]
    s0 --> s0: x-left
    s0 --> s0: x-right
    s0 --> s0: z-up
    s0 --> s0: z-down
    s1 --> s1: x-left [x - step ＜ -xLimit]
    s1 --> s1: x-left
    s1 --> s1: x-right [x + step ＞ xLimit]
    s1 --> s1: x-right
    s1 --> s1: z-up [z - step ＜ 0]
    s1 --> s1: z-up
    s1 --> s1: z-down [z + step ＞ 220]
    s1 --> s1: z-down
    any_state --> s1: home-done
    any_state --> any_state: motors-off
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Not homed |  | initial | Klipper has no reference position. |  |
| Homed |  | normal | The position is known and the arrow buttons work. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | step-1 |  | same state | The step becomes 1 mm. | `step = 1` |  | [`ff_batch11_kb_temp.cpp:604`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L604) |
| 1 | any state | step-10 |  | same state | The step becomes 10 mm. | `step = 10` |  | [`ff_batch11_kb_temp.cpp:615`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L615) |
| 2 | any state | step-50 |  | same state | The step becomes 50 mm. | `step = 50` |  | [`ff_batch11_kb_temp.cpp:626`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L626) |
| 3 | any state | step-100 |  | same state | The step becomes 100 mm. | `step = 100` |  | [`ff_batch11_kb_temp.cpp:637`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L637) |
| 4 | any state | x-left | `printing` | same state | The notice "Printing,operation not allowed." shows for 2 seconds. | `refusal = 1` | `checkAllowOperation` | [`ff_batch11_kb_temp.cpp:896`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L896) |
| 5 | any state | x-right | `printing` | same state | The notice "Printing,operation not allowed." shows for 2 seconds. | `refusal = 1` | `checkAllowOperation` | [`ff_batch11_kb_temp.cpp:896`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L896) |
| 6 | any state | z-up | `printing` | same state | The notice "Printing,operation not allowed." shows for 2 seconds. | `refusal = 1` | `checkAllowOperation` | [`ff_batch11_kb_temp.cpp:896`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L896) |
| 7 | any state | z-down | `printing` | same state | The notice "Printing,operation not allowed." shows for 2 seconds. | `refusal = 1` | `checkAllowOperation` | [`ff_batch11_kb_temp.cpp:896`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L896) |
| 8 | any state | motors-off | `printing` | same state | The notice "Printing,operation not allowed." shows for 2 seconds. | `refusal = 1` | `checkAllowOperation` | [`ff_batch11_kb_temp.cpp:896`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L896) |
| 9 | Not homed | x-left |  | Not homed | The message "Please go home first" opens. | `refusal = 2` | `checkGoHome` | [`ff_batch11_kb_temp.cpp:667`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L667) |
| 10 | Not homed | x-right |  | Not homed | The message "Please go home first" opens. | `refusal = 2` | `checkGoHome` | [`ff_batch11_kb_temp.cpp:667`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L667) |
| 11 | Not homed | z-up |  | Not homed | The message "Please go home first" opens. | `refusal = 2` | `checkGoHome` | [`ff_batch11_kb_temp.cpp:667`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L667) |
| 12 | Not homed | z-down |  | Not homed | The message "Please go home first" opens. | `refusal = 2` | `checkGoHome` | [`ff_batch11_kb_temp.cpp:667`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L667) |
| 13 | Homed | x-left | `x - step < -xLimit` | Homed | The next position would lie outside the limit, so a warning appears and nothing moves. | `refusal = 3` | `showMoveBoundaryWarning` | [`ff_batch11_kb_temp.cpp:939`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L939) |
| 14 | Homed | x-left |  | Homed | The head moves left at 2000 mm per minute. | `x -= step`<br>`refusal = 0` | `G1 X` | [`ff_batch11_kb_temp.cpp:943`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L943) |
| 15 | Homed | x-right | `x + step > xLimit` | Homed | The next position would lie outside the limit, so a warning appears and nothing moves. | `refusal = 3` | `showMoveBoundaryWarning` | [`ff_batch11_kb_temp.cpp:954`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L954) |
| 16 | Homed | x-right |  | Homed | The head moves right at 2000 mm per minute. | `x += step`<br>`refusal = 0` | `G1 X` | [`ff_batch11_kb_temp.cpp:958`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L958) |
| 17 | Homed | z-up | `z - step < 0` | Homed | The next position would lie outside the limit, so a warning appears and nothing moves. | `refusal = 3` | `showMoveBoundaryWarning` | [`ff_batch11_kb_temp.cpp:969`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L969) |
| 18 | Homed | z-up |  | Homed | The gap between nozzle and bed shrinks at 800 mm per minute. | `z -= step`<br>`refusal = 0` | `G1 Z` | [`ff_batch11_kb_temp.cpp:973`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L973) |
| 19 | Homed | z-down | `z + step > 220` | Homed | The next position would lie outside the limit, so a warning appears and nothing moves. | `refusal = 3` | `showMoveBoundaryWarning` | [`ff_batch11_kb_temp.cpp:984`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L984) |
| 20 | Homed | z-down |  | Homed | The gap between nozzle and bed grows at 800 mm per minute. | `z += step`<br>`refusal = 0` | `G1 Z` | [`ff_batch11_kb_temp.cpp:988`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L988) |
| 21 | any state | home-done |  | Homed | The wait dialog closes and the page reads the real position with M114. | `x = homeX`<br>`z = homeZ`<br>`xLimit = max(xLimit, abs(homeX))`<br>`refusal = 0` | `M114`<br>`calibrateMoveLimit` | [`settings_methods_w4.cpp:322`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp#L322) |
| 22 | any state | motors-off |  | same state | The command M18 releases the motors. The page keeps its old position numbers. | `refusal = 0` | `M18` | [`ff_batch11_kb_temp.cpp:999`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L999) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `step-1` | 1 mm | Step size button. |
| `step-10` | 10 mm | Step size button. |
| `step-50` | 50 mm | Step size button. |
| `step-100` | 100 mm | Step size button. |
| `x-left` | X left | Arrow button for the X axis. |
| `x-right` | X right | Arrow button for the X axis. |
| `z-up` | Z up | Arrow button that brings nozzle and bed together. |
| `z-down` | Z down | Arrow button that moves nozzle and bed apart. |
| `home-done` | Homing finished | The homing thread reports its end. |
| `motors-off` | Motors off | Releases all axis motors. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `printing` | input | bool | 0 |  | A print page object exists. |
| `step` | internal | int | 10 | 1 = 1 mm, 10 = 10 mm, 50 = 50 mm, 100 = 100 mm | Step size in millimeters. The value selected when the page opens was not checked. |
| `xLimit` | input | int | 110 |  | Largest allowed distance from the center on X. It grows when a report shows the head further out. |
| `x` | internal | int | 0 |  | X position the page believes in. |
| `z` | internal | int | 0 |  | Z position the page believes in. Larger values move the bed down. |
| `homeX` | input | int | 110 |  | X position reported after homing. The factory configuration puts the X endstop at 110. |
| `homeZ` | input | int | 220 |  | Z position reported after homing. The factory configuration puts the Z endstop at 220. |
| `refusal` | output | int | 0 | 0 = none, 1 = print running, 2 = not homed, 3 = outside the limit | Why the last button did nothing. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `Settings::checkAllowOperation` | `0x79bc0` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Settings::checkGoHome` | `0x77304` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Settings::on_move_1_clicked` | `0x76568` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Settings::on_move_10_clicked` | `0x76674` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Settings::on_move_50_clicked` | `0x76780` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Settings::on_move_100_clicked` | `0x7688c` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Settings::on_move_x_left_clicked` | `0x7a104` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Settings::on_move_x_right_clicked` | `0x7a340` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Settings::on_move_z_up_clicked` | `0x7a578` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Settings::on_move_z_down_clicked` | `0x7a7b4` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Settings::on_xyzMutex_clicked` | `0x7a9f0` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Settings::doHomeFinished` | `0x76ee4` | code | [`settings_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp) |
| `Settings::calibrateMoveLimit` | `0x7699c` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |

## Open questions and notes

- The Y buttons work like the X buttons with their own limit. The start value 110 of both limits was read from the stock binary, because the constructor is not matched.
- The real lower Z limit is -0.5 mm (ff_batch11_kb_temp.cpp:968). With whole-millimeter steps from a whole position it acts like 0.
- The function behind the homing button is not matched, and whether M18 clears the homed mark was not checked.
- The endstop positions come from docs/reverse-engineering/ad5m-pro-klipper-hardware-config.md.
