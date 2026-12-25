# Linux init

Generated from [`data/boot/linux-init.json`](../../data/boot/linux-init.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Boot, system start and recovery](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Boot chain](boot-overview.md)

The first Linux process mounts the file systems, runs the system start script once and then keeps a login on the serial port alive. On shutdown it stops the services in reverse order. The model follows the open replacement for the stock scripts, which has the same order of steps.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/linux-init)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (feature) | 10 | 17 |  |

![State diagram: Linux init](../../svg/boot/linux-init.svg)

```mermaid
stateDiagram-v2
    state "Mount file systems" as s0
    state "Optional early script" as s1
    state "Ethernet port" as s2
    state "Start services" as s3
    state "Sound and links" as s4
    state "Printer script" as s5
    state "Console only" as s6
    state "Stop services" as s7
    state "Unmount" as s8
    state "Halted" as s9
    [*] --> s0
    s0 --> s1: step [has_preinit]
    s0 --> s2: step
    s1 --> s1: step [preinit_hangs]
    s1 --> s2: step
    s2 --> s3: step [has_mac]
    s2 --> s3: step
    s3 --> s3: step [running ＜ services]
    s3 --> s4: step
    s4 --> s5: step [has_printer_script]
    s4 --> s6: step
    s5 --> s5: login-exit
    s6 --> s6: login-exit
    s5 --> s7: reboot
    s6 --> s7: reboot
    s7 --> s7: step [running ＞ 0]
    s7 --> s8: step
    s8 --> s9: step
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Mount file systems |  | initial | The root file system becomes writable, and the standard folders and device links are created. |  |
| Optional early script |  | normal | A script that add-ons use to run before everything else. init waits for it. |  |
| Ethernet port |  | normal | The system start script sets the address of the wired port and switches it on. |  |
| Start services |  | normal | Each service script runs in the order of its number. |  |
| Sound and links |  | normal | The sound output is routed, and links with old library names are created if they are missing. |  |
| Printer script |  | normal | The printer's own start script takes over. | [Printer start script](auto-run.md) |
| Console only |  | normal | Linux runs, but neither Klipper nor the touchscreen application was started. |  |
| Stop services |  | normal | Each service script is asked to stop, the last one first. |  |
| Unmount |  | normal | Swap is switched off and the file systems are unmounted or made read-only. |  |
| Halted |  | final | init has finished, and the kernel restarts or powers off. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Mount file systems | step | `has_preinit` | Optional early script | init finds the optional script and runs it. |  |  | [`inittab:13`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/inittab#L13) |
| 1 | Mount file systems | step |  | Ethernet port | In the usual case there is no early script, and the system start script begins. |  |  | [`inittab:16`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/inittab#L16) |
| 2 | Optional early script | step | `preinit_hangs` | Optional early script | init waits without a limit. Neither the network, the login nor the recovery from a USB stick will come up. |  |  | [`partition-map.md:38`](../../../../docs/board-notes/partition-map.md#L38) |
| 3 | Optional early script | step |  | Ethernet port | The early script is done. Its result does not matter. |  |  | [`inittab:13`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/inittab#L13) |
| 4 | Ethernet port | step | `has_mac` | Start services | The port gets the stored address and is switched on. |  |  | [`rcS:18`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/init.d/rcS#L18) |
| 5 | Ethernet port | step |  | Start services | Without a stored address the port is still switched on. |  |  | [`rcS:20`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/init.d/rcS#L20) |
| 6 | Start services | step | `running < services` | Start services | One more service is started. | `running++` |  | [`rcS:37`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/init.d/rcS#L37) |
| 7 | Start services | step |  | Sound and links | All services have been started. |  |  | [`rcS:44`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/init.d/rcS#L44) |
| 8 | Sound and links | step | `has_printer_script` | Printer script | The printer script starts in the background, so init can go on. |  |  | [`rcS:62`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/init.d/rcS#L62) |
| 9 | Sound and links | step |  | Console only | The printer script is missing. Only the login and the services remain. |  |  | [`rcS:61`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/init.d/rcS#L61) |
| 10 | Printer script | login-exit |  | Printer script | init starts a new login on the serial port. |  |  | [`inittab:19`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/inittab#L19) |
| 11 | Console only | login-exit |  | Console only | init starts a new login on the serial port. |  |  | [`inittab:19`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/inittab#L19) |
| 12 | Printer script | reboot |  | Stop services | init runs the stop script. |  |  | [`inittab:25`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/inittab#L25) |
| 13 | Console only | reboot |  | Stop services | init runs the stop script. |  |  | [`inittab:25`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/inittab#L25) |
| 14 | Stop services | step | `running > 0` | Stop services | One more service is stopped. | `running--` |  | [`rcK:26`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/init.d/rcK#L26) |
| 15 | Stop services | step |  | Unmount | All services are down. |  |  | [`inittab:26`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/inittab#L26) |
| 16 | Unmount | step |  | Halted | The file systems are clean, and the restart is safe. |  |  | [`inittab:27`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/inittab#L27) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `step` | Step | The current script line finishes. |
| `login-exit` | Serial login ends | The login on the serial port exits. |
| `reboot` | Reboot or power off | Someone runs reboot or presses the reboot keys. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `has_preinit` | input | bool | 0 |  | The optional file /etc/preinit exists. Stock does not ship it, but some add-ons do. |
| `preinit_hangs` | input | bool | 0 |  | The optional script never returns. |
| `has_mac` | input | bool | 1 |  | The file /etc/MAC holds an address for the network port. |
| `services` | input | int | 3 | 0 to 20 | Number of service scripts in /etc/init.d. This is an example value. |
| `has_printer_script` | input | bool | 1 |  | The file /opt/auto_run.sh exists and may be run. |
| `running` | internal | int | 0 |  | Services started so far. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `sysinit` |  | code | [`inittab`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/inittab) |
| `rcS` |  | code | [`rcS`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/init.d/rcS) |
| `rcK` |  | code | [`rcK`](../../../../br-external/board/ad5m/stock/rootfs-overlay/etc/init.d/rcK) |
| `Brick-Safety Boundary` |  | verified notes | [`partition-map.md`](../../../../docs/board-notes/partition-map.md) |

## Machines inside this one

- [Application supervisor](ui-supervisor.md): The stock supervisor starts the newest installed version of the touchscreen application. If it fails, the supervisor tries the version before it. Once a version has run for 30 seconds, the other one is deleted, and with it the way back.
- [Printer start script](auto-run.md): The open replacement for the stock start script. It mounts the data partition, loads the Wi-Fi driver, looks for a rescue file on a USB stick, flashes the motion boards if asked, and then starts Klipper and the supervisor.

## Open questions and notes

- A forced reboot, as the stock start script uses after it flashes the motion boards, skips the stop script.
- The stock versions of these files are not in this repository. The rootfs manifest lists the known differences.
