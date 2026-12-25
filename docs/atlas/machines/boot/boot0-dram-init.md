# Memory setup

Generated from [`data/boot/boot0-dram-init.json`](../../data/boot/boot0-dram-init.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Boot, system start and recovery](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Boot chain](boot-overview.md) / [boot0 main program](boot0-main.md)

Brings up the 128 MB of memory inside the processor package: calibrate the drivers, set the voltage, start the controller, measure the size and run a short write test. After a standby the test is skipped, because it would destroy the saved contents.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/boot0-dram-init)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (component) | 9 | 19 |  |

![State diagram: Memory setup](../../svg/boot/boot0-dram-init.svg)

```mermaid
stateDiagram-v2
    state "Calibrate drivers" as s0
    state "Find power chip" as s1
    state "Layout known?" as s2
    state "Scan layout" as s3
    state "Start controller" as s4
    state "Refresh mode" as s5
    state "Open to bus masters" as s6
    state "Memory ready" as s7
    state "Memory failed" as s8
    [*] --> s0
    s0 --> s1: step [internal_zq]
    s0 --> s1: step
    s1 --> s2: step [pmic && ram_type == 3]
    s1 --> s2: step [pmic && ram_type == 2]
    s1 --> s2: step [pmic]
    s1 --> s2: step
    s2 --> s3: [!skip_scan]
    s2 --> s4
    s3 --> s4: step [scan_ok]
    s3 --> s8: step
    s4 --> s8: step [!core_ok]
    s4 --> s5: step [stored_mb ＞ 0]
    s4 --> s5: step
    s5 --> s6: step [self_refresh]
    s5 --> s6: step
    s6 --> s7: step [!write_test]
    s6 --> s7: step [after_standby]
    s6 --> s7: step [memory_good]
    s6 --> s8: step
    s7 --> [*]
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Calibrate drivers |  | initial | The strength of the memory drivers is matched to a reference resistor. |  |
| Find power chip |  | normal | The program asks whether a power management chip is present. |  |
| Layout known? |  | choice | The option word decides whether the memory layout is trusted. |  |
| Scan layout |  | normal | Rows, banks and columns are found by writing patterns. | [Memory layout scan](dram-geometry-scan.md) |
| Start controller |  | normal | Timing, clock and link training are applied. |  |
| Refresh mode |  | normal | The idle refresh behavior is written to the controller. |  |
| Open to bus masters |  | normal | Other blocks of the chip may now use the memory. |  |
| Memory ready |  | final | boot0 gets the size in MB. |  |
| Memory failed |  | final | boot0 gets 0 and takes its error exit. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Calibrate drivers | step | `internal_zq` | Find power chip | The internal reference is switched on. No external resistor is used. |  |  | [`stock-boot0-reconstruction.patch:4964`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L4964) |
| 1 | Calibrate drivers | step |  | Find power chip | A calibration run is started, and its result is printed on the console. |  |  | [`stock-boot0-reconstruction.patch:4919`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L4919) |
| 2 | Find power chip | step | `pmic && ram_type == 3` | Layout known? | DDR3 memory gets 1.5 V from the power chip. | `millivolts = 1500` | `set_ddr_voltage` | [`stock-boot0-reconstruction.patch:4974`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L4974) |
| 3 | Find power chip | step | `pmic && ram_type == 2` | Layout known? | DDR2 memory gets 1.8 V from the power chip. | `millivolts = 1800` | `set_ddr_voltage` | [`stock-boot0-reconstruction.patch:4978`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L4978) |
| 4 | Find power chip | step | `pmic` | Layout known? | Other memory types leave the voltage as it is. |  |  | [`stock-boot0-reconstruction.patch:4973`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L4973) |
| 5 | Find power chip | step |  | Layout known? | Without a power chip the voltage is set through a register inside the processor. |  | `dram_vol_set` | [`stock-boot0-reconstruction.patch:4931`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L4931) |
| 6 | Layout known? | automatic | `!skip_scan` | Scan layout | The layout is unknown and has to be probed. |  |  | [`stock-boot0-reconstruction.patch:4936`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L4936) |
| 7 | Layout known? | automatic |  | Start controller | The stored layout is used. This is what the stock header asks for. |  |  | [`stock-boot0-reconstruction.patch:4935`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L4935) |
| 8 | Scan layout | step | `scan_ok` | Start controller | The found layout replaces the stored one. |  |  | [`stock-boot0-reconstruction.patch:4988`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L4988) |
| 9 | Scan layout | step |  | Memory failed | No layout worked, so the setup stops. | `size_mb = 0` |  | [`stock-boot0-reconstruction.patch:4991`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L4991) |
| 10 | Start controller | step | `!core_ok` | Memory failed | The controller did not come up. The console shows an initialisation error. | `size_mb = 0` |  | [`stock-boot0-reconstruction.patch:5013`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L5013) |
| 11 | Start controller | step | `stored_mb > 0` | Refresh mode | A stored size is believed without measuring. | `size_mb = stored_mb` |  | [`stock-boot0-reconstruction.patch:5029`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L5029) |
| 12 | Start controller | step |  | Refresh mode | The size is measured and saved in the parameters that U-Boot and OP-TEE receive. | `size_mb = measured_mb` | `DRAMC_get_dram_size` | [`stock-boot0-reconstruction.patch:5115`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L5115) |
| 13 | Refresh mode | step | `self_refresh` | Open to bus masters | The memory may refresh itself when idle. |  |  | [`stock-boot0-reconstruction.patch:5050`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L5050) |
| 14 | Refresh mode | step |  | Open to bus masters | Automatic self refresh is switched off. |  |  | [`stock-boot0-reconstruction.patch:5130`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L5130) |
| 15 | Open to bus masters | step | `!write_test` | Memory ready | The test is disabled, and the setup ends here. |  | `handler_super_standby` | [`stock-boot0-reconstruction.patch:5111`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L5111) |
| 16 | Open to bus masters | step | `after_standby` | Memory ready | The memory still holds the state from before standby. The test would overwrite it, so it is skipped. |  | `handler_super_standby` | [`stock-boot0-reconstruction.patch:5138`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L5138) |
| 17 | Open to bus masters | step | `memory_good` | Memory ready | 4096 words in each half of the memory were written and read back correctly. |  | `dramc_simple_wr_test` | [`stock-boot0-reconstruction.patch:5143`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L5143) |
| 18 | Open to bus masters | step |  | Memory failed | A word came back wrong. The console shows its address and both values. | `size_mb = 0` | `dramc_simple_wr_test` | [`stock-boot0-reconstruction.patch:5144`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L5144) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `step` | Step | The current part of the setup finishes. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `internal_zq` | input | bool | 0 |  | Bit 16 of the option word: use only the calibration resistor inside the chip. |
| `skip_scan` | input | bool | 1 |  | Bit 0 of the option word: trust the stored memory layout. It is set in the stock header. |
| `self_refresh` | input | bool | 0 |  | Bit 30 of the option word: let the memory refresh itself when idle. It is clear in the stock header. |
| `write_test` | input | bool | 1 |  | Bit 28 of the option word: test the memory after setup. It is set in the stock header. |
| `pmic` | input | bool | 0 |  | A power management chip answers. The fallback routine in the published patch always says no. |
| `ram_type` | input | int | 3 | 2 = DDR2, 3 = DDR3, 6 = LPDDR2, 7 = LPDDR3 | Memory type from the stored parameters. |
| `scan_ok` | input | bool | 1 |  | The layout scan finds a working layout. |
| `core_ok` | input | bool | 1 |  | The controller and its link training come up. |
| `stored_mb` | input | int | 0 | 0 to 2048 | Size in MB stored in the parameters. 0 means that no size is stored, as in the stock header. |
| `measured_mb` | input | int | 128 | 0 to 2048 | Size in MB that a measurement finds. |
| `after_standby` | input | bool | 0 |  | A flag in the real-time clock block says that the processor wakes from standby. |
| `memory_good` | input | bool | 1 |  | The written test pattern can be read back. |
| `millivolts` | output | int | 0 |  | Memory voltage requested from the power chip. 0 means that the chip was not asked. |
| `size_mb` | output | int | 0 |  | Memory size in MB returned to boot0. 0 reports a failure. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `init_DRAM` |  | code | [`stock-boot0-reconstruction.patch`](../../../../tools/build/patches/stock-boot0-reconstruction.patch) |
| `auto_scan_dram_config` |  | code | [`stock-boot0-reconstruction.patch`](../../../../tools/build/patches/stock-boot0-reconstruction.patch) |
| `dramc_simple_wr_test` |  | code | [`stock-boot0-reconstruction.patch`](../../../../tools/build/patches/stock-boot0-reconstruction.patch) |

## Machines inside this one

- [Memory layout scan](dram-geometry-scan.md): Finds the size of an unknown memory chip by looking for the address where it starts to repeat itself. The scan tries row counts, then banks, then columns. The stock header switches this scan off, so it only runs with other boot0 parameters.

## Open questions and notes

- The published patch contains fallback routines that report no power chip and do nothing after a standby. Whether the base code replaces them was not checked.
- The option word in the stock header is 0xb4006103. The input values above follow its bits.
