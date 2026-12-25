# Extruder board bootloader (factory)

Generated from [`data/mcu/eboard-bootloader.json`](../../data/mcu/eboard-bootloader.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Motion boards](mcu-overview.md)

The first 64 KiB of the extruder board's flash. It waits on the serial port for 'A' (start the firmware) or 'C' (erase and receive new firmware).

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/eboard-bootloader)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 2 (feature) | 8 | 23 | `g_iap_state` |

![State diagram: Extruder board bootloader (factory)](../../svg/mcu/eboard-bootloader.svg)

```mermaid
stateDiagram-v2
    state "Chip in reset" as s0
    state "Sending Ready" as s1
    state "Erasing" as s2
    state "Receiving" as s3
    state "Upload finished" as s4
    state "Restarting" as s5
    state "Starting firmware" as s6
    state "Firmware runs" as s7
    [*] --> s0
    s0 --> s7: power-up [warm && app_valid]
    s0 --> s1: power-up [warm]
    s0 --> s1: power-up
    s1 --> s1: loop
    s1 --> s6: byte-a [!locked]
    s1 --> s2: byte-c [!locked]
    s1 --> s1: frame
    s2 --> s3: loop
    s3 --> s3: frame
    s3 --> s3: broken-burst
    s3 --> s3: loop [frame_ready && stale]
    s3 --> s3: loop [frame_ready && frame_good]
    s3 --> s3: loop [frame_ready]
    s3 --> s3: byte-c
    s3 --> s3: byte-a
    s6 --> s6: byte-c
    s1 --> s4: eot
    s3 --> s4: eot
    s6 --> s4: eot
    s4 --> s5: loop
    s5 --> s0: loop
    s6 --> s7: loop [app_valid]
    s6 --> s6: loop
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Chip in reset |  | initial | All bootloader variables are cleared when the chip starts. |  |
| Sending Ready | `0` | normal | The board sends "Ready." again and again and waits for a command. |  |
| Erasing | `1` | normal | The old firmware is erased. |  |
| Receiving | `2` | normal | Each good block is written behind the one before. |  |
| Upload finished | `3` | normal | The end byte is confirmed. |  |
| Restarting | `4` | normal | The flash is locked and the chip is about to restart. |  |
| Starting firmware | `5` | normal | 'A' is confirmed and the board tries to jump to the firmware. |  |
| Firmware runs |  | final | The Klipper firmware at 0x08010000 has taken over. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Chip in reset | power-up | `warm && app_valid` | Firmware runs | The running firmware asked for this restart, so the bootloader steps aside at once. | `warm = 0` | `iap_load_app` | [`main.c:57`](../../../../lab/eboard-iap-rebrew/src/main.c#L57) |
| 1 | Chip in reset | power-up | `warm` | Sending Ready | The mark is cleared but there is no valid firmware, so the bootloader stays. | `warm = 0` | `BSP_Init`<br>`uart_iap_init` | [`main.c:61`](../../../../lab/eboard-iap-rebrew/src/main.c#L61) |
| 2 | Chip in reset | power-up |  | Sending Ready | After power on the board always waits for the printer's main processor. |  | `BSP_Init`<br>`uart_iap_init` | [`main.c:62`](../../../../lab/eboard-iap-rebrew/src/main.c#L62) |
| 3 | Sending Ready | loop |  | Sending Ready | "Ready." goes out once every 2863437 passes. |  | `usart1_printf_str` | [`main.c:70`](../../../../lab/eboard-iap-rebrew/src/main.c#L70) |
| 4 | Sending Ready | byte-a | `!locked` | Starting firmware | The printer wants to start normally. | `locked = 1` |  | [`n32g45x_it.c:116`](../../../../lab/eboard-iap-rebrew/src/n32g45x_it.c#L116) |
| 5 | Sending Ready | byte-c | `!locked` | Erasing | The printer wants to load new firmware. | `locked = 1` |  | [`n32g45x_it.c:122`](../../../../lab/eboard-iap-rebrew/src/n32g45x_it.c#L122) |
| 6 | Sending Ready | frame |  | Sending Ready | A block arrives before 'C'. It gets no answer but is remembered. | `frame_ready = 1`<br>`stale = 1` |  | [`n32g45x_it.c:131`](../../../../lab/eboard-iap-rebrew/src/n32g45x_it.c#L131) |
| 7 | Erasing | loop |  | Receiving | 'C' is confirmed first, then 80 pages (160 KiB) are erased. From here on the old firmware is gone. | `acks++`<br>`app_valid = 0`<br>`written = 0` | `FLASH_EraseOnePage` | [`main.c:80`](../../../../lab/eboard-iap-rebrew/src/main.c#L80) |
| 8 | Receiving | frame |  | Receiving | The block waits for the main loop. Its number is not looked at. | `frame_ready = 1`<br>`stale = 0` |  | [`n32g45x_it.c:131`](../../../../lab/eboard-iap-rebrew/src/n32g45x_it.c#L131) |
| 9 | Receiving | broken-burst |  | Receiving | Neither piece is 1030 bytes long, so both are dropped without an answer. |  |  | [`n32g45x_it.c:130`](../../../../lab/eboard-iap-rebrew/src/n32g45x_it.c#L130) |
| 10 | Receiving | loop | `frame_ready && stale` | Receiving | The remembered block is now all zeros, and so is its checksum, so it passes. 1 KiB of zeros is written and the real firmware lands 1 KiB too high. | `frame_ready = 0`<br>`stale = 0`<br>`written++`<br>`acks++` | `FLASH_ProgramWord` | [`main.c:90`](../../../../lab/eboard-iap-rebrew/src/main.c#L90) |
| 11 | Receiving | loop | `frame_ready && frame_good` | Receiving | The block is written and confirmed. The result of the write is stored but never checked. | `frame_ready = 0`<br>`app_valid = written == 0 \|\| app_valid`<br>`written++`<br>`acks++` | `FLASH_ProgramWord` | [`main.c:96`](../../../../lab/eboard-iap-rebrew/src/main.c#L96) |
| 12 | Receiving | loop | `frame_ready` | Receiving | The checksum is wrong. The block stays marked as ready, so another NAK goes out on every pass until a good block arrives. | `naks++` |  | [`main.c:102`](../../../../lab/eboard-iap-rebrew/src/main.c#L102) |
| 13 | Receiving | byte-c |  | Receiving | Only one command is accepted per restart, so a second 'C' is ignored. |  |  | [`n32g45x_it.c:119`](../../../../lab/eboard-iap-rebrew/src/n32g45x_it.c#L119) |
| 14 | Receiving | byte-a |  | Receiving | 'A' is ignored too. The printer has to send the end byte first. |  |  | [`n32g45x_it.c:113`](../../../../lab/eboard-iap-rebrew/src/n32g45x_it.c#L113) |
| 15 | Starting firmware | byte-c |  | Starting firmware | The board cannot be updated from here. It needs the end byte or a power cut first. |  |  | [`n32g45x_it.c:119`](../../../../lab/eboard-iap-rebrew/src/n32g45x_it.c#L119) |
| 16 | Sending Ready | eot |  | Upload finished | The end byte is accepted in any state, even without an upload. |  |  | [`n32g45x_it.c:127`](../../../../lab/eboard-iap-rebrew/src/n32g45x_it.c#L127) |
| 17 | Receiving | eot |  | Upload finished | The printer has sent the last block. |  |  | [`n32g45x_it.c:127`](../../../../lab/eboard-iap-rebrew/src/n32g45x_it.c#L127) |
| 18 | Starting firmware | eot |  | Upload finished | The end byte also gets the board out of the endless start attempt. |  |  | [`n32g45x_it.c:127`](../../../../lab/eboard-iap-rebrew/src/n32g45x_it.c#L127) |
| 19 | Upload finished | loop |  | Restarting | The end byte is confirmed. | `acks++` |  | [`main.c:109`](../../../../lab/eboard-iap-rebrew/src/main.c#L109) |
| 20 | Restarting | loop |  | Chip in reset | A second ACK goes out and the chip restarts. The mark for a quick start is not set, so the board waits at "Ready." again. | `acks++`<br>`locked = 0`<br>`frame_ready = 0`<br>`stale = 0` | `FLASH_Lock`<br>`NVIC_SystemReset` | [`main.c:122`](../../../../lab/eboard-iap-rebrew/src/main.c#L122) |
| 21 | Starting firmware | loop | `app_valid` | Firmware runs | 'A' is confirmed and the firmware starts. | `acks++` | `iap_load_app` | [`main.c:130`](../../../../lab/eboard-iap-rebrew/src/main.c#L130) |
| 22 | Starting firmware | loop |  | Starting firmware | There is no valid firmware. The board stays here and sends an ACK on every pass, so it looks as if it had started. | `acks++` | `iap_load_app` | [`main.c:127`](../../../../lab/eboard-iap-rebrew/src/main.c#L127) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `power-up` | Chip leaves reset | Power comes on or the chip was restarted. |
| `byte-a` | 'A' received | A single byte 0x41 followed by a pause on the line. |
| `byte-c` | 'C' received | A single byte 0x43 followed by a pause on the line. |
| `frame` | 1030 byte block received | One start byte, number, length, 1024 data bytes and checksum, without a pause. |
| `broken-burst` | Block with a gap | The line goes quiet in the middle of a block, so the receiver sees two short pieces. |
| `eot` | End byte received | A single byte 0x04 followed by a pause on the line. |
| `loop` | Main loop pass | The main loop looks at the state once. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `warm` | input | bool | 0 |  | Backup register holds 0x1234, written by the running firmware before it restarted the chip. |
| `frame_good` | input | bool | 1 |  | The checksum of the received block is right. |
| `app_valid` | internal | bool | 1 |  | The first word at 0x08010000 looks like a stack address. No other check is made. |
| `locked` | internal | bool | 0 |  | An 'A' or 'C' was accepted. No second one is accepted until the chip restarts. |
| `frame_ready` | internal | bool | 0 |  | A block of 1030 bytes waits for the main loop. |
| `stale` | internal | bool | 0 |  | The waiting block came before 'C', and its buffer has been overwritten since. |
| `written` | output | int | 0 |  | KiB written since the erase. |
| `acks` | output | int | 0 |  | ACK bytes (0x06) sent. |
| `naks` | output | int | 0 |  | NAK bytes (0x15) sent. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `main` | `0x080020ac` | code | [`main.c`](../../../../lab/eboard-iap-rebrew/src/main.c) |
| `iap_load_app` | `0x08002070` | code | [`main.c`](../../../../lab/eboard-iap-rebrew/src/main.c) |
| `USART1_IRQHandler` | `0x080011a8` | code | [`n32g45x_it.c`](../../../../lab/eboard-iap-rebrew/src/n32g45x_it.c) |
| `Xmodem_Crc16` | `0x08001698` | code | [`crc16.c`](../../../../lab/eboard-iap-rebrew/src/crc16.c) |
| `Extruder board bootloader notes` |  | verified notes | [`eboard-iap-bootloader.md`](../../../../docs/board-notes/eboard-iap-bootloader.md) |

## Open questions and notes

- State 6 (IAP_STATE_DONE) exists but nothing sets it (bsp_iap.h:54).
- The code sets the serial port to 115200 baud without parity (bsp_uart.c:131). The board notes and IAPCommand use even parity (eboard-iap-bootloader.md:30, stm32.c:162). Which one a real board accepts was not checked here.
- The model treats the firmware as valid once the first real block is written at the start. The jump check reads only the first word.
