# Boot package items

Generated from [`data/boot/toc1-load.json`](../../data/boot/toc1-load.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Boot, system start and recovery](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Boot chain](boot-overview.md) / [boot0 main program](boot0-main.md)

boot0 walks through the table of the boot package and copies each item to the address where it will run. The stock package holds three items: U-Boot, OP-TEE and a device tree. The code knows several more that this printer does not use.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/toc1-load)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (component) | 3 | 9 |  |

![State diagram: Boot package items](../../svg/boot/toc1-load.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Package in memory" as s0
    state "Next item" as s1
    state "All items placed" as s2
    [*] --> s0
    s0 --> s1: read-table
    s1 --> s2: [items_left == 0]
    s1 --> s1: item-u-boot
    s1 --> s1: item-optee
    s1 --> s1: item-dtb [monitor_base]
    s1 --> s1: item-dtb
    s1 --> s1: item-monitor
    s1 --> s1: item-logo
    s1 --> s1: item-unknown
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Package in memory |  | initial | The whole package was read to a fixed address before this function runs. |  |
| Next item |  | normal | The name of the next entry goes to the serial console and decides what happens. |  |
| All items placed |  | final | boot0 returns to its main program with the addresses it found. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Package in memory | read-table |  | Next item | The stock package names three items. | `items_left = 3` |  | [`pack-stock-toc1.py:60`](../../../../tools/build/pack-stock-toc1.py#L60) |
| 1 | Next item | automatic | `items_left == 0` | All items placed | The table is finished. |  |  | [`stock-boot0-reconstruction.patch:2821`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2821) |
| 2 | Next item | item-u-boot |  | Next item | U-Boot goes to the address written in its own header. | `uboot_base = 1`<br>`items_left--` | `toc1_get_image_addr`<br>`toc1_flash_read` | [`stock-boot0-reconstruction.patch:2767`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2767) |
| 3 | Next item | item-optee |  | Next item | OP-TEE is copied. The memory settings are stored in its header, because it needs them for standby. | `optee_base = 1`<br>`items_left--` | `toc1_flash_read` | [`stock-boot0-reconstruction.patch:2774`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2774) |
| 4 | Next item | item-dtb | `monitor_base` | Next item | The device tree is copied 2 MB above U-Boot, and the monitor is told where it is. | `dtb_copied = 1`<br>`items_left--` | `toc1_flash_read` | [`stock-boot0-reconstruction.patch:2789`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2789) |
| 5 | Next item | item-dtb |  | Next item | The device tree is copied 2 MB above U-Boot. The code still writes its address into a monitor header, although no monitor was loaded and the base is 0. | `dtb_copied = 1`<br>`items_left--` | `toc1_flash_read` | [`stock-boot0-reconstruction.patch:2788`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2788) |
| 6 | Next item | item-monitor |  | Next item | A monitor would be copied and get the memory settings as well. | `monitor_base = 1`<br>`items_left--` | `toc1_flash_read` | [`stock-boot0-reconstruction.patch:2778`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2778) |
| 7 | Next item | item-logo |  | Next item | A picture would be placed 3 MB above U-Boot, with its length in front. | `items_left--` | `set_uboot_func_mask` | [`stock-boot0-reconstruction.patch:2795`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2795) |
| 8 | Next item | item-unknown |  | Next item | The entry is skipped without a message beyond its name. | `items_left--` |  | [`stock-boot0-reconstruction.patch:2816`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2816) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `read-table` | Read table | The program reads the item count from the package header. |
| `item-u-boot` | Item u-boot | The next table entry is named u-boot. |
| `item-optee` | Item optee | The next table entry is named optee. |
| `item-dtb` | Item dtb | The next table entry is named dtb. |
| `item-monitor` | Item monitor | The next table entry is a secure monitor. The stock package has none. |
| `item-logo` | Item logo | The next table entry is a boot picture. The stock package has none. |
| `item-unknown` | Unknown item | The next table entry has a name the code does not know. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `items_left` | internal | int | 0 |  | Items of the table that have not been handled yet. |
| `uboot_base` | output | bool | 0 |  | The address of U-Boot is known. |
| `optee_base` | output | bool | 0 |  | The address of OP-TEE is known. |
| `monitor_base` | output | bool | 0 |  | The address of a separate secure monitor is known. It is never set with the stock package. |
| `dtb_copied` | output | bool | 0 |  | The device tree for U-Boot has been copied. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `load_image` |  | code | [`stock-boot0-reconstruction.patch`](../../../../tools/build/patches/stock-boot0-reconstruction.patch) |
| `toc1_get_image_addr` |  | code | [`stock-boot0-reconstruction.patch`](../../../../tools/build/patches/stock-boot0-reconstruction.patch) |
| `pack` |  | code | [`pack-stock-toc1.py`](../../../../tools/build/pack-stock-toc1.py) |

## Open questions and notes

- The order of the stock items is u-boot, optee, dtb. The device tree address depends on the U-Boot address, so u-boot has to come first.
- The checks on the package itself, such as its magic number and checksum, happen in a function whose body is not in this repository.
