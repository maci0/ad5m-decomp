# Settings page

Generated from [`data/ui/ui-settings.json`](../../data/ui/ui-settings.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Touchscreen](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Touchscreen application](ui-overview.md)

The settings page has six tabs. The network tab holds one of five panels at a time, and the two filter switches exclude each other. Closing the page switches the heaters off when no print is running.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-settings)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (feature) | 7 | 24 | `tabWidget index` |

![State diagram: Settings page](../../svg/ui/ui-settings.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Move" as s0
    state "Network" as s1
    state "Cloud" as s2
    state "Calibration" as s3
    state "Camera" as s4
    state "Filter" as s5
    state "Page closed" as s6
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: tab-manual
    any_state --> s1: tab-network
    any_state --> s2: tab-cloud [flashCloudOn]
    any_state --> s2: tab-cloud [polarCloudOn]
    any_state --> s2: tab-cloud
    any_state --> s3: tab-calibration
    any_state --> s4: tab-camera
    any_state --> s5: tab-filter
    s1 --> s1: tap-wifi
    s1 --> s1: tap-ethernet
    s1 --> s1: tap-hotspot
    s1 --> s1: tap-static
    s1 --> s1: tap-mode
    s2 --> s2: tap-flashcloud
    s2 --> s2: tap-printeros
    s4 --> s4: tap-camera [cameraBusy]
    s4 --> s4: tap-camera [cameraOn]
    s4 --> s4: tap-camera
    s5 --> s5: tap-internal [filterMode == 1]
    s5 --> s5: tap-internal
    s5 --> s5: tap-external [filterMode == 2]
    s5 --> s5: tap-external
    any_state --> s6: leave [!printing]
    any_state --> s6: leave
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Move | `0` | initial | The tab has axis buttons, step sizes and homing. | [Manual axis moves](ui-jog.md) |
| Network | `1` | normal | The tab has buttons for five connection panels. |  |
| Cloud | `2` | normal | The tab has the account pages of two cloud services. |  |
| Calibration | `3` | normal | The tab has check boxes for leveling, vibration test and PID tuning. | [Calibration run](ui-calibration.md) |
| Camera | `4` | normal | The tab has switches for camera and time-lapse, and the pictures and videos. | [Pictures and videos](ui-camera-gallery.md) |
| Filter | `5` | normal | The tab has two switches for the air filter loop. |  |
| Page closed |  | final | The page object is gone. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | tab-manual |  | Move | Only the camera tab mark is cleared. |  |  | [`ff_batch11_kb_temp.cpp:813`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L813) |
| 1 | any state | tab-network |  | Network | Only the camera tab mark is cleared. No panel opens by itself here. |  |  | [`ff_batch11_kb_temp.cpp:816`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L816) |
| 2 | any state | tab-cloud | `flashCloudOn` | Cloud | FlashCloud is on, so its panel opens. | `cloudPanel = 1` | `on_btnFlashCloud_clicked` | [`settings_ui.cpp:1512`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp#L1512) |
| 3 | any state | tab-cloud | `polarCloudOn` | Cloud | Only the second service is on, so its panel opens. | `cloudPanel = 2` | `on_btnPrinterOs_clicked` | [`settings_ui.cpp:1514`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp#L1514) |
| 4 | any state | tab-cloud |  | Cloud | No service is on, so no panel opens. |  | `initSettingCloudWidget` | [`ff_batch11_kb_temp.cpp:819`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L819) |
| 5 | any state | tab-calibration |  | Calibration | The calibration view returns to its start: leveling and vibration checked, PID not. |  | `initSettingCalibrationWidget` | [`ff_batch11_kb_temp.cpp:822`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L822) |
| 6 | any state | tab-camera |  | Camera | The switches are set from the running camera and the stored video setting. |  | `initSettingCameraWidget` | [`ff_batch11_kb_temp.cpp:825`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L825) |
| 7 | any state | tab-filter |  | Filter | The two switches are set from the settings file. |  | `initSettingFilterWidget` | [`ff_batch11_kb_temp.cpp:828`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L828) |
| 8 | Network | tap-wifi |  | Network | The four other panels close and the Wi-Fi panel is created if it does not exist yet. | `panel = 1` |  | [`settings_ui.cpp:1402`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp#L1402) |
| 9 | Network | tap-ethernet |  | Network | The four other panels close and the Ethernet panel is created if it does not exist yet. | `panel = 2` |  | [`settings_ui.cpp:1424`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp#L1424) |
| 10 | Network | tap-hotspot |  | Network | The four other panels close and the hotspot panel is created if it does not exist yet. | `panel = 3` |  | [`settings_ui.cpp:1439`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp#L1439) |
| 11 | Network | tap-static |  | Network | The four other panels close and the static address panel is created if it does not exist yet. | `panel = 4` |  | [`settings_ui.cpp:1454`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp#L1454) |
| 12 | Network | tap-mode |  | Network | The four other panels close and the network mode panel is created if it does not exist yet. | `panel = 5` |  | [`settings_ui.cpp:1534`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp#L1534) |
| 13 | Cloud | tap-flashcloud |  | Cloud | The other cloud panel closes and the FlashCloud panel opens. | `cloudPanel = 1` |  | [`settings_ui.cpp:1483`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp#L1483) |
| 14 | Cloud | tap-printeros |  | Cloud | The FlashCloud panel closes and the PrinterOs panel opens. | `cloudPanel = 2` |  | [`settings_ui.cpp:1498`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp#L1498) |
| 15 | Camera | tap-camera | `cameraBusy` | Camera | The last camera operation is not finished, so the tap is dropped. |  |  | [`tu_settings_w66.cpp:1112`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_settings_w66.cpp#L1112) |
| 16 | Camera | tap-camera | `cameraOn` | Camera | The camera stops. The time-lapse video setting is switched off with it. | `cameraOn = 0` | `closeCamera`<br>`setCameraVideoStatus` | [`tu_settings_w66.cpp:1123`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_settings_w66.cpp#L1123) |
| 17 | Camera | tap-camera |  | Camera | The camera starts. A wait dialog covers the page for two seconds. | `cameraOn = 1` | `openCamera` | [`tu_settings_w66.cpp:1133`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_settings_w66.cpp#L1133) |
| 18 | Filter | tap-internal | `filterMode == 1` | Filter | The loop fan stops. | `filterMode = 0` | `closeLoopFan` | [`ff_batch11_kb_temp.cpp:1032`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1032) |
| 19 | Filter | tap-internal |  | Filter | The internal loop starts and the external switch goes off. | `filterMode = 1` | `openInternalLoopFan` | [`ff_batch11_kb_temp.cpp:1040`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1040) |
| 20 | Filter | tap-external | `filterMode == 2` | Filter | The loop fan stops. | `filterMode = 0` | `closeLoopFan` | [`ff_batch11_kb_temp.cpp:1049`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1049) |
| 21 | Filter | tap-external |  | Filter | The external loop starts and the internal switch goes off. | `filterMode = 2` | `openExternalLoopFan` | [`ff_batch11_kb_temp.cpp:1057`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp#L1057) |
| 22 | any state | leave | `!printing` | Page closed | No print is running, so closing the page sets nozzle and bed targets to 0. | `heatersCut = 1` | `setNozzleHeat 0`<br>`setPlatformHeat 0` | [`settings_methods_w4.cpp:398`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp#L398) |
| 23 | any state | leave |  | Page closed | A print is running, so the heaters are left alone. |  |  | [`settings_methods_w4.cpp:405`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp#L405) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `tab-manual` | Move tab | Tab 0, manual axis moves. |
| `tab-network` | Network tab | Tab 1 of the settings page. |
| `tab-cloud` | Cloud tab | Tab 2 of the settings page. |
| `tab-calibration` | Calibration tab | Tab 3 of the settings page. |
| `tab-camera` | Camera tab | Tab 4 of the settings page. |
| `tab-filter` | Filter tab | Tab 5 of the settings page. |
| `tap-wifi` | Wi-Fi | Network panel button. |
| `tap-ethernet` | Ethernet | Network panel button. |
| `tap-hotspot` | Hotspot | Network panel button. |
| `tap-static` | Static address | Network panel button. |
| `tap-mode` | Network mode | Network panel button. |
| `tap-flashcloud` | FlashCloud | Cloud panel button. |
| `tap-printeros` | PrinterOs | Cloud panel button. |
| `tap-camera` | Camera switch | Starts or stops the camera. |
| `tap-internal` | Internal filter | Switch for internal circulation. |
| `tap-external` | External filter | Switch for the external exhaust. |
| `leave` | Other main page | The main window closes the settings page. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `printing` | input | bool | 0 |  | A print page object exists. |
| `flashCloudOn` | input | bool | 1 |  | FlashCloud is switched on in the settings file. |
| `polarCloudOn` | input | bool | 0 |  | The second cloud is switched on. The code calls it PrinterOs, its icon file polarcloud. |
| `panel` | internal | int | 0 | 0 = none, 1 = Wi-Fi, 2 = Ethernet, 3 = hotspot, 4 = static address, 5 = network mode | The open panel of the network tab. |
| `cloudPanel` | internal | int | 0 | 0 = none, 1 = FlashCloud, 2 = PrinterOs | The open panel of the cloud tab. |
| `cameraBusy` | input | bool | 0 |  | A camera start or stop is still in progress. |
| `cameraOn` | internal | bool | 0 |  | The camera is running. |
| `filterMode` | internal | int | 0 | 0 = off, 1 = internal circulation, 2 = external exhaust | Which air filter loop runs. |
| `heatersCut` | output | bool | 0 |  | Nozzle and bed targets were set to 0 when the page closed. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `Settings::on_tabWidget_currentChanged` | `0x785d4` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Settings::showNetworkWifi` | `0x75ef0` | code | [`settings_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp) |
| `Settings::showNetworkEth` | `0x75f88` | code | [`settings_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp) |
| `Settings::showNetworkHotspot` | `0x7601c` | code | [`settings_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp) |
| `Settings::showNetworkStatic` | `0x760b0` | code | [`settings_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp) |
| `Settings::showNetworkMode` | `0x781d4` | code | [`settings_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp) |
| `Settings::initSettingCloudWidget` | `0x76528` | code | [`settings_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp) |
| `Settings::showFlashCloud` | `0x76170` | code | [`settings_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp) |
| `Settings::showPrinterOsCloud` | `0x7634c` | code | [`settings_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp) |
| `Settings::initSettingCameraWidget` | `0x75b14` | code | [`settings_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui.cpp) |
| `Settings::on_camera_clicked` | `0x78980` | code | [`tu_settings_w66.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/tu_settings_w66.cpp) |
| `Settings::on_internal_clicked` | `0x7b650` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Settings::on_external_clicked` | `0x7b898` | code | [`ff_batch11_kb_temp.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_kb_temp.cpp) |
| `Settings::~Settings` | `0x7d24c` | code | [`settings_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_methods_w4.cpp) |
| `Ui_Settings::setupUi` | `0x834c4` | code | [`settings_ui_qt.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/settings_ui_qt.cpp) |

## Machines inside this one

- [Calibration run](ui-calibration.md): Leveling, vibration test and PID tuning run in this order, each only if its box is checked. The page and all navigation buttons stay locked until the results are saved.
- [Manual axis moves](ui-jog.md): Each arrow button sends one absolute move. The page keeps its own copy of the position. A step that would cross the limit is refused, not shortened.
- [Pictures and videos](ui-camera-gallery.md): Camera pictures and time-lapse videos, four per page. Files can be opened, selected, copied to a USB stick or deleted. The "All" button remembers its last state after Cancel.

## Open questions and notes

- Settings::doCameraOpFinished is not matched. How the busy mark is cleared and the switch redrawn after a camera start is not covered.
- The tab order comes from the addTab calls in settings_ui_qt.cpp.
