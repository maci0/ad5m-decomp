# Klipper messages

Generated from [`data/printer/printer-messages.json`](../../data/printer/printer-messages.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Printing and motion control](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Printer control](printer-overview.md) / [Connection to Klipper](printer-connection.md)

Klipper sends JSON texts that end with the byte 0x03. The client collects bytes until it sees that byte and then sorts each message by its id: status, console text or reply to a command.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/printer-messages)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 3 (component) | 6 | 14 |  |

![State diagram: Klipper messages](../../svg/printer/printer-messages.svg)

```mermaid
stateDiagram-v2
    state "Waiting" as s0
    state "Collect logs" as s1
    state "End byte?" as s2
    state "Message complete" as s3
    state "Sort by id" as s4
    state "Read failed" as s5
    [*] --> s0
    s0 --> s0: send-command
    s0 --> s0: readable [chunk == 0]
    s0 --> s2: readable
    s2 --> s3: [has_end]
    s2 --> s0
    s0 --> s1: timeout
    s1 --> s0
    s0 --> s0: select-error
    s0 --> s5: recv-error
    s5 --> s0: call-again
    s3 --> s4: handle
    s4 --> s0: [kind == 1]
    s4 --> s0: [kind == 2]
    s4 --> s0
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Waiting |  | initial | select() waits for bytes from Klipper. |  |
| Collect logs |  | normal | The application frees file caches and saves the kernel log and memory figures under /data/logFiles. |  |
| End byte? |  | choice | The new bytes are added to the buffer and searched for 0x03. |  |
| Message complete |  | normal | Everything up to the last 0x03 is returned to the caller. |  |
| Sort by id |  | choice | The id decides which handler gets the message. |  |
| Read failed |  | normal | The call returned -1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting | send-command |  | Waiting | The G-code is wrapped in a gcode/script request with its own number and an end byte. | `next_id += 1`<br>`waiting_replies += 1` | `ClientAPI::clientSend` | [`firmwareexe-local-print-api.md:17`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-local-print-api.md#L17) |
| 1 | Waiting | readable | `chunk == 0` | Waiting | A closed socket reads as 0 bytes. Only negative values are treated as an error, so the loop goes back to select() at once. | `empty_reads += 1` |  | [`clientapi_cfg_w42.cpp:65`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L65) |
| 2 | Waiting | readable |  | End byte? | Up to 4096 bytes are read and added to the kept text. | `buffered += chunk` |  | [`clientapi_cfg_w42.cpp:69`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L69) |
| 3 | End byte? | automatic | `has_end` | Message complete | The text up to the last 0x03 becomes the result and the rest is kept. | `buffered = tail` |  | [`clientapi_cfg_w42.cpp:73`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L73) |
| 4 | End byte? | automatic |  | Waiting | There is no end byte yet, so the loop waits for more. |  |  | [`clientapi_cfg_w42.cpp:70`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L70) |
| 5 | Waiting | timeout |  | Collect logs | The application treats silence as a system problem and collects evidence. | `dumps += 1` |  | [`clientapi_cfg_w42.cpp:56`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L56) |
| 6 | Collect logs | automatic |  | Waiting | The files are flushed to storage and the wait starts again. |  |  | [`clientapi_cfg_w42.cpp:61`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L61) |
| 7 | Waiting | select-error |  | Waiting | The error is logged and the loop repeats. |  |  | [`clientapi_cfg_w42.cpp:54`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L54) |
| 8 | Waiting | recv-error |  | Read failed | The call ends with an error. | returns `-1` |  | [`clientapi_cfg_w42.cpp:66`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L66) |
| 9 | Read failed | call-again |  | Waiting | The next call starts with an empty read buffer. |  |  | [`clientapi_cfg_w42.cpp:43`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L43) |
| 10 | Message complete | handle |  | Sort by id | The handler looks at the id in the JSON text. |  |  | [`firmwareexe-local-print-api.md:27`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-local-print-api.md#L27) |
| 11 | Sort by id | automatic | `kind == 1` | Waiting | Temperatures, positions, print progress and sensors are updated. |  | `SerialObject::doQueryResponse` | [`firmwareexe-local-print-api.md:24`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-local-print-api.md#L24) |
| 12 | Sort by id | automatic | `kind == 2` | Waiting | Console text is searched for words such as "action:paused", "action:cancel" and "Done printing file". |  | `SerialObject::doApiResponse` | [`firmwareexe-local-print-api.md:28`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-local-print-api.md#L28) |
| 13 | Sort by id | automatic |  | Waiting | The reply is matched with the command of the same number. | `waiting_replies = max(0, waiting_replies - 1)` |  | [`firmwareexe-local-print-api.md:26`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-local-print-api.md#L26) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `send-command` | Send a command | Any part of the application sends a line of G-code. |
| `readable` | Data arrives | select() reports that the socket can be read. |
| `timeout` | Nothing arrives | The time limit of select() runs out. |
| `select-error` | select() fails | select() returns a negative value. |
| `recv-error` | recv() fails | recv() returns a negative value. |
| `handle` | Handle the message | The caller takes the message. |
| `call-again` | Next call | The caller asks for the next message. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `chunk` | input | int | 900 | 0 to 4096 | Bytes that the next recv() call delivers. 0 means Klipper closed the socket. |
| `has_end` | input | bool | 1 |  | The new bytes contain at least one 0x03. |
| `tail` | input | int | 0 | 0 to 4095 | Bytes that follow the last 0x03 in the buffer. |
| `kind` | input | int | 1 | 1 = status, id 98888888, 2 = console text, key 99999999, 3 = reply to a command | What the message is. |
| `next_id` | internal | int | 1 |  | Number for the next command. It counts up so a reply can be matched. |
| `waiting_replies` | internal | int | 0 | 0 to  | Commands sent without a reply yet. |
| `buffered` | internal | int | 0 | 0 to  | Bytes kept from earlier reads. |
| `dumps` | output | int | 0 | 0 to  | Times the timeout wrote log files. |
| `empty_reads` | output | int | 0 | 0 to  | Reads that returned nothing. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `ClientAPI::clientRecv` | `0x150f5c` | code | [`clientapi_cfg_w42.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp) |
| `ClientAPI::clientSend` | `0x1509b8` | code | [`ff_batch7_net.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_net.cpp) |
| `SerialObject::sendGcodeCmd` |  | verified notes | [`firmwareexe-local-print-api.md`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-local-print-api.md) |
| `SerialObject::doQueryResponse` |  | verified notes | [`firmwareexe-local-print-api.md`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-local-print-api.md) |
| `SerialObject::doApiResponse` |  | verified notes | [`firmwareexe-local-print-api.md`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-local-print-api.md) |

## Findings

- The read buffer has 4096 bytes and recv() may fill all of them, but the append treats it as a zero-terminated text. A full read runs past the end of the buffer.
- The buffer is cleared once per call, not once per read. After a long read, a shorter one in the same call is followed by old bytes.
- A second reader, clientRecvSync, overwrites the end byte with the digit 3 instead of a zero, so its text does not end where it should.

## Open questions and notes

- The sorting step comes from the local print API note. doQueryResponse, doApiResponse and sendGcodeCmd are not matched.
- If several messages arrive together, the caller gets them as one text with the 0x03 bytes still between them, because the cut is made at the last one.
- The timeout length is a parameter of the call; its value at the call sites is not shown.
