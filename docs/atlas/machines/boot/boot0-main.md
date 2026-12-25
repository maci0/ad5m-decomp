# boot0 main program

Generated from [`data/boot/boot0-main.json`](../../data/boot/boot0-main.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Boot, system start and recovery](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Boot chain](boot-overview.md)

The first program loaded from the eMMC. It opens the serial port, listens for one key, trains the memory, loads the boot package and tells U-Boot what it found. Every failure ends in one error exit.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/boot0-main)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (feature) | 11 | 15 |  |

![State diagram: boot0 main program](../../svg/boot/boot0-main.svg)

```mermaid
stateDiagram-v2
    state "Serial setup" as s0
    state "Clocks and voltages" as s1
    state "Recovery request?" as s2
    state "Debug pins" as s3
    state "Console key" as s4
    state "Memory setup" as s5
    state "Read boot package" as s6
    state "Copy items" as s7
    state "Fill handoff data" as s8
    state "Next stage runs" as s9
    state "Error exit" as s10
    [*] --> s0
    s0 --> s1: step
    s1 --> s2: step
    s2 --> s10: [fel_flag]
    s2 --> s3
    s3 --> s4: step
    s4 --> s10: step [key == 1]
    s4 --> s5: step [key == 2]
    s4 --> s5: step [key == 3]
    s4 --> s5: step
    s5 --> s10: step [dram_mb == 0]
    s5 --> s6: step
    s6 --> s10: step [!package_ok]
    s6 --> s7: step
    s7 --> s8: step
    s8 --> s9: step
    s9 --> [*]
    s10 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Serial setup |  | initial | The program opens the serial console on UART3. |  |
| Clocks and voltages |  | normal | Clocks and supply voltages are set for the memory setup. |  |
| Recovery request? |  | choice | The program looks for a request for USB recovery from before the reset. |  |
| Debug pins |  | normal | The program header decides whether the JTAG pins are connected. |  |
| Console key |  | normal | One read of the serial port decides between normal start, recovery and message level. |  |
| Memory setup |  | normal | The memory controller is started and tested. | [Memory setup](boot0-dram-init.md) |
| Read boot package |  | normal | The boot package is read from the eMMC into memory. |  |
| Copy items |  | normal | Each part of the package goes to the address where it will run. | [Boot package items](toc1-load.md) |
| Fill handoff data |  | normal | U-Boot gets the memory size, memory settings, key and message level. |  |
| Next stage runs |  | final | boot0 is finished and never gets control back. |  |
| Error exit |  | final | The shared exit for every failure and for key 2. The flashing guide names FEL as its target. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Serial setup | step |  | Clocks and voltages | The first line appears on the serial console: the build label of boot0. |  | `sunxi_serial_init`<br>`print_commit_log` | [`stock-boot0-reconstruction.patch:2530`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2530) |
| 1 | Clocks and voltages | step |  | Recovery request? | The core and system voltages are set, then the serial console shows that the board is ready. |  | `sunxi_board_init` | [`stock-boot0-reconstruction.patch:2532`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2532) |
| 2 | Recovery request? | automatic | `fel_flag` | Error exit | The request is cleared first, so it works for one start only. | `fel_flag = 0` | `rtc_clear_fel_flag` | [`stock-boot0-reconstruction.patch:2539`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2539) |
| 3 | Recovery request? | automatic |  | Debug pins | No request is waiting, and the start continues. |  |  | [`stock-boot0-reconstruction.patch:2549`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2549) |
| 4 | Debug pins | step |  | Console key | The stock header switches the debug pins on for every start. | `jtag_on = 1` | `boot_set_gpio` | [`stock-boot0-reconstruction.patch:2551`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2551) |
| 5 | Console key | step | `key == 1` | Error exit | Key 2 sends the printer to recovery. | `verbosity = 3` |  | [`stock-boot0-reconstruction.patch:2558`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2558) |
| 6 | Console key | step | `key == 2` | Memory setup | Key d makes boot0 and later U-Boot print everything. | `verbosity = 8` |  | [`stock-boot0-reconstruction.patch:2560`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2560) |
| 7 | Console key | step | `key == 3` | Memory setup | Key q silences the messages. | `verbosity = 0` |  | [`stock-boot0-reconstruction.patch:2564`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2564) |
| 8 | Console key | step |  | Memory setup | No known key was pressed. |  |  | [`stock-boot0-reconstruction.patch:2574`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2574) |
| 9 | Memory setup | step | `dram_mb == 0` | Error exit | Without memory nothing else can be loaded. The console shows that the memory setup failed. |  |  | [`stock-boot0-reconstruction.patch:2579`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2579) |
| 10 | Memory setup | step |  | Read boot package | The size is printed, caches are switched on and the package is read. |  | `mmu_enable`<br>`malloc_init`<br>`load_package` | [`stock-boot0-reconstruction.patch:2601`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2601) |
| 11 | Read boot package | step | `!package_ok` | Error exit | No usable package was found. |  |  | [`stock-boot0-reconstruction.patch:2607`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2607) |
| 12 | Read boot package | step |  | Copy items | The package is good, and its parts are spread over the memory. |  | `load_image` | [`stock-boot0-reconstruction.patch:2605`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2605) |
| 13 | Copy items | step |  | Fill handoff data | The findings are written into the header of the U-Boot copy in memory. |  | `update_uboot_info` | [`stock-boot0-reconstruction.patch:2639`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2639) |
| 14 | Fill handoff data | step |  | Next stage runs | Caches go off again and boot0 jumps away for good. |  | `mmu_disable` | [`stock-boot0-reconstruction.patch:2643`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L2643) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `step` | Step | The current statement of the program finishes. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `fel_flag` | input | bool | 0 |  | Software left a request for USB recovery in a register that survives a reset. |
| `key` | input | int | 0 | 0 = none, 1 = 2, 2 = d, 3 = q | The character waiting on the serial console. |
| `dram_mb` | input | int | 128 | 0 to 256 | Memory size in MB found by the memory setup. 0 means that the setup failed. |
| `package_ok` | input | bool | 1 |  | The boot package loads from the eMMC without an error. |
| `jtag_on` | output | bool | 0 |  | The debug pins of the processor are connected to its JTAG port. |
| `verbosity` | output | int | -1 | 0 = quiet, 3 = level 3, 8 = verbose, -1 = unchanged | Serial message level chosen by the key. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `main` |  | code | [`stock-boot0-reconstruction.patch`](../../../../tools/build/patches/stock-boot0-reconstruction.patch) |
| `sunxi_board_init` |  | code | [`stock-boot0-reconstruction.patch`](../../../../tools/build/patches/stock-boot0-reconstruction.patch) |
| `update_uboot_info` |  | code | [`stock-boot0-reconstruction.patch`](../../../../tools/build/patches/stock-boot0-reconstruction.patch) |
| `Boot-time console keys` |  | verified notes | [`FLASHING-AND-RECOVERY.md`](../../../../docs/FLASHING-AND-RECOVERY.md) |

## Machines inside this one

- [Boot package items](toc1-load.md): boot0 walks through the table of the boot package and copies each item to the address where it will run. The stock package holds three items: U-Boot, OP-TEE and a device tree. The code knows several more that this printer does not use.
- [Memory setup](boot0-dram-init.md): Brings up the 128 MB of memory inside the processor package: calibrate the drivers, set the voltage, start the controller, measure the size and run a short write test. After a standby the test is skipped, because it would destroy the saved contents.

## Open questions and notes

- The board setup routine always returns 0, so the error check after it can never fire. It is left out of the diagram.
- How the loader picks one of the two package copies is not in the published patch.
- The default message level in the stock boot0 header is not shown in the published patch.
