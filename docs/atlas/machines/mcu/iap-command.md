# IAPCommand

Generated from [`data/mcu/iap-command.json`](../../data/mcu/iap-command.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Motion boards](mcu-overview.md)

The factory tool on the Linux side that loads new firmware into the extruder board. It wakes the bootloader with 'C', sends 1 KiB blocks and repeats each one until it gets an ACK.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/iap-command)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (feature) | 8 | 13 |  |

![State diagram: IAPCommand](../../svg/mcu/iap-command.svg)

```mermaid
stateDiagram-v2
    state "Starting" as s0
    state "Calling the bootloader" as s1
    state "Reading the hex file" as s2
    state "Sending blocks" as s3
    state "Ending" as s4
    state "Finished" as s5
    state "No update needed" as s6
    state "Failed" as s7
    [*] --> s0
    s0 --> s7: start [!port_ok]
    s0 --> s1: start
    s1 --> s2: reply [answer == 6]
    s1 --> s6: reply [answer == 7]
    s1 --> s1: reply [tries ＜ 4]
    s1 --> s7: reply
    s2 --> s7: [!file_ok]
    s2 --> s4: [blocks == 0]
    s2 --> s3
    s3 --> s3: reply [answer == 6 && sent + 1 ＜ blocks]
    s3 --> s4: reply [answer == 6]
    s3 --> s3: reply
    s4 --> s5: reply
    s5 --> [*]
    s6 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Starting |  | initial | The tool waits 1 second and opens the port at 8 data bits with even parity. |  |
| Calling the bootloader |  | normal | The tool sends 'C' and waits for an answer, four times at most. |  |
| Reading the hex file |  | choice | The file is opened only now, after the board has started to erase. |  |
| Sending blocks |  | normal | One block is on its way and the tool waits for ACK. |  |
| Ending |  | normal | The end byte 0x04 was sent. |  |
| Finished |  | final | The tool wrote the marker /root/N32 and deleted the Update file in its folder. |  |
| No update needed |  | final | The board answered 7 and the tool ends without touching it. |  |
| Failed |  | final | The tool ends with an error. If the board had confirmed 'C', it is left without firmware. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Starting | start | `!port_ok` | Failed | The port cannot be opened and the tool ends. | returns `-1` |  | [`stm32.c:169`](../../../../lab/tools-rebrew/iapcommand/stm32.c#L169) |
| 1 | Starting | start |  | Calling the bootloader | The first 'C' goes out. | `tries = 1` | `stm32Connected` | [`stm32.c:112`](../../../../lab/tools-rebrew/iapcommand/stm32.c#L112) |
| 2 | Calling the bootloader | reply | `answer == 6` | Reading the hex file | The bootloader is there. It starts to erase its firmware as soon as it has sent this ACK. | `board_erased = 1` | `readHexFile` | [`stm32.c:117`](../../../../lab/tools-rebrew/iapcommand/stm32.c#L117) |
| 3 | Calling the bootloader | reply | `answer == 7` | No update needed | The board says that it needs no update. | returns `0` |  | [`main.c:107`](../../../../lab/tools-rebrew/iapcommand/main.c#L107) |
| 4 | Calling the bootloader | reply | `tries < 4` | Calling the bootloader | No useful answer came, so the tool sends 'C' again. | `tries++` | `stm32Sync` | [`stm32.c:152`](../../../../lab/tools-rebrew/iapcommand/stm32.c#L152) |
| 5 | Calling the bootloader | reply |  | Failed | Four tries went without an answer. The board keeps its old firmware. | returns `-1` |  | [`main.c:111`](../../../../lab/tools-rebrew/iapcommand/main.c#L111) |
| 6 | Reading the hex file | automatic | `!file_ok` | Failed | The file is missing, but the board has already erased its firmware. | returns `-1` |  | [`main.c:104`](../../../../lab/tools-rebrew/iapcommand/main.c#L104) |
| 7 | Reading the hex file | automatic | `blocks == 0` | Ending | The file holds no usable line. The tool sends only the end byte and goes on as if all was well. |  | `stm32Write` | [`stm32.c:64`](../../../../lab/tools-rebrew/iapcommand/stm32.c#L64) |
| 8 | Reading the hex file | automatic |  | Sending blocks | Blocks are numbered and get their checksum, then the first one goes out. |  | `fillPacket`<br>`stm32Write` | [`stm32.c:77`](../../../../lab/tools-rebrew/iapcommand/stm32.c#L77) |
| 9 | Sending blocks | reply | `answer == 6 && sent + 1 < blocks` | Sending blocks | The board took the block, and the next one goes out. | `sent++` |  | [`stm32.c:88`](../../../../lab/tools-rebrew/iapcommand/stm32.c#L88) |
| 10 | Sending blocks | reply | `answer == 6` | Ending | The last block is confirmed and the end byte goes out. | `sent++` |  | [`stm32.c:93`](../../../../lab/tools-rebrew/iapcommand/stm32.c#L93) |
| 11 | Sending blocks | reply |  | Sending blocks | Any other answer, or none, makes the tool send the same block again. There is no limit. | `repeats++` |  | [`stm32.c:82`](../../../../lab/tools-rebrew/iapcommand/stm32.c#L82) |
| 12 | Ending | reply |  | Finished | The answer to the end byte only decides whether a success line is printed. The Update file is deleted in any case. | returns `0` | `stm32Close`<br>`system` | [`main.c:99`](../../../../lab/tools-rebrew/iapcommand/main.c#L99) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `start` | Tool starts | run.sh starts the tool after the mainboard was updated. |
| `reply` | Wait for answer ends | A byte arrives or the 5 second limit is over. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `port_ok` | input | bool | 1 |  | The serial port can be opened. |
| `answer` | input | int | 6 | 0 = nothing for 5 s, 6 = ACK, 7 = HD, no update needed, 21 = NAK | Next byte from the board, or 0 if nothing comes for 5 seconds. |
| `file_ok` | input | bool | 1 |  | The hex file can be opened. |
| `blocks` | input | int | 3 | 0 to 448 | 1 KiB blocks read from the hex file. A bad line ends the reading early. |
| `tries` | internal | int | 0 |  | 'C' bytes sent so far. |
| `sent` | output | int | 0 |  | Blocks the board has confirmed. |
| `repeats` | output | int | 0 |  | Blocks sent again. |
| `board_erased` | output | bool | 0 |  | The board has confirmed 'C' and erases its firmware. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `main` |  | code | [`main.c`](../../../../lab/tools-rebrew/iapcommand/main.c) |
| `stm32Sync` |  | code | [`stm32.c`](../../../../lab/tools-rebrew/iapcommand/stm32.c) |
| `stm32Connected` |  | code | [`stm32.c`](../../../../lab/tools-rebrew/iapcommand/stm32.c) |
| `stm32Write` |  | code | [`stm32.c`](../../../../lab/tools-rebrew/iapcommand/stm32.c) |
| `stm32Init` |  | code | [`stm32.c`](../../../../lab/tools-rebrew/iapcommand/stm32.c) |
| `readHexFile` |  | code | [`hexfile.c`](../../../../lab/tools-rebrew/iapcommand/hexfile.c) |
| `serialRead` |  | code | [`serial.c`](../../../../lab/tools-rebrew/iapcommand/serial.c) |

## Open questions and notes

- The tool never sends 'A'. Something else has to start the new firmware.
- The result of stm32Write is not used (main.c:89).
