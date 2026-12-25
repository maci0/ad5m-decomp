# Boot ROM and FEL

Generated from [`data/boot/boot-rom-select.json`](../../data/boot/boot-rom-select.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Boot, system start and recovery](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Boot chain](boot-overview.md)

The boot ROM inside the processor tries two copies of boot0 on the eMMC. When neither can be read it opens FEL, a USB recovery mode that works even on an empty eMMC. The printer has no connector for it, only solder pads.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/boot-rom-select)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 5 | 9 |  |

![State diagram: Boot ROM and FEL](../../svg/boot/boot-rom-select.svg)

```mermaid
stateDiagram-v2
    state "Off" as s0
    state "Reading first copy" as s1
    state "Reading second copy" as s2
    state "boot0 runs" as s3
    state "FEL mode" as s4
    [*] --> s0
    s0 --> s1: power-on
    s1 --> s4: read-done [cmd_grounded]
    s1 --> s3: read-done [primary_ok]
    s1 --> s2: read-done
    s2 --> s3: read-done [backup_ok]
    s2 --> s4: read-done
    s3 --> s4: key-2
    s3 --> s4: efex-command
    s4 --> s0: write-boot0
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Off |  | initial | The processor has no power. |  |
| Reading first copy |  | normal | The boot ROM reads boot0 at sector 16. |  |
| Reading second copy |  | normal | The boot ROM reads the spare boot0 at sector 256. |  |
| boot0 runs |  | normal | A valid copy was found and has control. The later stages follow. | [boot0 main program](boot0-main.md) |
| FEL mode |  | normal | The boot ROM waits for commands on the internal USB port. Nothing on the eMMC is needed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Off | power-on |  | Reading first copy | The boot ROM starts with the first copy. | `slot = 0` |  | [`FLASHING-AND-RECOVERY.md:133`](../../../../docs/FLASHING-AND-RECOVERY.md#L133) |
| 1 | Reading first copy | read-done | `cmd_grounded` | FEL mode | The eMMC does not answer, so the boot ROM gives up on it and opens FEL mode. |  |  | [`FLASHING-AND-RECOVERY.md:345`](../../../../docs/FLASHING-AND-RECOVERY.md#L345) |
| 2 | Reading first copy | read-done | `primary_ok` | boot0 runs | In the normal case the first copy is good and runs. | `slot = 1` |  | [`FLASHING-AND-RECOVERY.md:133`](../../../../docs/FLASHING-AND-RECOVERY.md#L133) |
| 3 | Reading first copy | read-done |  | Reading second copy | The first copy is damaged, so the boot ROM turns to the spare one. |  |  | [`FLASHING-AND-RECOVERY.md:134`](../../../../docs/FLASHING-AND-RECOVERY.md#L134) |
| 4 | Reading second copy | read-done | `backup_ok` | boot0 runs | The printer starts from the spare copy. The user sees no difference. | `slot = 2` |  | [`FLASHING-AND-RECOVERY.md:134`](../../../../docs/FLASHING-AND-RECOVERY.md#L134) |
| 5 | Reading second copy | read-done |  | FEL mode | Both copies are damaged. The boot ROM opens FEL mode without any button. |  |  | [`FLASHING-AND-RECOVERY.md:347`](../../../../docs/FLASHING-AND-RECOVERY.md#L347) |
| 6 | boot0 runs | key-2 |  | FEL mode | boot0 notices the key and jumps back into the boot ROM. |  |  | [`FLASHING-AND-RECOVERY.md:344`](../../../../docs/FLASHING-AND-RECOVERY.md#L344) |
| 7 | boot0 runs | efex-command |  | FEL mode | U-Boot has a command that enters the same mode. |  |  | [`FLASHING-AND-RECOVERY.md:343`](../../../../docs/FLASHING-AND-RECOVERY.md#L343) |
| 8 | FEL mode | write-boot0 |  | Off | Both copies are replaced. This also removes the old spare, so a wrong image damages both. | `primary_ok = 1`<br>`backup_ok = 1`<br>`cmd_grounded = 0` |  | [`FLASHING-AND-RECOVERY.md:551`](../../../../docs/FLASHING-AND-RECOVERY.md#L551) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `power-on` | Power on | The processor leaves reset. |
| `read-done` | Read finishes | The boot ROM has tried to read a boot0 copy. |
| `key-2` | Key 2 on serial | The character 2 arrives on the serial console while boot0 starts. |
| `efex-command` | efex in U-Boot | Someone types efex at the U-Boot prompt. |
| `write-boot0` | Write boot0 over USB | A computer writes both boot0 copies through FEL. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `primary_ok` | input | bool | 1 |  | The first boot0 copy, at sector 16, is intact. |
| `backup_ok` | input | bool | 1 |  | The second boot0 copy, at sector 256, is intact. |
| `cmd_grounded` | input | bool | 0 |  | Someone holds the eMMC command line to ground, so no copy can be read. |
| `slot` | output | int | 0 | 0 = none, 1 = primary, 2 = backup | Which copy of boot0 was started. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `Live Linux / SSH / U-Boot Partition Flashing` |  | verified notes | [`FLASHING-AND-RECOVERY.md`](../../../../docs/FLASHING-AND-RECOVERY.md) |
| `Three Ways to Enter FEL Mode` |  | verified notes | [`FLASHING-AND-RECOVERY.md`](../../../../docs/FLASHING-AND-RECOVERY.md) |
| `Enabling FEL` |  | verified notes | [`t113-s4-256mb-ram-upgrade.md`](../../../../docs/board-notes/t113-s4-256mb-ram-upgrade.md) |
| `pack` |  | code | [`pack-stock-boot0.py`](../../../../tools/build/pack-stock-boot0.py) |

## Open questions and notes

- The boot ROM code is not in this repository. What it checks before it accepts a copy is unknown; the packer shows a magic text, a length and a checksum in the boot0 header.
- FEL is routed to the internal USB0 pads only. The USB socket on the front is a different port that can act as host only.
