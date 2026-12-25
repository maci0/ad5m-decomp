# Calibration run

Generated from [`data/ui/ui-calibration.json`](../../data/ui/ui-calibration.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Touchscreen](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Touchscreen application](ui-overview.md) / [Settings page](ui-settings.md)

Leveling, vibration test and PID tuning run in this order, each only if its box is checked. The page and all navigation buttons stay locked until the results are saved.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-calibration)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (component) | 13 | 28 |  |

![State diagram: Calibration run](../../svg/ui/ui-calibration.svg)

```mermaid
stateDiagram-v2
    state "Check boxes" as s0
    state "Homing" as s1
    state "Moving to the probe start" as s2
    state "Heating the bed" as s3
    state "Heating the nozzle" as s4
    state "Probe offset" as s5
    state "Wiping the nozzle" as s6
    state "Bed mesh" as s7
    state "Vibration test" as s8
    state "PID tuning" as s9
    state "Saving" as s10
    state "Finished" as s11
    state "Probe error" as s12
    [*] --> s0
    s0 --> s0: toggle-level [levelOn]
    s0 --> s0: toggle-level
    s0 --> s0: toggle-vibration [vibrationOn]
    s0 --> s0: toggle-vibration
    s0 --> s0: toggle-pid [pidOn]
    s0 --> s0: toggle-pid
    s0 --> s1: start [levelOn || vibrationOn]
    s0 --> s9: start [pidOn]
    s1 --> s2: step-done [levelOn]
    s1 --> s8: step-done
    s2 --> s3: step-done
    s3 --> s4: temp-reached
    s4 --> s5: temp-reached
    s5 --> s12: step-done [probeFault]
    s5 --> s6: step-done
    s6 --> s7: temp-reached
    s7 --> s8: step-done [vibrationOn]
    s7 --> s9: step-done [pidOn]
    s7 --> s10: step-done
    s8 --> s9: step-done [pidOn]
    s8 --> s10: step-done
    s9 --> s10: step-done
    s10 --> s11: step-done
    s11 --> s1: again [levelOn || vibrationOn]
    s11 --> s9: again [pidOn]
    s12 --> s1: again
    s11 --> s0: stop
    s12 --> s0: stop
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Check boxes |  | initial | The user selects what to calibrate. |  |
| Homing |  | normal | The old bed mesh is cleared and all axes find their reference. |  |
| Moving to the probe start |  | normal | The head travels to X -20, Y 111 and down to Z 5. |  |
| Heating the bed |  | normal | The application waits for the bed to reach 60 degrees. |  |
| Heating the nozzle |  | normal | The application waits for the nozzle to reach 230 degrees. |  |
| Probe offset |  | normal | The command PROBE_CALIBRATE touches the bed. |  |
| Wiping the nozzle |  | normal | The hot nozzle rubs over the rear edge of the plate and cools to 120 degrees. |  |
| Bed mesh |  | normal | The probe measures the grid of points. |  |
| Vibration test |  | normal | The input shaper test runs on X and Y. |  |
| PID tuning |  | normal | The nozzle heater control is tuned. |  |
| Saving |  | normal | SAVE_CONFIG restarts Klipper. The application sleeps 13 seconds and then tries to reconnect every second. |  |
| Finished |  | normal | The results are stored and the buttons work again. |  |
| Probe error |  | normal | A dialog asks the user to check the level probe. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Check boxes | toggle-level | `levelOn` | Check boxes | The leveling box is cleared. | `levelOn = 0` |  | [`ff_batch11_kb_temp.cpp:1067`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1067) |
| 1 | Check boxes | toggle-level |  | Check boxes | The leveling box is checked. | `levelOn = 1` |  | [`ff_batch11_kb_temp.cpp:1070`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1070) |
| 2 | Check boxes | toggle-vibration | `vibrationOn` | Check boxes | The vibration box is cleared. | `vibrationOn = 0` |  | [`ff_batch11_kb_temp.cpp:1085`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1085) |
| 3 | Check boxes | toggle-vibration |  | Check boxes | The vibration box is checked. | `vibrationOn = 1` |  | [`ff_batch11_kb_temp.cpp:1088`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1088) |
| 4 | Check boxes | toggle-pid | `pidOn` | Check boxes | The PID box is cleared. | `pidOn = 0` |  | [`ff_batch11_kb_temp.cpp:1103`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1103) |
| 5 | Check boxes | toggle-pid |  | Check boxes | The PID box is checked. | `pidOn = 1` |  | [`ff_batch11_kb_temp.cpp:1106`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1106) |
| 6 | Check boxes | start | `levelOn \|\| vibrationOn` | Homing | The page locks, the old mesh is cleared and homing starts. | `locked = 1` | `setCalibratonButtonEnable`<br>`BED_MESH_CLEAR`<br>`homeManager` | [`settings_methods_w4.cpp:429`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp#L429) |
| 7 | Check boxes | start | `pidOn` | PID tuning | Only PID is checked, so the run skips homing. | `locked = 1` | `cmdPidCalibration` | [`settings_methods_w4.cpp:420`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp#L420) |
| 8 | Homing | step-done | `levelOn` | Moving to the probe start | Leveling is checked, so the head moves to the probe start. |  | `doZCalibrationShowUI` | [`settings_methods_w4.cpp:443`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp#L443) |
| 9 | Homing | step-done |  | Vibration test | Only the vibration test follows. |  | `preTestShaper` | [`settings_methods_w4.cpp:449`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp#L449) |
| 10 | Moving to the probe start | step-done |  | Heating the bed | The point table is cleared and the bed starts heating. | `bedTarget = 60` | `preAutoCalibration`<br>`setPlatformHeat` | [`autocal_mesh_settings_w53.cpp:50`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/autocal_mesh_settings_w53.cpp#L50) |
| 11 | Heating the bed | temp-reached |  | Heating the nozzle | The bed is warm, so the nozzle heats next. | `nozzleTarget = 230` | `setRightNozzleTemp` | [`autocal_mesh_settings_w53.cpp:55`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/autocal_mesh_settings_w53.cpp#L55) |
| 12 | Heating the nozzle | temp-reached |  | Probe offset | The hot nozzle measures its offset to the probe. |  | `checkLevelPinStatus`<br>`PROBE_CALIBRATE` | [`autocal_mesh_settings_w53.cpp:62`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/autocal_mesh_settings_w53.cpp#L62) |
| 13 | Probe offset | step-done | `probeFault` | Probe error | The probe answered with a fault. The run ends, the heaters go off and the page unlocks. | `bedTarget = 0`<br>`nozzleTarget = 0`<br>`locked = 0` | `sig_doAutoCalibrationMesh` | [`autocal_mesh_settings_w53.cpp:64`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/autocal_mesh_settings_w53.cpp#L64) |
| 14 | Probe offset | step-done |  | Wiping the nozzle | The offset is known. The nozzle wipes itself while its target drops to 120. | `nozzleTarget = 120` | `setRightNozzleTemp` | [`autocal_mesh_settings_w53.cpp:87`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/autocal_mesh_settings_w53.cpp#L87) |
| 15 | Wiping the nozzle | temp-reached |  | Bed mesh | The nozzle is cool enough not to ooze, so the mesh measurement starts. |  | `cmdBedCalibration` | [`autocal_mesh_settings_w53.cpp:101`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/autocal_mesh_settings_w53.cpp#L101) |
| 16 | Bed mesh | step-done | `vibrationOn` | Vibration test | The mesh is stored and the vibration test follows. |  | `preTestShaper`<br>`startTestShaper` | [`settings_w15.cpp:58`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_w15.cpp#L58) |
| 17 | Bed mesh | step-done | `pidOn` | PID tuning | The mesh is stored and PID tuning follows. |  | `cmdPidCalibration` | [`settings_methods_w4.cpp:420`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp#L420) |
| 18 | Bed mesh | step-done |  | Saving | The mesh is stored and nothing else is checked. |  | `startSavePrinter` | [`settings_methods_w4.cpp:461`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp#L461) |
| 19 | Vibration test | step-done | `pidOn` | PID tuning | The vibration test is done and PID tuning follows. |  | `doPidCalibrate` | [`settings_w15.cpp:84`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_w15.cpp#L84) |
| 20 | Vibration test | step-done |  | Saving | The vibration test is done. Saving starts after half a second. |  | `startSavePrinter` | [`settings_w15.cpp:86`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_w15.cpp#L86) |
| 21 | PID tuning | step-done |  | Saving | PID tuning is done. Saving starts after half a second. |  | `startSavePrinter` | [`settings_methods_w4.cpp:413`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp#L413) |
| 22 | Saving | step-done |  | Finished | The connection is back. The chamber light is restored and the page unlocks. | `locked = 0` | `sync`<br>`doSaveCfg` | [`ff_batch11_kb_temp.cpp:1016`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1016) |
| 23 | Finished | again | `levelOn \|\| vibrationOn` | Homing | The page locks and the same selection runs again. | `locked = 1` | `on_start_clicked` | [`settings_ui.cpp:1579`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp#L1579) |
| 24 | Finished | again | `pidOn` | PID tuning | The page locks and PID tuning runs again. | `locked = 1` | `on_start_clicked` | [`settings_ui.cpp:1579`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp#L1579) |
| 25 | Probe error | again |  | Homing | The page locks and the same selection runs again. | `locked = 1` | `on_start_clicked` | [`settings_ui.cpp:1579`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp#L1579) |
| 26 | Finished | stop |  | Check boxes | The check boxes return with leveling and vibration checked. | `levelOn = 1`<br>`vibrationOn = 1`<br>`pidOn = 0` |  | [`ff_batch9_app_o2b.cpp:564`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch9_app_o2b.cpp#L564) |
| 27 | Probe error | stop |  | Check boxes | The check boxes return with leveling and vibration checked. | `levelOn = 1`<br>`vibrationOn = 1`<br>`pidOn = 0` |  | [`ff_batch9_app_o2b.cpp:564`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch9_app_o2b.cpp#L564) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `toggle-level` | Leveling box | Checks or clears the box. |
| `toggle-vibration` | Vibration box | Checks or clears the box. |
| `toggle-pid` | PID box | Checks or clears the box. |
| `start` | Start | The Start button. It is hidden while no box is checked. |
| `step-done` | Step finished | The current motion or command has ended. |
| `temp-reached` | Temperature reached | The heater is at its target. |
| `again` | Again | Runs the calibration once more. |
| `stop` | Finish | Returns to the check boxes. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `levelOn` | internal | bool | 1 |  | Check box for bed leveling. It is set each time the tab opens. |
| `vibrationOn` | internal | bool | 1 |  | Check box for the vibration test. It is set each time the tab opens. |
| `pidOn` | internal | bool | 0 |  | Check box for PID tuning. It is clear when the tab opens. |
| `probeFault` | input | bool | 0 |  | The probe answers "No trigger", "Probe triggered prior to movement" or an error line. |
| `locked` | output | bool | 0 |  | Navigation buttons, tabs and power button are disabled. |
| `bedTarget` | output | int | 0 |  | Bed target in degrees Celsius. |
| `nozzleTarget` | output | int | 0 |  | Nozzle target in degrees Celsius. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `Settings::initSettingCalibrationWidget` | `0x756d8` | code | [`settings_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp) |
| `Settings::on_btnBoxLevel_clicked` | `0x7bae0` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Settings::on_btnBoxVitration_clicked` | `0x7bbd0` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Settings::on_btnBoxPid_clicked` | `0x7bcb4` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Settings::homeFirst` | `0x7d44c` | code | [`settings_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp) |
| `Settings::doZCalibrationShowUI` | `0x7aa70` | code | [`settings_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp) |
| `Settings::preAutoCalibration` | `0x7ac1c` | code | [`ff_batch9_app_o2b.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch9_app_o2b.cpp) |
| `Settings::doAutoCalibrationMesh` | `0x7c678` | code | [`autocal_mesh_settings_w53.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/autocal_mesh_settings_w53.cpp) |
| `Settings::preTestShaper` | `0x7b268` | code | [`settings_w15.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_w15.cpp) |
| `Settings::doStartShaper` | `0x7b610` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Settings::completeTestShaper` | `0x80560` | code | [`settings_w15.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_w15.cpp) |
| `Settings::doStartPidCalibrate` | `0x7d0a8` | code | [`settings_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp) |
| `Settings::completePidCalibrate` | `0x7cf08` | code | [`settings_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp) |
| `Settings::saveCfg` | `0x7acb0` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Settings::doSaveCfg` | `0x7add0` | code | [`settings_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp) |
| `Settings::setCalibratonButtonEnable` | `0x79300` | code | [`ff_batch9_app_o2b.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch9_app_o2b.cpp) |
| `Settings::on_zAutoStop_clicked` | `0x7b234` | code | [`ff_batch9_app_o2b.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch9_app_o2b.cpp) |
| `Settings::on_zAutoAgain_clicked` | `0x7b248` | code | [`settings_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp) |

## Open questions and notes

- on_start_clicked and slot_doAutoCalibrationMesh are not matched. The choice of the next step after Start and after the mesh, and the heaters going off after a probe fault, were read from the call list of the stock binary.
- The heater targets after the mesh are not tracked here.
- A run that hangs in Klipper has no time limit in these functions, and the page has no cancel button while it is locked.
