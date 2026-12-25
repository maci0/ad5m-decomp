# Extruder board bootloader (clean-room)

Generated from [`data/mcu/eboard-bootloader-rebuild.json`](../../data/mcu/eboard-bootloader-rebuild.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Motion boards](mcu-overview.md)

A drop-in replacement for the factory bootloader, written from scratch for the same protocol. It adds time limits, checks block numbers and flash writes, and erases only the pages it needs.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/eboard-bootloader-rebuild)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 2 (feature) | 7 | 23 |  |

![State diagram: Extruder board bootloader (clean-room)](../../svg/mcu/eboard-bootloader-rebuild.svg)

```mermaid
stateDiagram-v2
    state "Chip in reset" as s0
    state "Sending Ready" as s1
    state "Waiting for block" as s2
    state "Checking block" as s3
    state "Writing block" as s4
    state "Upload finished" as s5
    state "Firmware runs" as s6
    [*] --> s0
    s0 --> s6: power-up [warm && app_valid]
    s0 --> s1: power-up
    s1 --> s1: quiet
    s1 --> s6: byte-a [app_valid]
    s1 --> s1: byte-a
    s1 --> s2: byte-c
    s2 --> s2: byte-c [written == 0]
    s2 --> s2: byte-c
    s2 --> s6: byte-a [written == 0 && app_valid]
    s2 --> s2: byte-a
    s2 --> s3: block
    s3 --> s2: [!complete]
    s3 --> s2: [!header_ok]
    s3 --> s2: [!crc_ok]
    s3 --> s4
    s4 --> s2: [flash_ok]
    s4 --> s2
    s2 --> s5: eot
    s2 --> s1: quiet
    s5 --> s6: byte-a [app_valid]
    s5 --> s1: byte-a
    s5 --> s1: byte-c
    s5 --> s1: quiet
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Chip in reset |  | initial | The chip has just started. |  |
| Sending Ready |  | normal | "Ready." goes out every 500 ms while the board waits for a command. |  |
| Waiting for block |  | normal | The board waits up to 10 seconds for the next block or command. |  |
| Checking block |  | choice | The pauses between bytes, the header and the checksum are tested in this order. |  |
| Writing block |  | choice | A new page is erased if needed, then the data is written and read back. |  |
| Upload finished |  | normal | The flash is locked. The board waits 3 seconds for 'A'. |  |
| Firmware runs |  | final | The firmware at 0x08010000 has taken over. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Chip in reset | power-up | `warm && app_valid` | Firmware runs | The running firmware asked for this restart, so the bootloader starts it again at once. | `warm = 0` | `jump_to_app` | [`eboard_iap.c:443`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L443) |
| 1 | Chip in reset | power-up |  | Sending Ready | The board waits for the host. | `warm = 0` | `usart1_init` | [`eboard_iap.c:447`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L447) |
| 2 | Sending Ready | quiet |  | Sending Ready | "Ready." is sent again. |  |  | [`eboard_iap.c:451`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L451) |
| 3 | Sending Ready | byte-a | `app_valid` | Firmware runs | 'A' is confirmed and the firmware starts. | `acks++` | `jump_to_app` | [`eboard_iap.c:459`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L459) |
| 4 | Sending Ready | byte-a |  | Sending Ready | Without valid firmware the board gives no answer, so the host can tell that something is wrong. |  |  | [`eboard_iap.c:456`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L456) |
| 5 | Sending Ready | byte-c |  | Waiting for block | 'C' is confirmed. Nothing is erased yet. | `acks++`<br>`written = 0`<br>`erased = 0` | `run_iap_download` | [`eboard_iap.c:462`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L462) |
| 6 | Waiting for block | byte-c | `written == 0` | Waiting for block | The host repeats 'C' because it missed the first ACK. It gets another one. | `acks++` |  | [`eboard_iap.c:317`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L317) |
| 7 | Waiting for block | byte-c |  | Waiting for block | In the middle of an upload 'C' is ignored. |  |  | [`eboard_iap.c:345`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L345) |
| 8 | Waiting for block | byte-a | `written == 0 && app_valid` | Firmware runs | The host changed its mind. The old firmware is untouched and starts. | `acks++` | `jump_to_app` | [`eboard_iap.c:325`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L325) |
| 9 | Waiting for block | byte-a |  | Waiting for block | In the middle of an upload, or without valid firmware, 'A' is ignored. |  |  | [`eboard_iap.c:345`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L345) |
| 10 | Waiting for block | block |  | Checking block | The board collects the block. |  |  | [`eboard_iap.c:352`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L352) |
| 11 | Checking block | automatic | `!complete` | Waiting for block | A byte is more than 1 second late, so the board asks for the block again. | `naks++` |  | [`eboard_iap.c:358`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L358) |
| 12 | Checking block | automatic | `!header_ok` | Waiting for block | The block has the wrong number or length and is refused. A repeated block is refused as well, so it cannot be written twice. | `naks++` |  | [`eboard_iap.c:370`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L370) |
| 13 | Checking block | automatic | `!crc_ok` | Waiting for block | The block is damaged, so the board asks for it again. | `naks++` |  | [`eboard_iap.c:375`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L375) |
| 14 | Checking block | automatic |  | Writing block | Every second block needs a fresh 2 KiB page. The first erase removes the start of the old firmware. | `app_valid = written == 0 ? 0 : app_valid`<br>`erased += erased <= written ? 2 : 0` | `flash_erase_page` | [`eboard_iap.c:383`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L383) |
| 15 | Writing block | automatic | `flash_ok` | Waiting for block | The block is in flash and has been read back. The board asks for the next one. | `app_valid = written == 0 \|\| app_valid`<br>`written++`<br>`acks++` | `flash_program_word` | [`eboard_iap.c:423`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L423) |
| 16 | Writing block | automatic |  | Waiting for block | A word did not read back correctly. The page is marked for another erase and the block is requested again. | `erased = written`<br>`naks++` |  | [`eboard_iap.c:408`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L408) |
| 17 | Waiting for block | eot |  | Upload finished | The end byte is confirmed. | `acks++` | `flash_lock` | [`eboard_iap.c:332`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L332) |
| 18 | Waiting for block | quiet |  | Sending Ready | The host was silent for 10 seconds. The board drops the upload and sends "Ready." again. |  |  | [`eboard_iap.c:313`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L313) |
| 19 | Upload finished | byte-a | `app_valid` | Firmware runs | The new firmware starts without a chip restart. | `acks++` | `jump_to_app` | [`eboard_iap.c:339`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L339) |
| 20 | Upload finished | byte-a |  | Sending Ready | The new firmware is not valid, so the board waits for another try. |  |  | [`eboard_iap.c:342`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L342) |
| 21 | Upload finished | byte-c |  | Sending Ready | Any byte other than 'A' ends the wait. This 'C' is lost and must be sent again. |  |  | [`eboard_iap.c:342`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L342) |
| 22 | Upload finished | quiet |  | Sending Ready | 3 seconds pass without 'A'. The board waits at "Ready." |  |  | [`eboard_iap.c:342`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c#L342) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `power-up` | Chip leaves reset | Power comes on or the chip was restarted. |
| `byte-a` | 'A' received | The host wants to start the firmware. |
| `byte-c` | 'C' received | The host wants to load new firmware. |
| `block` | Start byte received | 0x01 arrives and the board collects the other 1029 bytes. |
| `eot` | End byte received | 0x04 arrives: the upload is complete. |
| `quiet` | Line stays quiet | Nothing arrives until the time limit of the current state is over. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `warm` | input | bool | 0 |  | Backup register holds 0x1234. |
| `complete` | input | bool | 1 |  | The rest of the block arrives with less than 1 second between bytes. |
| `header_ok` | input | bool | 1 |  | The length is 1 to 1024, the number is the expected one and the block fits into flash. |
| `crc_ok` | input | bool | 1 |  | The checksum of the block is right. |
| `flash_ok` | input | bool | 1 |  | Erase and write succeed and the written words read back correctly. |
| `app_valid` | internal | bool | 1 |  | The stack address and the start address of the firmware are both plausible. |
| `written` | output | int | 0 |  | KiB written in this upload. |
| `erased` | output | int | 0 |  | KiB erased in this upload. Pages are 2 KiB. |
| `acks` | output | int | 0 |  | ACK bytes sent. |
| `naks` | output | int | 0 |  | NAK bytes sent. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `Reset_Handler` |  | code | [`eboard_iap.c`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c) |
| `run_iap_download` |  | code | [`eboard_iap.c`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c) |
| `app_is_valid` |  | code | [`eboard_iap.c`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c) |
| `check_and_clear_bkp_bypass` |  | code | [`eboard_iap.c`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c) |
| `jump_to_app` |  | code | [`eboard_iap.c`](../../../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c) |

## Open questions and notes

- flash_ok covers the erase and the write. If the erase itself fails, the board also sends NAK but does not move the erase mark back (eboard_iap.c:384).
- This is project code, not factory code. No test on a real board is recorded in the files read for this page.
