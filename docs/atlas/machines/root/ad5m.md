# Adventurer 5M firmware

Generated from [`data/root/ad5m.json`](../../data/root/ad5m.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Whole printer](README.md)

The whole printer, from mains power to a running print and back. The boot chain starts Linux, init starts the touchscreen application, and the application drives the motion boards, the cloud and the local network. An update, a shutdown and a repair are part of the same path.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ad5m)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 0 (root) | 14 | 26 |  |

![State diagram: Adventurer 5M firmware](../../svg/root/ad5m.svg)

```mermaid
stateDiagram-v2
    state "Off" as s0
    state "Boot chain" as s1
    state "Linux starts" as s2
    state "USB install" as s3
    state "Install finished" as s4
    state "Motion board flash" as s5
    state "Application starts" as s6
    state "Waiting for Klipper" as s7
    state "Ready" as s8
    state "Printing" as s9
    state "Cloud session" as s10
    state "LAN session" as s11
    state "Application down" as s12
    state "Recovery" as s13
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: power-on
    s1 --> s13: phase-done [!boot_ok]
    s1 --> s2: phase-done
    s2 --> s3: phase-done [usb_package]
    s2 --> s5: phase-done [mcu_update]
    s2 --> s6: phase-done
    s3 --> s4: phase-done
    s4 --> s1: restart
    s5 --> s1: phase-done
    s6 --> s7: phase-done [app_ok]
    s6 --> s12: phase-done
    s7 --> s8: phase-done
    s8 --> s9: start-print
    s8 --> s10: cloud-connect
    s8 --> s11: lan-connect
    s8 --> s0: power-button
    s8 --> s12: app-crash
    s10 --> s9: start-print
    s10 --> s8: link-lost
    s11 --> s9: start-print
    s11 --> s8: link-lost
    s9 --> s8: print-done
    s9 --> s12: app-crash
    s12 --> s13: phase-done
    s13 --> s0: repair
    any_state --> s0: power-cut
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Off |  | initial | The printer has no power. The eMMC keeps the firmware, the settings and any Update flag. |  |
| Boot chain |  | normal | The processor runs its boot ROM, boot0, OP-TEE and U-Boot, one after the other. | [Boot chain](../boot/boot-overview.md) |
| Linux starts |  | normal | The kernel is up and init runs the system start scripts. | [Linux init](../boot/linux-init.md) |
| USB install |  | normal | The installer from the stick runs before the touchscreen application is allowed to start. | [Firmware update paths](../boot/firmware-update-paths.md) |
| Install finished |  | normal | The start script sleeps on purpose, so that the application does not run on half-updated files. |  |
| Motion board flash |  | normal | Both motion boards receive new firmware over their serial ports. | [Motion boards](../mcu/mcu-overview.md) |
| Application starts |  | normal | The supervisor picks an installed version of the application and launches it. | [Application supervisor](../boot/ui-supervisor.md) |
| Waiting for Klipper |  | normal | The application tries to reach the Klipper host process through a local socket. |  |
| Ready |  | normal | The home screen responds and the printer waits for work. | [Touchscreen application](../ui/ui-overview.md) |
| Printing |  | normal | The job runs. The motion boards handle heating, motion and sensors. | [Printer control](../printer/printer-overview.md) |
| Cloud session |  | normal | The printer is registered with the vendor cloud and accepts commands from it. | [Cloud services](../cloud/cloud-overview.md) |
| LAN session |  | normal | A computer on the same network reads the status or sends a file. | [Network connection](../network/network-overview.md) |
| Application down |  | normal | Linux still runs, but nothing draws on the touchscreen. |  |
| Recovery |  | normal | Someone has to repair the firmware by hand. | [Recovery decision](../boot/recovery-decision.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Off | power-on |  | Boot chain | Power resets the processor, and its boot ROM reads the first boot stage from the eMMC. |  |  | [`FLASHING-AND-RECOVERY.md:133`](../../../../docs/FLASHING-AND-RECOVERY.md#L133) |
| 1 | Boot chain | phase-done | `!boot_ok` | Recovery | The screen stays black and no U-Boot prompt appears. A USB update cannot help, because nothing is running that could read it. |  |  | [`FLASHING-AND-RECOVERY.md:460`](../../../../docs/FLASHING-AND-RECOVERY.md#L460) |
| 2 | Boot chain | phase-done |  | Linux starts | U-Boot loads the kernel and device tree from the FAT partition and starts Linux. |  |  | [`environment.txt:26`](../../../../br-external/board/ad5m/stock/environment.txt#L26) |
| 3 | Linux starts | phase-done | `usb_package` | USB install | The start script finds a firmware package on the stick and unpacks it. |  |  | [`fw-upgrade-mechanisms.md:16`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L16) |
| 4 | Linux starts | phase-done | `mcu_update` | Motion board flash | The start script finds the Update flag left by an earlier install. |  |  | [`fw-upgrade-mechanisms.md:94`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L94) |
| 5 | Linux starts | phase-done |  | Application starts | With no update waiting, the start script launches the application supervisor. |  |  | [`fw-upgrade-mechanisms.md:10`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L10) |
| 6 | USB install | phase-done |  | Install finished | The new files are in place, and the Update flag is set so that the next start flashes the motion boards. | `mcu_update = 1` |  | [`fw-upgrade-mechanisms.md:60`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L60) |
| 7 | Install finished | restart |  | Boot chain | Only a restart leaves this phase in practice: the script sleeps for 100000 seconds. | `usb_package = 0` |  | [`fw-upgrade-mechanisms.md:48`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L48) |
| 8 | Motion board flash | phase-done |  | Boot chain | The start script forces a reboot, so the new motion board firmware meets a freshly started application. | `mcu_update = 0` |  | [`fw-upgrade-mechanisms.md:97`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L97) |
| 9 | Application starts | phase-done | `app_ok` | Waiting for Klipper | The application process is running. |  |  | [`startup.go:284`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L284) |
| 10 | Application starts | phase-done |  | Application down | No installed version starts, and the supervisor gives up. |  |  | [`startup.go:282`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L282) |
| 11 | Waiting for Klipper | phase-done |  | Ready | The socket accepts the connection. Until then the application tries again once a second, without a limit. |  |  | [`ff_batch7_net.cpp:737`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_net.cpp#L737) |
| 12 | Ready | start-print |  | Printing | The application sets the job temperature and starts the file three seconds later. |  |  | [`print_methods_w4.cpp:460`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp#L460) |
| 13 | Ready | cloud-connect |  | Cloud session | The application registers the printer with the vendor cloud. |  |  | [`ff_batch11_mainwindow.cpp:1401`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1401) |
| 14 | Ready | lan-connect |  | LAN session | The LAN HTTP server answers slicers on the local network. |  |  | [`firmwareexe-reverse-engineering.md:156`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-reverse-engineering.md#L156) |
| 15 | Ready | power-button |  | Off | The application asks Klipper to drop the power pin. This call does not run the Linux shutdown scripts. |  |  | [`main_window_methods_w4.cpp:758`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L758) |
| 16 | Ready | app-crash |  | Application down | The supervisor sees the error exit. After 30 seconds of normal work the older version is deleted, so there is nothing to fall back to. |  |  | [`startup.go:296`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L296) |
| 17 | Cloud session | start-print |  | Printing | A cloud command starts a file that is already on the printer. |  |  | [`app_client_w4.cpp:701`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L701) |
| 18 | Cloud session | link-lost |  | Ready | The cloud login drops, and the application marks itself as offline. |  |  | [`ff_batch11_mainwindow.cpp:1413`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1413) |
| 19 | LAN session | start-print |  | Printing | A slicer starts a file that is already on the printer. |  |  | [`firmwareexe-orcaserver-lan-api.md:17`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-orcaserver-lan-api.md#L17) |
| 20 | LAN session | link-lost |  | Ready | Restarting or stopping the LAN HTTP server closes the session. |  |  | [`ff_batch11_mainwindow.cpp:1386`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_mainwindow.cpp#L1386) |
| 21 | Printing | print-done |  | Ready | The end of the job is announced to the rest of the application. |  |  | [`moc_serial_object.cpp:218`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_serial_object.cpp#L218) |
| 22 | Printing | app-crash |  | Application down | The screen dies during a print. What Klipper then does with the job is outside this model. |  |  | [`startup.go:296`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go#L296) |
| 23 | Application down | phase-done |  | Recovery | A printer that shows its splash picture but no working screen needs a repair of the root file system or the application. |  |  | [`FLASHING-AND-RECOVERY.md:458`](../../../../docs/FLASHING-AND-RECOVERY.md#L458) |
| 24 | Recovery | repair |  | Off | The repaired printer is closed up and can be switched on again. | `boot_ok = 1`<br>`app_ok = 1` |  | [`FLASHING-AND-RECOVERY.md:589`](../../../../docs/FLASHING-AND-RECOVERY.md#L589) |
| 25 | any state | power-cut |  | Off | Everything stops at once. A print can later resume only from the position saved in the power-loss file. |  |  | [`firmwareexe-local-print-api.md:54`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-local-print-api.md#L54) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `power-on` | Power on | The mains switch is turned on. |
| `phase-done` | Phase ends | The current phase finishes on its own. |
| `restart` | Pull stick, restart | The user removes the USB stick and power-cycles the printer. |
| `start-print` | Start print | A job is started from the touchscreen, the cloud or the local network. |
| `print-done` | Print done | The motion boards report that the file has finished. |
| `cloud-connect` | Cloud connects | The application has a network link and contacts the vendor cloud. |
| `lan-connect` | Slicer connects | A slicer on the local network talks to the printer. |
| `link-lost` | Link closes | The remote connection ends. |
| `power-button` | Confirm power off | The user answers Yes to the power-off question on the screen. |
| `app-crash` | Application dies | The touchscreen application exits with an error. |
| `repair` | Repair succeeds | The damaged part has been written again. |
| `power-cut` | Mains lost | The printer loses mains power. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `boot_ok` | input | bool | 1 |  | The bootloaders, kernel and device tree on the eMMC are intact. Set this to 0 to see a printer that never reaches Linux. |
| `usb_package` | input | bool | 0 |  | A USB stick with a stock firmware package is in the front port at power on. |
| `app_ok` | input | bool | 1 |  | The installed touchscreen application can start. |
| `mcu_update` | internal | bool | 0 |  | The Update flag file, which tells the next start to flash both motion boards. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `The five upgrade paths` |  | verified notes | [`fw-upgrade-mechanisms.md`](../../../../docs/board-notes/fw-upgrade-mechanisms.md) |
| `Unbrick & Recovery Playbook` |  | verified notes | [`FLASHING-AND-RECOVERY.md`](../../../../docs/FLASHING-AND-RECOVERY.md) |
| `bootcmd` |  | code | [`environment.txt`](../../../../br-external/board/ad5m/stock/environment.txt) |
| `Startup` |  | code | [`startup.go`](../../../../lab/tools-rebrew/ffstartup-arm/src/core/startup.go) |
| `ClientAPI::startOpen` | `0x00150d58` | code | [`ff_batch7_net.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_net.cpp) |
| `Print::startPrint` | `0x00134684` | code | [`print_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_methods_w4.cpp) |
| `MainWindow::doPowerOff` | `0x00049b14` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |

## Machines inside this one

- [Boot chain](../boot/boot-overview.md): Six programs hand the processor to each other before the home screen appears: the boot ROM, boot0, OP-TEE, U-Boot, the Linux kernel and init. Break one of the inputs to see where the chain stops and what is left to repair it with.
- [Cloud services](../cloud/cloud-overview.md): How the touchscreen application joins the FlashForge cloud: it finds the service address, registers the printer, opens a message link, and falls back to HTTP polling when that link drops. LAN-only mode keeps all of it off.
- [Motion boards](../mcu/mcu-overview.md): Two N32G455 processors run Klipper v0.11. The mainboard moves the axes and heats the bed, the extruder board feeds filament and heats the nozzle. This page follows one of them from power on to printing, shutdown and update.
- [Network connection](../network/network-overview.md): The touchscreen application uses one network at a time: Wi-Fi, Ethernet or its own hotspot. The stored printer address decides whether LAN discovery, the LAN HTTP server and the cloud clients run.
- [Printer control](../printer/printer-overview.md): How the touchscreen application takes the printer from power on to a finished job. It talks to Klipper, the program that moves the motors, and hands each activity to one of the machines below.
- [Touchscreen application](../ui/ui-overview.md): The Qt application behind the touchscreen, from its start-up dialog to the power-off question. A row of buttons switches between pages. Dialogs, errors and the idle picture appear on top of them.

## Open questions and notes

- On the real printer the cloud, the local network and printing run at the same time. The model shows them one at a time.
- The quoted start script does not show what clears the Update flag after the motion boards are flashed. The model clears it so that the boot can continue.
- The flashing guide speaks of automatic reboots after a USB install, while the quoted start script sleeps for 100000 seconds. The model waits for the user.
