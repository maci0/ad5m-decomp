# Pictures and videos

Generated from [`data/ui/ui-camera-gallery.json`](../../data/ui/ui-camera-gallery.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Touchscreen](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Touchscreen application](ui-overview.md) / [Settings page](ui-settings.md)

Camera pictures and time-lapse videos, four per page. Files can be opened, selected, copied to a USB stick or deleted. The "All" button remembers its last state after Cancel.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-camera-gallery)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (component) | 8 | 27 |  |

![State diagram: Pictures and videos](../../svg/ui/ui-camera-gallery.svg)

```mermaid
stateDiagram-v2
    state "Pictures" as s0
    state "Videos" as s1
    state "Selecting pictures" as s2
    state "Copying" as s3
    state "Delete the selection?" as s4
    state "One picture" as s5
    state "One video" as s6
    state "Playing" as s7
    [*] --> s0
    s0 --> s1: show-videos
    s1 --> s0: show-pictures
    s0 --> s5: tap-tile [files ＞ 0]
    s1 --> s6: tap-tile [files ＞ 0]
    s0 --> s2: tap-select
    s2 --> s2: tap-tile [selected ＜ files]
    s2 --> s2: tap-all [allMark]
    s2 --> s2: tap-all
    s2 --> s0: tap-cancel
    s2 --> s2: tap-copy [selected == 0]
    s2 --> s2: tap-copy [!usbPresent]
    s2 --> s2: tap-copy [!usbHasRoom]
    s2 --> s3: tap-copy
    s3 --> s0: copy-done
    s3 --> s0: copy-failed
    s2 --> s2: tap-delete [selected == 0]
    s2 --> s4: tap-delete
    s4 --> s0: tap-yes
    s4 --> s0: tap-no
    s5 --> s0: tap-back
    s5 --> s0: tap-yes
    s6 --> s6: tap-play [printOpen]
    s6 --> s6: tap-play [videoKb ≤ 30]
    s6 --> s7: tap-play
    s7 --> s6: video-ends
    s6 --> s1: tap-yes
    s6 --> s1: tap-back
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Pictures |  | initial | The tiles show the files in /data/camera/jpeg. |  |
| Videos |  | normal | The tiles show the files in /data/camera/video. |  |
| Selecting pictures |  | normal | The tiles have check boxes, and a bar offers All, Copy, Delete and Cancel. |  |
| Copying |  | normal | A "Copying file..." dialog covers the screen while a thread copies. |  |
| Delete the selection? |  | normal | The question is "Delete file ?" or, with a folder in the list, "Delete folder and all files in it ?". |  |
| One picture |  | normal | The picture fills the screen, with export and delete buttons. |  |
| One video |  | normal | The page shows the video with play, export and delete buttons. |  |
| Playing |  | normal | The buttons are locked while the video plays. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Pictures | show-videos |  | Videos | The list is read from /data/camera/video. |  | `getDiskFileList` | [`ff_batch11_print_wifi.cpp:1265`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L1265) |
| 1 | Videos | show-pictures |  | Pictures | The list is read from /data/camera/jpeg. |  | `getDiskFileList` | [`ff_batch11_print_wifi.cpp:1279`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L1279) |
| 2 | Pictures | tap-tile | `files > 0` | One picture | Without the selection bar, a tap opens the file. |  | `slot_click_btn_clicked` | [`show_camera_picture_w4.cpp:1164`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w4.cpp#L1164) |
| 3 | Videos | tap-tile | `files > 0` | One video | A tap opens the video page. |  | `slot_click_btn_clicked` | [`show_camera_picture_w4.cpp:1164`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w4.cpp#L1164) |
| 4 | Pictures | tap-select |  | Selecting pictures | The selection bar replaces the normal buttons. The flag of the "All" button is left as it was. | `selected = 0` |  | [`ff_batch11_print_wifi.cpp:1233`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L1233) |
| 5 | Selecting pictures | tap-tile | `selected < files` | Selecting pictures | A tap toggles the check box of the tile. This model only adds files. | `selected += 1` | `slot_click_btn_clicked` | [`show_camera_picture_w4.cpp:1164`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w4.cpp#L1164) |
| 6 | Selecting pictures | tap-all | `allMark` | Selecting pictures | The flag is set from an earlier use. The button empties the selection. | `allMark = 0`<br>`selected = 0` |  | [`show_camera_picture_w4.cpp:472`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w4.cpp#L472) |
| 7 | Selecting pictures | tap-all |  | Selecting pictures | All files of the folder go into the selection, also those on other pages. | `allMark = 1`<br>`selected = files` |  | [`show_camera_picture_w4.cpp:480`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w4.cpp#L480) |
| 8 | Selecting pictures | tap-cancel |  | Pictures | The selection is emptied and the bar goes away. The flag of the "All" button survives. | `selected = 0` | `initWidgetShow` | [`ff_batch11_print_wifi.cpp:1252`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp#L1252) |
| 9 | Selecting pictures | tap-copy | `selected == 0` | Selecting pictures | The message "Not select file." opens. |  | `oneButtonDialogShow` | [`show_camera_picture_w4.cpp:618`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w4.cpp#L618) |
| 10 | Selecting pictures | tap-copy | `!usbPresent` | Selecting pictures | The message "Please insert USB Disk." opens. |  | `oneButtonDialogShow` | [`show_camera_picture_w4.cpp:625`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w4.cpp#L625) |
| 11 | Selecting pictures | tap-copy | `!usbHasRoom` | Selecting pictures | The stick is too full, and the message says "Insufficient RAM." |  | `oneButtonDialogShow` | [`show_camera_picture_w4.cpp:639`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w4.cpp#L639) |
| 12 | Selecting pictures | tap-copy |  | Copying | The dialog opens and a thread starts to copy. |  | `WaitMovieDialog::show`<br>`pthread_create` | [`show_camera_picture_w4.cpp:655`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w4.cpp#L655) |
| 13 | Copying | copy-done |  | Pictures | The message "Copied" opens and the selection ends. | `copied += selected`<br>`selected = 0` | `ConfirmDialog::show` | [`show_camera_picture_w4.cpp:720`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w4.cpp#L720) |
| 14 | Copying | copy-failed |  | Pictures | The message "Copy failed, please try again." opens and the selection is lost. | `selected = 0` | `ConfirmDialog::show` | [`show_camera_picture_w4.cpp:687`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w4.cpp#L687) |
| 15 | Selecting pictures | tap-delete | `selected == 0` | Selecting pictures | The message "Not select file." opens. |  | `oneButtonDialogShow` | [`show_camera_picture_w11.cpp:953`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w11.cpp#L953) |
| 16 | Selecting pictures | tap-delete |  | Delete the selection? | The question opens. |  | `SelectDialog::exec` | [`show_camera_picture_w11.cpp:969`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w11.cpp#L969) |
| 17 | Delete the selection? | tap-yes |  | Pictures | Each path is checked against the camera folder and removed. The list is read again. | `files -= selected`<br>`selected = 0`<br>`allMark = 0` | `removeSelectItem`<br>`sync`<br>`refreshAfterDelete` | [`show_camera_picture_w11.cpp:999`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w11.cpp#L999) |
| 18 | Delete the selection? | tap-no |  | Pictures | Nothing is deleted, but the selection is gone. | `selected = 0` |  | [`show_camera_picture_w11.cpp:1003`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w11.cpp#L1003) |
| 19 | One picture | tap-back |  | Pictures | The page closes. |  | `close` | [`ff_batch7_ui.cpp:436`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui.cpp#L436) |
| 20 | One picture | tap-yes |  | Pictures | Delete was tapped and confirmed. The picture is removed and the list is read again. | `files -= 1` | `FileManager::remove`<br>`showPicturePage` | [`sbp_del_w50.cpp:72`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/sbp_del_w50.cpp#L72) |
| 21 | One video | tap-play | `printOpen` | One video | The notice "Printing,operation not allowed." shows for 2 seconds. |  | `AutoCloseDialog::show` | [`play_camera_video_w6.cpp:64`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/play_camera_video_w6.cpp#L64) |
| 22 | One video | tap-play | `videoKb <= 30` | One video | A file of 30 KiB or less counts as broken, and the message is "The file corruption !". |  | `ConfirmDialog::show` | [`play_camera_video_w6.cpp:75`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/play_camera_video_w6.cpp#L75) |
| 23 | One video | tap-play |  | Playing | The buttons are locked and the video plays. |  | `setEnableBtn`<br>`playVideo` | [`play_camera_video_w6.cpp:81`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/play_camera_video_w6.cpp#L81) |
| 24 | Playing | video-ends |  | One video | The decoder is closed, the buttons work again and the preview picture returns. |  | `setEnableBtn` | [`playcam_sbp_w52.cpp:145`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/playcam_sbp_w52.cpp#L145) |
| 25 | One video | tap-yes |  | Videos | Delete was tapped and confirmed. The video and its .bmp preview are removed and the list is read again. | `files -= 1` | `FileManager::remove`<br>`showVideoPage` | [`pcv_del_w51.cpp:80`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pcv_del_w51.cpp#L80) |
| 26 | One video | tap-back |  | Videos | The page closes. |  | `close` | [`camera_ui.cpp:582`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp#L582) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `show-pictures` | Pictures | The Pictures entry of the camera tab. |
| `show-videos` | Videos | The Videos entry of the camera tab. |
| `tap-tile` | A preview tile | A tap on one of the four preview tiles. |
| `tap-select` | Select | The Select button above the tiles. |
| `tap-all` | All | The button that selects every file. |
| `tap-cancel` | Cancel | The Cancel button of the selection bar. |
| `tap-copy` | Copy | The copy button of the selection bar. |
| `copy-done` | Copy finished | The copy thread reports success. |
| `copy-failed` | Copy failed | The copy thread reports an error, for example a removed stick. |
| `tap-delete` | Delete | The delete button. |
| `tap-yes` | Yes | The Yes button of the question. |
| `tap-no` | No | The No button of the question. |
| `tap-play` | Play | The play button of the video page. |
| `video-ends` | Video ends | The player reaches the end of the file. |
| `tap-back` | Back | The Back button of the opened file. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `usbPresent` | input | bool | 1 |  | A USB stick is plugged in. |
| `usbHasRoom` | input | bool | 1 |  | The selected files fit on the USB stick. |
| `printOpen` | input | bool | 0 |  | A print page exists. |
| `videoKb` | input | int | 500 | 0 to 2000 | Size of the opened video in KiB. |
| `files` | internal | int | 6 |  to 6 | Files in the open folder. |
| `selected` | internal | int | 0 |  to 6 | Files in the selection list. |
| `allMark` | internal | bool | 0 |  | Internal flag of the "All" button. |
| `copied` | output | int | 0 |  | Files copied to the USB stick. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `ShowCameraPicture::ShowCameraPicture` | `0x1726ac` | code | [`show_camera_picture_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w4.cpp) |
| `ShowCameraPicture::showVideoInfo` | `0x17251c` | code | [`ff_batch11_print_wifi.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp) |
| `ShowCameraPicture::showAlbumInfo` | `0x1725e4` | code | [`ff_batch11_print_wifi.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp) |
| `ShowCameraPicture::on_select_clicked` | `0x16ceec` | code | [`ff_batch11_print_wifi.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp) |
| `ShowCameraPicture::on_selectAllBtn_clicked` | `0x16d0f4` | code | [`show_camera_picture_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w4.cpp) |
| `ShowCameraPicture::on_selectCancel_clicked` | `0x16d034` | code | [`ff_batch11_print_wifi.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch11_print_wifi.cpp) |
| `ShowCameraPicture::on_copyBtn_clicked` | `0x16eabc` | code | [`show_camera_picture_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w4.cpp) |
| `ShowCameraPicture::slot_copyFailed` | `0x16ef88` | code | [`show_camera_picture_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w4.cpp) |
| `ShowCameraPicture::slot_copySuccessful` | `0x16f1c8` | code | [`show_camera_picture_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w4.cpp) |
| `ShowCameraPicture::on_deleteBtn_clicked` | `0x17179c` | code | [`show_camera_picture_w11.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w11.cpp) |
| `ShowCameraPicture::removeSelectItem` | `0x16d7e0` | code | [`show_camera_picture_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/show_camera_picture_w4.cpp) |
| `ShowBigPicture::on_delectBtn_clicked` | `0x17748c` | code | [`sbp_del_w50.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/sbp_del_w50.cpp) |
| `ShowBigPicture::on_back_clicked` | `0x175f7c` | code | [`ff_batch7_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_ui.cpp) |
| `PlayCameraVideo::on_playBtn_clicked` | `0x17c5ec` | code | [`play_camera_video_w6.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/play_camera_video_w6.cpp) |
| `PlayCameraVideo::finishPlayVideo` | `0x178a40` | code | [`playcam_sbp_w52.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/playcam_sbp_w52.cpp) |
| `PlayCameraVideo::on_delectBtn_clicked` | `0x17a084` | code | [`pcv_del_w51.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/pcv_del_w51.cpp) |
| `PlayCameraVideo::on_back_clicked` | `0x1785e8` | code | [`camera_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/camera_ui.cpp) |

## Open questions and notes

- slot_click_btn_clicked is not matched. That a tap opens ShowBigPicture or PlayCameraVideo, or toggles the check box, was read from its call list in the stock binary.
- Selecting, copying and deleting work the same in the video list. The model shows them for pictures only.
- The question of the single-file pages is left out: "Yes" stands for Delete followed by Yes.
- playVideo is not matched. That it calls finishPlayVideo at the end was read from the call list of the stock binary.
- The constructor does not set the flag of the "All" button, so its first value depends on old memory contents. The model starts with 0.
