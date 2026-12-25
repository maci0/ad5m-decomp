# U-Boot start command

Generated from [`data/boot/uboot-bootcmd.json`](../../data/boot/uboot-bootcmd.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Boot, system start and recovery](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Boot chain](boot-overview.md)

U-Boot waits three seconds for a key and then runs its stored command: build the kernel command line, start the audio signal processor, load the kernel and device tree from the FAT partition, and start Linux.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/uboot-bootcmd)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (feature) | 10 | 15 |  |

![State diagram: U-Boot start command](../../svg/boot/uboot-bootcmd.svg)

```mermaid
stateDiagram-v2
    state "Read settings" as s0
    state "Countdown" as s1
    state "Prompt" as s2
    state "Build command line" as s3
    state "Start signal processor" as s4
    state "Load kernel" as s5
    state "Load device tree" as s6
    state "Linux runs" as s7
    state "Linux does not start" as s8
    state "FEL mode" as s9
    [*] --> s0
    s0 --> s1: step
    s1 --> s1: second [seconds ＞ 1]
    s1 --> s3: second
    s1 --> s2: key
    s2 --> s3: run-bootcmd
    s2 --> s0: reset
    s2 --> s9: efex
    s3 --> s4: step
    s4 --> s5: step [dsp_ok]
    s4 --> s5: step
    s5 --> s6: step [uimage_ok]
    s5 --> s8: step
    s6 --> s7: step [dtb_ok]
    s6 --> s8: step
    s8 --> s0: reset
    s7 --> [*]
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Read settings |  | initial | The stored environment is loaded from the eMMC. | [U-Boot settings load](uboot-env-load.md) |
| Countdown |  | normal | The serial console shows a countdown. Without a serial cable nobody can stop it. |  |
| Prompt |  | normal | The U-Boot prompt accepts commands. This is the main repair tool for a broken kernel. |  |
| Build command line |  | normal | The kernel command line is put together from stored values. |  |
| Start signal processor |  | normal | The firmware of the audio signal processor is read from partition 5. |  |
| Load kernel |  | normal | The file uImage is read from the first partition. |  |
| Load device tree |  | normal | The file sunxi.dtb is read from the first partition and given room to grow. |  |
| Linux runs |  | final | The kernel has control and U-Boot is gone. |  |
| Linux does not start |  | normal | The kernel does not get control or stops early. The USB update path needs Linux, so it cannot help. |  |
| FEL mode |  | final | The boot ROM waits for a computer on the internal USB pads. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Read settings | step |  | Countdown | The settings are ready and the countdown starts. | `seconds = 3` |  | [`environment.txt:25`](../../../../br-external/board/ad5m/stock/environment.txt#L25) |
| 1 | Countdown | second | `seconds > 1` | Countdown | U-Boot still waits for a key. | `seconds--` |  | [`environment.txt:25`](../../../../br-external/board/ad5m/stock/environment.txt#L25) |
| 2 | Countdown | second |  | Build command line | Nobody pressed a key, and the stored command runs. | `seconds = 0` |  | [`environment.txt:26`](../../../../br-external/board/ad5m/stock/environment.txt#L26) |
| 3 | Countdown | key |  | Prompt | The countdown stops and the prompt appears. |  |  | [`FLASHING-AND-RECOVERY.md:327`](../../../../docs/FLASHING-AND-RECOVERY.md#L327) |
| 4 | Prompt | run-bootcmd |  | Build command line | The normal start continues from the prompt. |  |  | [`environment.txt:26`](../../../../br-external/board/ad5m/stock/environment.txt#L26) |
| 5 | Prompt | reset |  | Read settings | The printer starts again, now with any settings that were saved at the prompt. |  |  | [`FLASHING-AND-RECOVERY.md:509`](../../../../docs/FLASHING-AND-RECOVERY.md#L509) |
| 6 | Prompt | efex |  | FEL mode | U-Boot hands over to FEL mode. |  |  | [`FLASHING-AND-RECOVERY.md:343`](../../../../docs/FLASHING-AND-RECOVERY.md#L343) |
| 7 | Build command line | step |  | Start signal processor | The kernel will use partition 6 as its root and UART3 as its console. |  |  | [`environment.txt:19`](../../../../br-external/board/ad5m/stock/environment.txt#L19) |
| 8 | Start signal processor | step | `dsp_ok` | Load kernel | The signal processor starts. | `dsp_running = 1` |  | [`environment.txt:20`](../../../../br-external/board/ad5m/stock/environment.txt#L20) |
| 9 | Start signal processor | step |  | Load kernel | The signal processor stays silent, but the main processor still boots. |  |  | [`partition-map.md:22`](../../../../docs/board-notes/partition-map.md#L22) |
| 10 | Load kernel | step | `uimage_ok` | Load device tree | The kernel is in memory. |  |  | [`environment.txt:24`](../../../../br-external/board/ad5m/stock/environment.txt#L24) |
| 11 | Load kernel | step |  | Linux does not start | The kernel file is missing or damaged. |  |  | [`FLASHING-AND-RECOVERY.md:459`](../../../../docs/FLASHING-AND-RECOVERY.md#L459) |
| 12 | Load device tree | step | `dtb_ok` | Linux runs | U-Boot starts the kernel with this device tree. |  |  | [`environment.txt:24`](../../../../br-external/board/ad5m/stock/environment.txt#L24) |
| 13 | Load device tree | step |  | Linux does not start | Without a usable device tree the kernel cannot find its hardware. |  |  | [`FLASHING-AND-RECOVERY.md:459`](../../../../docs/FLASHING-AND-RECOVERY.md#L459) |
| 14 | Linux does not start | reset |  | Read settings | A restart gives another chance to stop the countdown and repair the files. |  |  | [`FLASHING-AND-RECOVERY.md:500`](../../../../docs/FLASHING-AND-RECOVERY.md#L500) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `step` | Step | The current command finishes. |
| `second` | 1 s passes | One second of the countdown passes. |
| `key` | Press Enter or s | A key arrives on the serial console. |
| `run-bootcmd` | Run boot command | The user starts the stored command by hand. |
| `reset` | Reset | The processor is reset from the prompt or by a power cycle. |
| `efex` | Type efex | The user asks for FEL, the USB recovery mode of the processor. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `dsp_ok` | input | bool | 1 |  | The signal processor firmware on partition 5 is intact. |
| `uimage_ok` | input | bool | 1 |  | The file uImage on the FAT partition is a good kernel. |
| `dtb_ok` | input | bool | 1 |  | The file sunxi.dtb on the FAT partition is a good device tree. |
| `seconds` | internal | int | 0 | 0 to 3 | Seconds left in the countdown. |
| `dsp_running` | output | bool | 0 |  | The audio signal processor runs its own firmware. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `bootcmd` |  | code | [`environment.txt`](../../../../br-external/board/ad5m/stock/environment.txt) |
| `boot_uImage` |  | code | [`environment.txt`](../../../../br-external/board/ad5m/stock/environment.txt) |
| `Boot-time console keys` |  | verified notes | [`FLASHING-AND-RECOVERY.md`](../../../../docs/FLASHING-AND-RECOVERY.md) |
| `The seven partitions` |  | verified notes | [`partition-map.md`](../../../../docs/board-notes/partition-map.md) |

## Machines inside this one

- [U-Boot settings load](uboot-env-load.md): U-Boot keeps its settings twice, on partitions 2 and 3, each copy with its own checksum. Before it reads them in a normal boot, the vendor code waits for the display driver to finish, with no time limit.

## Open questions and notes

- How U-Boot reacts when one command in the list fails is not in this repository. The model follows the partition notes and the recovery guide.
- The settings also define boot_normal for partition 4 and boot_recovery for a partition that does not exist on this eMMC. The stored start command uses neither.
