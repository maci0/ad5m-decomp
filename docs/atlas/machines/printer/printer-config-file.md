# Settings file

Generated from [`data/printer/printer-config-file.json`](../../data/printer/printer-config-file.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Printing and motion control](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Printer control](printer-overview.md)

All settings live in one JSON file, /opt/config/Adventurer5M.json. Reading a missing setting stores its default. Every change writes the whole file again, directly over the old one.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/printer-config-file)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (feature) | 7 | 11 |  |

![State diagram: Settings file](../../svg/printer/printer-config-file.svg)

```mermaid
stateDiagram-v2
    state "Not read" as s0
    state "Section there?" as s1
    state "Ready" as s2
    state "Setting there?" as s3
    state "Open for writing" as s4
    state "File open and empty" as s5
    state "File damaged" as s6
    [*] --> s0
    s0 --> s1: program-start
    s1 --> s2: [has_general]
    s1 --> s2
    s2 --> s3: read
    s3 --> s2: [has_key]
    s3 --> s4
    s2 --> s4: change
    s4 --> s5: [can_open]
    s4 --> s2
    s5 --> s2: written
    s5 --> s6: power-cut
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Not read |  | initial | The application has just started. |  |
| Section there? |  | choice | The code looks for the section "general" in the JSON text. |  |
| Ready |  | normal | All settings are in memory. |  |
| Setting there? |  | choice | The getter tests whether the setting is in the file. |  |
| Open for writing |  | choice | The setting is changed in memory and the file is opened. |  |
| File open and empty |  | normal | Opening for writing cuts the old content. The new text follows. |  |
| File damaged |  | final | The file is empty or incomplete at the next start. | [Repairing a config file](printer-config-recovery.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not read | program-start |  | Section there? | The file is read and parsed. |  |  | [`config_ctor_w19.cpp:214`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/config_ctor_w19.cpp#L214) |
| 1 | Section there? | automatic | `has_general` | Ready | The settings are read one after the other. At the end the file is written once. | `writes += 1` |  | [`config_ctor_w19.cpp:229`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/config_ctor_w19.cpp#L229) |
| 2 | Section there? | automatic |  | Ready | All defaults are set one after the other. Each of the 34 setters writes the file, and the final write follows. | `writes += 35` |  | [`config_file.cpp:363`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/config_file.cpp#L363) |
| 3 | Ready | read |  | Setting there? | A getter locks the object and looks up its setting. |  |  | [`ff_batch8_config_get.cpp:1190`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_config_get.cpp#L1190) |
| 4 | Setting there? | automatic | `has_key` | Ready | The value from the file is returned. |  |  | [`ff_batch8_config_get.cpp:1191`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_config_get.cpp#L1191) |
| 5 | Setting there? | automatic |  | Open for writing | The default is stored as if the user had chosen it, which writes the file. | `has_key = 1` |  | [`ff_batch8_config_get.cpp:1194`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_config_get.cpp#L1194) |
| 6 | Ready | change |  | Open for writing | The new value goes into the JSON tree and the file is written at once. |  |  | [`ff_batch8_config_set.cpp:1136`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_config_set.cpp#L1136) |
| 7 | Open for writing | automatic | `can_open` | File open and empty | The old content is gone from this moment on. |  |  | [`config_w10.cpp:103`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/config_w10.cpp#L103) |
| 8 | Open for writing | automatic |  | Ready | The failure is logged and -1 is returned. The setter ignores it, so the change lives only in memory. | `lost += 1`<br>returns `-1` |  | [`config_w10.cpp:106`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/config_w10.cpp#L106) |
| 9 | File open and empty | written |  | Ready | The text is written, the file is closed and the storage is flushed. | `writes += 1` |  | [`config_w10.cpp:110`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/config_w10.cpp#L110) |
| 10 | File open and empty | power-cut |  | File damaged | The new text was not complete yet, and the old text is gone. | `lost += 1` |  | [`config_w10.cpp:108`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/config_w10.cpp#L108) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `program-start` | Application starts | The settings object is created. |
| `read` | Read a setting | Any part of the application reads a setting. |
| `change` | Change a setting | The user, the phone app or the application changes a setting. |
| `written` | Write finished | The text is in the file and flushed to storage. |
| `power-cut` | Power cut | The power fails while the file is open. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `has_general` | input | bool | 1 |  | The file contains the section "general". |
| `has_key` | input | bool | 1 |  | The requested setting is in the file. |
| `can_open` | input | bool | 1 |  | The file can be opened for writing. |
| `writes` | output | int | 0 | 0 to  | Times the whole file was written. |
| `lost` | output | int | 0 | 0 to  | Changes that never reached the file. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `Config::Config` | `0xf706c` | code | [`config_ctor_w19.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/config_ctor_w19.cpp) |
| `Config::initGeneralConfig` | `0xf3818` | code | [`config_file.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/config_file.cpp) |
| `Config::getLcdProtect` | `0xf20a8` | code | [`ff_batch8_config_get.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_config_get.cpp) |
| `Config::setLcdProtect` | `0xf2020` | code | [`ff_batch8_config_set.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_config_set.cpp) |
| `Config::writeToConfig` | `0xecd80` | code | [`config_w10.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/config_w10.cpp) |

## Machines inside this one

- [Repairing a config file](printer-config-recovery.md): A repair function judges a config file by its size alone. If the file is missing or more than 100 bytes smaller than the built-in copy, it is replaced by the backup, or else by the built-in copy.

## Findings

- The file is not written to a temporary name and renamed. A power cut between opening and writing can lose all settings, not only the changed one.
- A missing "general" section causes 35 complete writes with a flush of the storage after each.

## Open questions and notes

- The display option lcdProtect stands for all settings of the type yes or no. Other setters follow the same pattern.
- getBrightness may add one more write when the section is missing. readFromConfig is not matched, so its reaction to a damaged file is not shown.
