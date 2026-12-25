# Shutdown and restart

Generated from [`data/mcu/mcu-shutdown.json`](../../data/mcu/mcu-shutdown.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Motion boards](mcu-overview.md)

How a board stops everything after a fault, keeps the first reason, and gets back to work through a clear command or a chip restart.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/mcu-shutdown)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 4 | 14 | `SchedStatus.shutdown_status` |

![State diagram: Shutdown and restart](../../svg/mcu/mcu-shutdown.svg)

```mermaid
stateDiagram-v2
    state "Running" as s0
    state "Stopping" as s1
    state "Shut down" as s2
    state "Chip restarted" as s3
    [*] --> s0
    s0 --> s1: fault
    s0 --> s1: soft-fault
    s0 --> s1: emergency-stop
    s0 --> s1: clear-shutdown
    s0 --> s3: reset
    s0 --> s3: set-pg0
    s1 --> s2: hooks-finish
    s1 --> s1: fault
    s1 --> s1: soft-fault
    s2 --> s1: fault
    s2 --> s2: soft-fault
    s2 --> s1: emergency-stop
    s2 --> s0: clear-shutdown
    s2 --> s3: reset
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Running | `0` | initial | The board works normally and accepts all commands. |  |
| Stopping | `2` | normal | Interrupts are off while heaters, motors and other outputs are put into their shutdown position. |  |
| Shut down | `1` | normal | The board still answers, but refuses every command that is not marked as safe in shutdown. |  |
| Chip restarted |  | final | The processor restarts. All settings and object ids are gone. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Running | fault |  | Stopping | The board drops whatever it was doing and jumps to the shutdown code. | `reason = request` | `longjmp` | [`sched.c:194`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L194) |
| 1 | Running | soft-fault |  | Stopping | The first guarded fault stops the board like any other fault. | `reason = request` | `sched_shutdown` | [`sched.c:220`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L220) |
| 2 | Running | emergency-stop |  | Stopping | The host stops the printer. The stored reason is "Command request". | `reason = 8` | `sched_shutdown` | [`basecmd.c:300`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c#L300) |
| 3 | Running | clear-shutdown |  | Stopping | Clearing a shutdown that is not there is itself a fault and stops the board. | `reason = 2` | `sched_shutdown` | [`sched.c:209`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L209) |
| 4 | Running | reset |  | Chip restarted | The board writes 0x1234 to a backup register and restarts. The extruder board then skips its bootloader wait. | `warm = 1` |  | [`armcm_boot.c:98`](../../../../lab/mcu-rebrew/src/mcu/armcm_boot.c#L98) |
| 5 | Running | set-pg0 |  | Chip restarted | The board writes 1 to flash address 0x0807F800 and restarts without the backup register mark, so the extruder board stops in its bootloader. | `warm = 0` | `ff_flash_write_boot_flag` | [`ff_gpio_write.c:49`](../../../../lab/mcu-rebrew/src/mcu/ff_gpio_write.c#L49) |
| 6 | Stopping | hooks-finish |  | Shut down | Motors, heaters and pins are now safe. The board sends the shutdown message with the time and the reason. | `reports++` | `ctr_run_shutdownfuncs` | [`sched.c:262`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L262) |
| 7 | Stopping | fault |  | Stopping | A module fails while it is being stopped. The hooks run again from the start and the first reason is kept. |  |  | [`sched.c:257`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L257) |
| 8 | Stopping | soft-fault |  | Stopping | Guarded faults are ignored once stopping has begun. |  |  | [`sched.c:219`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L219) |
| 9 | Shut down | fault |  | Stopping | Another fatal fault runs the hooks once more. The host is told the first reason again. |  |  | [`sched.c:257`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L257) |
| 10 | Shut down | soft-fault |  | Shut down | Repeated guarded faults change nothing. |  |  | [`sched.c:219`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L219) |
| 11 | Shut down | emergency-stop |  | Stopping | The command is allowed in shutdown and repeats the stop. The first reason stays. |  |  | [`basecmd.c:300`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c#L300) |
| 12 | Shut down | clear-shutdown |  | Running | The board accepts all commands again. Its configuration is still in place. |  |  | [`sched.c:213`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L213) |
| 13 | Shut down | reset |  | Chip restarted | A restart is the only way to load a new configuration. | `warm = 1` |  | [`armcm_boot.c:100`](../../../../lab/mcu-rebrew/src/mcu/armcm_boot.c#L100) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `fault` | Fatal check fails | Code calls sched_shutdown, for example when a step is more than 1 ms late. |
| `soft-fault` | Guarded check fails | Code calls sched_try_shutdown, which is used for faults that can repeat, such as a bad temperature. |
| `emergency-stop` | emergency_stop command | The host asks the board to stop at once. |
| `hooks-finish` | Shutdown hooks finish | Every module has put its outputs into the safe position. |
| `clear-shutdown` | clear_shutdown command | The host asks the board to accept commands again. |
| `reset` | reset command | The host asks for a chip restart. |
| `set-pg0` | Pin PG0 set high | The host drives PG0, which the firmware treats as a restart request instead of a pin. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `request` | input | int | 24 | 2 = Shutdown cleared when not shutdown, 3 = Timer too close, 4 = sentinel timer called, 8 = Command request, 15 = Move queue overflow, 24 = Stepper too far in past, 26 = ADC out of range | Message number of the check that fails next, from lookup_static_string_id. |
| `reason` | internal | int | 0 | 0 = none yet, 2 = Shutdown cleared when not shutdown, 3 = Timer too close, 4 = sentinel timer called, 8 = Command request, 15 = Move queue overflow, 24 = Stepper too far in past, 26 = ADC out of range | Stored shutdown reason that the host is told about. |
| `reports` | output | int | 0 |  | How many shutdown messages the board has sent. |
| `warm` | output | bool | 0 |  | Backup register holds 0x1234, so the extruder board bootloader starts the firmware by itself. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `sched_shutdown` | `0x08002c40` | code | [`sched.c`](../../../../lab/mcu-rebrew/src/mcu/sched.c) |
| `sched_try_shutdown` | `0x08002c98` | code | [`sched.c`](../../../../lab/mcu-rebrew/src/mcu/sched.c) |
| `sched_clear_shutdown` | `0x08002c68` | code | [`sched.c`](../../../../lab/mcu-rebrew/src/mcu/sched.c) |
| `run_shutdown` |  | code | [`sched.c`](../../../../lab/mcu-rebrew/src/mcu/sched.c) |
| `ctr_run_shutdownfuncs` | `0x080048e0` | code | [`ff_lookup.c`](../../../../lab/mcu-rebrew/src/mcu/ff_lookup.c) |
| `armcm_reset` | `0x08006a6c` | code | [`armcm_boot.c`](../../../../lab/mcu-rebrew/src/mcu/armcm_boot.c) |
| `gpio_out_write` | `0x08005ce8` | code | [`ff_gpio_write.c`](../../../../lab/mcu-rebrew/src/mcu/ff_gpio_write.c) |

## Open questions and notes

- sched_clear_shutdown also returns early while the state is 2 (sched.c:211). Commands do not run in that state, so the path is not drawn.
- The mainboard handles PG0 the same way at ff_gpio_write.c:69. It has no bootloader wait, so the missing mark makes no difference there.
