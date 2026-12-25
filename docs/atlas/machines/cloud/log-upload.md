# Log upload

Generated from [`data/cloud/log-upload.json`](../../data/cloud/log-upload.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Cloud services](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Cloud services](cloud-overview.md)

On request the printer packs its log files, asks the cloud for a storage address with a signed request, uploads the archive and reports the result.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/log-upload)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (feature) | 7 | 11 |  |

![State diagram: Log upload](../../svg/cloud/log-upload.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Packing" as s1
    state "Asking for storage" as s2
    state "Open archive" as s3
    state "Uploading" as s4
    state "Reporting" as s5
    state "Failed" as s6
    [*] --> s0
    s0 --> s1: request
    s6 --> s1: request
    s1 --> s2: packed [!haveToken]
    s1 --> s2: packed
    s2 --> s6: config-reply [!configOk]
    s2 --> s3: config-reply
    s3 --> s6: [archiveBytes ≤ 0]
    s3 --> s4
    s4 --> s5: upload-ended [transferOk && (httpCode == 200 || httpCode == 2…]
    s4 --> s6: upload-ended
    s5 --> s0: notify-ended
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No upload runs. |  |
| Packing |  | normal | A thread collects and packs the log files. |  |
| Asking for storage |  | normal | The printer sends an encrypted, signed request. |  |
| Open archive |  | choice | The printer opens the archive and checks its size. |  |
| Uploading |  | normal | The archive is sent with a time limit of 60 seconds. |  |
| Reporting |  | normal | The printer tells the cloud that the archive is available. |  |
| Failed |  | normal | The upload ended early. The user can only find this in the log. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | request |  | Packing | A thread starts to pack the log files. | `uploaded = 0` |  | [`app_client_w4.cpp:819`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L819) |
| 1 | Failed | request |  | Packing | A new request starts from the beginning. | `uploaded = 0` |  | [`app_client_w4.cpp:819`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp#L819) |
| 2 | Packing | packed | `!haveToken` | Asking for storage | The token is missing. That is logged, and the upload goes on without it. |  |  | [`app_client_w10.cpp:668`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w10.cpp#L668) |
| 3 | Packing | packed |  | Asking for storage | The archive and the token go to the uploader. |  |  | [`app_client_w10.cpp:670`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w10.cpp#L670) |
| 4 | Asking for storage | config-reply | `!configOk` | Failed | The cloud gave no storage address. | returns `false` |  | [`oss_log_uploader.cpp:124`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/oss_log_uploader.cpp#L124) |
| 5 | Asking for storage | config-reply |  | Open archive | The printer has an address and prepares the file. |  |  | [`oss_log_uploader.cpp:128`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/oss_log_uploader.cpp#L128) |
| 6 | Open archive | automatic | `archiveBytes <= 0` | Failed | The archive is empty, so nothing is sent. | returns `false` |  | [`oss_upload_file_w56.cpp:86`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/oss_upload_file_w56.cpp#L86) |
| 7 | Open archive | automatic |  | Uploading | The transfer starts. The certificate of the server is not checked. |  |  | [`oss_upload_file_w56.cpp:119`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/oss_upload_file_w56.cpp#L119) |
| 8 | Uploading | upload-ended | `transferOk && (httpCode == 200 \|\| httpCode == 204)` | Reporting | The storage service accepted the archive. | `uploaded = 1` |  | [`oss_upload_file_w56.cpp:136`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/oss_upload_file_w56.cpp#L136) |
| 9 | Uploading | upload-ended |  | Failed | The transfer failed or the storage service refused it. There is no second try here. |  |  | [`oss_upload_file_w56.cpp:140`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/oss_upload_file_w56.cpp#L140) |
| 10 | Reporting | notify-ended |  | Idle | The cloud knows where the archive is. |  |  | [`oss_log_uploader.cpp:131`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/oss_log_uploader.cpp#L131) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `request` | Log request | The cloud asks for the log files. |
| `packed` | Packed | The archive is written to the printer storage. |
| `config-reply` | Storage address reply | The cloud answers the request for a storage address. |
| `upload-ended` | Upload ended | The file transfer returned. |
| `notify-ended` | Report sent | The report about the finished upload returned. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `haveToken` | input | bool | 1 |  | The printer holds a cloud token. |
| `configOk` | input | bool | 1 |  | The cloud answered the signed request with a storage address. |
| `archiveBytes` | input | int | 4096 | 0 to  | Size of the packed archive in bytes. |
| `transferOk` | input | bool | 1 |  | The upload finished without a transfer error. |
| `httpCode` | input | int | 200 |  | HTTP status returned by the storage service. |
| `uploaded` | output | bool | 0 |  | The archive reached the storage service. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `AppClient::createUploadLogPthread` | `0x1c4600` | code | [`app_client_w4.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w4.cpp) |
| `AppClient::logFileUpload` | `0x1cffe8` | code | [`app_client_w10.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/app_client_w10.cpp) |
| `OssLogUploader::uploadLogFile` | `0x261b40` | code | [`oss_log_uploader.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/oss_log_uploader.cpp) |
| `OssLogUploader::uploadFileToOss` | `0x25e4dc` | code | [`oss_upload_file_w56.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/oss_upload_file_w56.cpp) |
| `OssLogUploader::makeRequestData` | `0x25d77c` | code | [`oss_makereq_w58.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/oss_makereq_w58.cpp) |

## Findings

- The request is signed with a fixed time stamp instead of the current time.
- The signing secrets are compiled into the application.

## Open questions and notes

- The handler starts a thread named pthreadCopyLogfiles. The matched function with that name belongs to the USB log export, so the packing step of the cloud version is not confirmed.
- The two requests around the upload (requestEncryptConfig and notifyUploadSuccess) are not matched.
