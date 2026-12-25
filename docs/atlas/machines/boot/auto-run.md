# Printer start script

Generated from [`data/boot/auto-run.json`](../../data/boot/auto-run.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Boot, system start and recovery](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Boot chain](boot-overview.md) / [Linux init](linux-init.md)

The open replacement for the stock start script. It mounts the data partition, loads the Wi-Fi driver, looks for a rescue file on a USB stick, flashes the motion boards if asked, and then starts Klipper and the supervisor.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/auto-run)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (component) | 12 | 20 |  |

![State diagram: Printer start script](../../svg/boot/auto-run.svg)

```mermaid
stateDiagram-v2
    state "Mount data" as s0
    state "Load Wi-Fi driver" as s1
    state "Search USB stick" as s2
    state "Check archive" as s3
    state "Unpack" as s4
    state "Run installer" as s5
    state "Plain script too?" as s6
    state "Run plain script" as s7
    state "Motion board update?" as s8
    state "Flash motion boards" as s9
    state "Start Klipper" as s10
    state "Supervisor runs" as s11
    [*] --> s0
    s0 --> s1: step
    s1 --> s2: step
    s2 --> s3: step [position == stick_at && has_package]
    s2 --> s7: step [position == stick_at && has_script]
    s2 --> s8: step [position == stick_at]
    s2 --> s2: step [position ＜ 5]
    s2 --> s8: step
    s3 --> s4: step [package_safe]
    s3 --> s8: step
    s4 --> s5: step [unpack_ok]
    s4 --> s6: step
    s5 --> s6: step
    s6 --> s7: [has_script]
    s6 --> s8
    s7 --> s8: step
    s8 --> s9: step [update_flag]
    s8 --> s10: step
    s9 --> s10: step [flash_ok]
    s9 --> s10: step
    s10 --> s11: step
    s11 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Mount data |  | initial | The data partition is checked and mounted. Errors are ignored so that the start can go on. |  |
| Load Wi-Fi driver |  | normal | The kernel module of the Wi-Fi chip is loaded. |  |
| Search USB stick |  | normal | The first four partitions of the stick are tried, then the whole stick. |  |
| Check archive |  | normal | The file list of the archive is searched for unsafe entries before anything is unpacked. |  |
| Unpack |  | normal | The archive is unpacked on the data partition. |  |
| Run installer |  | normal | The script from the archive runs with full rights. |  |
| Plain script too? |  | choice | The stick is still mounted, and a plain script on it is looked for as well. |  |
| Run plain script |  | normal | The script runs directly from the stick. |  |
| Motion board update? |  | normal | The script looks for an Update flag in the folders that hold the motion board firmware. |  |
| Flash motion boards |  | normal | The flash script that came with the motion board firmware runs. |  |
| Start Klipper |  | normal | The Klipper host process starts in the background. |  |
| Supervisor runs |  | final | The script has replaced itself with the supervisor of the touchscreen application. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Mount data | step |  | Load Wi-Fi driver | User files, logs and the application overlay become available. |  |  | [`auto_run.sh:26`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L26) |
| 1 | Load Wi-Fi driver | step |  | Search USB stick | The driver is loaded if its file exists. | `position = 1` |  | [`auto_run.sh:44`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L44) |
| 2 | Search USB stick | step | `position == stick_at && has_package` | Check archive | A package is on the stick. The folder of an earlier update is deleted first. |  |  | [`auto_run.sh:60`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L60) |
| 3 | Search USB stick | step | `position == stick_at && has_script` | Run plain script | The stick holds only a plain script. |  |  | [`auto_run.sh:81`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L81) |
| 4 | Search USB stick | step | `position == stick_at` | Motion board update? | The stick holds nothing of interest. No other device is tried after it. |  |  | [`auto_run.sh:87`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L87) |
| 5 | Search USB stick | step | `position < 5` | Search USB stick | This device name does not exist, and the next one is tried. | `position++` |  | [`auto_run.sh:52`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L52) |
| 6 | Search USB stick | step |  | Motion board update? | No stick is present. |  |  | [`auto_run.sh:88`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L88) |
| 7 | Check archive | step | `package_safe` | Unpack | The file list is clean. |  |  | [`auto_run.sh:70`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L70) |
| 8 | Check archive | step |  | Motion board update? | The archive is refused with a message, and the stick is unmounted. A plain script on the same stick is then not run either. |  |  | [`auto_run.sh:67`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L67) |
| 9 | Unpack | step | `unpack_ok` | Run installer | The archive is on the data partition and its script is started. |  |  | [`auto_run.sh:73`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L73) |
| 10 | Unpack | step |  | Plain script too? | Unpacking failed, so the script from the archive is not run. |  |  | [`auto_run.sh:77`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L77) |
| 11 | Run installer | step |  | Plain script too? | The installer ended. Its result is not checked. |  |  | [`auto_run.sh:74`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L74) |
| 12 | Plain script too? | automatic | `has_script` | Run plain script | The plain script runs as a second hook. |  |  | [`auto_run.sh:82`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L82) |
| 13 | Plain script too? | automatic |  | Motion board update? | The stick is unmounted and the start goes on. |  |  | [`auto_run.sh:86`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L86) |
| 14 | Run plain script | step |  | Motion board update? | The script ended, and the stick is unmounted. |  |  | [`auto_run.sh:83`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L83) |
| 15 | Motion board update? | step | `update_flag` | Flash motion boards | The flag is there, so the flash script starts. |  |  | [`auto_run.sh:100`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L100) |
| 16 | Motion board update? | step |  | Start Klipper | There is no flag, so nothing is flashed. |  |  | [`auto_run.sh:109`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L109) |
| 17 | Flash motion boards | step | `flash_ok` | Start Klipper | The flag is deleted only because the script succeeded. | `update_flag = 0` |  | [`auto_run.sh:103`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L103) |
| 18 | Flash motion boards | step |  | Start Klipper | The flag stays, and the next start tries again. |  |  | [`auto_run.sh:103`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L103) |
| 19 | Start Klipper | step |  | Supervisor runs | The start is complete. |  |  | [`auto_run.sh:114`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh#L114) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `step` | Step | The current part of the script finishes. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `stick_at` | input | int | 1 | 0 to 5 | Position of the stick in the search order of five device names. 0 means that no stick is plugged in. |
| `has_package` | input | bool | 1 |  | The stick holds a file named Adventurer5M*.tgz. |
| `has_script` | input | bool | 0 |  | The stick holds a plain flashforge_init.sh. |
| `package_safe` | input | bool | 1 |  | The archive has no absolute paths, parent paths, links or device files. |
| `unpack_ok` | input | bool | 1 |  | The archive unpacks without an error. |
| `update_flag` | input | bool | 0 |  | The Update flag file for the motion boards exists. |
| `flash_ok` | input | bool | 1 |  | The flash script for the motion boards reports success. |
| `position` | internal | int | 0 |  | Device name being tried. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `run_usb_recovery` |  | code | [`auto_run.sh`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh) |
| `ctrl_dir` |  | code | [`auto_run.sh`](../../../../br-external/board/ad5m/stock/rootfs-overlay/opt/auto_run.sh) |
| `Script & Config Diffs` |  | verified notes | [`stock-p6-rootfs-manifest.md`](../../../../docs/board-notes/stock-p6-rootfs-manifest.md) |

## Open questions and notes

- The stock script differs in three places: a successful installer makes it sleep instead of continuing, it reboots after it has flashed the motion boards, and it leaves the start of Klipper to the touchscreen application.
- Several folders may hold an Update flag. The script handles each of them, while the model shows one.
