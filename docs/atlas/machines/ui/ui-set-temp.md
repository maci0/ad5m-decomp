# Temperature entry dialog

Generated from [`data/ui/ui-set-temp.json`](../../data/ui/ui-set-temp.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Touchscreen](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Touchscreen application](ui-overview.md)

The dialog behind the nozzle and bed fields. Its plus and minus buttons respect both limits, the digit keys respect only the upper one, and OK checks nothing.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-set-temp)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 2 | 15 | `text field` |

![State diagram: Temperature entry dialog](../../svg/ui/ui-set-temp.svg)

```mermaid
stateDiagram-v2
    state "Closed" as s0
    state "Editing" as s1
    [*] --> s0
    s0 --> s1: open-nozzle [currentTarget == 0]
    s0 --> s1: open-nozzle
    s0 --> s1: open-bed [currentTarget == 0]
    s0 --> s1: open-bed
    s1 --> s1: plus
    s1 --> s1: minus
    s1 --> s1: digit-zero [field * 10 ＞ maxTemp]
    s1 --> s1: digit-zero
    s1 --> s1: digit-one [field * 10 + 1 ＞ maxTemp]
    s1 --> s1: digit-one
    s1 --> s1: delete-digit
    s1 --> s1: clear-field
    s1 --> s0: ok
    s1 --> s0: heater-off
    s1 --> s0: cancel
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Closed |  | initial | No temperature dialog is open. |  |
| Editing |  | normal | The number field and the keypad are on the screen. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Closed | open-nozzle | `currentTarget == 0` | Editing | The nozzle is off, so the field starts at 200. | `minTemp = 100`<br>`maxTemp = 280`<br>`field = 200` |  | [`ctor_set_temp_dialog_w19.cpp:66`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ctor_set_temp_dialog_w19.cpp#L66) |
| 1 | Closed | open-nozzle |  | Editing | The field starts at the current target. | `minTemp = 100`<br>`maxTemp = 280`<br>`field = currentTarget` |  | [`ctor_set_temp_dialog_w19.cpp:68`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ctor_set_temp_dialog_w19.cpp#L68) |
| 2 | Closed | open-bed | `currentTarget == 0` | Editing | The bed is off, so the field starts at 50. | `minTemp = 0`<br>`maxTemp = 110`<br>`field = 50` |  | [`ctor_set_temp_dialog_w19.cpp:84`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ctor_set_temp_dialog_w19.cpp#L84) |
| 3 | Closed | open-bed |  | Editing | The field starts at the current target. | `minTemp = 0`<br>`maxTemp = 110`<br>`field = currentTarget` |  | [`ctor_set_temp_dialog_w19.cpp:86`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ctor_set_temp_dialog_w19.cpp#L86) |
| 4 | Editing | plus |  | Editing | The number goes up by one and stops at the upper limit. | `field = min(field + 1, maxTemp)` |  | [`ff_batch11_kb_temp.cpp:1496`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1496) |
| 5 | Editing | minus |  | Editing | The number goes down by one and stops at the lower limit. A typed number below the limit jumps up to it. | `field = max(field - 1, minTemp)` |  | [`ff_batch11_kb_temp.cpp:1484`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1484) |
| 6 | Editing | digit-zero | `field * 10 > maxTemp` | Editing | The new number would exceed the upper limit. The field restarts with the digit alone. | `field = 0` |  | [`ff_batch11_kb_temp.cpp:1518`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1518) |
| 7 | Editing | digit-zero |  | Editing | The digit is appended. | `field = field * 10` |  | [`ff_batch11_kb_temp.cpp:1516`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1516) |
| 8 | Editing | digit-one | `field * 10 + 1 > maxTemp` | Editing | The new number would exceed the upper limit. The field restarts with the digit alone. | `field = 1` |  | [`ff_batch11_kb_temp.cpp:1528`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1528) |
| 9 | Editing | digit-one |  | Editing | The digit is appended. | `field = field * 10 + 1` |  | [`ff_batch11_kb_temp.cpp:1526`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1526) |
| 10 | Editing | delete-digit |  | Editing | The last digit is removed. | `field = field / 10` |  | [`ff_batch11_kb_temp.cpp:1617`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1617) |
| 11 | Editing | clear-field |  | Editing | The field is empty. | `field = 0` |  | [`ff_batch11_kb_temp.cpp:1624`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1624) |
| 12 | Editing | ok |  | Closed | The number is sent as it stands, even below the lower limit. An empty field sends 0. | `sent = field` | `sig_sendValue`<br>`close` | [`ff_batch11_kb_temp.cpp:1508`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1508) |
| 13 | Editing | heater-off |  | Closed | Target 0 is sent and the dialog closes. | `sent = 0` | `sig_sendValue`<br>`close` | [`flashforge_app_extra.cpp:847`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_app_extra.cpp#L847) |
| 14 | Editing | cancel |  | Closed | The dialog closes and the heater keeps its target. |  | `close` | [`flashforge_app_extra.cpp:840`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_app_extra.cpp#L840) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `open-nozzle` | Tap nozzle temperature | The home page opens the dialog for the extruder. |
| `open-bed` | Tap bed temperature | The home page opens the dialog for the bed. |
| `plus` | Plus | Raises the number by one. |
| `minus` | Minus | Lowers the number by one. |
| `digit-zero` | Digit 0 | Appends a zero. |
| `digit-one` | Digit 1 | Appends a one. |
| `delete-digit` | Delete | Removes the last digit. |
| `clear-field` | Clear | Empties the field. |
| `ok` | OK | Sends the number. |
| `heater-off` | Stop | Turns the heater off. |
| `cancel` | Cancel | Leaves without a change. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `currentTarget` | input | int | 0 | 0 to 280 | Temperature handed over by the caller. Zero selects the default value. |
| `minTemp` | internal | int | 0 | 0 = bed, 100 = nozzle | Lower limit of the opened dialog. |
| `maxTemp` | internal | int | 0 | 110 = bed, 280 = nozzle | Upper limit of the opened dialog. |
| `field` | internal | int | 0 | 0 to 280 | Number in the text field. An empty field counts as 0. |
| `sent` | output | int | -1 |  | Temperature sent to the heater. -1 means nothing was sent yet. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `SetTempDialog::SetTempDialog` | `0x1178f8` | code | [`ctor_set_temp_dialog_w19.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ctor_set_temp_dialog_w19.cpp) |
| `SetTempDialog::on_decrease_clicked` | `0x11662c` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `SetTempDialog::on_increase_clicked` | `0x1166fc` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `SetTempDialog::on_number0_clicked` | `0x116838` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `SetTempDialog::on_number1_clicked` | `0x11697c` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `SetTempDialog::on_numberDelete_clicked` | `0x1174e0` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `SetTempDialog::on_numberClear_clicked` | `0x11755c` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `SetTempDialog::on_ok_clicked` | `0x1167cc` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `SetTempDialog::on_stop_clicked` | `0x116824` | code | [`flashforge_app_extra.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_app_extra.cpp) |
| `SetTempDialog::on_cancel_clicked` | `0x116820` | code | [`flashforge_app_extra.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_app_extra.cpp) |
| `Home::on_extruderL_clicked` | `0x62180` | code | [`ff_batch8_settings_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_settings_ui.cpp) |
| `Home::on_platform_clicked` | `0x62204` | code | [`ff_batch8_settings_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_settings_ui.cpp) |
| `Print::getTempValue` | `0x13b130` | code | [`print_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp) |

## Open questions and notes

- Digits 2 to 9 behave like digit 1. The class also knows a chamber type with limits 0 and 100.
- The print page seeds the nozzle dialog with the measured temperature (print_ui.cpp:1072). The home page seeds it with the target (ff_batch8_settings_ui.cpp:429).
- CustomTemp, the similar dialog of the filament page, clamps typed numbers to 180 to 280 when OK is tapped (ff_batch11_kb_temp.cpp:1846).
