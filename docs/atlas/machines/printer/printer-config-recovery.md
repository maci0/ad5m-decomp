# Repairing a config file

Generated from [`data/printer/printer-config-recovery.json`](../../data/printer/printer-config-recovery.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Printing and motion control](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Printer control](printer-overview.md) / [Program settings file](printer-config-file.md)

A repair function judges a config file by its size alone. If the file is missing or more than 100 bytes smaller than the built-in copy, it is replaced by the backup, or else by the built-in copy.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/printer-config-recovery)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (component) | 8 | 11 |  |

![State diagram: Repairing a config file](../../svg/printer/printer-config-recovery.svg)

```mermaid
stateDiagram-v2
    state "Not checked" as s0
    state "Big enough?" as s1
    state "Backup usable?" as s2
    state "Copying the backup" as s3
    state "Copying the built-in file" as s4
    state "Valid" as s5
    state "No built-in copy" as s6
    state "Failed" as s7
    [*] --> s0
    s0 --> s6: check [!has_builtin]
    s0 --> s1: check
    s1 --> s5: [size ≥ min_size]
    s1 --> s2
    s2 --> s3: [backup_size ≥ min_size]
    s2 --> s4
    s3 --> s5: copied [copy_ok]
    s3 --> s4: copied
    s4 --> s5: copied [copy_ok]
    s4 --> s7: copied [tries ≥ 4]
    s4 --> s4: copied
    s5 --> [*]
    s6 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Not checked |  | initial | Nothing is known about the file. |  |
| Big enough? |  | choice | The sizes are compared. The content is not read. |  |
| Backup usable? |  | choice | The backup has to pass the same size test. |  |
| Copying the backup |  | normal | The bad file is deleted and the backup takes its place. |  |
| Copying the built-in file |  | normal | The bad file is deleted and the built-in copy takes its place. |  |
| Valid |  | final | The function returns true. |  |
| No built-in copy |  | final | The function returns false and changes nothing. |  |
| Failed |  | final | The function returns false after five attempts. The file may be missing now. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not checked | check | `!has_builtin` | No built-in copy | Without the built-in copy there is no size to compare with. | returns `false` |  | [`clientapi_cfg_w42.cpp:132`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L132) |
| 1 | Not checked | check |  | Big enough? | The limit is the size of the built-in copy minus 100 bytes, but at least 1. | `min_size = max(1, builtin_size - 100)` |  | [`clientapi_cfg_w42.cpp:134`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L134) |
| 2 | Big enough? | automatic | `size >= min_size` | Valid | The file is large enough and is not touched. | returns `true` |  | [`clientapi_cfg_w42.cpp:139`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L139) |
| 3 | Big enough? | automatic |  | Backup usable? | The file is missing or too small. |  |  | [`clientapi_cfg_w42.cpp:141`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L141) |
| 4 | Backup usable? | automatic | `backup_size >= min_size` | Copying the backup | The bad file is deleted before the copy starts. |  |  | [`clientapi_cfg_w42.cpp:144`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L144) |
| 5 | Backup usable? | automatic |  | Copying the built-in file | The backup is missing or too small. |  |  | [`clientapi_cfg_w42.cpp:157`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L157) |
| 6 | Copying the backup | copied | `copy_ok` | Valid | The copy has the right size. | `size = backup_size`<br>returns `true` |  | [`clientapi_cfg_w42.cpp:152`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L152) |
| 7 | Copying the backup | copied |  | Copying the built-in file | The copy failed. The backup is tried only once. | `size = 0` |  | [`clientapi_cfg_w42.cpp:157`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L157) |
| 8 | Copying the built-in file | copied | `copy_ok` | Valid | The copy has the right size. All personal values are back to the factory state. | `size = builtin_size`<br>returns `true` |  | [`clientapi_cfg_w42.cpp:166`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L166) |
| 9 | Copying the built-in file | copied | `tries >= 4` | Failed | The fifth attempt failed. | `tries += 1`<br>`size = 0`<br>returns `false` |  | [`clientapi_cfg_w42.cpp:171`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L171) |
| 10 | Copying the built-in file | copied |  | Copying the built-in file | The attempt failed and the next one starts at once. | `tries += 1` |  | [`clientapi_cfg_w42.cpp:159`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp#L159) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `check` | Check the file | The program calls the repair function. |
| `copied` | Copy attempt ends | The copy was made or failed, and the size was checked. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `has_builtin` | input | bool | 1 |  | The built-in copy exists in the program. |
| `builtin_size` | input | int | 2000 | 0 to 100000 | Size of the built-in copy in bytes. |
| `size` | input | int | 0 | 0 to 100000 | Size of the file in use. 0 stands for missing or empty. |
| `backup_size` | input | int | 2000 | 0 to 100000 | Size of the backup. 0 stands for missing or empty. |
| `copy_ok` | input | bool | 1 |  | Copying to the config folder works. |
| `min_size` | internal | int | 1 | 1 to  | Smallest size that counts as valid. |
| `tries` | internal | int | 0 | 0 to 5 | Attempts to copy the built-in file. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `recoverCfgFile` | `0xa5ad4` | code | [`clientapi_cfg_w42.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/clientapi_cfg_w42.cpp) |

## Findings

- A damaged file of the right size passes the test, because only the size is compared.

## Open questions and notes

- The matched code does not show which files are repaired this way: the three paths are parameters and the caller has no matched body.
