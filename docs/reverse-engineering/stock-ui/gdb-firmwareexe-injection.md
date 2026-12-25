# gdb on the AD5M: live symbol injection into `firmwareExe`

Verified live on `root@192.168.0.158` using GNU gdb 7.10.1 (`/usr/bin/gdb`, present on host and forge-x chroot).

## Mechanism
`/opt/PROGRAM/software/5.1.4/firmwareExe` is unstripped, exporting Itanium-mangled C++ methods and static singleton pointers (`instMainWindow`, `instSettings`, …). forge-x attaches gdb to the live process to call UI methods directly from shell scripts:

```sh
pid=$(ps | grep "[f]irmwareExe -1" | awk '{print $1}')   # -1 & [f]: avoid helpers/gdb
gdb -q -batch \
  -ex "set auto-solib-add off" \
  -ex "attach $pid" \
  -ex "call (RET) MANGLED(INSTANCE_PTR, args...)" \
  -ex "detach" -ex "quit"
```

- Instance pointers (`this`): `_ZN10MainWindow14instMainWindowE`, `_ZN8Settings12instSettingsE`, `_ZN12CancelDialog16instCancelDialogE`, `_ZN19CompletePrintDialog23instCompletePrintDialogE`, `_ZN6Config11getInstanceEv()` / `_ZN6Config17m_singletonConfigE`.
- Example mangled method: `_ZN10MainWindow11closeCameraEv` = `MainWindow::closeCamera()`.

## forge-x usage
- `.shell/restart_klipper.sh`: `MainWindow::on_settings_clicked()` → `Settings::saveCfg()` (saves config + restarts Klipper) → `MainWindow::on_home_clicked()`; falls back to `zmoon.sh restart_klipper` if `firmwareExe` is absent; `--hard` kills `klippy.py` and runs `/opt/klipper/start.sh`.
- `.shell/close_dialogs.sh`: dismisses stuck dialogs (`CancelDialog::setStateClear()`, `CompletePrintDialog::…`).

## Control-panel camera toggle
`firmwareExe` (`MainWindow`/`CameraControl`/`InputCamera`) holds `/dev/video0` independently of forge-x `S98camera` (`mjpg_streamer` on `:8080`). To release `/dev/video0`:
```sh
pid=$(ps | grep "[f]irmwareExe -1" | awk '{print $1}')
gdb -q -batch -ex "set auto-solib-add off" -ex "attach $pid" \
  -ex "call (void) _ZN10MainWindow11closeCameraEv(_ZN10MainWindow14instMainWindowE)" \
  -ex "detach" -ex "quit"
```
To turn the camera on, call `_ZN10MainWindow10openCameraEv`.
Pitfall: `MainWindow::doSetCameraStatus(bool)` (`_ZN10MainWindow17doSetCameraStatusEb`) no-ops if `Config::getCameraStatus` already matches. A panel-started live preview leaves that flag `0`, so call `closeCamera()`/`openCamera()` directly.

## Other usage and safety
- VE bring-up: `lab/venc/` and `lab/venc-scratch/` set a breakpoint on `rc_init_frame` to patch float fields (`set *(float*)($r0+4)=15.0`) and bypass divide-by-zero (`lab/venc/README.md`).
- **Safety:** Attaching pauses the UI. Always use `-batch`, `set auto-solib-add off`, and prompt `detach`. Calls execute on the attached thread; restrict to simple self-contained methods.
