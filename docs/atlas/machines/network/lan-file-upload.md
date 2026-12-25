# LAN file upload

Generated from [`data/network/lan-file-upload.json`](../../data/network/lan-file-upload.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Local network and camera](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Network connection](network-overview.md) / [LAN control session](lan-tcp-control.md)

M28 starts a file transfer over the LAN control port, raw data follows, and M29 ends it and checks the size. Any other command in between closes the file.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/lan-file-upload)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (component) | 5 | 17 | `m_file, m_currentSize, m_totalSize` |

![State diagram: LAN file upload](../../svg/network/lan-file-upload.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Receiving" as s1
    state "Interrupted" as s2
    state "Complete" as s3
    state "Verify size" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: m28
    s1 --> s3: data [received + chunk ≥ fileSize]
    s1 --> s1: data
    s2 --> s2: data
    s1 --> s2: other-code
    s1 --> s4: m29
    s2 --> s4: m29
    s3 --> s4: m29
    s4 --> s0: [received != fileSize]
    s4 --> s0
    s1 --> s1: one-second [received != lastSeen]
    s2 --> s2: one-second [received != lastSeen]
    s1 --> s0: one-second [stalled ≥ 10]
    s2 --> s0: one-second [stalled ≥ 10]
    s1 --> s1: one-second
    s2 --> s2: one-second
    s3 --> s3: one-second
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No transfer is running. |  |
| Receiving |  | normal | The file is open and data is written. |  |
| Interrupted |  | normal | The file was closed in the middle of the transfer. |  |
| Complete |  | normal | All announced data arrived and the file is closed. |  |
| Verify size |  | choice | The printer compares the size on disk with the announced size. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | m28 |  | Receiving | A file that is still open is closed. A new one is opened and the screen shows a transfer. | `received = 0`<br>`lastSeen = 0`<br>`stalled = 0`<br>`percent = 0`<br>`result = 0` |  | [`server_listener_w4.cpp:860`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp#L860) |
| 1 | Receiving | data | `received + chunk >= fileSize` | Complete | The last block arrived. The file is closed and written to storage. | `received = min(received + chunk, 100000)`<br>`percent = 100` |  | [`server_listener_w4.cpp:836`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp#L836) |
| 2 | Receiving | data |  | Receiving | The block is written and the progress on the screen moves on. | `received += chunk`<br>`percent = received * 100 / fileSize` |  | [`server_listener_w4.cpp:833`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp#L833) |
| 3 | Interrupted | data |  | Interrupted | The file is closed, so the block is thrown away. |  |  | [`server_listener_w4.cpp:827`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp#L827) |
| 4 | Receiving | other-code |  | Interrupted | The dispatcher closes the open file before it looks at the code. |  |  | [`server_listener_w4.cpp:848`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp#L848) |
| 5 | Receiving | m29 |  | Verify size | The file is closed and checked. |  |  | [`srv_m29_w63.cpp:76`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/srv_m29_w63.cpp#L76) |
| 6 | Interrupted | m29 |  | Verify size | The file is checked although data is missing. |  |  | [`srv_m29_w63.cpp:76`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/srv_m29_w63.cpp#L76) |
| 7 | Complete | m29 |  | Verify size | The file is closed and checked. |  |  | [`srv_m29_w63.cpp:76`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/srv_m29_w63.cpp#L76) |
| 8 | Verify size | automatic | `received != fileSize` | Idle | The size is wrong and the file is deleted. The reply text says that the file was saved. | `result = 2`<br>returns `-1` |  | [`srv_m29_w63.cpp:82`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/srv_m29_w63.cpp#L82) |
| 9 | Verify size | automatic |  | Idle | The size matches. The file appears in the file list. | `result = 1`<br>returns `0` |  | [`srv_m29_w63.cpp:85`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/srv_m29_w63.cpp#L85) |
| 10 | Receiving | one-second | `received != lastSeen` | Receiving | New data arrived since the last check. | `lastSeen = received`<br>`stalled = 0` |  | [`server_listener_w14.cpp:225`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w14.cpp#L225) |
| 11 | Interrupted | one-second | `received != lastSeen` | Interrupted | The last block before the interruption is noted. | `lastSeen = received`<br>`stalled = 0` |  | [`server_listener_w14.cpp:225`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w14.cpp#L225) |
| 12 | Receiving | one-second | `stalled >= 10` | Idle | Eleven checks passed without new data. The partial file is deleted. | `stalled = 0`<br>`lastSeen = 0`<br>`result = 3` |  | [`server_listener_w14.cpp:236`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w14.cpp#L236) |
| 13 | Interrupted | one-second | `stalled >= 10` | Idle | Eleven checks passed without new data. The partial file is deleted. | `stalled = 0`<br>`lastSeen = 0`<br>`result = 3` |  | [`server_listener_w14.cpp:236`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w14.cpp#L236) |
| 14 | Receiving | one-second |  | Receiving | No new data arrived in the last second. | `stalled++` |  | [`server_listener_w14.cpp:228`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w14.cpp#L228) |
| 15 | Interrupted | one-second |  | Interrupted | No new data arrived in the last second. | `stalled++` |  | [`server_listener_w14.cpp:228`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w14.cpp#L228) |
| 16 | Complete | one-second |  | Complete | All data is here, so the watch stops. | `lastSeen = 0`<br>`stalled = 0` |  | [`server_listener_w14.cpp:243`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w14.cpp#L243) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `m28` | M28 | The sender announces a file with name and size. |
| `data` | Data block | A block of file data arrives. |
| `m29` | M29 | The sender ends the transfer. |
| `other-code` | Other code | Another G or M code arrives. |
| `one-second` | 1 s passes | The transfer watch fires. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `fileSize` | input | int | 400 | 1 to 100000 | File size announced with M28, in KiB. |
| `chunk` | input | int | 100 | 1 to 100000 | Size of the next data block, in KiB. |
| `received` | internal | int | 0 | 0 to 100000 | Data received so far, in KiB. |
| `lastSeen` | internal | int | 0 | 0 to 100000 | Amount received at the last check, in KiB. |
| `stalled` | internal | int | 0 | 0 to 11 | Checks in a row without new data. |
| `percent` | output | int | 0 | 0 to 100 | Progress on the screen. |
| `result` | output | int | 0 | 0 = none, 1 = saved, 2 = wrong size, file deleted, 3 = timed out, file deleted | Outcome of the last transfer. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `ServerListener::cmdReceived` | `0x101d04` | code | [`server_listener_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp) |
| `ServerListener::dataReceived` | `0xffc64` | code | [`server_listener_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w4.cpp) |
| `ServerListener::cmd_M29` | `0x10068c` | code | [`srv_m29_w63.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/srv_m29_w63.cpp) |
| `ServerListener::slot_checkSendFile` | `0xfff30` | code | [`server_listener_w14.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/server_listener_w14.cpp) |
| `LAN protocol and discovery` |  | verified notes | [`firmwareexe-lan-protocol-and-crypto.md`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-lan-protocol-and-crypto.md) |

## Findings

- M29 builds its success text before it checks the size.

## Open questions and notes

- The M28 handler is not matched. That it opens the file and stores the announced size is read from the code that uses both.
- The three functions use different names for the same fields. They were matched by their offsets in the object.
