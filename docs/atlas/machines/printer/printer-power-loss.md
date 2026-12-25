# Print after a power cut

Generated from [`data/printer/printer-power-loss.json`](../../data/printer/printer-power-loss.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Printing and motion control](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Printer control](printer-overview.md)

A text file, /opt/config/PowerOff, holds what is needed to continue a print: file position, temperatures, speed, Z offset and skipped objects. The file is rewritten during the print and reset for a new job.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/printer-power-loss)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (feature) | 7 | 15 |  |

![State diagram: Print after a power cut](../../svg/printer/printer-power-loss.svg)

```mermaid
stateDiagram-v2
    state "No file" as s0
    state "Empty record" as s1
    state "Recording" as s2
    state "After the restart" as s3
    state "Searching the line" as s4
    state "Which temperature?" as s5
    state "Heating up" as s6
    [*] --> s0
    s0 --> s1: first-access
    s1 --> s2: print-runs
    s2 --> s2: speed-change
    s2 --> s2: z-change
    s2 --> s2: mesh-saved
    s2 --> s3: power-cut
    s3 --> s4: accept
    s4 --> s4: one-second
    s4 --> s5: line-found
    s5 --> s6: [record_nozzle ＞ 10]
    s5 --> s6
    s6 --> s2: fans-set
    s2 --> s2: job-ends
    s2 --> s1: new-job
    s3 --> s1: new-job
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| No file |  | initial | The record file does not exist. |  |
| Empty record |  | normal | The record says PowerFlag:OFF. |  |
| Recording |  | normal | The record follows the running print. |  |
| After the restart |  | normal | The application looks for an interrupted print one second after the home page opens. |  |
| Searching the line |  | normal | The dialog "Searching the line." shows how much of the file was read. |  |
| Which temperature? |  | choice | A saved nozzle target of 10 or less is not trusted. |  |
| Heating up |  | normal | Nozzle, bed and both fans get their old values back. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No file | first-access |  | Empty record | The file is created with 27 default lines, for example filePos:0 and speedOffset:100. |  |  | [`power_saving_mode_file.cpp:31`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/power_saving_mode_file.cpp#L31) |
| 1 | Empty record | print-runs |  | Recording | The values of the job are written to the file. |  |  | [`serial_object_w23.cpp:183`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w23.cpp#L183) |
| 2 | Recording | speed-change |  | Recording | Each change of the speed writes the whole record. | `saved_speed = live_speed` |  | [`serial_object.cpp:741`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object.cpp#L741) |
| 3 | Recording | z-change |  | Recording | Each change of the Z offset writes the whole record. | `saved_z = live_z` |  | [`serial_object.cpp:734`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object.cpp#L734) |
| 4 | Recording | mesh-saved |  | Recording | The mesh goes to levelPrint.cfg, in the format of the Klipper config, and not into the record. | `mesh_file = 1` |  | [`print_save_level_w54.cpp:57`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_save_level_w54.cpp#L57) |
| 5 | Recording | power-cut |  | After the restart | The home page is open and the check for an interrupted print is scheduled. |  | `MainWindow::checkRocoveryPrint` | [`main_window_methods_w4.cpp:1170`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp#L1170) |
| 6 | After the restart | accept |  | Searching the line | A dialog opens while the application looks for the saved place. |  |  | [`print_w9.cpp:75`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w9.cpp#L75) |
| 7 | Searching the line | one-second |  | Searching the line | The dialog reads how far the search is. |  |  | [`print_ui.cpp:1121`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp#L1121) |
| 8 | Searching the line | line-found |  | Which temperature? | The dialog closes. |  |  | [`print_ui.cpp:1111`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp#L1111) |
| 9 | Which temperature? | automatic | `record_nozzle > 10` | Heating up | The nozzle returns to the saved temperature. | `nozzle_target = record_nozzle`<br>`bed_target = record_bed` |  | [`serial_object_w4.cpp:338`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w4.cpp#L338) |
| 10 | Which temperature? | automatic |  | Heating up | The saved value is unusable, so the temperature of the file is taken. | `nozzle_target = file_nozzle`<br>`bed_target = record_bed` |  | [`serial_object_w4.cpp:340`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w4.cpp#L340) |
| 11 | Heating up | fans-set |  | Recording | The part fan and the chamber fan return to their saved speeds, and the print goes on. |  |  | [`serial_object_w4.cpp:347`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w4.cpp#L347) |
| 12 | Recording | job-ends |  | Recording | The mesh is removed from Klipper and levelPrint.cfg is deleted. | `mesh_file = 0` |  | [`serial_object_w10.cpp:85`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w10.cpp#L85) |
| 13 | Recording | new-job |  | Empty record | All values return to their defaults and the flag is OFF. | `saved_speed = 100`<br>`saved_z = 0` |  | [`serial_object_w8.cpp:74`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w8.cpp#L74) |
| 14 | After the restart | new-job |  | Empty record | All values return to their defaults and the flag is OFF. | `saved_speed = 100`<br>`saved_z = 0` |  | [`serial_object_w8.cpp:74`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w8.cpp#L74) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `first-access` | First access | The record class is used for the first time. |
| `print-runs` | Print runs | A job is printing. |
| `speed-change` | Speed changed | The user or the phone app changes the speed. |
| `z-change` | Z offset changed | The user or the phone app changes the Z offset. |
| `mesh-saved` | Mesh saved | The bed mesh of this job is written to its own file. |
| `power-cut` | Power cut and restart | The power fails, comes back, and the application has started again. |
| `accept` | Continue the print | The user wants to continue. |
| `one-second` | 1 s passes | The progress timer runs out. |
| `line-found` | Line found | The saved place in the file is found. |
| `fans-set` | Fans set | The saved fan speeds are sent. |
| `job-ends` | Job ends | The job ends and its data is removed. |
| `new-job` | New job | A job starts that does not continue an old one. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `live_speed` | input | int | 100 | 50 to 150 | Speed in percent that the user sets during the print. |
| `live_z` | input | int | 0 | -500 to 500 | Z offset in hundredths of a millimeter that the user sets during the print. |
| `record_nozzle` | input | int | 210 | 0 to 280 | Nozzle temperature in the record. |
| `record_bed` | input | int | 60 | 0 to 110 | Bed temperature in the record. |
| `file_nozzle` | input | int | 220 | 0 to 280 | Nozzle temperature from the print file. |
| `saved_speed` | internal | int | 100 |  | Speed in the record. |
| `saved_z` | internal | int | 0 |  | Z offset in the record. |
| `mesh_file` | internal | bool | 0 |  | levelPrint.cfg with the bed mesh of this job exists. |
| `nozzle_target` | output | int | 0 |  | Nozzle target after the restart. |
| `bed_target` | output | int | 0 |  | Bed target after the restart. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `CPowerSavingModeFile::CPowerSavingModeFile` | `0x12af9c` | code | [`power_saving_mode_file.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/power_saving_mode_file.cpp) |
| `SerialObject::savePowerCfgFile` | `0xb796c` | code | [`serial_object_w23.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w23.cpp) |
| `SerialObject::loadPowerCfgFile` | `0xb78c0` | code | [`ff_batch11_serial_app.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_serial_app.cpp) |
| `SerialObject::powerSavingParamClear` | `0xb7fbc` | code | [`serial_object_w8.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w8.cpp) |
| `SerialObject::setSpeedPrinting` | `0xb7c4c` | code | [`serial_object.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object.cpp) |
| `SerialObject::setzAdjustPrinting` | `0xb7c38` | code | [`serial_object.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object.cpp) |
| `SerialObject::resumePrintPreHeating` | `0xbde10` | code | [`serial_object_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w4.cpp) |
| `SerialObject::deletePrinterData` | `0xc23f4` | code | [`serial_object_w10.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/serial_object_w10.cpp) |
| `MainWindow::checkSendCmd` | `0x59218` | code | [`main_window_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_methods_w4.cpp) |
| `Print::doOpenRecoveryProgressDialog` | `0x131228` | code | [`print_w9.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_w9.cpp) |
| `Print::getRecoveryProgress` | `0x13142c` | code | [`print_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp) |
| `Print::doCloseRecoveryProgressDialog` | `0x13140c` | code | [`print_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/print_ui.cpp) |
| `Print g-code sequences` |  | verified notes | [`firmwareexe-local-print-api.md`](../../../../docs/reverse-engineering/stock-ui/firmwareexe-local-print-api.md) |

## Findings

- Several functions write the record, and each writes the whole file, even for a single change such as one tap on the speed button.

## Open questions and notes

- checkRocoveryPrint and the function that sets the flag to ON are not matched. How the user is asked, and what happens after a refusal, is not shown.
- The order of searching and heating is assumed. The matched functions show both steps but not their caller.
- The print API note adds that the file position is sought and the axes are homed again before printing.
