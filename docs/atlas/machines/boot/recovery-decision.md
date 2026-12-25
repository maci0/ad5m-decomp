# Recovery decision

Generated from [`data/boot/recovery-decision.json`](../../data/boot/recovery-decision.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Boot, system start and recovery](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Boot chain](boot-overview.md)

Which repair fits which symptom. The further the printer still gets through its start, the easier the repair: from a USB stick, through a serial cable, to an eMMC reader or a debug probe. Set the inputs to the tools you have.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/recovery-decision)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (feature) | 13 | 30 |  |

![State diagram: Recovery decision](../../svg/boot/recovery-decision.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Look at the symptom" as s0
    state "Repair from a login" as s1
    state "Stock USB package" as s2
    state "Restore U-Boot settings" as s3
    state "Kernel from USB stick" as s4
    state "USB recovery mode" as s5
    state "eMMC reader" as s6
    state "Flash main board controller" as s7
    state "Listen to print head" as s8
    state "Flash print head controller" as s9
    state "Debug probe" as s10
    state "Repaired" as s11
    state "Beyond this guide" as s12
    [*] --> s0
    s0 --> s1: screen-dead [has_shell]
    s0 --> s2: screen-dead
    s0 --> s3: no-linux [has_serial]
    s0 --> s5: no-linux [has_usb0]
    s0 --> s6: no-linux
    s0 --> s5: silent [has_usb0]
    s0 --> s6: silent
    s0 --> s7: main-board-lost
    s0 --> s8: head-lost
    s1 --> s11: try [works]
    s1 --> s2: try
    s2 --> s11: try [works]
    s2 --> s6: try
    s3 --> s11: try [works]
    s3 --> s4: try
    s4 --> s11: try [works]
    s4 --> s6: try
    s5 --> s11: try [works]
    s5 --> s6: try
    s6 --> s11: try [works]
    s6 --> s12: try
    s7 --> s11: try [works]
    s7 --> s10: try
    s8 --> s9: try [hears_ready && !works]
    s8 --> s11: try [hears_ready]
    s8 --> s10: try
    s9 --> s11: try [works]
    s9 --> s10: try
    s10 --> s11: try [works]
    s10 --> s12: try
    s11 --> [*]
    s12 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Look at the symptom |  | initial | The last sign of life tells how far the start still gets. |  |
| Repair from a login |  | normal | The damaged overlay or add-on is removed, and the printer restarts. |  |
| Stock USB package |  | normal | A stock package on a stick installs clean files before the application starts. | [USB package installer](usb-update-package.md) |
| Restore U-Boot settings |  | normal | At the U-Boot prompt the settings go back to their stock values. |  |
| Kernel from USB stick |  | normal | U-Boot starts a known good kernel from a stick without writing to the eMMC, and then restores the partition. |  |
| USB recovery mode |  | normal | A computer writes boot0 and the boot package through the processor ROM. | [Boot ROM and FEL](boot-rom-select.md) |
| eMMC reader |  | normal | The printer is opened, and a full backup is written with an external reader. This always reaches the data. |  |
| Flash main board controller |  | normal | The controller has a loader in ROM, so a bad image cannot lock it for good. |  |
| Listen to print head |  | normal | After a cold start the print head controller waits in its loader. That alone is not a fault. |  |
| Flash print head controller |  | normal | New firmware goes in through the resident loader of the controller. |  |
| Debug probe |  | normal | A probe on the debug pins writes the controller directly. |  |
| Repaired |  | final | The printer starts normally again. |  |
| Beyond this guide |  | final | The documented repairs did not help. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Look at the symptom | screen-dead | `has_shell` | Repair from a login | Linux runs and lets you in. This is the mildest case. |  |  | [`FLASHING-AND-RECOVERY.md:470`](../../../../docs/FLASHING-AND-RECOVERY.md#L470) |
| 1 | Look at the symptom | screen-dead |  | Stock USB package | Linux runs, so the start script still looks at the USB stick. |  |  | [`FLASHING-AND-RECOVERY.md:482`](../../../../docs/FLASHING-AND-RECOVERY.md#L482) |
| 2 | Look at the symptom | no-linux | `has_serial` | Restore U-Boot settings | The U-Boot prompt can be reached with the serial cable. |  |  | [`FLASHING-AND-RECOVERY.md:500`](../../../../docs/FLASHING-AND-RECOVERY.md#L500) |
| 3 | Look at the symptom | no-linux | `has_usb0` | USB recovery mode | Without a serial cable the prompt is out of reach. The internal USB port still works. |  |  | [`FLASHING-AND-RECOVERY.md:497`](../../../../docs/FLASHING-AND-RECOVERY.md#L497) |
| 4 | Look at the symptom | no-linux |  | eMMC reader | Neither pads nor cable: the printer has to be opened. |  |  | [`FLASHING-AND-RECOVERY.md:497`](../../../../docs/FLASHING-AND-RECOVERY.md#L497) |
| 5 | Look at the symptom | silent | `has_usb0` | USB recovery mode | Boot0, U-Boot or the partition table is damaged. The processor ROM is still there. |  |  | [`FLASHING-AND-RECOVERY.md:541`](../../../../docs/FLASHING-AND-RECOVERY.md#L541) |
| 6 | Look at the symptom | silent |  | eMMC reader | Nothing on the printer can help, so the eMMC is written from outside. |  |  | [`FLASHING-AND-RECOVERY.md:571`](../../../../docs/FLASHING-AND-RECOVERY.md#L571) |
| 7 | Look at the symptom | main-board-lost |  | Flash main board controller | Linux is fine. Only the controller on the main board needs new firmware. |  |  | [`FLASHING-AND-RECOVERY.md:461`](../../../../docs/FLASHING-AND-RECOVERY.md#L461) |
| 8 | Look at the symptom | head-lost |  | Listen to print head | Linux is fine. First find out whether the print head controller only waits. |  |  | [`FLASHING-AND-RECOVERY.md:462`](../../../../docs/FLASHING-AND-RECOVERY.md#L462) |
| 9 | Repair from a login | try | `works` | Repaired | The stock application from the program folder is used again. |  |  | [`FLASHING-AND-RECOVERY.md:480`](../../../../docs/FLASHING-AND-RECOVERY.md#L480) |
| 10 | Repair from a login | try |  | Stock USB package | The damage is larger than one file. |  |  | [`FLASHING-AND-RECOVERY.md:482`](../../../../docs/FLASHING-AND-RECOVERY.md#L482) |
| 11 | Stock USB package | try | `works` | Repaired | The package replaced the damaged files. |  |  | [`FLASHING-AND-RECOVERY.md:484`](../../../../docs/FLASHING-AND-RECOVERY.md#L484) |
| 12 | Stock USB package | try |  | eMMC reader | The root file system itself is damaged and has to be written from outside. |  |  | [`FLASHING-AND-RECOVERY.md:488`](../../../../docs/FLASHING-AND-RECOVERY.md#L488) |
| 13 | Restore U-Boot settings | try | `works` | Repaired | The settings are saved, and the next start finds the kernel. |  |  | [`FLASHING-AND-RECOVERY.md:508`](../../../../docs/FLASHING-AND-RECOVERY.md#L508) |
| 14 | Restore U-Boot settings | try |  | Kernel from USB stick | The settings were not the cause, so the kernel files are next. |  |  | [`FLASHING-AND-RECOVERY.md:512`](../../../../docs/FLASHING-AND-RECOVERY.md#L512) |
| 15 | Kernel from USB stick | try | `works` | Repaired | The first partition is written with a clean image. |  |  | [`FLASHING-AND-RECOVERY.md:528`](../../../../docs/FLASHING-AND-RECOVERY.md#L528) |
| 16 | Kernel from USB stick | try |  | eMMC reader | Kernel and settings are good, so the fault lies in the root file system. |  |  | [`FLASHING-AND-RECOVERY.md:488`](../../../../docs/FLASHING-AND-RECOVERY.md#L488) |
| 17 | USB recovery mode | try | `works` | Repaired | Both copies of boot0 and of the boot package are written. |  |  | [`FLASHING-AND-RECOVERY.md:554`](../../../../docs/FLASHING-AND-RECOVERY.md#L554) |
| 18 | USB recovery mode | try |  | eMMC reader | The direct way did not work. A full image from outside replaces everything. |  |  | [`FLASHING-AND-RECOVERY.md:573`](../../../../docs/FLASHING-AND-RECOVERY.md#L573) |
| 19 | eMMC reader | try | `works` | Repaired | The backup is on the eMMC. User data from after the backup is lost. |  |  | [`FLASHING-AND-RECOVERY.md:581`](../../../../docs/FLASHING-AND-RECOVERY.md#L581) |
| 20 | eMMC reader | try |  | Beyond this guide | A good image does not start either, so the firmware is not the cause. |  |  | [`FLASHING-AND-RECOVERY.md:589`](../../../../docs/FLASHING-AND-RECOVERY.md#L589) |
| 21 | Flash main board controller | try | `works` | Repaired | The controller answers again. |  |  | [`FLASHING-AND-RECOVERY.md:599`](../../../../docs/FLASHING-AND-RECOVERY.md#L599) |
| 22 | Flash main board controller | try |  | Debug probe | The serial line or the reset pins are damaged. |  |  | [`FLASHING-AND-RECOVERY.md:606`](../../../../docs/FLASHING-AND-RECOVERY.md#L606) |
| 23 | Listen to print head | try | `hears_ready && !works` | Flash print head controller | The loader answers, but the program behind it does not start. |  |  | [`FLASHING-AND-RECOVERY.md:625`](../../../../docs/FLASHING-AND-RECOVERY.md#L625) |
| 24 | Listen to print head | try | `hears_ready` | Repaired | One letter sent to the loader starts the program. Nothing was broken. |  |  | [`FLASHING-AND-RECOVERY.md:624`](../../../../docs/FLASHING-AND-RECOVERY.md#L624) |
| 25 | Listen to print head | try |  | Debug probe | The loader is gone, and no serial method is left. |  |  | [`FLASHING-AND-RECOVERY.md:632`](../../../../docs/FLASHING-AND-RECOVERY.md#L632) |
| 26 | Flash print head controller | try | `works` | Repaired | The new program runs, and the loader was not touched. |  |  | [`FLASHING-AND-RECOVERY.md:629`](../../../../docs/FLASHING-AND-RECOVERY.md#L629) |
| 27 | Flash print head controller | try |  | Debug probe | The loader does not accept the file. |  |  | [`FLASHING-AND-RECOVERY.md:633`](../../../../docs/FLASHING-AND-RECOVERY.md#L633) |
| 28 | Debug probe | try | `works` | Repaired | Loader and program are written through the debug pins. |  |  | [`FLASHING-AND-RECOVERY.md:639`](../../../../docs/FLASHING-AND-RECOVERY.md#L639) |
| 29 | Debug probe | try |  | Beyond this guide | The controller cannot be reached at all, so the board itself is suspect. |  |  | [`FLASHING-AND-RECOVERY.md:633`](../../../../docs/FLASHING-AND-RECOVERY.md#L633) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `screen-dead` | Splash, no working screen | Linux is up, but the application crashes, loops or never appears. |
| `no-linux` | Linux never starts | U-Boot still writes to the serial port, and then the boot stops. |
| `silent` | Completely silent | Black screen and nothing on the serial port, or an error from boot0. |
| `main-board-lost` | Main board not found | Klipper cannot connect to the controller on the main board. |
| `head-lost` | Print head not found | Klipper cannot connect to the controller in the print head. |
| `try` | Try the repair | The repair of the current state is carried out. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `has_shell` | input | bool | 1 |  | A login over the network or the serial port works. |
| `has_serial` | input | bool | 0 |  | A serial adapter is soldered to the internal console pads. |
| `has_usb0` | input | bool | 0 |  | A USB cable is soldered to the internal USB0 pads. |
| `hears_ready` | input | bool | 1 |  | The print head controller sends the word Ready on its serial line. |
| `works` | input | bool | 1 |  | The repair that is tried next solves the problem. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `Quick Triage Table` |  | verified notes | [`FLASHING-AND-RECOVERY.md`](../../../../docs/FLASHING-AND-RECOVERY.md) |
| `Unbrick & Recovery Playbook` |  | verified notes | [`FLASHING-AND-RECOVERY.md`](../../../../docs/FLASHING-AND-RECOVERY.md) |
| `Brick-Safety Boundary` |  | verified notes | [`partition-map.md`](../../../../docs/board-notes/partition-map.md) |

## Open questions and notes

- The guide lists the repairs side by side. The order from mild to heavy follows its text; the steps after a failed repair are a reading aid.
- No step of the guide has been confirmed on hardware with images built from this repository.
