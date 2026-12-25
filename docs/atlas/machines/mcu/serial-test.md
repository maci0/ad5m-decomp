# serial-test

Generated from [`data/mcu/serial-test.json`](../../data/mcu/serial-test.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Motion boards](mcu-overview.md)

A developer tool that talks G-code to a printer on /dev/ttyUSB0. It takes lines typed by hand, lines from a file, or one line that it repeats over and over.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/serial-test)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 7 | 21 |  |

![State diagram: serial-test](../../svg/mcu/serial-test.svg)

```mermaid
stateDiagram-v2
    state "Opening the port" as s0
    state "Waiting for input" as s1
    state "Sending" as s2
    state "Waiting for the answer" as s3
    state "Printer buffer full" as s4
    state "Pause" as s5
    state "Ended" as s6
    [*] --> s0
    s0 --> s6: open [!port_ok]
    s0 --> s1: open [mode == 1]
    s0 --> s2: open [mode == 2]
    s0 --> s2: open [mode == 3]
    s0 --> s6: open
    s1 --> s6: type-q
    s1 --> s2: type-line
    s2 --> s6: write [line_len ＞ 253]
    s2 --> s3: write
    s3 --> s3: silence
    s3 --> s1: reply [mode == 1]
    s3 --> s5: reply [mode == 3]
    s3 --> s6: reply [number ＜ 0]
    s3 --> s4: reply [number == 0]
    s3 --> s2: reply [left ＞ 1]
    s3 --> s6: reply
    s4 --> s4: silence
    s4 --> s4: reply [number == 0]
    s4 --> s2: reply [left ＞ 0]
    s4 --> s6: reply
    s5 --> s2: interval
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Opening the port |  | initial | The command line has been read. |  |
| Waiting for input |  | normal | The tool asks for a G-code line. |  |
| Sending |  | normal | A line is ready to be written. |  |
| Waiting for the answer |  | normal | Every line needs an answer before the next one is sent. |  |
| Printer buffer full |  | normal | The printer reported 0 free places. The tool only listens. |  |
| Pause |  | normal | Repeat mode waits before it sends the line again. |  |
| Ended |  | final | The tool has ended. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Opening the port | open | `!port_ok` | Ended | The port cannot be opened. | `exit_code = -1` |  | [`Main.cpp:101`](../../../../lab/tools-rebrew/serial-test/Main.cpp#L101) |
| 1 | Opening the port | open | `mode == 1` | Waiting for input | The user can type lines. |  | `interactive` | [`Main.cpp:105`](../../../../lab/tools-rebrew/serial-test/Main.cpp#L105) |
| 2 | Opening the port | open | `mode == 2` | Sending | The tool skips the file header and reads the first G-code line. | `left = file_lines` | `print` | [`Print.cpp:43`](../../../../lab/tools-rebrew/serial-test/Print.cpp#L43) |
| 3 | Opening the port | open | `mode == 3` | Sending | The tool prepares the line from the command line. |  | `repeat` | [`Main.cpp:109`](../../../../lab/tools-rebrew/serial-test/Main.cpp#L109) |
| 4 | Opening the port | open |  | Ended | No mode was chosen, so there is nothing to do. |  |  | [`Main.cpp:112`](../../../../lab/tools-rebrew/serial-test/Main.cpp#L112) |
| 5 | Waiting for input | type-q |  | Ended | The user is done. |  |  | [`Main.cpp:124`](../../../../lab/tools-rebrew/serial-test/Main.cpp#L124) |
| 6 | Waiting for input | type-line |  | Sending | The line is passed on as typed. |  |  | [`Main.cpp:127`](../../../../lab/tools-rebrew/serial-test/Main.cpp#L127) |
| 7 | Sending | write | `line_len > 253` | Ended | The line does not fit into the send buffer. The tool gives up, even in the middle of a file. | `exit_code = -1` |  | [`Serial.cpp:98`](../../../../lab/tools-rebrew/serial-test/Serial.cpp#L98) |
| 8 | Sending | write |  | Waiting for the answer | The line goes to the printer. | `sent++` | `Serial::send` | [`Serial.cpp:109`](../../../../lab/tools-rebrew/serial-test/Serial.cpp#L109) |
| 9 | Waiting for the answer | silence |  | Waiting for the answer | The tool prints "waiting..." and keeps reading. There is no limit. |  |  | [`Serial.cpp:146`](../../../../lab/tools-rebrew/serial-test/Serial.cpp#L146) |
| 10 | Waiting for the answer | reply | `mode == 1` | Waiting for input | The answer is shown and the user can type again. |  |  | [`Main.cpp:139`](../../../../lab/tools-rebrew/serial-test/Main.cpp#L139) |
| 11 | Waiting for the answer | reply | `mode == 3` | Pause | The answer is shown. |  |  | [`Main.cpp:165`](../../../../lab/tools-rebrew/serial-test/Main.cpp#L165) |
| 12 | Waiting for the answer | reply | `number < 0` | Ended | The answer holds no number. The tool stops printing but still reports success. |  |  | [`Print.cpp:63`](../../../../lab/tools-rebrew/serial-test/Print.cpp#L63) |
| 13 | Waiting for the answer | reply | `number == 0` | Printer buffer full | The printer took the line but has no room for more. | `left--` | `wait_buf` | [`Print.cpp:67`](../../../../lab/tools-rebrew/serial-test/Print.cpp#L67) |
| 14 | Waiting for the answer | reply | `left > 1` | Sending | There is room, so the next line follows. | `left--` |  | [`Print.cpp:45`](../../../../lab/tools-rebrew/serial-test/Print.cpp#L45) |
| 15 | Waiting for the answer | reply |  | Ended | The last line was answered and the file is done. | `left = 0` |  | [`Print.cpp:72`](../../../../lab/tools-rebrew/serial-test/Print.cpp#L72) |
| 16 | Printer buffer full | silence |  | Printer buffer full | The tool keeps listening. |  |  | [`Serial.cpp:146`](../../../../lab/tools-rebrew/serial-test/Serial.cpp#L146) |
| 17 | Printer buffer full | reply | `number == 0` | Printer buffer full | The printer still has no room. |  |  | [`Print.cpp:93`](../../../../lab/tools-rebrew/serial-test/Print.cpp#L93) |
| 18 | Printer buffer full | reply | `left > 0` | Sending | There is room again. An answer without a number also ends the wait, because its error is ignored. |  |  | [`Print.cpp:67`](../../../../lab/tools-rebrew/serial-test/Print.cpp#L67) |
| 19 | Printer buffer full | reply |  | Ended | The file is done. |  |  | [`Print.cpp:72`](../../../../lab/tools-rebrew/serial-test/Print.cpp#L72) |
| 20 | Pause | interval |  | Sending | The same line is sent again. Only Ctrl-C ends this mode. |  |  | [`Main.cpp:165`](../../../../lab/tools-rebrew/serial-test/Main.cpp#L165) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `open` | Port opened or not | The tool starts and opens the port at 230400 baud. |
| `type-line` | User enters a line | The user types a G-code line. |
| `type-q` | User enters q | The user wants to stop. |
| `write` | Line is written | The tool adds ~ in front and a line end, then writes to the port. |
| `reply` | Answer line arrives | The printer sends a line that ends with CR and LF. |
| `silence` | Nothing arrives | A read from the port returns without data. |
| `interval` | Interval is over | The pause between two repeats has passed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 2 | 0 = none, 1 = interactive (-i), 2 = print a file (-p), 3 = repeat (-r) | Mode chosen on the command line. |
| `port_ok` | input | bool | 1 |  | /dev/ttyUSB0 can be opened. |
| `file_lines` | input | int | 3 | 1 to 100000 | G-code lines in the file. |
| `line_len` | input | int | 20 | 0 to 400 | Length of the next line. |
| `number` | input | int | 5 | -1 to 100 | First number in the printer's answer: free places in its buffer. -1 means the answer holds no number. |
| `left` | internal | int | 0 |  | Lines of the file still to be sent. |
| `sent` | output | int | 0 |  | Lines sent to the printer so far. |
| `exit_code` | output | int | 0 |  | Exit code of the tool. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `main` |  | code | [`Main.cpp`](../../../../lab/tools-rebrew/serial-test/Main.cpp) |
| `interactive` |  | code | [`Main.cpp`](../../../../lab/tools-rebrew/serial-test/Main.cpp) |
| `repeat` |  | code | [`Main.cpp`](../../../../lab/tools-rebrew/serial-test/Main.cpp) |
| `print` |  | code | [`Print.cpp`](../../../../lab/tools-rebrew/serial-test/Print.cpp) |
| `wait_buf` |  | code | [`Print.cpp`](../../../../lab/tools-rebrew/serial-test/Print.cpp) |
| `Serial::send` |  | code | [`Serial.cpp`](../../../../lab/tools-rebrew/serial-test/Serial.cpp) |
| `Serial::recv` |  | code | [`Serial.cpp`](../../../../lab/tools-rebrew/serial-test/Serial.cpp) |

## Open questions and notes

- That the number stands for free buffer places follows from the names in the code (parse_result, wait_buf). The printer side is not part of this tool.
