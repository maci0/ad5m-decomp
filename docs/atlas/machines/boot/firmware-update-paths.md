# Firmware update paths

Generated from [`data/boot/firmware-update-paths.json`](../../data/boot/firmware-update-paths.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Boot, system start and recovery](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Boot chain](boot-overview.md)

Stock firmware can be replaced in six ways: a USB package, a plain USB script, the Update flag for the motion boards, the software and the kernel or library installers inside a package, and a cloud download. All of them end in a script that runs with full rights.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/firmware-update-paths)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (feature) | 9 | 15 |  |

![State diagram: Firmware update paths](../../svg/boot/firmware-update-paths.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Start script" as s0
    state "USB package" as s1
    state "USB script" as s2
    state "Parked" as s3
    state "Motion board update" as s4
    state "Application runs" as s5
    state "Download" as s6
    state "Unpack in place" as s7
    state "Run component scripts" as s8
    [*] --> s0
    s0 --> s1: step [usb_package]
    s0 --> s2: step [usb_script]
    s0 --> s4: step [update_flag]
    s0 --> s5: step
    s1 --> s3: step [exit_code == 0]
    s1 --> s0: step
    s2 --> s3: step [exit_code == 0]
    s2 --> s0: step
    s3 --> s0: restart
    s4 --> s0: step
    s5 --> s6: cloud-update
    s6 --> s7: accept [download_ok]
    s6 --> s5: step [!download_ok]
    s7 --> s8: step
    s8 --> s0: step
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Start script |  | initial | The stock start script looks for work in a fixed order: first the stick, then the Update flag. |  |
| USB package |  | normal | Path 1. The installer from the package runs and calls the component installers, paths 4 and 5. | [USB package installer](usb-update-package.md) |
| USB script |  | normal | Path 2. A script runs straight from the stick. |  |
| Parked |  | normal | The start script sleeps for 100000 seconds, so the touchscreen application stays off. |  |
| Motion board update |  | normal | Path 3. The mainboard and the extruder board are flashed. | [Motion boards](../mcu/mcu-overview.md) |
| Application runs |  | normal | No update was waiting, and the printer is in normal use. |  |
| Download |  | normal | Path 6. The component archives are fetched and checked. |  |
| Unpack in place |  | normal | The archives are unpacked next to the installed versions. |  |
| Run component scripts |  | normal | The old folder of the same version is deleted, and the scripts of the new files run. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Start script | step | `usb_package` | USB package | The newest matching package is copied to the data partition and unpacked. |  |  | [`fw-upgrade-mechanisms.md:40`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L40) |
| 1 | Start script | step | `usb_script` | USB script | No package is there, but a plain script is. |  |  | [`fw-upgrade-mechanisms.md:75`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L75) |
| 2 | Start script | step | `update_flag` | Motion board update | The Update flag from an earlier install is found in the newest folder with motion board firmware. |  |  | [`fw-upgrade-mechanisms.md:94`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L94) |
| 3 | Start script | step |  | Application runs | There is nothing to update, and the supervisor starts. |  |  | [`fw-upgrade-mechanisms.md:10`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L10) |
| 4 | USB package | step | `exit_code == 0` | Parked | The files are installed, and the Update flag is set. | `update_flag = 1` |  | [`fw-upgrade-mechanisms.md:48`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L48) |
| 5 | USB package | step |  | Start script | The installer reported an error. The script goes on with the next device name. | `usb_package = 0` |  | [`fw-upgrade-mechanisms.md:51`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L51) |
| 6 | USB script | step | `exit_code == 0` | Parked | The script reported success, and the printer stays parked. |  |  | [`fw-upgrade-mechanisms.md:78`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L78) |
| 7 | USB script | step |  | Start script | The script reported an error, and the normal start continues. | `usb_script = 0` |  | [`FLASHING-AND-RECOVERY.md:115`](../../../../docs/FLASHING-AND-RECOVERY.md#L115) |
| 8 | Parked | restart |  | Start script | With the stick removed, the next start sees only the Update flag. | `usb_package = 0`<br>`usb_script = 0`<br>`reboots++` |  | [`FLASHING-AND-RECOVERY.md:113`](../../../../docs/FLASHING-AND-RECOVERY.md#L113) |
| 9 | Motion board update | step |  | Start script | Both motion boards are flashed, and the script forces a reboot. | `update_flag = 0`<br>`reboots++` |  | [`fw-upgrade-mechanisms.md:97`](../../../../docs/board-notes/fw-upgrade-mechanisms.md#L97) |
| 10 | Application runs | cloud-update |  | Download | The download starts as soon as the server names new packages. The user is not asked first. |  | `downloadLatestVersion` | [`updatemgr_checkcb_w58.cpp:163`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/updatemgr_checkcb_w58.cpp#L163) |
| 11 | Download | accept | `download_ok` | Unpack in place | The archives passed the first check, and the user accepted. |  |  | [`mqtt_update_mgr.cpp:846`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_update_mgr.cpp#L846) |
| 12 | Download | step | `!download_ok` | Application runs | An MD5 sum is wrong. The damaged file is deleted and nothing is installed. |  |  | [`ff_batch10_net_cloud.cpp:661`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_net_cloud.cpp#L661) |
| 13 | Unpack in place | step |  | Run component scripts | The unpacked files are checked too, but the result is not used. The install goes on in either case. |  | `checkDecompressedPacketDamage`<br>`renameTempDirToVersionDir` | [`mqtt_update_mgr.cpp:847`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_update_mgr.cpp#L847) |
| 14 | Run component scripts | step |  | Start script | The library, software and kernel scripts ran. The printer restarts with the new version. | `reboots++` |  | [`update_mgr_w53.cpp:212`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_mgr_w53.cpp#L212) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `step` | Step | The current phase finishes. |
| `restart` | Pull stick, restart | The user removes the stick and power-cycles the printer. |
| `cloud-update` | Update from the cloud | The application finds a newer version on the vendor server. |
| `accept` | Install | The user accepts the update on the touchscreen. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `usb_package` | input | bool | 1 |  | The stick holds a stock package for this model. |
| `usb_script` | input | bool | 0 |  | The stick holds a plain flashforge_init.sh. |
| `exit_code` | input | int | 0 | 0 to 255 | Result of the script from the stick. 0 means success. |
| `update_flag` | internal | bool | 0 |  | The flag that asks the next start to flash the motion boards. |
| `download_ok` | input | bool | 1 |  | The downloaded files match the MD5 sums from the server. |
| `reboots` | output | int | 0 |  | Restarts since the update began. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `The five upgrade paths` |  | verified notes | [`fw-upgrade-mechanisms.md`](../../../../docs/board-notes/fw-upgrade-mechanisms.md) |
| `USB OTA Flash` |  | verified notes | [`FLASHING-AND-RECOVERY.md`](../../../../docs/FLASHING-AND-RECOVERY.md) |
| `UpdateManager::startInstallUpdatePackets` | `0x0015a244` | code | [`mqtt_update_mgr.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_update_mgr.cpp) |
| `UpdateManager::upgradeFirewareToPrinter` | `0x00153a24` | code | [`update_mgr_w53.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_mgr_w53.cpp) |
| `UpdateManager::checkCB` | `0x00158088` | code | [`updatemgr_checkcb_w58.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/updatemgr_checkcb_w58.cpp) |
| `UpdateManager::checkPacketDamage` |  | code | [`ff_batch10_net_cloud.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_net_cloud.cpp) |
| `UpdateManager::checkDecompressedPacketDamage` | `0x0015953c` | code | [`update_mgr_dmg_w54.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_mgr_dmg_w54.cpp) |

## Machines inside this one

- [USB package installer](usb-update-package.md): What the installer inside a stock USB package does. It checks the file list, unpacks four component archives and runs the script of each. The kernel script writes the FAT partition that U-Boot reads; bootloaders and settings are never touched.

## Open questions and notes

- The quoted start script does not show what deletes the Update flag. The model clears it after the flash.
- The cloud path does not flash the motion boards itself. The package with their firmware ships with its own Update file, which the next start would find.
- The checks compare MD5 sums only. No signature is checked on any path.
