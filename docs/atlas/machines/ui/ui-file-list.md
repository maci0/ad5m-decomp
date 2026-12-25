# File list and file preview

Generated from [`data/ui/ui-file-list.json`](../../data/ui/ui-file-list.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Touchscreen](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Touchscreen application](ui-overview.md)

The page shows printer storage or a USB stick, six files at a time. The user can look at one file and then print, copy or delete it. A file on a stick is always copied to the printer before it prints.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-file-list)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (feature) | 8 | 33 | `m_fromWhere` |

![State diagram: File list and file preview](../../svg/ui/ui-file-list.svg)

```mermaid
stateDiagram-v2
    state "Printer storage" as s0
    state "Files on USB stick" as s1
    state "No USB stick" as s2
    state "Extracting" as s3
    state "File preview" as s4
    state "Preview closing" as s5
    state "Copying" as s6
    state "Print page" as s7
    state "any state" as any_state
    [*] --> s0
    s1 --> s0: tap-local
    s2 --> s0: tap-local
    s0 --> s1: tap-usb [usbPresent]
    s0 --> s2: tap-usb
    s2 --> s1: usb-in
    any_state --> any_state: usb-in [!usbPresent]
    s1 --> s2: usb-out
    s2 --> s0: delay-over [returnTimer]
    s1 --> s0: delay-over [returnTimer]
    s4 --> s5: usb-out [usbPresent]
    s3 --> s3: usb-out [usbPresent]
    s5 --> s0: delay-over
    any_state --> any_state: sort-time [sortMode == 2]
    any_state --> any_state: sort-time
    any_state --> any_state: sort-name [sortMode == 0]
    any_state --> any_state: sort-name
    s0 --> s3: tap-file [is3mf]
    s0 --> s4: tap-file
    s1 --> s3: tap-file [is3mf]
    s1 --> s4: tap-file
    s3 --> s4: extracted
    s4 --> s4: tap-print [sensorFault]
    s4 --> s4: tap-print [printOpen]
    s4 --> s6: tap-print [fromUsb]
    s4 --> s7: tap-print
    s4 --> s6: tap-copy [fromUsb]
    s4 --> s1: tap-delete [fromUsb]
    s4 --> s0: tap-delete
    s4 --> s1: close [fromUsb]
    s4 --> s0: close
    s6 --> s7: copy-done [printAfterCopy]
    s6 --> s1: copy-done
    s6 --> s1: copy-failed
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Printer storage | `1` | initial | Files in the printer. The page always opens here. On entry: `fromUsb = 0`, `returnTimer = 0`. |  |
| Files on USB stick | `0` | normal | Files on the USB stick. On entry: `fromUsb = 1`. |  |
| No USB stick | `0` | normal | The USB tab is open without a stick. Check boxes, tiles and page buttons are hidden. On entry: `fromUsb = 1`. |  |
| Extracting |  | normal | A thread unpacks the 3mf file behind the dialog "Extracting file,please wait...". |  |
| File preview |  | normal | The preview shows the picture, the print time and the buttons Print, Copy and Delete. |  |
| Preview closing |  | normal | The stick is gone. The close button is hidden and a 200 ms timer runs. |  |
| Copying |  | normal | A file is copied from the USB stick to the printer. |  |
| Print page |  | final | The print page took over the screen. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Files on USB stick | tap-local |  | Printer storage | The list of printer storage is read again. |  | `initLocalFileWidget` | [`ff_batch7_app.cpp:743`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_app.cpp#L743) |
| 1 | No USB stick | tap-local |  | Printer storage | The list of printer storage is read again. |  | `initLocalFileWidget` | [`ff_batch7_app.cpp:743`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_app.cpp#L743) |
| 2 | Printer storage | tap-usb | `usbPresent` | Files on USB stick | A stick is present and its files are listed. |  | `initUsbFileWidget` | [`show_file_list_methods_w4.cpp:370`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_file_list_methods_w4.cpp#L370) |
| 3 | Printer storage | tap-usb |  | No USB stick | No stick is present, so the file area is cleared. |  | `initUsbFileWidget` | [`show_file_list_methods_w4.cpp:375`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_file_list_methods_w4.cpp#L375) |
| 4 | No USB stick | usb-in |  | Files on USB stick | The new stick is read at once because the USB tab is open. | `usbPresent = 1` | `flashUDiskFileList` | [`main_window_w25.cpp:550`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w25.cpp#L550) |
| 5 | any state | usb-in | `!usbPresent` | same state | The stick is noted, and the current view stays. | `usbPresent = 1` |  | [`main_window_w25.cpp:543`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w25.cpp#L543) |
| 6 | Files on USB stick | usb-out |  | No USB stick | The file area is cleared. A timer that leads back to printer storage starts. | `usbPresent = 0`<br>`returnTimer = 1` | `sig_usbUnmount`<br>`flashUDiskFileList` | [`main_window_w25.cpp:562`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w25.cpp#L562) |
| 7 | No USB stick | delay-over | `returnTimer` | Printer storage | The page returns to printer storage. |  | `delayClose` | [`flashforge_app_extra.cpp:553`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_app_extra.cpp#L553) |
| 8 | Files on USB stick | delay-over | `returnTimer` | Printer storage | The stick came back within 200 ms. The old timer still leads to printer storage. |  | `delayClose` | [`flashforge_app_extra.cpp:553`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_app_extra.cpp#L553) |
| 9 | File preview | usb-out | `usbPresent` | Preview closing | The preview will close, also when it shows a file from printer storage. | `usbPresent = 0` | `PreBuild::slot_usbRemove` | [`pre_build_w6.cpp:52`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build_w6.cpp#L52) |
| 10 | Extracting | usb-out | `usbPresent` | Extracting | An extraction is running, so the preview stays open. | `usbPresent = 0` |  | [`pre_build_w6.cpp:51`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build_w6.cpp#L51) |
| 11 | Preview closing | delay-over |  | Printer storage | The preview closes, and the list shows printer storage. |  | `PreBuild::on_close_clicked` | [`flashforge_app_extra.cpp:652`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_app_extra.cpp#L652) |
| 12 | any state | sort-time | `sortMode == 2` | same state | The order by time is reversed. | `sortMode = 3` | `getDiskFileList` | [`ff_batch11_print_wifi.cpp:877`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L877) |
| 13 | any state | sort-time |  | same state | The list is ordered by time. | `sortMode = 2` | `getDiskFileList` | [`ff_batch11_print_wifi.cpp:879`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L879) |
| 14 | any state | sort-name | `sortMode == 0` | same state | The order by name is reversed. | `sortMode = 1` | `getDiskFileList` | [`ff_batch11_print_wifi.cpp:890`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L890) |
| 15 | any state | sort-name |  | same state | The list is ordered by name. | `sortMode = 0` | `getDiskFileList` | [`ff_batch11_print_wifi.cpp:892`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L892) |
| 16 | Printer storage | tap-file | `is3mf` | Extracting | A 3mf file is an archive, so it is unpacked first. | `refusal = 0` | `PreBuild::PreBuild`<br>`startPthreadUncompress` | [`pre_build.cpp:207`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build.cpp#L207) |
| 17 | Printer storage | tap-file |  | File preview | The preview reads picture and print data from the file. | `refusal = 0` | `PreBuild::PreBuild`<br>`getFileInfo` | [`pre_build.cpp:210`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build.cpp#L210) |
| 18 | Files on USB stick | tap-file | `is3mf` | Extracting | A 3mf file is an archive, so it is unpacked first. | `refusal = 0` | `PreBuild::PreBuild`<br>`startPthreadUncompress` | [`pre_build.cpp:207`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build.cpp#L207) |
| 19 | Files on USB stick | tap-file |  | File preview | The preview reads picture and print data from the file. | `refusal = 0` | `PreBuild::PreBuild`<br>`getFileInfo` | [`pre_build.cpp:210`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build.cpp#L210) |
| 20 | Extracting | extracted |  | File preview | The dialog closes and the preview shows the first model of the archive. |  | `doEndUncompress` | [`ff_batch7_extra.cpp:788`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_extra.cpp#L788) |
| 21 | File preview | tap-print | `sensorFault` | File preview | A message names the broken temperature sensor and the print does not start. | `refusal = 1` | `ConfirmDialog::show` | [`pre_build.cpp:181`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build.cpp#L181) |
| 22 | File preview | tap-print | `printOpen` | File preview | The message "The printer is printing." opens and nothing starts. | `refusal = 2` | `ConfirmDialog::show` | [`pre_build.cpp:191`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build.cpp#L191) |
| 23 | File preview | tap-print | `fromUsb` | Copying | The file is on the USB stick, so it is copied first. | `refusal = 0`<br>`printAfterCopy = 1` | `sig_print`<br>`on_copyBtn_clicked` | [`show_file_list_methods_w4.cpp:409`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_file_list_methods_w4.cpp#L409) |
| 24 | File preview | tap-print |  | Print page | The print page opens with this file. | `refusal = 0` | `sig_print`<br>`showPrintWidget` | [`show_file_list_methods_w4.cpp:413`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_file_list_methods_w4.cpp#L413) |
| 25 | File preview | tap-copy | `fromUsb` | Copying | The file is copied to the printer. | `printAfterCopy = 0` | `sig_copy`<br>`on_copyBtn_clicked` | [`ff_batch9_app_o2c.cpp:393`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch9_app_o2c.cpp#L393) |
| 26 | File preview | tap-delete | `fromUsb` | Files on USB stick | The preview closes and the file is handed to the delete routine. |  | `sig_remove`<br>`on_deleteBtn_clicked` | [`ff_batch9_app_o2c.cpp:407`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch9_app_o2c.cpp#L407) |
| 27 | File preview | tap-delete |  | Printer storage | The preview closes and the file is handed to the delete routine. |  | `sig_remove`<br>`on_deleteBtn_clicked` | [`ff_batch9_app_o2c.cpp:407`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch9_app_o2c.cpp#L407) |
| 28 | File preview | close | `fromUsb` | Files on USB stick | The preview closes. |  |  | [`flashforge_app_extra.cpp:652`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_app_extra.cpp#L652) |
| 29 | File preview | close |  | Printer storage | The preview closes. |  |  | [`flashforge_app_extra.cpp:652`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_app_extra.cpp#L652) |
| 30 | Copying | copy-done | `printAfterCopy` | Print page | The copy is complete and the print page opens with it. |  | `sig_copySuccessful`<br>`showPrintWidget` | [`ff_batch11_print_wifi.cpp:857`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L857) |
| 31 | Copying | copy-done |  | Files on USB stick | The message "Copied" opens over the list. |  | `sig_copySuccessful` | [`ff_batch11_print_wifi.cpp:857`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L857) |
| 32 | Copying | copy-failed |  | Files on USB stick | The message "Copy failed, please try again." opens and the selection is cleared. | `printAfterCopy = 0` | `slot_copyFail` | [`show_file_list_methods_w4.cpp:440`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_file_list_methods_w4.cpp#L440) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `tap-local` | Printer storage | The left tab of the list. |
| `tap-usb` | USB | The right tab of the list. |
| `usb-in` | USB stick plugged in | The kernel reports a new stick. |
| `usb-out` | USB stick removed | The kernel reports that the stick is gone. |
| `sort-time` | Sort by time | The clock icon. |
| `sort-name` | Sort by name | The letter icon. |
| `tap-file` | A file | One of the six file tiles. |
| `extracted` | Extraction ends | The extraction thread reports its end. |
| `tap-print` | Print | The Print button of the preview. |
| `tap-copy` | Copy | The Copy button of the preview, for USB files. |
| `tap-delete` | Delete | The Delete button of the preview. |
| `close` | Close | The close button of the preview. |
| `delay-over` | 200 ms pass | The short timer after a USB removal ends. |
| `copy-done` | Copy finished | The copy thread reports success. |
| `copy-failed` | Copy failed | The copy thread reports an error. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `usbPresent` | internal | bool | 0 |  | A USB stick is mounted. |
| `fromUsb` | internal | bool | 0 |  | The list shows the USB stick. The code uses 0 for USB and 1 for printer storage. |
| `is3mf` | input | bool | 0 |  | The chosen file name ends in 3mf. |
| `sensorFault` | input | bool | 0 |  | Nozzle or bed report a temperature below -10 degrees. |
| `printOpen` | input | bool | 0 |  | Another print page already exists. |
| `printAfterCopy` | internal | bool | 0 |  | The running copy was started by the Print button. |
| `returnTimer` | internal | bool | 0 |  | The 200 ms timer that leads back to printer storage is running. |
| `sortMode` | internal | int | 0 | 0 = name, 1 = name, other direction, 2 = time, 3 = time, other direction | Order of the list. The value at opening was not checked. |
| `refusal` | output | int | 0 | 0 = none, 1 = temperature sensor fault, 2 = printer is busy | Why the last Print tap did not start. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `ShowFileList::ShowFileList` | `0x6e24c` | code | [`show_file_list_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_file_list_methods_w4.cpp) |
| `ShowFileList::initLocalFileWidget` | `0x6e174` | code | [`ff_batch11_print_wifi.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp) |
| `ShowFileList::initUsbFileWidget` | `0x6e6c4` | code | [`show_file_list_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_file_list_methods_w4.cpp) |
| `ShowFileList::flashUDiskFileList` | `0x6e7d0` | code | [`flashforge_app_extra.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_app_extra.cpp) |
| `ShowFileList::slot_usbRemove` | `0x68c14` | code | [`show_file_list_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_file_list_methods_w4.cpp) |
| `ShowFileList::delayClose` | `0x6e698` | code | [`flashforge_app_extra.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_app_extra.cpp) |
| `ShowFileList::prepareShowWidget` | `0x6cb3c` | code | [`show_file_list_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_file_list_methods_w4.cpp) |
| `ShowFileList::on_listTime_clicked` | `0x6fc48` | code | [`ff_batch11_print_wifi.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp) |
| `ShowFileList::on_listChara_clicked` | `0x6fd5c` | code | [`ff_batch11_print_wifi.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp) |
| `ShowFileList::preBuildPrint` | `0x6a374` | code | [`show_file_list_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_file_list_methods_w4.cpp) |
| `ShowFileList::preBuildCopy` | `0x6a2fc` | code | [`ff_batch9_app_o2c.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch9_app_o2c.cpp) |
| `ShowFileList::preBuildRemove` | `0x6fbd4` | code | [`ff_batch9_app_o2c.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch9_app_o2c.cpp) |
| `ShowFileList::copySuccessful` | `0x6a5ec` | code | [`ff_batch11_print_wifi.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp) |
| `ShowFileList::slot_copyFail` | `0x682dc` | code | [`show_file_list_methods_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_file_list_methods_w4.cpp) |
| `PreBuild::PreBuild` | `0x9affc` | code | [`ctor_prebuild_w19.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ctor_prebuild_w19.cpp) |
| `PreBuild::initWidget` | `0x9f310` | code | [`pre_build.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build.cpp) |
| `PreBuild::doEndUncompress` | `0x9f494` | code | [`ff_batch7_extra.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_extra.cpp) |
| `PreBuild::on_print_clicked` | `0x99ad8` | code | [`pre_build.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build.cpp) |
| `PreBuild::on_copy_clicked` | `0x99a78` | code | [`ff_batch11_print_wifi.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp) |
| `PreBuild::on_remove_clicked` | `0x99a18` | code | [`ff_batch11_print_wifi.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp) |
| `PreBuild::on_close_clicked` | `0x999fc` | code | [`flashforge_app_extra.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/flashforge_app_extra.cpp) |
| `PreBuild::slot_usbRemove` | `0x9ae44` | code | [`pre_build_w6.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pre_build_w6.cpp) |
| `MainWindow::slot_usbNotifyEvent` | `0x557d4` | code | [`main_window_w25.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/main_window_w25.cpp) |

## Open questions and notes

- The functions behind the file tiles, the copy and delete buttons and the end of a successful copy are not matched. That a finished copy opens the print page was read from the call list of the stock binary.
- slot_usbRemove also honors a mark that skips the return to printer storage once (show_file_list_methods_w4.cpp:386). Where the mark is set was not found.
- The Copy button is shown in the model only for USB files. The code of its visibility was not traced.
- A list page holds six files (show_file_list_methods_w4.cpp:572).
