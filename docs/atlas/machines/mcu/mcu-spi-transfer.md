# SPI device

Generated from [`data/mcu/mcu-spi-transfer.json`](../../data/mcu/mcu-spi-transfer.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Motion boards](mcu-overview.md)

A sensor or driver on the SPI bus. The bus is chosen once; after that, each transfer selects the chip, swaps bytes and releases the chip. On shutdown the chip gets a last message if the host set one.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/mcu-spi-transfer)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (feature) | 5 | 13 | `spi->flags` |

![State diagram: SPI device](../../svg/mcu/mcu-spi-transfer.svg)

```mermaid
stateDiagram-v2
    state "No bus chosen" as s0
    state "Ready" as s1
    state "Swapping bytes" as s2
    state "Stuck" as s3
    state "Shut down" as s4
    [*] --> s0
    s0 --> s4: set-bus [mode ＞ 3]
    s0 --> s4: set-bus [bus ≥ 5]
    s0 --> s1: set-bus
    s1 --> s4: set-bus
    s0 --> s0: transfer
    s1 --> s2: transfer
    s2 --> s2: byte-done [left ＞ 1]
    s2 --> s1: byte-done
    s2 --> s3: no-flag
    s1 --> s2: shutdown [stop_msg ＞ 0]
    s1 --> s1: shutdown
    s2 --> s2: shutdown [stop_msg ＞ 0]
    s2 --> s1: shutdown
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| No bus chosen |  | initial | The chip select pin is set up, but the device has no bus yet. |  |
| Ready |  | normal | The bus is chosen and the chip is not selected. |  |
| Swapping bytes |  | normal | The chip is selected and the processor waits for each byte. |  |
| Stuck |  | final | The wait loop has no time limit, so the task loop stands still. |  |
| Shut down |  | final | The board stopped because of a wrong setup command. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No bus chosen | set-bus | `mode > 3` | Shut down | There is no such mode. The board stops with "Invalid spi config". |  | `sched_shutdown` | [`spicmds.c:89`](../../../../lab/mcu-rebrew/src/mcu/spicmds.c#L89) |
| 1 | No bus chosen | set-bus | `bus >= 5` | Shut down | There is no such bus. The board stops with "Invalid spi bus". |  | `sched_shutdown` | [`ff_spi_i2c_pwm.c:339`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L339) |
| 2 | No bus chosen | set-bus |  | Ready | The bus pins are switched on and the clock divider is set to the fastest speed that is not above the requested one, or to the slowest. |  | `spi_setup` | [`spicmds.c:92`](../../../../lab/mcu-rebrew/src/mcu/spicmds.c#L92) |
| 3 | Ready | set-bus |  | Shut down | The bus can be chosen only once. The board stops with "Invalid spi config". |  | `sched_shutdown` | [`spicmds.c:87`](../../../../lab/mcu-rebrew/src/mcu/spicmds.c#L87) |
| 4 | No bus chosen | transfer |  | No bus chosen | Nothing is sent on any bus, yet the host gets a reply. It holds the host's own bytes. | `replies++` | `command_sendf` | [`spicmds.c:124`](../../../../lab/mcu-rebrew/src/mcu/spicmds.c#L124) |
| 5 | Ready | transfer |  | Swapping bytes | The chip is selected and the first byte goes out. | `left = len`<br>`answering = 1`<br>`selected = 1` | `spi_prepare`<br>`gpio_out_write` | [`spicmds.c:132`](../../../../lab/mcu-rebrew/src/mcu/spicmds.c#L132) |
| 6 | Swapping bytes | byte-done | `left > 1` | Swapping bytes | One byte went out, one came in, and the next follows. | `left--` |  | [`ff_spi_i2c_pwm.c:378`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L378) |
| 7 | Swapping bytes | byte-done |  | Ready | The last byte is done and the chip is released. The host gets the received bytes. | `left = 0`<br>`selected = 0`<br>`replies += answering`<br>`answering = 0` | `gpio_out_write`<br>`command_sendf` | [`spicmds.c:140`](../../../../lab/mcu-rebrew/src/mcu/spicmds.c#L140) |
| 8 | Swapping bytes | no-flag |  | Stuck | The processor waits forever. On the extruder board the watchdog ends this; the mainboard hangs. |  |  | [`ff_spi_i2c_pwm.c:376`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c#L376) |
| 9 | Ready | shutdown | `stop_msg > 0` | Swapping bytes | The chip gets the message the host stored for this case. | `left = stop_msg`<br>`answering = 0`<br>`selected = 1` | `spidev_transfer` | [`spicmds.c:178`](../../../../lab/mcu-rebrew/src/mcu/spicmds.c#L178) |
| 10 | Ready | shutdown |  | Ready | The chip select pin is set to inactive once more. There is no message to send. |  |  | [`spicmds.c:173`](../../../../lab/mcu-rebrew/src/mcu/spicmds.c#L173) |
| 11 | Swapping bytes | shutdown | `stop_msg > 0` | Swapping bytes | The running transfer is cut off, the chip is released and then selected again for its shutdown message. | `left = stop_msg`<br>`answering = 0`<br>`selected = 1` | `spidev_transfer` | [`spicmds.c:178`](../../../../lab/mcu-rebrew/src/mcu/spicmds.c#L178) |
| 12 | Swapping bytes | shutdown |  | Ready | The running transfer is cut off and the chip is released. The host gets no reply. | `left = 0`<br>`answering = 0`<br>`selected = 0` |  | [`spicmds.c:173`](../../../../lab/mcu-rebrew/src/mcu/spicmds.c#L173) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `set-bus` | spi_set_bus command | The host picks the bus, the mode and the speed. |
| `transfer` | spi_transfer command | The host sends bytes and wants the received ones back. |
| `byte-done` | Byte swapped | The hardware has sent one byte and received one. |
| `no-flag` | Status flag never comes | The SPI hardware does not finish the byte. |
| `shutdown` | Board shuts down | The shutdown hooks handle every SPI device. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `bus` | input | int | 1 | 0 to 7 | Bus number in the command. The board knows 0 to 4. |
| `mode` | input | int | 0 | 0 to 7 | SPI mode, 0 to 3. |
| `len` | input | int | 3 | 1 to 64 | Bytes in the transfer. |
| `stop_msg` | input | int | 0 | 0 to 64 | Length of the shutdown message set with config_spi_shutdown. 0 means none. |
| `left` | internal | int | 0 |  | Bytes left to swap. |
| `answering` | internal | bool | 0 |  | The host waits for the received bytes. |
| `selected` | output | bool | 0 |  | The chip select pin is active. |
| `replies` | output | int | 0 |  | Replies sent to the host. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `command_spi_set_bus` | `0x0800386c` | code | [`spicmds.c`](../../../../lab/mcu-rebrew/src/mcu/spicmds.c) |
| `spidev_transfer` | `0x0800390c` | code | [`spicmds.c`](../../../../lab/mcu-rebrew/src/mcu/spicmds.c) |
| `command_spi_transfer` | `0x080039bc` | code | [`spicmds.c`](../../../../lab/mcu-rebrew/src/mcu/spicmds.c) |
| `spidev_shutdown` | `0x08003a38` | code | [`spicmds.c`](../../../../lab/mcu-rebrew/src/mcu/spicmds.c) |
| `spi_transfer` | `0x08006450` | code | [`ff_spi_i2c_pwm.c`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c) |
| `spi_setup` | `0x08006388` | code | [`ff_spi_i2c_pwm.c`](../../../../lab/mcu-rebrew/src/mcu/ff_spi_i2c_pwm.c) |

## Open questions and notes

- Software buses (spicmds.c:97) follow the same steps with pins driven by the processor and are not drawn.
- The load cell and the air sensor of the mainboard are set up as SPI temperature chips, but their values come from two serial ports (thermocouple.c:103, thermocouple.c:118).
