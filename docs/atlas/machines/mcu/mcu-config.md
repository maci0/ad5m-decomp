# Configuration and move pool

Generated from [`data/mcu/mcu-config.json`](../../data/mcu/mcu-config.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Motion boards](mcu-overview.md)

The host names every motor, heater and sensor as a numbered object, then freezes the setup. Only a restart opens it again.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/mcu-config)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (feature) | 4 | 16 | `move_count` |

![State diagram: Configuration and move pool](../../svg/mcu/mcu-config.svg)

```mermaid
stateDiagram-v2
    state "Blank" as s0
    state "Creating objects" as s1
    state "Frozen" as s2
    state "Shut down" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> any_state: get-config
    any_state --> s0: reset
    s3 --> s3: allocate-oids
    s3 --> s3: create-object
    s3 --> s3: finalize
    any_state --> s3: allocate-oids [table]
    s0 --> s1: allocate-oids
    s2 --> s2: allocate-oids
    s1 --> s1: create-object [objects ＜ oid_count]
    any_state --> s3: create-object
    s2 --> s3: finalize
    any_state --> s3: finalize [free_slots ＜ 1]
    any_state --> s2: finalize
    s3 --> s2: clear-shutdown [move_count ＞ 0]
    s3 --> s1: clear-shutdown [table]
    s3 --> s0: clear-shutdown
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Blank |  | initial | After a fresh start the board knows no motors, heaters or sensors. |  |
| Creating objects |  | normal | The table exists and objects are being added. |  |
| Frozen |  | normal | All remaining memory is one pool of move entries. The printer can work. |  |
| Shut down |  | normal | A setup command came at the wrong time. The board refuses all setup commands. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | get-config |  | same state | The host compares is_config and the checksum with its own setup. This also works in shutdown. | `reported = move_count != 0` | `command_sendf` | [`basecmd.c:204`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c#L204) |
| 1 | any state | reset |  | Blank | The chip restarts and forgets everything. | `table = 0`<br>`oid_count = 0`<br>`objects = 0`<br>`move_count = 0`<br>`config_crc = 0` |  | [`armcm_boot.c:100`](../../../../lab/mcu-rebrew/src/mcu/armcm_boot.c#L100) |
| 2 | Shut down | allocate-oids |  | Shut down | The command is refused and the shutdown reason is sent again. |  |  | [`command.c:289`](../../../../lab/mcu-rebrew/src/mcu/command.c#L289) |
| 3 | Shut down | create-object |  | Shut down | The command is refused and the shutdown reason is sent again. |  |  | [`command.c:289`](../../../../lab/mcu-rebrew/src/mcu/command.c#L289) |
| 4 | Shut down | finalize |  | Shut down | The command is refused and the shutdown reason is sent again. |  |  | [`command.c:289`](../../../../lab/mcu-rebrew/src/mcu/command.c#L289) |
| 5 | any state | allocate-oids | `table` | Shut down | The table can be made only once per start. The board stops with "oids already allocated". |  |  | [`basecmd.c:193`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c#L193) |
| 6 | Blank | allocate-oids |  | Creating objects | Memory for the object table is taken and never given back. | `table = 1`<br>`oid_count = count_arg` | `alloc_chunk` | [`basecmd.c:197`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c#L197) |
| 7 | Frozen | allocate-oids |  | Frozen | The setup was frozen without a table. A table can still be made, but no object can be put in it. | `table = 1`<br>`oid_count = count_arg` | `alloc_chunk` | [`basecmd.c:197`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c#L197) |
| 8 | Creating objects | create-object | `objects < oid_count` | Creating objects | The object gets its number and its memory. | `objects++` | `oid_alloc` | [`basecmd.c:166`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c#L166) |
| 9 | any state | create-object |  | Shut down | There is no free number, or the setup is frozen. The board stops with "Can't assign oid". |  | `sched_shutdown` | [`basecmd.c:164`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c#L164) |
| 10 | Frozen | finalize |  | Shut down | The setup is already frozen. The board stops with "Already finalized". |  | `sched_shutdown` | [`basecmd.c:233`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c#L233) |
| 11 | any state | finalize | `free_slots < 1` | Shut down | Not even one move entry fits. The board stops with "alloc_chunks failed". |  | `sched_shutdown` | [`basecmd.c:214`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c#L214) |
| 12 | any state | finalize |  | Frozen | Free memory becomes the move pool and the host's checksum is stored. | `move_count = min(free_slots, extruder_board ? 2048 : 1024)`<br>`config_crc = crc_arg` | `move_free_init` | [`basecmd.c:245`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c#L245) |
| 13 | Shut down | clear-shutdown | `move_count > 0` | Frozen | The board works again with the same frozen setup. |  |  | [`sched.c:213`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L213) |
| 14 | Shut down | clear-shutdown | `table` | Creating objects | Setup can go on where it stopped. Objects that exist stay. |  |  | [`sched.c:213`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L213) |
| 15 | Shut down | clear-shutdown |  | Blank | Setup can start, because the table was never made. |  |  | [`sched.c:213`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L213) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `allocate-oids` | allocate_oids command | The host reserves a table for its objects. |
| `create-object` | Any config_ command | The host creates the next object, such as a stepper or a sensor. |
| `finalize` | finalize_config command | The host ends the setup. |
| `get-config` | get_config command | The host asks for the state of the setup. |
| `clear-shutdown` | clear_shutdown command | The host ends the shutdown. |
| `reset` | reset command | The host restarts the chip. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `count_arg` | input | int | 3 | 0 to 255 | Number of objects the host wants to create. |
| `crc_arg` | input | int | 4660 |  | Checksum of the configuration, sent by the host with finalize_config. |
| `free_slots` | input | int | 5000 | 0 to 10000 | Move entries that would fit into the free memory. |
| `extruder_board` | input | bool | 0 |  | 1 for the extruder board, 0 for the mainboard. |
| `table` | internal | bool | 0 |  | The object table exists. |
| `oid_count` | internal | int | 0 |  | Size of the object table. |
| `objects` | internal | int | 0 |  | Objects created so far. |
| `move_count` | output | int | 0 |  | Entries in the shared move pool. Any value above 0 means the setup is frozen. |
| `config_crc` | output | int | 0 |  | Checksum that get_config reports, so the host can tell whether the board already has the right setup. |
| `reported` | output | bool | 0 |  | is_config value in the last get_config reply. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `command_allocate_oids` | `0x08000de8` | code | [`basecmd.c`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c) |
| `oid_alloc` | `0x08000d4c` | code | [`basecmd.c`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c) |
| `command_finalize_config` | `0x08000e68` | code | [`basecmd.c`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c) |
| `command_get_config` | `0x08000e24` | code | [`basecmd.c`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c) |
| `sched_clear_shutdown` | `0x08002c68` | code | [`sched.c`](../../../../lab/mcu-rebrew/src/mcu/sched.c) |
| `armcm_reset` | `0x08006a6c` | code | [`armcm_boot.c`](../../../../lab/mcu-rebrew/src/mcu/armcm_boot.c) |

## Open questions and notes

- There is no config_reset command in the command table. Only its error text is left (ff_lookup.c:193), so a chip restart is the only way back to a blank setup.
- Object numbers are modeled as filled in order. The firmware checks each number on its own (basecmd.c:162).
