# Serial receive and frame sync

Generated from [`data/mcu/mcu-uart-receive.json`](../../data/mcu/mcu-uart-receive.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Motion boards](mcu-overview.md)

Bytes from the host fill a 192 byte buffer. The board cuts them into checked blocks and finds its place again after noise.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/mcu-uart-receive)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 2 (feature) | 2 | 10 | `sync_state` |

![State diagram: Serial receive and frame sync](../../svg/mcu/mcu-uart-receive.svg)

```mermaid
stateDiagram-v2
    state "In sync" as s0
    state "Looking for 0x7E" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> any_state: bytes [fill + chunk ＞ 192]
    any_state --> any_state: bytes
    s0 --> s0: block [crc_ok && seq == expected]
    s0 --> s0: block [crc_ok]
    s0 --> s0: block
    s0 --> s1: noise
    s0 --> s0: lone-sync
    s1 --> s0: block
    s1 --> s0: lone-sync
    s1 --> s1: noise
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| In sync | `0` | initial | The next byte in the buffer is expected to be the length of a block. |  |
| Looking for 0x7E | `CF_NEED_SYNC` | normal | Everything up to the next end byte is thrown away. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | bytes | `fill + chunk > 192` | same state | The buffer is full. The extra bytes are gone and the block they belong to will fail its check. | `lost += fill + chunk - 192`<br>`fill = 192` |  | [`ff_uart_dma.c:385`](../../../../lab/mcu-rebrew/src/mcu/ff_uart_dma.c#L385) |
| 1 | any state | bytes |  | same state | The bytes wait in the buffer. A 0x7E among them wakes the task loop. | `fill += chunk` |  | [`ff_uart_dma.c:387`](../../../../lab/mcu-rebrew/src/mcu/ff_uart_dma.c#L387) |
| 2 | In sync | block | `crc_ok && seq == expected` | In sync | The block is good. Its commands run and the host gets an ACK with the next number. | `expected = (expected + 1) & 15`<br>`quiet = 0`<br>`accepted++`<br>`fill = 0`<br>returns `1` | `command_dispatch`<br>`command_send_ack` | [`command.c:242`](../../../../lab/mcu-rebrew/src/mcu/command.c#L242) |
| 3 | In sync | block | `crc_ok` | In sync | The block is intact but out of order, for example a repeat. The board drops it and tells the host which number it wants. | `quiet = 0`<br>`naks++`<br>`fill = 0`<br>returns `-1` |  | [`command.c:241`](../../../../lab/mcu-rebrew/src/mcu/command.c#L241) |
| 4 | In sync | block |  | In sync | The block is damaged. The board skips to its end byte and asks once for a repeat. | `naks += !quiet`<br>`quiet = 1`<br>`fill = 0`<br>returns `-1` |  | [`command.c:257`](../../../../lab/mcu-rebrew/src/mcu/command.c#L257) |
| 5 | In sync | noise |  | Looking for 0x7E | Garbage arrives. The board discards it and starts to look for an end byte. | `naks += !quiet`<br>`quiet = 1`<br>`fill = 0`<br>returns `-1` |  | [`command.c:253`](../../../../lab/mcu-rebrew/src/mcu/command.c#L253) |
| 6 | In sync | lone-sync |  | In sync | An extra end byte is dropped without a reply. | `fill = 0`<br>returns `-1` |  | [`command.c:250`](../../../../lab/mcu-rebrew/src/mcu/command.c#L250) |
| 7 | Looking for 0x7E | block |  | In sync | The first block after noise is thrown away even if it is good. Only its end byte is used. | `naks += !quiet`<br>`quiet = 1`<br>`fill = 0`<br>returns `-1` |  | [`command.c:258`](../../../../lab/mcu-rebrew/src/mcu/command.c#L258) |
| 8 | Looking for 0x7E | lone-sync |  | In sync | The end byte marks the start of the next block. The next good block is accepted. | `naks += !quiet`<br>`quiet = 1`<br>`fill = 0`<br>returns `-1` |  | [`command.c:257`](../../../../lab/mcu-rebrew/src/mcu/command.c#L257) |
| 9 | Looking for 0x7E | noise |  | Looking for 0x7E | More garbage is discarded without a reply. | `naks += !quiet`<br>`quiet = 1`<br>`fill = 0`<br>returns `-1` |  | [`command.c:260`](../../../../lab/mcu-rebrew/src/mcu/command.c#L260) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `bytes` | Bytes arrive | The interrupt stores bytes while the tasks are busy. |
| `block` | Block complete | The task loop sees a block that ends with 0x7E. |
| `noise` | Noise without 0x7E | The buffer starts with bytes that cannot be a block and holds no end byte. |
| `lone-sync` | Single 0x7E | The buffer starts with an extra end byte. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `seq` | input | int | 0 | 0 to 15 | Sequence number in the next block. |
| `crc_ok` | input | bool | 1 |  | Length, header, checksum and end byte of the next block are right. |
| `chunk` | input | int | 40 | 1 to 255 | Bytes that arrive before the task loop gets to look at the buffer. |
| `expected` | internal | int | 0 |  | Sequence number the board wants next. |
| `fill` | internal | int | 0 |  | Bytes waiting in the buffer. 192 is the limit. |
| `quiet` | internal | bool | 0 |  | A NAK was already sent for this run of bad data, so no more are sent until a good block arrives. |
| `accepted` | output | int | 0 |  | Blocks passed on to command dispatch. |
| `naks` | output | int | 0 |  | Replies that tell the host to send again. |
| `lost` | output | int | 0 |  | Bytes thrown away because the buffer was full. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `serial_rx_byte` | `0x08006890` | code | [`ff_uart_dma.c`](../../../../lab/mcu-rebrew/src/mcu/ff_uart_dma.c) |
| `command_find_block` | `0x08001530` | code | [`command.c`](../../../../lab/mcu-rebrew/src/mcu/command.c) |
| `console_task` | `0x080068f0` | code | [`ff_main.c`](../../../../lab/mcu-rebrew/src/mcu/ff_main.c) |
| `USART1_IRQHandler` | `0x080067e4` | code | [`ff_main.c`](../../../../lab/mcu-rebrew/src/mcu/ff_main.c) |

## Open questions and notes

- After each block the model empties the buffer. The firmware removes only the bytes of that block (ff_main.c:109).
- The block event assumes that the block holds no other 0x7E. If a damaged block does, the board resumes after the first one.
- A NAK is not a separate message: it is the normal ACK frame with the number the board expects (command.c:266).
