# I2C transfer

Generated from [`data/mcu/mcu-i2c-transfer.json`](../../data/mcu/mcu-i2c-transfer.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Motion boards](mcu-overview.md)

The board reads or writes a chip on the I2C bus. It waits for each status flag and allows 5 ms for the whole transfer. When that time is over, it shuts down.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/mcu-i2c-transfer)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (feature) | 7 | 19 |  |

![State diagram: I2C transfer](../../svg/mcu/mcu-i2c-transfer.svg)

```mermaid
stateDiagram-v2
    state "Bus free" as s0
    state "Start condition" as s1
    state "Address byte" as s2
    state "Sending" as s3
    state "Receiving" as s4
    state "Stop condition" as s5
    state "Shut down" as s6
    [*] --> s0
    s0 --> s1: write
    s0 --> s1: read [reg_len ＞ 0]
    s0 --> s1: read
    s1 --> s2: flag
    s2 --> s6: flag [!still_master]
    s2 --> s4: flag [phase == 2]
    s2 --> s5: flag [left == 0]
    s2 --> s3: flag
    s3 --> s3: flag [left ＞ 1]
    s3 --> s1: flag [phase == 1]
    s3 --> s5: flag
    s4 --> s4: flag [left ＞ 1]
    s4 --> s0: flag
    s5 --> s0: flag
    s1 --> s6: deadline
    s2 --> s6: deadline
    s3 --> s6: deadline
    s4 --> s6: deadline
    s5 --> s6: deadline
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Bus free |  | initial | No transfer is running. |  |
| Start condition |  | normal | The board takes the bus and waits until it owns it. |  |
| Address byte |  | normal | The chip address is on the bus. The board waits for the chip to answer. |  |
| Sending |  | normal | Data bytes go out one at a time. |  |
| Receiving |  | normal | Data bytes come in one at a time. |  |
| Stop condition |  | normal | The bus is being released. |  |
| Shut down |  | final | The whole board stops, not only the transfer. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Bus free | write |  | Start condition | The 5 ms start now and the board asks for the bus. | `phase = 0`<br>`left = write_len` | `i2c_start` | [`ff_spi_i2c_pwm.c:298`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L298) |
| 1 | Bus free | read | `reg_len > 0` | Start condition | The board first writes which register it wants to read. | `phase = 1`<br>`left = reg_len` | `i2c_start` | [`ff_spi_i2c_pwm.c:315`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L315) |
| 2 | Bus free | read |  | Start condition | Without a register the board reads at once. | `phase = 2`<br>`left = read_len` | `i2c_start` | [`ff_spi_i2c_pwm.c:321`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L321) |
| 3 | Start condition | flag |  | Address byte | The board owns the bus and sends the chip address. |  |  | [`ff_spi_i2c_pwm.c:246`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L246) |
| 4 | Address byte | flag | `!still_master` | Shut down | The board lost control of the bus. It stops with "Failed to send i2c addr". |  | `sched_shutdown` | [`ff_spi_i2c_pwm.c:257`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L257) |
| 5 | Address byte | flag | `phase == 2` | Receiving | The chip answered and sends its data. For a single byte the stop condition is requested right away. |  |  | [`ff_spi_i2c_pwm.c:322`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L322) |
| 6 | Address byte | flag | `left == 0` | Stop condition | A write without data only checks that the chip is there. |  |  | [`ff_spi_i2c_pwm.c:303`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L303) |
| 7 | Address byte | flag |  | Sending | The chip answered and the first byte goes out. |  |  | [`ff_spi_i2c_pwm.c:300`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L300) |
| 8 | Sending | flag | `left > 1` | Sending | The next byte goes out. | `left--` |  | [`ff_spi_i2c_pwm.c:299`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L299) |
| 9 | Sending | flag | `phase == 1` | Start condition | The register is chosen. A second start condition turns the transfer into a read. | `phase = 2`<br>`left = read_len` | `i2c_start` | [`ff_spi_i2c_pwm.c:321`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L321) |
| 10 | Sending | flag |  | Stop condition | The last byte is out and the bus is released. | `left = 0` |  | [`ff_spi_i2c_pwm.c:303`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L303) |
| 11 | Receiving | flag | `left > 1` | Receiving | One byte is stored. When one more is to come, the stop condition is requested. | `left--` |  | [`ff_spi_i2c_pwm.c:325`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L325) |
| 12 | Receiving | flag |  | Bus free | The last byte is stored and the host gets the data. | `left = 0`<br>`done++` | `command_sendf` | [`ff_spi_i2c_pwm.c:331`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L331) |
| 13 | Stop condition | flag |  | Bus free | The bus is free again. A write sends no reply to the host. | `done++` |  | [`ff_spi_i2c_pwm.c:304`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L304) |
| 14 | Start condition | deadline |  | Shut down | Something holds the bus. The board stops with "i2c timeout". |  | `sched_shutdown` | [`ff_spi_i2c_pwm.c:235`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L235) |
| 15 | Address byte | deadline |  | Shut down | No chip answered at this address. The board stops with "i2c timeout". |  | `sched_shutdown` | [`ff_spi_i2c_pwm.c:235`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L235) |
| 16 | Sending | deadline |  | Shut down | The byte never went out. The board stops with "i2c timeout". |  | `sched_shutdown` | [`ff_spi_i2c_pwm.c:235`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L235) |
| 17 | Receiving | deadline |  | Shut down | The byte never arrived. The board stops with "i2c timeout". |  | `sched_shutdown` | [`ff_spi_i2c_pwm.c:235`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L235) |
| 18 | Stop condition | deadline |  | Shut down | The bus was not released. The board stops with "i2c timeout". |  | `sched_shutdown` | [`ff_spi_i2c_pwm.c:235`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L235) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `write` | i2c_write command | The host sends bytes to a chip. |
| `read` | i2c_read command | The host reads bytes from a chip. |
| `flag` | Awaited flag appears | The I2C hardware reports that the current step is done. |
| `deadline` | 5 ms are over | The time allowed for the whole transfer has passed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `write_len` | input | int | 2 | 0 to 64 | Bytes in the write command. |
| `reg_len` | input | int | 1 | 0 to 8 | Register address bytes sent before a read. |
| `read_len` | input | int | 3 | 1 to 64 | Bytes to read. |
| `still_master` | input | bool | 1 |  | The board still controls the bus after the address byte. |
| `phase` | internal | int | 0 | 0 = write command, 1 = register address of a read, 2 = data of a read | What the current part of the transfer does. |
| `left` | internal | int | 0 |  | Bytes left in this part. |
| `done` | output | int | 0 |  | Finished transfers. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `i2c_write` | `0x08006264` | code | [`ff_spi_i2c_pwm.c`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c) |
| `i2c_read` | `0x080062c4` | code | [`ff_spi_i2c_pwm.c`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c) |
| `i2c_start` | `0x080060e0` | code | [`ff_spi_i2c_pwm.c`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c) |
| `i2c_wait` | `0x08006098` | code | [`ff_spi_i2c_pwm.c`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c) |
| `command_i2c_read` | `0x08001da4` | code | [`i2ccmds.c`](../../../../lab/mcu-rebrew/src/mcu/i2ccmds.c) |
| `command_i2c_write` | `0x08001d74` | code | [`i2ccmds.c`](../../../../lab/mcu-rebrew/src/mcu/i2ccmds.c) |

## Open questions and notes

- The bus speed is always the input clock divided by 200000 in the divider register. The speed the host asks for is not used (ff_spi_i2c_pwm.c:286).
