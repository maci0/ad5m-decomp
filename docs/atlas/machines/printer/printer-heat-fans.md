# Heater and air fan commands

Generated from [`data/printer/printer-heat-fans.json`](../../data/printer/printer-heat-fans.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Printing and motion control](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Printer control](printer-overview.md)

Requests from the touchscreen and the phone app become G-code. A heater whose sensor reads below -10 degrees is switched off instead of heated. Three commands switch the air filter fans.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/printer-heat-fans)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (feature) | 5 | 15 |  |

![State diagram: Heater and air fan commands](../../svg/printer/printer-heat-fans.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Ready" as s0
    state "Nozzle sensor" as s1
    state "Bed sensor" as s2
    state "App bed value" as s3
    state "App nozzle value" as s4
    [*] --> s0
    s0 --> s1: set-nozzle
    s1 --> s0: [nozzle_real ＜ -10]
    s1 --> s0
    s0 --> s2: set-bed
    s2 --> s0: [bed_real ＜ -10]
    s2 --> s0
    s0 --> s0: set-left
    s0 --> s3: app-temperatures
    s3 --> s4: [app_bed ≥ 0]
    s3 --> s4
    s4 --> s0: [app_right ≥ 0]
    s4 --> s0
    s0 --> s0: filter-inside
    s0 --> s0: filter-outside
    s0 --> s0: filter-off
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Ready |  | initial | The object waits for the next request. |  |
| Nozzle sensor |  | choice | The measured nozzle temperature is compared with -10. |  |
| Bed sensor |  | choice | The measured bed temperature is compared with -10. |  |
| App bed value |  | choice | Negative values from the app mean no change. |  |
| App nozzle value |  | choice | Negative values from the app mean no change. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Ready | set-nozzle |  | Nozzle sensor | The value goes to the right nozzle, the only one this printer has. | `request = wanted` | `SerialObject::setRightNozzleTemp` | [`home_ui.cpp:427`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/home_ui.cpp#L427) |
| 1 | Nozzle sensor | automatic | `nozzle_real < -10` | Ready | The sensor value is impossible. The heater is switched off and the request is dropped. | `nozzle_target = 0`<br>returns `M104 S0 T0` |  | [`tu_serial_obj_w67.cpp:616`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_serial_obj_w67.cpp#L616) |
| 2 | Nozzle sensor | automatic |  | Ready | The nozzle target is sent. | `nozzle_target = request`<br>returns `M104 S<t> T0` |  | [`tu_serial_obj_w67.cpp:625`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_serial_obj_w67.cpp#L625) |
| 3 | Ready | set-bed |  | Bed sensor | The value goes to the bed. | `request = wanted` | `SerialObject::setPlatformHeat` | [`home_ui.cpp:430`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/home_ui.cpp#L430) |
| 4 | Bed sensor | automatic | `bed_real < -10` | Ready | The sensor value is impossible. The bed is switched off and the request is dropped. | `bed_target = 0`<br>returns `M140 S0` |  | [`ser_platheat_w63.cpp:34`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ser_platheat_w63.cpp#L34) |
| 5 | Bed sensor | automatic |  | Ready | The bed target is sent. | `bed_target = request`<br>returns `M140 S<t>` |  | [`ser_platheat_w63.cpp:43`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ser_platheat_w63.cpp#L43) |
| 6 | Ready | set-left |  | Ready | The command goes out for tool T1 without a sensor check. | `t1_commands += 1`<br>returns `M104 S<t> T1` |  | [`serial_object_w4.cpp:329`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w4.cpp#L329) |
| 7 | Ready | app-temperatures |  | App bed value | The four values are logged and checked one after the other. |  |  | [`app_client_w4.cpp:746`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L746) |
| 8 | App bed value | automatic | `app_bed >= 0` | App nozzle value | The bed command runs through the same sensor check. | `bed_target = bed_real < -10 ? 0 : app_bed` |  | [`app_client_w4.cpp:751`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L751) |
| 9 | App bed value | automatic |  | App nozzle value | The app did not change the bed. |  |  | [`app_client_w4.cpp:750`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L750) |
| 10 | App nozzle value | automatic | `app_right >= 0` | Ready | The nozzle command runs through the same sensor check. The status is then sent back early. | `nozzle_target = nozzle_real < -10 ? 0 : app_right` |  | [`app_client_w4.cpp:754`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L754) |
| 11 | App nozzle value | automatic |  | Ready | The app did not change the nozzle. The status is still sent back early. |  |  | [`app_client_w4.cpp:756`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L756) |
| 12 | Ready | filter-inside |  | Ready | The servo turns to 115 and only external_fan runs. The settings file remembers the choice. | `servo = 115`<br>`internal_fan = 0`<br>`external_fan = 1` |  | [`serial_object.cpp:770`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object.cpp#L770) |
| 13 | Ready | filter-outside |  | Ready | The servo turns to 165 and both fans run. The settings file remembers the choice. | `servo = 165`<br>`internal_fan = 1`<br>`external_fan = 1` |  | [`serial_object.cpp:757`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object.cpp#L757) |
| 14 | Ready | filter-off |  | Ready | The servo turns to 115 and both fans stop. The settings file remembers the choice. | `servo = 115`<br>`internal_fan = 0`<br>`external_fan = 0` |  | [`serial_object.cpp:783`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object.cpp#L783) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `set-nozzle` | Set nozzle | The user enters a nozzle temperature. |
| `set-bed` | Set bed | The user enters a bed temperature. |
| `set-left` | Set left nozzle | The temperature dialog was opened for the left nozzle. |
| `app-temperatures` | App temperatures | The phone app sends bed, right, left and chamber values. |
| `filter-inside` | Internal filter on | The user turns on the setting for the internal filter. |
| `filter-outside` | External filter on | The user turns on the setting for the external filter. |
| `filter-off` | Filter off | The user switches the air filter off. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `nozzle_real` | input | int | 25 | -50 to 300 | Measured nozzle temperature. Below -10 no heating starts. |
| `bed_real` | input | int | 25 | -50 to 120 | Measured bed temperature. |
| `wanted` | input | int | 220 | 0 to 280 | Temperature the user types on the touchscreen. |
| `app_bed` | input | int | 60 | -1 to 110 | Bed temperature from the phone app. -1 leaves it unchanged. |
| `app_right` | input | int | -1 | -1 to 280 | Nozzle temperature from the phone app. -1 leaves it unchanged. |
| `request` | internal | int | 0 |  | Temperature that is being checked. |
| `nozzle_target` | output | int | 0 |  | Last nozzle target sent, M104 with T0. |
| `bed_target` | output | int | 0 |  | Last bed target sent, M140. |
| `t1_commands` | output | int | 0 | 0 to  | M104 commands sent for a second nozzle, T1. |
| `servo` | output | int | 115 |  | Angle of the servo named my_servo. |
| `internal_fan` | output | bool | 0 |  | Command for the fan called internal_fan. |
| `external_fan` | output | bool | 0 |  | Command for the fan called external_fan. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `Home::getTempValue` | `0x6275c` | code | [`home_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/home_ui.cpp) |
| `SerialObject::setRightNozzleTemp` | `0xbd6d4` | code | [`tu_serial_obj_w67.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_serial_obj_w67.cpp) |
| `SerialObject::setPlatformHeat` | `0xbdb28` | code | [`ser_platheat_w63.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ser_platheat_w63.cpp) |
| `SerialObject::setLeftNozzleTemp` | `0xbb4e8` | code | [`serial_object_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w4.cpp) |
| `AppClient::doTemperatureControl` | `0x1bf9cc` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `SerialObject::openExternalLoopFan` | `0xbbc28` | code | [`serial_object.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object.cpp) |
| `SerialObject::openInternalLoopFan` | `0xbbdd4` | code | [`serial_object.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object.cpp) |
| `SerialObject::closeLoopFan` | `0xbbf80` | code | [`serial_object.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object.cpp) |

## Findings

- The phone app sends four temperatures. Those for the left nozzle and the chamber are written to the log and then ignored.
- The bed check writes "nozzle temp < -10" to the log, the text of the nozzle check.

## Open questions and notes

- The fan names, speeds and angles are text inside commands, so the byte match does not confirm them.
- One extra flag in both heater functions chooses between two branches that send the same command. Its meaning is unknown and it is left out.
