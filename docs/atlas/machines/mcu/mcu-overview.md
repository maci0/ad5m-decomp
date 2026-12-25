# Motion boards

Generated from [`data/mcu/mcu-overview.json`](../../data/mcu/mcu-overview.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md)

Two N32G455 processors run Klipper v0.11. The mainboard moves the axes and heats the bed, the extruder board feeds filament and heats the nozzle. This page follows one of them from power on to printing, shutdown and update.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/mcu-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 1 (overview) | 10 | 21 |  |

![State diagram: Motion boards](../../svg/mcu/mcu-overview.svg)

```mermaid
stateDiagram-v2
    state "Reset" as s0
    state "Bootloader" as s1
    state "Mainboard update" as s2
    state "Extruder board update" as s3
    state "Starting" as s4
    state "Waiting for configuration" as s5
    state "Ready" as s6
    state "Homing" as s7
    state "Moving" as s8
    state "Shut down" as s9
    [*] --> s0
    s0 --> s4: power-up [!extruder_board || warm]
    s0 --> s1: power-up
    s0 --> s2: isp [!extruder_board]
    s1 --> s4: byte-a
    s1 --> s3: byte-c
    s3 --> s0: update-done
    s2 --> s0: update-done
    s4 --> s5: init-done
    s5 --> s6: configure
    s6 --> s7: home
    s7 --> s6: endstop
    s6 --> s8: move
    s8 --> s6: queue-empty
    s5 --> s9: fault
    s6 --> s9: fault
    s7 --> s9: fault
    s8 --> s9: fault
    s9 --> s6: clear [configured]
    s9 --> s5: clear
    s9 --> s0: reset
    s6 --> s0: reset
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Reset |  | initial | The processor is off or in reset. |  |
| Bootloader |  | normal | The extruder board waits for the host. | [Extruder board bootloader (factory)](eboard-bootloader.md) |
| Mainboard update |  | normal | The mainboard is loaded through its ROM loader. | [NationsCommand](nations-command.md) |
| Extruder board update |  | normal | The extruder board receives new firmware. | [IAPCommand](iap-command.md) |
| Starting |  | normal | The Klipper firmware sets up clocks, timers and serial ports. | [Task loop and watchdog](mcu-task-loop.md) |
| Waiting for configuration |  | normal | The board answers commands but knows no motors or heaters. | [Configuration and move pool](mcu-config.md) |
| Ready |  | normal | The board reads the sensors the host asked for. No motor moves. | [Temperature sampling](mcu-adc-sampling.md) |
| Homing |  | normal | An axis moves until its endstop is hit. | [Endstop homing](mcu-endstop-homing.md) |
| Moving |  | normal | Motors play back queued steps. | [Stepper queue](mcu-stepper-queue.md) |
| Shut down |  | normal | Outputs are safe and most commands are refused. | [Shutdown and restart](mcu-shutdown.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Reset | power-up | `!extruder_board \|\| warm` | Starting | The mainboard has no bootloader of its own. The extruder board gets here directly only after a restart that its firmware asked for. | `warm = 0`<br>`configured = 0` |  | [`armcm_boot.c:27`](../../../../lab/mcu-rebrew/src/mcu/armcm_boot.c#L27) |
| 1 | Reset | power-up |  | Bootloader | After power on the extruder board stays in its bootloader and sends "Ready." | `configured = 0` |  | [`main.c:62`](../../../../lab/eboard-iap-rebrew/src/main.c#L62) |
| 2 | Reset | isp | `!extruder_board` | Mainboard update | The update tool restarts the mainboard processor with the boot pin held high. |  | `chip_enter_isp_status` | [`N32Isp.cpp:26`](../../../../lab/tools-rebrew/nationscommand/N32Isp.cpp#L26) |
| 3 | Bootloader | byte-a |  | Starting | The bootloader jumps to the firmware at 0x08010000. |  | `iap_load_app` | [`main.c:130`](../../../../lab/eboard-iap-rebrew/src/main.c#L130) |
| 4 | Bootloader | byte-c |  | Extruder board update | The bootloader erases the old firmware and waits for blocks. |  |  | [`n32g45x_it.c:122`](../../../../lab/eboard-iap-rebrew/src/n32g45x_it.c#L122) |
| 5 | Extruder board update | update-done |  | Reset | The bootloader restarts the chip. The new firmware does not start until 'A' comes. | `warm = 0` |  | [`main.c:122`](../../../../lab/eboard-iap-rebrew/src/main.c#L122) |
| 6 | Mainboard update | update-done |  | Reset | The ROM loader is told to restart the chip and the new firmware starts. |  |  | [`ISPCommand.cpp:182`](../../../../lab/tools-rebrew/nationscommand/ISPCommand.cpp#L182) |
| 7 | Starting | init-done |  | Waiting for configuration | The board sends "starting" to the host. |  | `command_sendf` | [`sched.c:309`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L309) |
| 8 | Waiting for configuration | configure |  | Ready | The setup is frozen and the move pool is created. | `configured = 1` | `command_finalize_config` | [`basecmd.c:245`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c#L245) |
| 9 | Ready | home |  | Homing | The board starts to watch the endstop. |  | `command_endstop_home` | [`endstop.c:93`](../../../../lab/mcu-rebrew/src/mcu/endstop.c#L93) |
| 10 | Homing | endstop |  | Ready | The motors stop at once, without a round trip to the host. |  | `trsync_do_trigger` | [`endstop.c:51`](../../../../lab/mcu-rebrew/src/mcu/endstop.c#L51) |
| 11 | Ready | move |  | Moving | The step timer starts. |  | `command_queue_step` | [`stepper.c:252`](../../../../lab/mcu-rebrew/src/mcu/stepper.c#L252) |
| 12 | Moving | queue-empty |  | Ready | The last step is done and the timer stops. |  |  | [`stepper.c:107`](../../../../lab/mcu-rebrew/src/mcu/stepper.c#L107) |
| 13 | Waiting for configuration | fault |  | Shut down | Even without a configuration a bad command stops the board. |  | `sched_shutdown` | [`sched.c:194`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L194) |
| 14 | Ready | fault |  | Shut down | Heaters go off and the board tells the host why. |  | `sched_shutdown` | [`sched.c:194`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L194) |
| 15 | Homing | fault |  | Shut down | The axis stops where it is. |  | `sched_shutdown` | [`sched.c:194`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L194) |
| 16 | Moving | fault |  | Shut down | All motors stop and the queue is emptied. |  | `sched_shutdown` | [`sched.c:194`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L194) |
| 17 | Shut down | clear | `configured` | Ready | The board works again with the same configuration. |  | `sched_clear_shutdown` | [`sched.c:213`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L213) |
| 18 | Shut down | clear |  | Waiting for configuration | The board accepts setup commands again. |  | `sched_clear_shutdown` | [`sched.c:213`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L213) |
| 19 | Shut down | reset |  | Reset | The chip restarts with the mark that skips the bootloader wait. | `warm = 1` | `armcm_reset` | [`armcm_boot.c:98`](../../../../lab/mcu-rebrew/src/mcu/armcm_boot.c#L98) |
| 20 | Ready | reset |  | Reset | The host restarts the board to load another configuration. | `warm = 1` | `armcm_reset` | [`armcm_boot.c:98`](../../../../lab/mcu-rebrew/src/mcu/armcm_boot.c#L98) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `power-up` | Power on or restart | The processor leaves reset. |
| `byte-a` | Host sends 'A' | The host, which is the main processor with Linux, tells the extruder board to start its firmware. |
| `byte-c` | Host sends 'C' | IAPCommand calls the extruder board for an update. |
| `isp` | Boot pin and restart | NationsCommand restarts the mainboard processor into its ROM loader. |
| `update-done` | Update ends | The tool ends the transfer and the chip restarts. |
| `init-done` | Start-up ends | Clocks, timers and serial ports are set up. |
| `configure` | finalize_config command | The host has named all motors, heaters and sensors. |
| `home` | endstop_home command | The host starts to home an axis. |
| `endstop` | Endstop confirmed | The endstop has been reached. |
| `move` | queue_step command | The host sends the first move. |
| `queue-empty` | Last step done | No moves are left. |
| `fault` | Fault or emergency stop | A check fails or the host stops the printer. |
| `clear` | clear_shutdown command | The host lets the board work again. |
| `reset` | reset command | The host restarts the chip. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `extruder_board` | input | bool | 1 |  | 1 for the extruder board, 0 for the mainboard. |
| `warm` | internal | bool | 0 |  | The firmware marked this restart as its own, so the extruder board skips the bootloader wait. |
| `configured` | internal | bool | 0 |  | The host has set up and frozen the configuration. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `main` | `0x08006790` | code | [`armcm_boot.c`](../../../../lab/mcu-rebrew/src/mcu/armcm_boot.c) |
| `sched_main` | `0x08002d28` | code | [`sched.c`](../../../../lab/mcu-rebrew/src/mcu/sched.c) |
| `main` | `0x080020ac` | code | [`main.c`](../../../../lab/eboard-iap-rebrew/src/main.c) |
| `ctr_run_taskfuncs` | `0x0800491c` | code | [`ff_lookup.c`](../../../../lab/mcu-rebrew/src/mcu/ff_lookup.c) |
| `connected_to_N32G45x` |  | code | [`N32Isp.cpp`](../../../../lab/tools-rebrew/nationscommand/N32Isp.cpp) |
| `stm32Sync` |  | code | [`stm32.c`](../../../../lab/tools-rebrew/iapcommand/stm32.c) |
| `Motion board firmware and pins` |  | verified notes | [`ad5m-mcu-firmware-and-config.md`](../../../../docs/reverse-engineering/ad5m-mcu-firmware-and-config.md) |

## Machines inside this one

- [Command dispatch](mcu-command-dispatch.md): One checked block can hold several commands. The board looks each one up in a table of 75, reads its arguments and runs it. In shutdown it refuses most of them.
- [Configuration and move pool](mcu-config.md): The host names every motor, heater and sensor as a numbered object, then freezes the setup. Only a restart opens it again.
- [Endstop homing](mcu-endstop-homing.md): While an axis homes, the board polls the endstop pin on a timer. Several equal readings in a row are needed before the motors are told to stop.
- [Extruder board bootloader (clean-room)](eboard-bootloader-rebuild.md): A drop-in replacement for the factory bootloader, written from scratch for the same protocol. It adds time limits, checks block numbers and flash writes, and erases only the pages it needs.
- [Extruder board bootloader (factory)](eboard-bootloader.md): The bootloader fills the first 64 KiB of the extruder board's flash. It waits on the serial port for 'A' (start the firmware) or 'C' (erase and receive new firmware).
- [I2C transfer](mcu-i2c-transfer.md): The board reads or writes a chip on the I2C bus. It waits for each status flag and allows 5 ms for the whole transfer. When that time is over, it shuts down.
- [IAPCommand](iap-command.md): The factory tool on the Linux side that loads new firmware into the extruder board. It wakes the bootloader with 'C', sends 1 KiB blocks and repeats each one until it gets an ACK.
- [NationsCommand](nations-command.md): The factory tool that loads firmware into the mainboard processor through the loader in its ROM. It holds a boot pin, restarts the chip, erases it, writes the file in 128 byte pieces and checks the result.
- [SPI device](mcu-spi-transfer.md): A sensor or driver on the SPI bus. The bus is chosen once; after that, each transfer selects the chip, swaps bytes and releases the chip. On shutdown the chip gets a last message if the host set one.
- [Serial receive and frame sync](mcu-uart-receive.md): Bytes from the host fill a 192 byte buffer. The board cuts them into checked blocks and finds its place again after noise.
- [Shutdown and restart](mcu-shutdown.md): How a board stops everything after a fault, keeps the first reason, and gets back to work through a clear command or a chip restart.
- [Start-up tune](buzzer-play.md): The play tool sounds the start-up tune on a PWM buzzer: 16 entries that last 3.74 seconds. The program exits 4 seconds after it queued the tune.
- [Stepper queue](mcu-stepper-queue.md): The host sends moves as step count, interval and change per step. The board plays them back to one motor. After a stop it refuses new ones until the step clock is set again.
- [Task loop and watchdog](mcu-task-loop.md): The endless loop that runs all work outside interrupts. On the extruder board every pass also feeds a hardware watchdog; the mainboard has none.
- [Temperature sampling](mcu-adc-sampling.md): The board reads a heater's temperature sensor several times, adds the readings up and stops when the sum stays out of range. The extruder board has a second check with fixed limits.
- [Timer dispatch](mcu-timer-dispatch.md): The SysTick interrupt runs every timed action: motor steps, sensor samples and timeouts. It must keep time without starving the rest of the firmware.
- [ffstartup](ffstartup.md): The stock tool that starts the newest version of the touchscreen application and falls back to one older version if it fails. Once a version has run for 30 seconds, the tool deletes the other one.
- [serial-test](serial-test.md): A developer tool that talks G-code to a printer on /dev/ttyUSB0. It takes lines typed by hand, lines from a file, or one line that it repeats over and over.

## Open questions and notes

- Homing and moving happen together on a real printer: the axis moves while the endstop is watched. The overview shows them one at a time.
- Whether the factory software ends a shutdown with clear_shutdown or always restarts the board is not shown by these files.
- Other pages below this one: timer dispatch, serial receive, command dispatch, trigger synchronization, I2C, SPI, the clean-room bootloader, serial-test, the start-up tune and ffstartup.
