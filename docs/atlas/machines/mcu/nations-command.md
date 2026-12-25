# NationsCommand

Generated from [`data/mcu/nations-command.json`](../../data/mcu/nations-command.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Motion boards](mcu-overview.md)

The factory tool that loads firmware into the mainboard processor through the loader in its ROM. It holds a boot pin, restarts the chip, erases it, writes the file in 128 byte pieces and checks the result.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/nations-command)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (feature) | 10 | 19 |  |

![State diagram: NationsCommand](../../svg/mcu/nations-command.svg)

```mermaid
stateDiagram-v2
    state "Starting" as s0
    state "Entering the ROM loader" as s1
    state "Asking for chip data" as s2
    state "Erasing" as s3
    state "Writing" as s4
    state "File written" as s5
    state "Checking" as s6
    state "Restarting the chip" as s7
    state "Finished" as s8
    state "Failed" as s9
    [*] --> s0
    s0 --> s1: start
    s1 --> s2: open [port_opens]
    s1 --> s1: open [attempt ＜ 7]
    s1 --> s9: open
    s2 --> s3: reply [chip_ok]
    s2 --> s3: reply
    s3 --> s4: reply [chip_ok]
    s3 --> s9: reply
    s4 --> s4: reply [chip_ok && left ＞ 1]
    s4 --> s5: reply [chip_ok]
    s4 --> s9: reply
    s5 --> s6: [verify]
    s5 --> s7: [restart]
    s5 --> s8
    s6 --> s7: reply [chip_ok && restart]
    s6 --> s8: reply [chip_ok]
    s6 --> s9: reply
    s7 --> s8: reply [chip_ok]
    s7 --> s8: reply
    s8 --> [*]
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Starting |  | initial | The command line is read. |  |
| Entering the ROM loader |  | normal | The boot pin is high and the chip has been restarted with GPIO 205. |  |
| Asking for chip data |  | normal | Command 0x10 was sent. |  |
| Erasing |  | normal | Command 0x30 was sent. |  |
| Writing |  | normal | Command 0x31 was sent with one piece of the file. |  |
| File written |  | choice | The tool looks at the options. |  |
| Checking |  | normal | Command 0x32 was sent with the checksum of the whole file. |  |
| Restarting the chip |  | normal | Command 0x50 was sent. |  |
| Finished |  | final | The port is closed and the boot pin is low. |  |
| Failed |  | final | The tool ends with an error and closes the port. After the erase step the mainboard has no working firmware. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Starting | start |  | Entering the ROM loader | The boot pin goes high and the chip is held in reset for 0.2 seconds. | `attempt = 0`<br>`boot_pin = 1` | `chip_enter_isp_status` | [`N32Isp.cpp:84`](../../../../lab/tools-rebrew/nationscommand/N32Isp.cpp#L84) |
| 1 | Entering the ROM loader | open | `port_opens` | Asking for chip data | The port is open, which the tool already calls connected. The boot pin goes low again. | `boot_pin = 0` | `get_chip_info` | [`N32Isp.cpp:88`](../../../../lab/tools-rebrew/nationscommand/N32Isp.cpp#L88) |
| 2 | Entering the ROM loader | open | `attempt < 7` | Entering the ROM loader | The port did not open. After 1 second the chip is restarted and the next speed is tried. | `attempt++` | `disconnected_N32G45X`<br>`chip_enter_isp_status` | [`N32Isp.cpp:93`](../../../../lab/tools-rebrew/nationscommand/N32Isp.cpp#L93) |
| 3 | Entering the ROM loader | open |  | Failed | All eight tries failed. | `boot_pin = 0`<br>returns `-1` |  | [`main.cpp:46`](../../../../lab/tools-rebrew/nationscommand/main.cpp#L46) |
| 4 | Asking for chip data | reply | `chip_ok` | Erasing | The chip sends its loader version and serial numbers and the tool prints them. |  | `erase_flash_by_file_size` | [`ISPCommand.cpp:252`](../../../../lab/tools-rebrew/nationscommand/ISPCommand.cpp#L252) |
| 5 | Asking for chip data | reply |  | Erasing | The chip is silent or reports an error. The tool prints what it has and goes on. |  | `erase_flash_by_file_size` | [`ISPCommand.cpp:270`](../../../../lab/tools-rebrew/nationscommand/ISPCommand.cpp#L270) |
| 6 | Erasing | reply | `chip_ok` | Writing | The whole chip is empty now, not only the part the file needs. | `pages_erased = 256`<br>`left = pieces` | `download_file_to_flash` | [`ISPCommand.cpp:333`](../../../../lab/tools-rebrew/nationscommand/ISPCommand.cpp#L333) |
| 7 | Erasing | reply |  | Failed | The erase was not confirmed. A chip that never answered is noticed here for the first time. | returns `-1` |  | [`ISPCommand.cpp:360`](../../../../lab/tools-rebrew/nationscommand/ISPCommand.cpp#L360) |
| 8 | Writing | reply | `chip_ok && left > 1` | Writing | The piece is written, and the next one goes out. | `left--` | `flash_download` | [`ISPCommand.cpp:490`](../../../../lab/tools-rebrew/nationscommand/ISPCommand.cpp#L490) |
| 9 | Writing | reply | `chip_ok` | File written | The last piece is written. | `left = 0` |  | [`ISPCommand.cpp:495`](../../../../lab/tools-rebrew/nationscommand/ISPCommand.cpp#L495) |
| 10 | Writing | reply |  | Failed | One piece was not confirmed. The tool does not try again. | returns `-1` |  | [`ISPCommand.cpp:452`](../../../../lab/tools-rebrew/nationscommand/ISPCommand.cpp#L452) |
| 11 | File written | automatic | `verify` | Checking | The chip is asked to compare its flash with the checksum of the file. |  | `check_download_file` | [`main.cpp:82`](../../../../lab/tools-rebrew/nationscommand/main.cpp#L82) |
| 12 | File written | automatic | `restart` | Restarting the chip | The tool restarts the chip without a check. |  | `chip_system_reset` | [`main.cpp:99`](../../../../lab/tools-rebrew/nationscommand/main.cpp#L99) |
| 13 | File written | automatic |  | Finished | The new firmware is in place but does not run yet. | returns `0` |  | [`main.cpp:114`](../../../../lab/tools-rebrew/nationscommand/main.cpp#L114) |
| 14 | Checking | reply | `chip_ok && restart` | Restarting the chip | The flash matches the file. The chip is told to restart. |  | `chip_system_reset` | [`main.cpp:99`](../../../../lab/tools-rebrew/nationscommand/main.cpp#L99) |
| 15 | Checking | reply | `chip_ok` | Finished | The flash matches the file. | returns `0` |  | [`ISPCommand.cpp:534`](../../../../lab/tools-rebrew/nationscommand/ISPCommand.cpp#L534) |
| 16 | Checking | reply |  | Failed | The flash differs from the file or the chip is silent. | returns `-1` |  | [`ISPCommand.cpp:558`](../../../../lab/tools-rebrew/nationscommand/ISPCommand.cpp#L558) |
| 17 | Restarting the chip | reply | `chip_ok` | Finished | The chip restarts and runs the new firmware. | returns `0` |  | [`ISPCommand.cpp:196`](../../../../lab/tools-rebrew/nationscommand/ISPCommand.cpp#L196) |
| 18 | Restarting the chip | reply |  | Finished | Silence is not an error here either. The tool reports success. | returns `0` |  | [`ISPCommand.cpp:203`](../../../../lab/tools-rebrew/nationscommand/ISPCommand.cpp#L203) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `start` | Tool starts | run.sh starts the tool with the options for connect, write, verify and restart. |
| `open` | Port opened or not | The tool tries to open the serial port. |
| `reply` | Answer or 2 s silence | The chip answers the last command, or the tool stops waiting. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `port_opens` | input | bool | 1 |  | The serial port can be opened at the next speed. |
| `chip_ok` | input | bool | 1 |  | The chip answers with code A0 00, which means success. If 0, it is silent or reports an error. |
| `pieces` | input | int | 4 | 1 to 4096 | 128 byte pieces in the firmware file. |
| `verify` | input | bool | 1 |  | Option --v: check the flash after writing. |
| `restart` | input | bool | 1 |  | Option -r: restart the chip at the end. |
| `attempt` | internal | int | 0 | 0 = requested speed, 1 = requested speed, 2 = 19200, 3 = 19200, 4 = 38400, 5 = 38400, 6 = 115200, 7 = 115200 | Position in the list of eight speeds. |
| `left` | internal | int | 0 |  | Pieces still to be written. |
| `boot_pin` | output | bool | 0 |  | GPIO 206 is high, so the chip starts its ROM loader at the next restart. |
| `pages_erased` | output | int | 0 |  | Flash pages erased, 2 KiB each. The chip has 256. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `main` |  | code | [`main.cpp`](../../../../lab/tools-rebrew/nationscommand/main.cpp) |
| `N32Isp::connected_to_N32G45x` |  | code | [`N32Isp.cpp`](../../../../lab/tools-rebrew/nationscommand/N32Isp.cpp) |
| `N32Isp::chip_enter_isp_status` |  | code | [`N32Isp.cpp`](../../../../lab/tools-rebrew/nationscommand/N32Isp.cpp) |
| `ISPCommand::get_chip_info` |  | code | [`ISPCommand.cpp`](../../../../lab/tools-rebrew/nationscommand/ISPCommand.cpp) |
| `ISPCommand::erase_flash` |  | code | [`ISPCommand.cpp`](../../../../lab/tools-rebrew/nationscommand/ISPCommand.cpp) |
| `ISPCommand::download_file_to_flash` |  | code | [`ISPCommand.cpp`](../../../../lab/tools-rebrew/nationscommand/ISPCommand.cpp) |
| `ISPCommand::data_crc_check` |  | code | [`ISPCommand.cpp`](../../../../lab/tools-rebrew/nationscommand/ISPCommand.cpp) |
| `ISPCommand::chip_system_reset` |  | code | [`ISPCommand.cpp`](../../../../lab/tools-rebrew/nationscommand/ISPCommand.cpp) |
| `Serial::serial_recv` |  | code | [`Serial.cpp`](../../../../lab/tools-rebrew/nationscommand/Serial.cpp) |

## Open questions and notes

- The options shown are those of the factory update script (docs/board-notes/fw-upgrade-mechanisms.md:109). Erase only and jump are left out.
- Answer code B0 00 to the restart command does count as a failure (ISPCommand.cpp:200). The model does not separate it from silence.
