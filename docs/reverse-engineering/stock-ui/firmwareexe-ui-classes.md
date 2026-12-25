# firmwareExe: UI / i18n / misc classes

The remaining UI subsystems (Qt 4.8.6 `QDialog`/`QWidget` singletons, `instXxx` static members,
`:/res/...` qrc resources). App version `5.1.4 20260514`.

## Keyboard (`UI/keyboard.cpp`)
The on-screen keyboard is the single entry point for all text/PIN/password/temp input. Three layouts
(`displayMode`): letter (caps via `CapKeyCode`/`LowerKeyCode`/`SpecialCode`), number/decimal,
symbols. Password show/hide. Commits via `on_pushButton_Enter_clicked`, which emits `sendData(QString)`.

## Language / i18n (`dialog/language.cpp`)
12 languages: english, chinese-cn, chinese-tra, german, french(`btnFrence`), russian, spanish,
turkish, italiano, japanese, korean, portuguese. `confirmLanguage(Language_Type)`. Translations
are qrc resources `:/res/language/firmware_<lang>.qm` loaded via `initTranslator()` (no on-disk
override). Persisted as `printerLanguage` (`Config::get/setPrinterLanguage`); `chooseLanguage` re-runs
at boot. To add a language in ReForge, inject `firmware_<code>.qm` into qrc and extend `Language_Type`.

## Scanner (`UI/scanner.cpp`)
This is the input handler for a USB barcode/HID scanner (not QR/network). It enumerates `/sys/class/input/event*/
device/name`, finds the device named `Barcode Reader`, opens `/dev/input/event<N>`, reads evdev
`EV_KEY` scancodes, maps them with `init_keymap()`, assembles `scanStr` and emits `sig_showScanStr`. There is no length
bound: whatever the HID scanner types goes into app fields.

## WeightAdjust (`dialog/weightAdjust.cpp`)
Manual load-cell calibration. The bed force sensor is read as Klipper `temperature_sensor weightValue`
(MAX31856) and shown via `getWeightValue()`. Jog Z (`goMove`/`on_moveUp/Down`), three-point pins
`SET_PIN PIN=level_h2/h3 VALUE=1/0`. Persists `extruderCalibrationValue`/`nozzleTempDifferentValue`.

## License (`UI/license.cpp`)
`showLicenses()` loads `:/res/icon/info/licenses.txt` (Qt/LGPL, paho-MQTT, boost, Klipper GPLv3) into
a read-only viewer. It blocks nothing: there is no EULA-acceptance flag, and the text is purely informational.

## Parameter dialogs
- SetTempDialog (`SetTempType`): numeric keypad + steppers + `on_stop_clicked`; the target is
  extruder/heater_bed/chamber; signal `sig_sendValue(int)`.
- CustomTemp: user-defined temp preset (same keypad).
- SetParameter: slim +/- stepper (e.g. fanSpeed).
- SetFanDialog: `SET_FAN_SPEED FAN=chamber_fan/pcb_fan/internal_fan/level_pin SPEED=…`,
  model cooling `M106 S255 T0`.

## Guider first-run wizard
On first boot (`isFirstLogin` → `showGuiderStart`): GuiderStart → GuiderQrencode → GuiderFilament →
GuiderLevelPrint → GuiderPrintState → GuiderComplete. `on_drop_clicked` skips a screen.
- GuiderLevelPrint (heavy): `homeFirst`, `doAutoCalibration`/`doAutoCalibrationMesh` (bed mesh),
  `doZCalibrationShowUI`, input-shaper test (`doStartShaper`, `doRecommendX/Y` resonance freqs),
  then `saveCfg`/`startSavePrinter`.
- GuiderPrintState runs the validation print `/data/Cube-PLA-Test.gcode`.

## QrencodeApp / GuiderQrencode (`UI/qrencodeApp.cpp`)
This is the cloud-binding QR code. `createQrencode()` builds JSON `{sn, name, version="5.1.4 20260514",
modelName="Adventurer 5M Pro"}` → `rsaEncrypt` (`:/res/icon/main/rsapub.pem` / `/usr/share/public.pem`,
`RSA_public_encrypt` PKCS#1v1.5) → base64 → QR. For Flash Studio / VoxelShare account binding.
`invertAndAddFive` obfuscation in the handshake. Unbinding calls `/firmware/unregister`. The QR leaks
SN/name/version/model to anyone with the matching private key.

## ExtruderTypeInfo (`dialog/extruderTypeInfo.cpp`)
Nozzle diameter select: 0.25 / 0.4 / 0.6 / 0.8 mm → `confirmTypeInfo` → config `extruderType`
(default `0.4-300`) + Klipper `nozzle_diameter:` + per-nozzle TMC currents.

## Other
- DrawWidget (`dialog/drawWidget.cpp`): Klipper exclude_object UI. It renders the object map; tap to
  cancel (`EXCLUDE_OBJECT NAME=<…>`, config `[exclude_object]`).
- ShowBigPicture: full-screen gcode thumbnail viewer + export-to-USB + delete.
- MakeImg: extracts the gcode `; thumbnail begin/end` image for previews.

## Cross-cutting
- Default creds `admin`/`ff123456` in config (`userID`/`userPass`).
- All UI ultimately drives Klipper via the single `objects/query` subscription + gcode macros
  (`SET_PIN`, `SET_FAN_SPEED`, `M106`, `EXCLUDE_OBJECT`).
