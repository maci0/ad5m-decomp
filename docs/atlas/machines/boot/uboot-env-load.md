# U-Boot settings load

Generated from [`data/boot/uboot-env-load.json`](../../data/boot/uboot-env-load.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Boot, system start and recovery](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Boot chain](boot-overview.md) / [U-Boot start command](uboot-bootcmd.md)

U-Boot keeps its settings twice, on partitions 2 and 3, each copy with its own checksum. Before it reads them in a normal boot, the vendor code waits for the display driver to finish, with no time limit.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/uboot-env-load)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (component) | 5 | 8 |  |

![State diagram: U-Boot settings load](../../svg/boot/uboot-env-load.svg)

```mermaid
stateDiagram-v2
    state "Find storage driver" as s0
    state "Wait for display" as s1
    state "Read both copies" as s2
    state "Settings loaded" as s3
    state "No settings" as s4
    [*] --> s0
    s0 --> s1: step [driver_usable && work_mode == 0]
    s0 --> s2: step [driver_usable]
    s0 --> s4: step
    s1 --> s2: millisecond [lcd_done]
    s1 --> s1: millisecond
    s2 --> s3: step [primary_ok]
    s2 --> s3: step [backup_ok]
    s2 --> s0: step
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Find storage driver |  | initial | U-Boot asks for the next driver that can load settings. |  |
| Wait for display |  | normal | The loop looks at one flag of the display driver. Only that flag ends it. |  |
| Read both copies |  | normal | The serial console names the storage it loads from. Each copy is checked against its checksum. |  |
| Settings loaded |  | final | U-Boot uses the settings. A wrong value with a right checksum is accepted as well. |  |
| No settings |  | final | No driver could deliver settings, and the function returns an error. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Find storage driver | step | `driver_usable && work_mode == 0` | Wait for display | In a normal boot the panel comes first. |  |  | [`stock-uboot-2025-backup.patch:2446`](../../../../tools/build/patches/stock-uboot-2025-backup.patch#L2446) |
| 1 | Find storage driver | step | `driver_usable` | Read both copies | In other work modes the settings are read at once. |  |  | [`stock-uboot-2025-backup.patch:2449`](../../../../tools/build/patches/stock-uboot-2025-backup.patch#L2449) |
| 2 | Find storage driver | step |  | No settings | There is no further driver to try. | returns `-ENODEV` |  | [`stock-uboot-2025-backup.patch:2465`](../../../../tools/build/patches/stock-uboot-2025-backup.patch#L2465) |
| 3 | Wait for display | millisecond | `lcd_done` | Read both copies | The panel is on and U-Boot continues. |  |  | [`stock-uboot-2025-backup.patch:2447`](../../../../tools/build/patches/stock-uboot-2025-backup.patch#L2447) |
| 4 | Wait for display | millisecond |  | Wait for display | The panel is not ready yet. If it never is, the printer hangs here. | `waited_ms++` |  | [`stock-uboot-2025-backup.patch:2448`](../../../../tools/build/patches/stock-uboot-2025-backup.patch#L2448) |
| 5 | Read both copies | step | `primary_ok` | Settings loaded | The copy on partition 2 is used. | `source_copy = 2`<br>returns `0` |  | [`stock-uboot-2025-backup.patch:2462`](../../../../tools/build/patches/stock-uboot-2025-backup.patch#L2462) |
| 6 | Read both copies | step | `backup_ok` | Settings loaded | The checksum on partition 2 is wrong, so the spare copy is used. | `source_copy = 3`<br>returns `0` |  | [`FLASHING-AND-RECOVERY.md:511`](../../../../docs/FLASHING-AND-RECOVERY.md#L511) |
| 7 | Read both copies | step |  | Find storage driver | Both copies are damaged. U-Boot prints a failure and asks for another driver. | `driver_usable = 0` |  | [`stock-uboot-2025-backup.patch:2459`](../../../../tools/build/patches/stock-uboot-2025-backup.patch#L2459) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `step` | Step | The current action finishes. |
| `millisecond` | 1 ms passes | The wait loop sleeps for one millisecond and looks again. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `work_mode` | input | int | 0 | 0 to 255 | Work mode in the U-Boot header. 0 is the value the code tests for before it waits. |
| `driver_usable` | input | bool | 1 |  | A storage driver for the settings exists and is initialised. |
| `lcd_done` | input | bool | 0 |  | The display driver reports that the panel is switched on. |
| `primary_ok` | input | bool | 1 |  | The checksum of the copy on partition 2 is right. |
| `backup_ok` | input | bool | 1 |  | The checksum of the copy on partition 3 is right. |
| `waited_ms` | output | int | 0 |  | Milliseconds spent waiting for the display. |
| `source_copy` | output | int | 0 | 0 = none, 2 = partition 2, 3 = partition 3 | The partition the settings came from. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `env_load` |  | code | [`stock-uboot-2025-backup.patch`](../../../../tools/build/patches/stock-uboot-2025-backup.patch) |
| `Device name` |  | code | [`fw_env.config`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/fw_env.config) |
| `environment` |  | code | [`build-stock-board-data.py`](../../../../tools/build/build-stock-board-data.py) |
| `Fix a bad U-Boot environment` |  | verified notes | [`FLASHING-AND-RECOVERY.md`](../../../../docs/FLASHING-AND-RECOVERY.md) |

## Open questions and notes

- How U-Boot chooses when both checksums are right is not in this repository. The stock image holds two identical copies, so the choice makes no difference there.
- What U-Boot does after the error return is not shown here. The recovery guide speaks of stock settings that are compiled in.
