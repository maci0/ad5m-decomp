# Saving the Klipper config

Generated from [`data/printer/printer-save-config.json`](../../data/printer/printer-save-config.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Printing and motion control](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Printer control](printer-overview.md) / [Probe height and bed mesh](printer-leveling.md)

SAVE_CONFIG makes Klipper write its config file and restart. The application sets a flag, waits for fixed times, opens the socket again and subscribes to the messages once more.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/printer-save-config)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (component) | 7 | 9 |  |

![State diagram: Saving the Klipper config](../../svg/printer/printer-save-config.svg)

```mermaid
stateDiagram-v2
    state "Nothing to save" as s0
    state "Save announced" as s1
    state "Klipper restarts" as s2
    state "Descriptor set?" as s3
    state "Connecting" as s4
    state "Listen again" as s5
    state "Saved" as s6
    [*] --> s0
    s0 --> s1: save
    s1 --> s2: two-seconds
    s2 --> s3: thirteen-seconds
    s3 --> s5: [fd_open]
    s3 --> s4
    s4 --> s4: second [no_socket]
    s4 --> s4: second [!klipper_up]
    s4 --> s5: second
    s5 --> s6
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Nothing to save |  | initial | No save is running. |  |
| Save announced |  | normal | The flag is set and the thread sleeps two seconds. |  |
| Klipper restarts |  | normal | SAVE_CONFIG was sent. The thread sleeps 13 seconds. |  |
| Descriptor set? |  | choice | The client looks at its descriptor, not at Klipper. |  |
| Connecting |  | normal | The client tries to reach the socket once a second. |  |
| Listen again |  | normal | The empty command of type 1 is sent as after the application start. |  |
| Saved |  | final | The page restores the chamber light and goes on. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Nothing to save | save |  | Save announced | The save flag is set. | `saving = 1` |  | [`ff_batch11_dialogs.cpp:2184`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L2184) |
| 1 | Save announced | two-seconds |  | Klipper restarts | Klipper gets the command and restarts. | returns `SAVE_CONFIG` |  | [`ff_batch11_dialogs.cpp:2186`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L2186) |
| 2 | Klipper restarts | thirteen-seconds |  | Descriptor set? | The application asks the client for a connection. |  | `SerialObject::apiClientOpen` | [`ff_batch11_dialogs.cpp:2188`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L2188) |
| 3 | Descriptor set? | automatic | `fd_open` | Listen again | The client reports success because its old descriptor is still set. |  |  | [`net_1800_w40.cpp:86`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/net_1800_w40.cpp#L86) |
| 4 | Descriptor set? | automatic |  | Connecting | A new socket is needed. |  |  | [`net_1800_w40.cpp:88`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/net_1800_w40.cpp#L88) |
| 5 | Connecting | second | `no_socket` | Connecting | No socket could be created. This is the only case that makes the outer loop repeat. | `attempts += 1` |  | [`ff_batch11_dialogs.cpp:2189`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L2189) |
| 6 | Connecting | second | `!klipper_up` | Connecting | Klipper is not ready. The inner loop sleeps one second and tries again. | `attempts += 1` |  | [`ff_batch7_net.cpp:738`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_net.cpp#L738) |
| 7 | Connecting | second |  | Listen again | Klipper accepts the connection. |  |  | [`net_1800_w40.cpp:93`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/net_1800_w40.cpp#L93) |
| 8 | Listen again | automatic |  | Saved | The flag is cleared, the files are flushed and the page is told. | `saving = 0` |  | [`ff_batch11_dialogs.cpp:2192`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp#L2192) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `save` | Save | A calibration is finished. |
| `two-seconds` | 2 s pass | The first pause is over. |
| `thirteen-seconds` | 13 s pass | The pause for the restart of Klipper is over. |
| `second` | 1 s passes | The time for the next connection attempt has come. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `klipper_up` | input | bool | 0 |  | Klipper listens on its socket again. |
| `fd_open` | input | bool | 0 |  | The old descriptor is still set in the client. |
| `no_socket` | input | bool | 0 |  | The system refuses to create a socket. |
| `saving` | internal | bool | 0 |  | The flag that marks a running save. |
| `attempts` | internal | int | 0 | 0 to  | Seconds spent on opening the socket. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `GuiderLevelPrint::saveCfg` | `0x190b18` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `GuiderLevelPrint::doSaveCfg` | `0x19073c` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `Settings::saveCfg` | `0x7acb0` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `SerialObject::setSaveConfig` | `0xb5858` | code | [`serial_object.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object.cpp) |
| `SerialObject::apiClientOpen` | `0xb6750` | code | [`serial_object.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object.cpp) |
| `ClientAPI::clientOpen` | `0x1525b4` | code | [`net_1800_w40.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/net_1800_w40.cpp) |
| `ClientAPI::startOpen` | `0x150d58` | code | [`ff_batch7_net.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_net.cpp) |
| `MoreInfo::on_saveconfig_clicked` | `0x8fd48` | code | [`more_info_w12.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/more_info_w12.cpp) |

## Findings

- The outer loop "while open fails, sleep one second" looks like the wait for Klipper, but the inner function already waits without a limit. The outer loop only repeats if no socket can be created.
- The save button of the debug page opens the connection once and ignores the result.

## Open questions and notes

- The calibration page and the PID button of the debug page use the same steps and the same pauses.
- The function that reads the save flag is not matched, and no matched function closes the socket after SAVE_CONFIG. Whether the old descriptor is still set at the check is therefore an input.
