# On-screen keyboard

Generated from [`data/ui/ui-keyboard.json`](../../data/ui/ui-keyboard.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Touchscreen](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Touchscreen application](ui-overview.md)

One dialog with four key sets serves names and Wi-Fi passwords. Enter checks for empty text and for the length only when the caller asked for it.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-keyboard)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 5 | 22 | `m_displayMode` |

![State diagram: On-screen keyboard](../../svg/ui/ui-keyboard.svg)

```mermaid
stateDiagram-v2
    state "Digit keys" as s0
    state "Upper case" as s1
    state "Lower case" as s2
    state "Signs" as s3
    state "Closed" as s4
    state "any state" as any_state
    [*] --> s0
    s2 --> s0: digits-key
    s1 --> s0: digits-key
    s3 --> s0: digits-key
    s0 --> s2: letters-key
    s3 --> s2: letters-key
    s0 --> s3: signs-key
    s2 --> s3: signs-key
    s1 --> s3: signs-key
    s2 --> s1: caps-key
    s1 --> s2: caps-key
    any_state --> any_state: page-down [signPage == 0]
    any_state --> any_state: page-down [signPage == 1]
    any_state --> any_state: page-up [signPage == 2]
    any_state --> any_state: page-up [signPage == 1]
    any_state --> any_state: type-key
    any_state --> any_state: delete-key [length ＞ 0]
    any_state --> any_state: mask-key [masked]
    any_state --> any_state: mask-key
    any_state --> any_state: enter [mustHaveText && length == 0]
    any_state --> any_state: enter [checkLength && (length ＜ minLength || length ＞ …]
    any_state --> s4: enter
    any_state --> s4: back
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Digit keys | `0` | initial | The keyboard opens in this mode. |  |
| Upper case | `1` | normal | The keys show twenty-six capital letters. |  |
| Lower case | `2` | normal | The keys show twenty-six small letters. |  |
| Signs | `3` | normal | The keyboard has three pages of nine signs. Opening this mode returns to the first page. On entry: `signPage = 0`. |  |
| Closed |  | final | The dialog deletes itself. The caller has the text only after Enter. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Lower case | digits-key |  | Digit keys | The digit keys replace the letters. |  | `displayMode` | [`keyboard_ui.cpp:656`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp#L656) |
| 1 | Upper case | digits-key |  | Digit keys | The digit keys replace the letters. |  | `displayMode` | [`keyboard_ui.cpp:656`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp#L656) |
| 2 | Signs | digits-key |  | Digit keys | The digit keys replace the signs. |  | `displayMode` | [`keyboard_ui.cpp:732`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp#L732) |
| 3 | Digit keys | letters-key |  | Lower case | Letters always start in lower case. |  | `displayMode` | [`keyboard_ui.cpp:664`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp#L664) |
| 4 | Signs | letters-key |  | Lower case | Letters always start in lower case. |  | `displayMode` | [`keyboard_ui.cpp:724`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp#L724) |
| 5 | Digit keys | signs-key |  | Signs | The sign keys replace the digits. |  | `displayMode` | [`keyboard_ui.cpp:716`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp#L716) |
| 6 | Lower case | signs-key |  | Signs | The sign keys replace the letters. |  | `displayMode` | [`keyboard_ui.cpp:672`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp#L672) |
| 7 | Upper case | signs-key |  | Signs | The sign keys replace the letters. |  | `displayMode` | [`keyboard_ui.cpp:672`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp#L672) |
| 8 | Lower case | caps-key |  | Upper case | All letter keys change to capitals and stay that way. |  | `displayMode` | [`keyboard_ui.cpp:681`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp#L681) |
| 9 | Upper case | caps-key |  | Lower case | All letter keys change to small letters. |  | `displayMode` | [`keyboard_ui.cpp:684`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp#L684) |
| 10 | any state | page-down | `signPage == 0` | same state | The second page of signs appears. | `signPage = 1` |  | [`keyboard_ui.cpp:783`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp#L783) |
| 11 | any state | page-down | `signPage == 1` | same state | The third and last page of signs appears. | `signPage = 2` |  | [`keyboard_ui.cpp:791`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp#L791) |
| 12 | any state | page-up | `signPage == 2` | same state | The second page of signs appears. | `signPage = 1` |  | [`keyboard_ui.cpp:765`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp#L765) |
| 13 | any state | page-up | `signPage == 1` | same state | The first page of signs appears. | `signPage = 0` |  | [`keyboard_ui.cpp:757`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp#L757) |
| 14 | any state | type-key |  | same state | The character goes into the text at the cursor. No length limit applies while typing. | `length += 1`<br>`refused = 0` | `get_key_letter` | [`scanner_kb_w14.cpp:168`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/scanner_kb_w14.cpp#L168) |
| 15 | any state | delete-key | `length > 0` | same state | The character before the cursor is removed. | `length -= 1` |  | [`ff_batch11_kb_temp.cpp:1263`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1263) |
| 16 | any state | mask-key | `masked` | same state | The text is shown in clear. | `masked = 0` |  | [`ff_batch11_kb_temp.cpp:1284`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1284) |
| 17 | any state | mask-key |  | same state | The text is replaced with stars on the screen. | `masked = 1` |  | [`ff_batch11_kb_temp.cpp:1291`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1291) |
| 18 | any state | enter | `mustHaveText && length == 0` | same state | The message "Can not is empty." appears and the keyboard stays open. | `refused = 1` | `ConfirmDialog::show` | [`kb_enter_w52.cpp:77`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/kb_enter_w52.cpp#L77) |
| 19 | any state | enter | `checkLength && (length < minLength \|\| length > maxLength)` | same state | A message names the allowed range and the keyboard stays open. | `refused = 2` | `ConfirmDialog::show` | [`kb_enter_w52.cpp:92`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/kb_enter_w52.cpp#L92) |
| 20 | any state | enter |  | Closed | The text is sent to the caller by signal and the keyboard closes. | `refused = 0` | `sendData`<br>`close` | [`kb_enter_w52.cpp:95`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/kb_enter_w52.cpp#L95) |
| 21 | any state | back |  | Closed | The keyboard closes without sending the text. |  | `backDialog`<br>`close` | [`keyboard_ui.cpp:692`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp#L692) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `digits-key` | 123 key | Shows the digit keys. |
| `letters-key` | abc key | Shows the letter keys in lower case. |
| `signs-key` | Sign key | Shows the sign keys, first page. |
| `caps-key` | Caps key | Switches between lower and upper case. |
| `page-down` | Next signs | The down arrow beside the sign keys. |
| `page-up` | Previous signs | The up arrow beside the sign keys. |
| `type-key` | Any character key | Adds one character at the cursor. |
| `delete-key` | Delete | Removes the character before the cursor. |
| `mask-key` | Eye button | Shows or hides the text. |
| `enter` | Enter | Checks the text and hands it to the caller. |
| `back` | Back | Leaves without a result. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `mustHaveText` | input | bool | 1 |  | Empty text is refused. The printer name dialog asks for it, the Wi-Fi page of the setup guide does not. |
| `checkLength` | input | bool | 1 |  | The caller wants the length checked. The printer name dialog does, the Wi-Fi password dialog does not. |
| `minLength` | input | int | 1 | 0 to  | Shortest text allowed. The printer name uses 1. |
| `maxLength` | input | int | 30 | 0 to  | Longest text allowed. The printer name uses 30, the printer position 64. |
| `length` | internal | int | 0 | 0 to  | Characters typed so far. |
| `signPage` | internal | int | 0 | 0 to 2 | Page of the sign keys, nine keys per page. |
| `masked` | internal | bool | 0 |  | Show stars in place of the text. The Wi-Fi password dialog starts with it set. |
| `refused` | output | int | 0 | 0 = none, 1 = empty text, 2 = wrong length | Reason why Enter did not close the keyboard. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `Keyboard::displayMode` | `0xe50b4` | code | [`keyboard_display_w49.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_display_w49.cpp) |
| `Keyboard::on_digital_pressed` | `0xe538c` | code | [`keyboard_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp) |
| `Keyboard::on_letter_pressed` | `0xe5394` | code | [`keyboard_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp) |
| `Keyboard::on_sign_pressed` | `0xe539c` | code | [`keyboard_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp) |
| `Keyboard::on_toolButton_cap_pressed` | `0xe53a4` | code | [`keyboard_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp) |
| `Keyboard::on_singNumber_clicked` | `0xe56d8` | code | [`keyboard_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp) |
| `Keyboard::on_special_letter_clicked` | `0xe56e0` | code | [`keyboard_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp) |
| `Keyboard::on_special_digital_clicked` | `0xe56e8` | code | [`keyboard_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp) |
| `Keyboard::on_specialUp_clicked` | `0xe5708` | code | [`keyboard_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp) |
| `Keyboard::on_specialDown_clicked` | `0xe57a8` | code | [`keyboard_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp) |
| `Keyboard::on_back_clicked` | `0xe5484` | code | [`keyboard_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp) |
| `Keyboard::get_key_letter` | `0xe6320` | code | [`scanner_kb_w14.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/scanner_kb_w14.cpp) |
| `Keyboard::on_toolButton_del_pressed` | `0xe53c0` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Keyboard::on_hidePasswd_clicked` | `0xe5498` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Keyboard::on_pushButton_Enter_clicked` | `0xe5a68` | code | [`kb_enter_w52.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/kb_enter_w52.cpp) |
| `MachineInfo::on_btnName_clicked` | `0x19d1c0` | code | [`machine_info_w6.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/machine_info_w6.cpp) |

## Open questions and notes

- The page keys belong to the sign keys. They are shown for every state here because the code checks only the page number.
- The constructor is not matched. The starting mode 0 was read from the stock binary.
- The empty check ignores spaces at both ends. The model counts typed characters only.
