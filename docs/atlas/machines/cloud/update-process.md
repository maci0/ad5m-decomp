# Firmware update

Generated from [`data/cloud/update-process.json`](../../data/cloud/update-process.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Cloud services](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Cloud services](cloud-overview.md)

UpdateManager checks for new packages, downloads them, compares MD5 sums and runs an install script per package. Two error paths leave it waiting for good until the application restarts.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/update-process)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 10 | 19 | `m_process` |

![State diagram: Firmware update](../../svg/cloud/update-process.svg)

```mermaid
stateDiagram-v2
    state "Idle or checking" as s0
    state "Prepare download" as s1
    state "Download not started" as s2
    state "Waiting for download" as s3
    state "Ready to install" as s4
    state "Download error" as s5
    state "Unpacking" as s6
    state "Upgrading" as s7
    state "Done" as s8
    state "Up to date" as s9
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: check [checkDue && !serverAnswers]
    s0 --> s9: check [checkDue && packages == 0]
    s0 --> s1: check [checkDue]
    s1 --> s4: [onDisk]
    s1 --> s3: [startOk]
    s1 --> s2
    s3 --> s5: download-ended [!downloadOk]
    s3 --> s4: download-ended [md5Ok]
    s3 --> s3: download-ended
    s4 --> s6: install
    s6 --> s7: unpacked [!filesOk]
    s6 --> s7: unpacked
    s7 --> s8: scripts-ended
    s9 --> s0: dialog-opened [networkUp]
    s5 --> s0: dialog-opened [networkUp]
    any_state --> any_state: dialog-opened
    s9 --> s0: timer
    s5 --> s0: timer
    any_state --> any_state: timer
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Idle or checking | `0` | initial | No result is known yet. The dialog shows that it is checking. |  |
| Prepare download | `1` | choice | The package list is known. Packages that are already on the printer are skipped. |  |
| Download not started | `1` | normal | The download could not be started. The dialog keeps showing a download. |  |
| Waiting for download | `2` | normal | The download thread is fetching the packages. |  |
| Ready to install | `3` | normal | All packages are on the printer. The dialog offers the update. |  |
| Download error | `4` | normal | The dialog reports a failed update and offers a retry. |  |
| Unpacking | `5` | normal | The archives are unpacked into temporary folders. |  |
| Upgrading | `6` | normal | The settings are copied and the install scripts run. |  |
| Done | `7` | final | The dialog asks the user to restart the printer. |  |
| Up to date | `8` | normal | The server offers nothing newer. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle or checking | check | `checkDue && !serverAnswers` | Idle or checking | The server did not answer. The thread tries again after two seconds, without a limit. |  |  | [`check_update_pthread_w46.cpp:31`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/check_update_pthread_w46.cpp#L31) |
| 1 | Idle or checking | check | `checkDue && packages == 0` | Up to date | The printer already has the newest firmware. | `checkDue = 0` |  | [`updatemgr_checkcb_w58.cpp:165`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/updatemgr_checkcb_w58.cpp#L165) |
| 2 | Idle or checking | check | `checkDue` | Prepare download | New packages exist. The download starts without a question to the user. | `checkDue = 0` |  | [`updatemgr_checkcb_w58.cpp:163`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/updatemgr_checkcb_w58.cpp#L163) |
| 3 | Prepare download | automatic | `onDisk` | Ready to install | Every package is already on the printer from an earlier download. |  |  | [`update_mgr_dl_w55.cpp:195`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_mgr_dl_w55.cpp#L195) |
| 4 | Prepare download | automatic | `startOk` | Waiting for download | The download thread is running. |  |  | [`update_mgr_dl_w55.cpp:207`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_mgr_dl_w55.cpp#L207) |
| 5 | Prepare download | automatic |  | Download not started | Starting the download failed. The status stays at downloading, and nothing tries again. |  |  | [`update_mgr_dl_w55.cpp:205`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_mgr_dl_w55.cpp#L205) |
| 6 | Waiting for download | download-ended | `!downloadOk` | Download error | The download failed. |  |  | [`update_manager.cpp:184`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_manager.cpp#L184) |
| 7 | Waiting for download | download-ended | `md5Ok` | Ready to install | All archives match their MD5 sums and the user is told about the update. |  |  | [`update_manager.cpp:189`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_manager.cpp#L189) |
| 8 | Waiting for download | download-ended |  | Waiting for download | A damaged archive is deleted. The status does not change, so the dialog keeps waiting. |  |  | [`update_manager.cpp:188`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_manager.cpp#L188) |
| 9 | Ready to install | install |  | Unpacking | The dialog shows that the update is being installed and the archives are unpacked. |  |  | [`mqtt_update_mgr.cpp:846`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_update_mgr.cpp#L846) |
| 10 | Unpacking | unpacked | `!filesOk` | Upgrading | A file does not match its MD5 sum. The result of the check is thrown away and the update goes on. | `badFiles = 1` |  | [`mqtt_update_mgr.cpp:847`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_update_mgr.cpp#L847) |
| 11 | Unpacking | unpacked |  | Upgrading | The files are fine. The folders get their final names and the scripts start. |  |  | [`mqtt_update_mgr.cpp:849`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_update_mgr.cpp#L849) |
| 12 | Upgrading | scripts-ended |  | Done | The result of the scripts is not checked. The update is reported as successful. |  |  | [`update_mgr_w53.cpp:225`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_mgr_w53.cpp#L225) |
| 13 | Up to date | dialog-opened | `networkUp` | Idle or checking | Opening the dialog starts a new check. | `checkDue = 1` |  | [`ff_batch8_ui_dialogs.cpp:634`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L634) |
| 14 | Download error | dialog-opened | `networkUp` | Idle or checking | Opening the dialog starts a new check. | `checkDue = 1` |  | [`ff_batch8_ui_dialogs.cpp:634`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L634) |
| 15 | any state | dialog-opened |  | same state | The dialog shows the current state. It starts no new check. |  |  | [`ff_batch8_ui_dialogs.cpp:632`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp#L632) |
| 16 | Up to date | timer |  | Idle or checking | After about 36 hours the printer checks again by itself. | `checkDue = 1` |  | [`check_update_pthread_w46.cpp:45`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/check_update_pthread_w46.cpp#L45) |
| 17 | Download error | timer |  | Idle or checking | After about 36 hours the printer checks again by itself. | `checkDue = 1` |  | [`check_update_pthread_w46.cpp:45`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/check_update_pthread_w46.cpp#L45) |
| 18 | any state | timer |  | same state | The timer has no effect in this state. |  |  | [`check_update_pthread_w46.cpp:43`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/check_update_pthread_w46.cpp#L43) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `check` | Check thread runs | The check thread wakes up, normally every three seconds. |
| `download-ended` | Download ended | The download thread reports its result. |
| `install` | Install | The user presses the update button. |
| `unpacked` | Unpacked | All archives are unpacked into temporary folders. |
| `scripts-ended` | Scripts ended | The install scripts of the packages have run. |
| `dialog-opened` | Dialog opened | The user opens the update dialog. |
| `timer` | 36 h | The check thread counted down 43200 rounds of three seconds. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `checkDue` | internal | bool | 1 |  | The check thread must ask the server. |
| `serverAnswers` | input | bool | 1 |  | The update server answered the check. |
| `packages` | input | int | 1 | 0 to 4 | Packages offered by the server. |
| `onDisk` | input | bool | 0 |  | All offered packages are already on the printer with the right MD5 sum. |
| `startOk` | input | bool | 1 |  | The download could be started. |
| `downloadOk` | input | bool | 1 |  | The download finished without an error code. |
| `md5Ok` | input | bool | 1 |  | The MD5 sums of the downloaded archives match. |
| `filesOk` | input | bool | 1 |  | The MD5 sums of the unpacked files match. |
| `networkUp` | input | bool | 1 |  | The printer has a network address. |
| `badFiles` | output | bool | 0 |  | Files with a wrong MD5 sum were installed. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `checkUpdatePthread` | `0x154c50` | code | [`check_update_pthread_w46.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/check_update_pthread_w46.cpp) |
| `UpdateManager::checkCB` | `0x158088` | code | [`updatemgr_checkcb_w58.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/updatemgr_checkcb_w58.cpp) |
| `UpdateManager::downloadLatestVersion` | `0x156700` | code | [`update_mgr_dl_w55.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_mgr_dl_w55.cpp) |
| `UpdateManager::downloadFinishedCB` | `0x159138` | code | [`update_manager.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_manager.cpp) |
| `UpdateManager::startInstallUpdatePackets` | `0x15a244` | code | [`mqtt_update_mgr.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/mqtt_update_mgr.cpp) |
| `UpdateManager::upgradeFirewareToPrinter` | `0x153a24` | code | [`update_mgr_w53.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_mgr_w53.cpp) |
| `UpdateMainDialog::showCheckProgress` | `0x183284` | code | [`ff_batch8_ui_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch8_ui_dialogs.cpp) |
| `UpdateManager::UpdateManager` | `0x155a88` | code | [`update_mgr_w53.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_mgr_w53.cpp) |
| `UpdateManager::checkUpdateFromUpdateSever` | `0x152de0` | code | [`ff_batch9_final_o2.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch9_final_o2.cpp) |
| `UpdateManager::startCheckUpdatePthread` | `0x154f7c` | code | [`update_manager.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_manager.cpp) |
| `UpdateManager::downloadProgressCB` | `0x154d64` | code | [`update_manager.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_manager.cpp) |
| `UpdateManager::decompressPacketToTempDir` | `0x152f14` | code | [`update_mgr_w22.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_mgr_w22.cpp) |
| `UpdateManager::checkDecompressedPacketDamage` | `0x15953c` | code | [`update_mgr_dmg_w54.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_mgr_dmg_w54.cpp) |
| `UpdateManager::renameTempDirToVersionDir` | `0x1534e8` | code | [`update_mgr_w21.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_mgr_w21.cpp) |
| `UpdateManager::checkPacketDamage` | `0x156640` | code | [`ff_batch10_net_cloud.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_net_cloud.cpp) |
| `UpdateManager::checkAllPacketDamage` | `0x158ec8` | code | [`ff_batch10_net_cloud.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch10_net_cloud.cpp) |
| `UpdateMainDialog::on_btnUpdate_clicked` | `0x1823dc` | code | [`ff_batch11_dialogs.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_dialogs.cpp) |
| `UpdateMainDialog::updateProcess` | `0x1826e0` | code | [`update_dialog_w53.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/update_dialog_w53.cpp) |
| `Update path` |  | verified notes | [`firmwareexe-ota-update.md`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-ota-update.md) |

## Findings

- The MD5 check of the unpacked files has no effect.
- If the download cannot start, or a downloaded archive is damaged, neither the timer nor the dialog starts a new check.
- Packages are not signed. MD5 sums that travel with the package are the only check.

## Open questions and notes

- The matched code names errorOccured as the callback for a finished download. That name cannot be confirmed from the comparison, and downloadFinishedCB has the same parameters. The simulator uses downloadFinishedCB.
- The 36 hours are 43200 rounds of three seconds and leave out the time spent in the checks.
