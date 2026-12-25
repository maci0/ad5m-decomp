# Boot chain

Generated from [`data/boot/boot-overview.json`](../../data/boot/boot-overview.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Boot, system start and recovery](README.md) / [Adventurer 5M firmware](../root/ad5m.md)

Six programs hand the processor to each other before the home screen appears: the boot ROM, boot0, OP-TEE, U-Boot, the Linux kernel and init. Break one of the inputs to see where the chain stops and what is left to repair it with.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/boot-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 1 (overview) | 11 | 15 |  |

![State diagram: Boot chain](../../svg/boot/boot-overview.svg)

```mermaid
stateDiagram-v2
    state "Off" as s0
    state "Boot ROM" as s1
    state "boot0" as s2
    state "OP-TEE" as s3
    state "U-Boot" as s4
    state "Linux kernel" as s5
    state "init" as s6
    state "Printer start script" as s7
    state "Application" as s8
    state "FEL mode" as s9
    state "No Linux" as s10
    [*] --> s0
    s0 --> s1: power-on
    s1 --> s9: next [!boot0_ok]
    s1 --> s2: next
    s2 --> s9: next [!package_ok]
    s2 --> s3: next
    s3 --> s4: next
    s4 --> s10: next [!kernel_ok]
    s4 --> s5: next
    s5 --> s10: next [!rootfs_ok]
    s5 --> s6: next
    s6 --> s7: next
    s7 --> s8: next
    s8 --> s1: reboot
    s9 --> s0: repair
    s10 --> s0: repair
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Off |  | initial | The processor has no power. |  |
| Boot ROM |  | normal | Code inside the chip looks for boot0. It cannot be changed or erased. | [Boot ROM and FEL](boot-rom-select.md) |
| boot0 |  | normal | The first program from the eMMC sets up the memory and loads the boot package. | [boot0 main program](boot0-main.md) |
| OP-TEE |  | normal | The operating system of the secure world. It stays resident and later serves power requests from Linux. | [OP-TEE request dispatch](optee-smc-dispatch.md) |
| U-Boot |  | normal | This bootloader has a command shell. It reads its settings and loads Linux. | [U-Boot start command](uboot-bootcmd.md) |
| Linux kernel |  | normal | The kernel starts its drivers and mounts the root file system. |  |
| init |  | normal | The first Linux process runs the system start scripts. | [Linux init](linux-init.md) |
| Printer start script |  | normal | The script checks for updates and then starts the supervisor. | [Printer start script](auto-run.md) |
| Application |  | normal | The supervisor and the touchscreen application run. | [Application supervisor](ui-supervisor.md) |
| FEL mode |  | normal | The boot ROM waits for a computer on an internal USB port. The screen is black. |  |
| No Linux |  | normal | U-Boot works, but Linux does not reach the start script, so USB updates never run. | [Recovery decision](recovery-decision.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Off | power-on |  | Boot ROM | The processor always starts in its own boot ROM. |  |  | [`FLASHING-AND-RECOVERY.md:133`](../../../../docs/FLASHING-AND-RECOVERY.md#L133) |
| 1 | Boot ROM | next | `!boot0_ok` | FEL mode | With both boot0 copies damaged, the boot ROM falls back to FEL, its USB recovery mode. |  |  | [`FLASHING-AND-RECOVERY.md:347`](../../../../docs/FLASHING-AND-RECOVERY.md#L347) |
| 2 | Boot ROM | next |  | boot0 | The boot ROM loads boot0 from the eMMC and runs it. |  |  | [`FLASHING-AND-RECOVERY.md:133`](../../../../docs/FLASHING-AND-RECOVERY.md#L133) |
| 3 | boot0 | next | `!package_ok` | FEL mode | boot0 cannot load the boot package and takes its error exit. |  |  | [`stock-boot0-reconstruction.patch:2607`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2607) |
| 4 | boot0 | next |  | OP-TEE | boot0 has copied OP-TEE, U-Boot and the device tree into memory and jumps to the next stage. |  |  | [`stock-boot0-reconstruction.patch:2643`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2643) |
| 5 | OP-TEE | next |  | U-Boot | OP-TEE receives the address of U-Boot from boot0 and continues there. |  |  | [`stock-boot0-reconstruction.patch:2347`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2347) |
| 6 | U-Boot | next | `!kernel_ok` | No Linux | U-Boot prints its messages on the serial port, but the kernel or device tree cannot be used. |  |  | [`FLASHING-AND-RECOVERY.md:459`](../../../../docs/FLASHING-AND-RECOVERY.md#L459) |
| 7 | U-Boot | next |  | Linux kernel | U-Boot reads the kernel and device tree from the FAT partition and starts the kernel. |  |  | [`environment.txt:24`](../../../../br-external/board/ad5m/stock/environment.txt#L24) |
| 8 | Linux kernel | next | `!rootfs_ok` | No Linux | A broken init or start script stops the boot before the update check. |  |  | [`partition-map.md:38`](../../../../docs/board-notes/partition-map.md#L38) |
| 9 | Linux kernel | next |  | init | The kernel starts the program named in its command line. |  |  | [`environment.txt:8`](../../../../br-external/board/ad5m/stock/environment.txt#L8) |
| 10 | init | next |  | Printer start script | The last act of the system start script is to launch the printer script in the background. |  |  | [`rcS:62`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/init.d/rcS#L62) |
| 11 | Printer start script | next |  | Application | The start script replaces itself with the supervisor. |  |  | [`auto_run.sh:114`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L114) |
| 12 | Application | reboot |  | Boot ROM | Linux asks OP-TEE to restart. OP-TEE arms the watchdog, and the processor begins again in its boot ROM. |  |  | [`system-reset.S:19`](../../../../vendor/optee/standby-host-src/system-reset.S#L19) |
| 13 | FEL mode | repair |  | Off | A computer writes boot0 and the boot package back over USB. | `boot0_ok = 1`<br>`package_ok = 1` |  | [`FLASHING-AND-RECOVERY.md:553`](../../../../docs/FLASHING-AND-RECOVERY.md#L553) |
| 14 | No Linux | repair |  | Off | Kernel files can be written from the U-Boot prompt. A damaged root file system needs an eMMC reader or a bootloader that exports the disk. | `kernel_ok = 1`<br>`rootfs_ok = 1` |  | [`FLASHING-AND-RECOVERY.md:528`](../../../../docs/FLASHING-AND-RECOVERY.md#L528) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `power-on` | Power on | Mains power reaches the processor. |
| `next` | Next stage | The running stage finishes its work. |
| `reboot` | Reboot | Software asks for a restart of the processor. |
| `repair` | Repair | The missing part is written back from outside. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `boot0_ok` | input | bool | 1 |  | At least one of the two boot0 copies on the eMMC is readable. |
| `package_ok` | input | bool | 1 |  | The boot package with U-Boot, OP-TEE and a device tree loads without an error. |
| `kernel_ok` | input | bool | 1 |  | The kernel and device tree files on the FAT partition are intact. |
| `rootfs_ok` | input | bool | 1 |  | The root file system has a working init and start script. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `main` |  | code | [`stock-boot0-reconstruction.patch`](../../../../tools/build/patches/stock-boot0-reconstruction.patch) |
| `bootcmd` |  | code | [`environment.txt`](../../../../br-external/board/ad5m/stock/environment.txt) |
| `rcS` |  | code | [`rcS`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/init.d/rcS) |
| `Quick Triage Table` |  | verified notes | [`FLASHING-AND-RECOVERY.md`](../../../../docs/FLASHING-AND-RECOVERY.md) |
| `The seven partitions` |  | verified notes | [`partition-map.md`](../../../../docs/board-notes/partition-map.md) |

## Machines inside this one

- [Boot ROM and FEL](boot-rom-select.md): The boot ROM inside the processor tries two copies of boot0 on the eMMC. When neither can be read it opens FEL, a USB recovery mode that works even on an empty eMMC. The printer has no connector for it, only solder pads.
- [Firmware update paths](firmware-update-paths.md): Stock firmware can be replaced in six ways: a USB package, a plain USB script, the Update flag for the motion boards, the software and the kernel or library installers inside a package, and a cloud download. All of them end in a script that runs with full rights.
- [Linux init](linux-init.md): The first Linux process mounts the file systems, runs the system start script once and then keeps a login on the serial port alive. On shutdown it stops the services in reverse order. The model follows the open replacement for the stock scripts, which has the same order of steps.
- [OP-TEE request dispatch](optee-smc-dispatch.md): After boot, OP-TEE only runs when Linux calls it. A call number selects the service: processor power, wake sources for standby, or a set of vendor helpers. Two of these helpers read and write any mapped register that Linux names.
- [Recovery decision](recovery-decision.md): Which repair fits which symptom. The further the printer still gets through its start, the easier the repair: from a USB stick, through a serial cable, to an eMMC reader or a debug probe. Set the inputs to the tools you have.
- [U-Boot start command](uboot-bootcmd.md): U-Boot waits three seconds for a key and then runs its stored command: build the kernel command line, start the audio signal processor, load the kernel and device tree from the FAT partition, and start Linux.
- [boot0 main program](boot0-main.md): The first program loaded from the eMMC. It opens the serial port, listens for one key, trains the memory, loads the boot package and tells U-Boot what it found. Every failure ends in the same error exit.

## Open questions and notes

- The jump from boot0 to OP-TEE is only declared in the published patch. Its body and the code in OP-TEE that continues to U-Boot were not found in this repository.
- The state after the error exit of boot0 follows the flashing guide, which names FEL as the target of that exit.
- The init and start script stages describe the open replacement root file system. The stock scripts differ in detail; the update path machines describe them.
