# USB package installer

Generated from [`data/boot/usb-update-package.json`](../../data/boot/usb-update-package.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Boot, system start and recovery](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Boot chain](boot-overview.md) / [Firmware update paths](firmware-update-paths.md)

What the installer inside a stock USB package does. It checks the file list, unpacks four component archives and runs the script of each. The kernel script writes the FAT partition that U-Boot reads; bootloaders and settings are never touched.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/usb-update-package)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (component) | 11 | 13 |  |

![State diagram: USB package installer](../../svg/boot/usb-update-package.svg)

```mermaid
stateDiagram-v2
    state "Check file list" as s0
    state "Unpack components" as s1
    state "Replace start scripts" as s2
    state "Replace application" as s3
    state "Kernel component" as s4
    state "Write FAT partition" as s5
    state "Library component" as s6
    state "Motion board component" as s7
    state "Finish" as s8
    state "Printer parked" as s9
    state "Next device" as s10
    [*] --> s0
    s0 --> s1: step
    s1 --> s2: step
    s2 --> s2: step [!copy_good]
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s5: step [has_kernel_file]
    s4 --> s6: step
    s5 --> s6: step
    s6 --> s7: step
    s7 --> s8: step [has_controller]
    s7 --> s8: step
    s8 --> s9: step [script_ok]
    s8 --> s10: step
    s9 --> [*]
    s10 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Check file list |  | initial | Each file in the package is compared with a list of MD5 sums from the same package. |  |
| Unpack components |  | normal | The component archives go to versioned folders on the root file system. |  |
| Replace start scripts |  | normal | The software installer overwrites the script that is running it. |  |
| Replace application |  | normal | A copy of the touchscreen application goes to the data partition, where it takes priority. |  |
| Kernel component |  | normal | The kernel installer looks for a kernel file. |  |
| Write FAT partition |  | normal | Kernel, device tree and splash pictures on the first partition are replaced. |  |
| Library component |  | normal | The encryption and helper libraries are replaced. |  |
| Motion board component |  | normal | The new motion board firmware waits on the root file system. |  |
| Finish |  | normal | All data is written to the eMMC before the installer ends. |  |
| Printer parked |  | final | The start script sleeps until the next restart. |  |
| Next device |  | final | The start script unmounts the stick and tries the next device name. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Check file list | step |  | Unpack components | The sums match. They protect against a bad copy and not against a changed package. |  |  | [`fw-upgrade-mechanisms.md:57`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L57) |
| 1 | Unpack components | step |  | Replace start scripts | The script of each component is started in turn. |  |  | [`fw-upgrade-mechanisms.md:59`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L59) |
| 2 | Replace start scripts | step | `!copy_good` | Replace start scripts | The copy differs from its source, for example after a write error, so it is made again. | `copies++` |  | [`fw-upgrade-mechanisms.md:150`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L150) |
| 3 | Replace start scripts | step |  | Replace application | The start script and the system start script are replaced for the next start. | `copies++` |  | [`fw-upgrade-mechanisms.md:139`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L139) |
| 4 | Replace application | step |  | Kernel component | The new application is stored outside the program folder. |  |  | [`fw-upgrade-mechanisms.md:145`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L145) |
| 5 | Kernel component | step | `has_kernel_file` | Write FAT partition | The first partition is mounted for writing. |  |  | [`fw-upgrade-mechanisms.md:165`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L165) |
| 6 | Kernel component | step |  | Library component | Without a kernel file the first partition is left alone. |  |  | [`fw-upgrade-mechanisms.md:166`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L166) |
| 7 | Write FAT partition | step |  | Library component | Kernel and device tree are replaced in place. There is no second copy, so a power cut here can stop Linux from starting. |  |  | [`fw-upgrade-mechanisms.md:170`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L170) |
| 8 | Library component | step |  | Motion board component | Klipper finds the new libraries at its next start. |  |  | [`fw-upgrade-mechanisms.md:185`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L185) |
| 9 | Motion board component | step | `has_controller` | Finish | The Update flag is set. The motion boards themselves are flashed at the next start. | `update_flag = 1` |  | [`fw-upgrade-mechanisms.md:60`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L60) |
| 10 | Motion board component | step |  | Finish | Without new motion board firmware the flag is not set. |  |  | [`fw-upgrade-mechanisms.md:128`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L128) |
| 11 | Finish | step | `script_ok` | Printer parked | The installer reports success. | returns `0` |  | [`fw-upgrade-mechanisms.md:45`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L45) |
| 12 | Finish | step |  | Next device | The installer reports an error. |  |  | [`fw-upgrade-mechanisms.md:51`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L51) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `step` | Step | The current part of the installer finishes. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `copy_good` | input | bool | 1 |  | A copied file has the same checksum as its source. |
| `has_kernel_file` | input | bool | 1 |  | The kernel component contains the file uImage. |
| `has_controller` | input | bool | 1 |  | The package brings new firmware for the motion boards. |
| `script_ok` | input | bool | 1 |  | The installer ends with a success code. |
| `copies` | output | int | 0 |  | Number of attempts to copy the start script. |
| `update_flag` | output | bool | 0 |  | The next start will flash the motion boards. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `Path #1 in detail` |  | verified notes | [`fw-upgrade-mechanisms.md`](../../../../docs/board-notes/fw-upgrade-mechanisms.md) |
| `Path #4 in detail` |  | verified notes | [`fw-upgrade-mechanisms.md`](../../../../docs/board-notes/fw-upgrade-mechanisms.md) |
| `Path #5 in detail` |  | verified notes | [`fw-upgrade-mechanisms.md`](../../../../docs/board-notes/fw-upgrade-mechanisms.md) |
| `USB OTA Flash` |  | verified notes | [`FLASHING-AND-RECOVERY.md`](../../../../docs/FLASHING-AND-RECOVERY.md) |

## Open questions and notes

- The installer script itself is not in this repository. The steps come from a description of it and from excerpts.
- The order in which the four component scripts run is not stated, and neither is the reaction to a wrong checksum.
- Boot0, U-Boot, OP-TEE, the U-Boot settings, partition 4 and the signal processor firmware are never written by a stock USB package.
