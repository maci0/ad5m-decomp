# Temperature sampling

Generated from [`data/mcu/mcu-adc-sampling.json`](../../data/mcu/mcu-adc-sampling.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Motion boards](mcu-overview.md)

The board reads a heater's temperature sensor several times, adds the readings up and stops when the sum stays out of range. The extruder board has a second check with fixed limits.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/mcu-adc-sampling)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 9 | 21 | `a->state` |

![State diagram: Temperature sampling](../../svg/mcu/mcu-adc-sampling.svg)

```mermaid
stateDiagram-v2
    state "Off" as s0
    state "Waiting for next round" as s1
    state "Collecting readings" as s2
    state "Reading added" as s3
    state "Outside fixed limits" as s4
    state "Checking host limits" as s5
    state "Outside host limits" as s6
    state "Result ready" as s7
    state "Shut down" as s8
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: query [sample_count == 0]
    any_state --> s1: query
    s1 --> s1: busy
    s2 --> s2: busy
    s1 --> s3: sample
    s7 --> s3: sample
    s2 --> s3: sample
    s3 --> s2: [taken ＜ sample_count]
    s3 --> s4: [extruder_board && (sum ＜ 0x330 || sum ＞ 0x7ff8)]
    s3 --> s5: [extruder_board]
    s3 --> s5
    s4 --> s8: [fixed_bad ＞ 4 && !in_shutdown]
    s4 --> s5: [fixed_bad ＞ 4]
    s4 --> s5
    s5 --> s6: [sum ＜ min_value || sum ＞ max_value]
    s5 --> s7
    s6 --> s7: [invalid ＜ range_checks]
    s6 --> s8: [!in_shutdown]
    s6 --> s7
    s7 --> s1: task
    s8 --> s1: hooks
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Off |  | initial | The sensor is not read. |  |
| Waiting for next round | `sample_count + 1` | normal | The last result was sent, or none was taken yet. |  |
| Collecting readings | `1 to sample_count - 1` | normal | Some readings are in the sum and more are needed. |  |
| Reading added |  | choice | The new reading is in the sum. |  |
| Outside fixed limits |  | choice | The sum is below 816 or above 32760. |  |
| Checking host limits |  | choice | The sum is compared with the limits from the host. |  |
| Outside host limits |  | choice | The bad result is counted. |  |
| Result ready | `sample_count` | normal | The sum waits to be sent. The timer for the next round is already set. |  |
| Shut down |  | normal | The board stopped with "ADC out of range". |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | query | `sample_count == 0` | Off | The host turns this sensor off. | `taken = 0` |  | [`adccmds.c:111`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L111) |
| 1 | any state | query |  | Waiting for next round | Sampling starts at the time the host chose. | `taken = 0` | `sched_add_timer` | [`adccmds.c:112`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L112) |
| 2 | Waiting for next round | busy |  | Waiting for next round | The board starts the converter and looks again after 20 microseconds. |  |  | [`adccmds.c:55`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L55) |
| 3 | Collecting readings | busy |  | Collecting readings | The board looks again after 20 microseconds. |  |  | [`adccmds.c:55`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L55) |
| 4 | Waiting for next round | sample |  | Reading added | The first reading replaces the old sum. | `sum = reading`<br>`taken = 1` | `gpio_adc_read` | [`adccmds.c:61`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L61) |
| 5 | Result ready | sample |  | Reading added | The next round starts before the old result was sent. The old result is lost. | `sum = reading`<br>`taken = 1`<br>`lost++` | `gpio_adc_read` | [`adccmds.c:61`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L61) |
| 6 | Collecting readings | sample |  | Reading added | One more reading is added. | `sum = (sum + reading) & 0xffff`<br>`taken++` | `gpio_adc_read` | [`adccmds.c:63`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L63) |
| 7 | Reading added | automatic | `taken < sample_count` | Collecting readings | More readings are needed. The timer is set to the next one. |  |  | [`adccmds.c:68`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L68) |
| 8 | Reading added | automatic | `extruder_board && (sum < 0x330 \|\| sum > 0x7ff8)` | Outside fixed limits | The extruder board counts results outside the limits built into its firmware. | `fixed_bad++` |  | [`adccmds.c:73`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L73) |
| 9 | Reading added | automatic | `extruder_board` | Checking host limits | The result is inside the fixed limits. This clears the shared counter, even if another sensor is still bad. | `fixed_bad = 0` |  | [`adccmds.c:79`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L79) |
| 10 | Reading added | automatic |  | Checking host limits | The mainboard firmware has no fixed limits. |  |  | [`adccmds.c:82`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L82) |
| 11 | Outside fixed limits | automatic | `fixed_bad > 4 && !in_shutdown` | Shut down | The fifth bad result in a row stops the board, whatever the host allows. | `in_shutdown = 1` | `sched_try_shutdown` | [`adccmds.c:74`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L74) |
| 12 | Outside fixed limits | automatic | `fixed_bad > 4` | Checking host limits | The board is already shut down and the sensor is still bad. The board marks pin PB7 to be switched off. | `pb7_off = 1`<br>`fixed_bad = 0` |  | [`adccmds.c:75`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L75) |
| 13 | Outside fixed limits | automatic |  | Checking host limits | There were fewer than five bad results so far. The host's limits are checked as well. |  |  | [`adccmds.c:82`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L82) |
| 14 | Checking host limits | automatic | `sum < min_value \|\| sum > max_value` | Outside host limits | The temperature is outside the range the host set. | `invalid++` |  | [`adccmds.c:83`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L83) |
| 15 | Checking host limits | automatic |  | Result ready | The result is good and waits for the task loop. | `invalid = 0` | `sched_wake_task` | [`adccmds.c:87`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L87) |
| 16 | Outside host limits | automatic | `invalid < range_checks` | Result ready | A few bad results are tolerated. The value is still sent. |  | `sched_wake_task` | [`adccmds.c:84`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L84) |
| 17 | Outside host limits | automatic | `!in_shutdown` | Shut down | Too many bad results came in a row. The board stops and the heaters go off. | `in_shutdown = 1` | `sched_try_shutdown` | [`adccmds.c:85`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L85) |
| 18 | Outside host limits | automatic |  | Result ready | The board is already shut down, so it only reports the value. | `invalid = 0` | `sched_wake_task` | [`adccmds.c:87`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L87) |
| 19 | Result ready | task |  | Waiting for next round | The sum goes to the host, which turns it into a temperature. | `sent++` | `command_sendf` | [`adccmds.c:132`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L132) |
| 20 | Shut down | hooks |  | Waiting for next round | Sampling starts again during shutdown, so the host still gets temperatures. | `taken = 0` | `sched_add_timer` | [`adccmds.c:151`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c#L151) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `query` | query_analog_in command | The host starts or changes sampling. |
| `busy` | Converter not ready | The timer fires while the conversion has not finished. |
| `sample` | Reading ready | The timer fires and the converter has a value. |
| `task` | Task loop runs | The task sends finished results. |
| `hooks` | Shutdown hooks run | The shutdown code restarts sampling. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `reading` | input | int | 2000 | 0 to 4095 | Next raw reading of the sensor. |
| `sample_count` | input | int | 4 | 0 to 16 | Readings added up for one result. 0 turns sampling off. |
| `min_value` | input | int | 1000 | 0 to 65535 | Lowest sum the host allows. |
| `max_value` | input | int | 15000 | 0 to 65535 | Highest sum the host allows. |
| `range_checks` | input | int | 3 | 0 to 255 | Bad results in a row before the board stops. |
| `extruder_board` | input | bool | 1 |  | 1 for the extruder board, 0 for the mainboard. |
| `taken` | internal | int | 0 |  | Readings in the current sum. |
| `sum` | internal | int | 0 |  | Sum of the readings, kept in 16 bits. |
| `invalid` | internal | int | 0 |  | Results in a row outside the host's limits. |
| `fixed_bad` | internal | int | 0 |  | Results in a row outside the fixed limits. All sensors on the board share this counter. |
| `in_shutdown` | internal | bool | 0 |  | The board is shut down, but sampling goes on. |
| `pb7_off` | output | bool | 0 |  | The extruder board was told to drive pin PB7 low. |
| `sent` | output | int | 0 |  | Results sent to the host. |
| `lost` | output | int | 0 |  | Results overwritten before they were sent. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `analog_in_event` | `0x080009a0` | code | [`adccmds.c`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c) |
| `command_query_analog_in` | `0x08000a4c` | code | [`adccmds.c`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c) |
| `analog_in_task` | `0x08000aa4` | code | [`adccmds.c`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c) |
| `analog_in_shutdown` | `0x08000b40` | code | [`adccmds.c`](../../../../lab/mcu-rebrew/src/mcu/adccmds.c) |
| `gpio_adc_sample` | `0x08005ac0` | code | [`ff_gpio_adc.c`](../../../../lab/mcu-rebrew/src/mcu/ff_gpio_adc.c) |
| `ff_swtimer_poll` | `0x080059c4` | code | [`ff_loadcell_tvoc.c`](../../../../lab/mcu-rebrew/src/mcu/ff_loadcell_tvoc.c) |

## Open questions and notes

- The shutdown jumps out of the interrupt before the counter is cleared (adccmds.c:74), so the first bad result after the shutdown already sets the PB7 flag. PB7 goes low at the next software timer check, which runs every 10000 timer ticks (ff_loadcell_tvoc.c:235).
- What the extruder board connects to PB7 is not named in the pin tables of this repository.
- Sample counts and limits here are examples. The host sends the real ones.
