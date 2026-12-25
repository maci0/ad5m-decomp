# File preview before a print

Generated from [`data/printer/printer-precheck.json`](../../data/printer/printer-precheck.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Printing and motion control](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Printer control](printer-overview.md)

The page between choosing a file and starting it. It unpacks 3mf files, offers leveling, and refuses to start with a broken temperature sensor or while another job exists.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/printer-precheck)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 8 | 16 |  |

![State diagram: File preview before a print](../../svg/printer/printer-precheck.svg)

```mermaid
stateDiagram-v2
    state "Opening" as s0
    state "Unpacking" as s1
    state "Ready" as s2
    state "Start checks" as s3
    state "Sent to print" as s4
    state "Copy requested" as s5
    state "Delete requested" as s6
    state "Closed" as s7
    [*] --> s0
    s0 --> s1: open [is_3mf]
    s0 --> s2: open
    s1 --> s2: unpacked [plates ＞ 1]
    s1 --> s2: unpacked
    s1 --> s2: thread-fails
    s1 --> s1: usb-removed
    s2 --> s7: usb-removed
    s2 --> s2: toggle-leveling [level_first]
    s2 --> s2: toggle-leveling
    s2 --> s3: print
    s3 --> s2: [bed_temp ＜ -10 || nozzle_temp ＜ -10]
    s3 --> s2: [job_exists]
    s3 --> s4
    s2 --> s5: copy
    s2 --> s6: remove
    s2 --> s7: close
    s4 --> [*]
    s5 --> [*]
    s6 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Opening |  | initial | The page is built and looks at the file name. |  |
| Unpacking |  | normal | A thread unpacks the 3mf file behind the dialog "Extracting file,please wait...". |  |
| Ready |  | normal | The page shows the file and waits for the user. |  |
| Start checks |  | choice | The sensors are checked first, then whether a job is running. |  |
| Sent to print |  | final | The job request has left the page. |  |
| Copy requested |  | final | The file list copies the file. |  |
| Delete requested |  | final | The file list deletes the file. |  |
| Closed |  | final | The page is gone and nothing happens to the file. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Opening | open | `is_3mf` | Unpacking | A 3mf file is an archive and has to be unpacked first. |  |  | [`pre_build.cpp:207`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build.cpp#L207) |
| 1 | Opening | open |  | Ready | Other files are read directly. | `details = 1` |  | [`pre_build.cpp:210`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build.cpp#L210) |
| 2 | Unpacking | unpacked | `plates > 1` | Ready | The dialog closes, the details are read, and two buttons select between the plates. | `plate_keys = 1`<br>`details = 1` |  | [`ff_batch7_extra.cpp:784`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_extra.cpp#L784) |
| 3 | Unpacking | unpacked |  | Ready | The dialog closes and the details are read. | `details = 1` |  | [`ff_batch7_extra.cpp:788`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_extra.cpp#L788) |
| 4 | Unpacking | thread-fails |  | Ready | The dialog closes at once. Nothing was unpacked, and no details are read. |  |  | [`pre_build_w6.cpp:77`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build_w6.cpp#L77) |
| 5 | Unpacking | usb-removed |  | Unpacking | The close button disappears, but the page stays because the unpack thread still runs. |  |  | [`pre_build_w6.cpp:51`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build_w6.cpp#L51) |
| 6 | Ready | usb-removed |  | Closed | The page closes itself after 200 milliseconds. |  |  | [`pre_build_w6.cpp:52`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build_w6.cpp#L52) |
| 7 | Ready | toggle-leveling | `level_first` | Ready | The leveling box is cleared. | `level_first = 0` |  | [`ff_batch11_print_wifi.cpp:604`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L604) |
| 8 | Ready | toggle-leveling |  | Ready | The leveling box is checked. | `level_first = 1` |  | [`ff_batch11_print_wifi.cpp:607`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L607) |
| 9 | Ready | print |  | Start checks | Both temperatures are read. | `refused = 0` |  | [`pre_build.cpp:164`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build.cpp#L164) |
| 10 | Start checks | automatic | `bed_temp < -10 \|\| nozzle_temp < -10` | Ready | A message names the faulty sensor and the page stays open. | `refused = 1` |  | [`pre_build.cpp:181`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build.cpp#L181) |
| 11 | Start checks | automatic | `job_exists` | Ready | The message "The printer is printing." appears and the page stays open. | `refused = 2` |  | [`pre_build.cpp:191`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build.cpp#L191) |
| 12 | Start checks | automatic |  | Sent to print | The path, the leveling choice and the plate number are sent and the page closes. |  |  | [`pre_build.cpp:198`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build.cpp#L198) |
| 13 | Ready | copy |  | Copy requested | The page hands the path to the file list and closes. |  |  | [`ff_batch11_print_wifi.cpp:594`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L594) |
| 14 | Ready | remove |  | Delete requested | The page hands the path to the file list and closes. |  |  | [`ff_batch11_print_wifi.cpp:585`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L585) |
| 15 | Ready | close |  | Closed | The page hides and closes. |  |  | [`flashforge_app_extra.cpp:652`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_app_extra.cpp#L652) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `open` | Page opens | 20 milliseconds have passed since the page was built. |
| `unpacked` | Unpacking done | The unpack thread reports its end. |
| `thread-fails` | No thread | The unpack thread cannot be created. |
| `usb-removed` | USB stick removed | The stick with the file is pulled out. |
| `toggle-leveling` | Tap leveling | The user taps the leveling box. |
| `print` | Tap Print | The user starts the job. |
| `copy` | Tap Copy | The user copies the file to the printer. |
| `remove` | Tap Delete | The user deletes the file. |
| `close` | Tap Close | The user leaves the page. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `is_3mf` | input | bool | 1 |  | The file name ends in 3mf. |
| `plates` | input | int | 2 | 1 to 8 | Plates found in the unpacked file. |
| `nozzle_temp` | input | int | 25 | -50 to 300 | Measured nozzle temperature. |
| `bed_temp` | input | int | 25 | -50 to 120 | Measured bed temperature. |
| `job_exists` | input | bool | 0 |  | A print page already exists. |
| `level_first` | internal | bool | 0 |  | The box for leveling before this print is checked. |
| `details` | internal | bool | 0 |  | File details were read. |
| `plate_keys` | output | bool | 0 |  | The buttons for the next and previous plate are visible. |
| `refused` | output | int | 0 | 0 = not refused, 1 = temperature sensor, 2 = printer is printing | Why the last start was refused. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `PreBuild::PreBuild` | `0x9affc` | code | [`ctor_prebuild_w19.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ctor_prebuild_w19.cpp) |
| `PreBuild::initWidget` | `0x9f310` | code | [`pre_build.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build.cpp) |
| `PreBuild::startPthreadUncompress` | `0x9ba5c` | code | [`pre_build_w6.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build_w6.cpp) |
| `PreBuild::doEndUncompress` | `0x9f494` | code | [`ff_batch7_extra.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_extra.cpp) |
| `PreBuild::slot_usbRemove` | `0x9ae44` | code | [`pre_build_w6.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build_w6.cpp) |
| `PreBuild::on_btnBoxLevel_clicked` | `0x9a028` | code | [`ff_batch11_print_wifi.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp) |
| `PreBuild::on_print_clicked` | `0x99ad8` | code | [`pre_build.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build.cpp) |
| `PreBuild::on_copy_clicked` | `0x99a78` | code | [`ff_batch11_print_wifi.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp) |
| `PreBuild::on_remove_clicked` | `0x99a18` | code | [`ff_batch11_print_wifi.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp) |
| `PreBuild::on_close_clicked` | `0x999fc` | code | [`flashforge_app_extra.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_app_extra.cpp) |

## Open questions and notes

- The code that reads the details, getFileInfo, is not shown here; it may set the leveling box.
- Which buttons are visible for a file on the printer and for a file on a stick is not modelled.
