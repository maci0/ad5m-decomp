# firmwareExe: OTA / firmware-update path and why it is insecure

Reverse-engineered from `firmwareExe` (not stripped). The OTA logic is in `common/UpdateManager.cpp`
(Qt `UpdateManager`) on top of the `ffupserver` namespace (~85 methods, a libcurl-based cloud
update client; despite the name it opens no port). These findings feed into ReForge's own OTA design.

## Security summary
**Firmware is checked by MD5 only. There is no cryptographic signature verification on the update path.** The
RSA/openssl code in the binary is for cloud account binding (`UI/qrencodeApp.cpp`) and Polar
Cloud challenge signing (`cloud/PolarClient.cpp`), not firmware. An attacker who serves a
tampered package (or MITMs the download) and ships a matching `md5sum.list` can push arbitrary
unsigned firmware, which is unpacked into `/opt/PROGRAM/...` and executed as root via `system(".../run.sh")`.
A plaintext-HTTP dev update server is compiled into the shipping binary.

## 1. Update check
There are two endpoint generations:
- v2 (voxelshare/dev): `https://update.voxelshare.com/api/updates/check` and
  `http://10.33.11.172:32112/api/updates/check` (internal dev server, plaintext HTTP, shipped).
  POST JSON (`getCheckParamJson`); download-URL GET query `?app_id=&platform=&version=&entity_id=&hardware_version=`.
  Response fields: `message`, `detail`, `language`, `changelist`, `force_update`, `version`.
- legacy (sz3dp): `https://update.sz3dp.com:10443` / `update.cn.sz3dp.com:10443` path `/update`,
  `hz.sz3dp.com:11002`. Request: `ClientSN/Name/OEM/Version/BuildTime/Hardware`. Response:
  `KernelPackage/ControlPackage/LibraryPackage/SoftwarePackage` + per-component versions/descriptions.
- Runs on a worker thread (`UpdateManager::startCheckUpdatePthread`→`ffupserver::checkThreadFunc`);
  on hit emits `sig_findNewVersion()` → `UpdateMainDialog::findNewFirmware()`.

## 2. Download
- `UpdateManager::downloadLatestVersion()` → `ffupserver::UpdateServerImpl::download(...)` →
  `downloadThreadFunc`, per-component progress CBs (kernel/control/library/software).
- Download URL via `/api/updates/v2/download_url`; payload ultimately from Alibaba OSS
  (aliyun-sdk-cpp linked).
- Package format: one `.tar.xz` per component (`kernel-`/`control-`/`library-`/`software-`+ver+`.tar.xz`).
  There are four `PackageType`s and no signed-container format.
- Staging under `/opt/PROGRAM/{kernel,control,library,software}/`; `software/` holds versioned
  subdirs. Temp-then-swap: `decompressPacketToTempDir()` → `renameTempDirToVersionDir()`.

## 3. Integrity: MD5 only, no signature
`common/UpdateManager.cpp` string group: `tar -xvf`, `rm -rf`, `/run.sh`, `software/`, `kernel-`,
`.tar.xz`, `/md5sum.list`, `md5sum.list check error.`, `system`. Functions: `getFileMD5SUM`,
`checkPacketDamage`, `checkAllPacketDamage`, `checkDecompressedPacketDamage`. Each compares against
the package's bundled `/md5sum.list` (attacker-controlled, travels inside the package).
The only RSA/verify primitives in the binary belong to qrencode cloud-binding and PolarClient
challenge, not to firmware. The authenticity of the firmware is therefore not checked.

## 4. Apply / flash
`startInstallUpdatePackets()` → `upgradeFirewareToPrinter()`:
1. MD5-verify each `.tar.xz` vs `/md5sum.list`.
2. `system("tar -xvf <pkg>")` into temp dir, re-verify extracted files.
3. `renameTempDirToVersionDir()` swaps into `/opt/PROGRAM/software/<version>/` (+ kernel/control/
   library), `rm -rf` old.
4. `system(".../run.sh")` runs the per-package install/activation script, which ships inside the
   (unsigned) package, as root. A tampered package therefore gives direct root RCE.
   Then `sig_upgradeCompleted()` and a reboot.
- **No A/B or recovery partition.** (`RecoveryProgressDialog`/`checkz` resume a print after power loss;
  they are not firmware recovery. `mainStartUncompress`/`UncompressDialog` extract 3MF/gcode jobs.
  `checkAppFrist`/`checkZFrist` are first-run UI flags in Config.)

## ffupserver role
This is the embedded cloud-update client (libcurl). `NetworkManager::{get,post,download}`,
`UpdateServerImpl::{checkUpdate,checkUpdateForNewServer,download,getUpdateDownLoadUrl,feedback}`,
types `CheckParam/ResponseResult/PackageUpdateInfo/DownloadParam/PackageType`. It does not listen or bind.

## Security issues and the resulting ReForge OTA requirements
1. Authenticate the firmware: use a detached signature (Ed25519 / RSA-PSS) over the whole package
   with a baked-in trusted pubkey, verified before unpack. Never trust an in-archive checksum
   manifest as the trust root.
2. Strip dev endpoints (`http://10.33.11.172:32112`) from production.
3. Even HTTPS to OSS without payload signing allows arbitrary firmware if the bucket/check server is abused.
4. `system("tar")` + `system("run.sh")` is root RCE by design; signing must cover `run.sh`.
5. Use SHA-256+ (MD5 is broken) and only as a post-signature corruption check.
6. Consider dual-bank A/B with rollback (current flow can brick on a bad swap).

## Companion tool
`tools/ota/check-ff-update.py` is a read-only checker built from this analysis. It queries the
v2/legacy endpoints above, compares the advertised version against the running one, and reports
availability (it never downloads or flashes). See `tools/ota/README.md`.

## Update-check request in full (2026-06-04)

Two request generations live in the binary; the live server only honours the newer one.

Old scheme: `ffupserver::UpdateServerImpl::getCheckParamJson` POSTs JSON keyed
`SN / VID / PID / Name / OEMName / Version / BuildTime / HardwareVersion /
{Kernel,Control,Library,Software}Version` (`Version` = `%d.%d.%d`, `BuildTime` =
`%Y-%m-%d %H:%M:%S`). The production server now answers `405` to POST, so this path is dead.

New scheme: `ffupserver::UpdateServerImpl::checkUpdateForNewServer` builds a GET:

```
/api/updates/check?app_id=%d&platform=%d&version=%d.%d.%d&entity_id=%d&hardware_version=%s
```

(internal validation string: `invalid params(vid|pid|packageVersions)`.) Response is a
`{code,message,data{list[{version, changelist, force_update, language(zh-CN/en), detail}]}}`
envelope; `code 1306` = "Latest release version not found".

The real request was captured from a live AD5M Pro (2026-06-04) by preloading a libcurl
`CURLOPT_URL`/`CURLOPT_HTTPHEADER` logger into stock firmwareExe (`LD_PRELOAD` via its
`env.cfg`) and reading the boot-time check. The request on the wire is a bare GET (snake_case params,
no auth headers; the hook logged zero `HDR:` lines):

```
GET …/api/updates/check?app_id=<id>&platform=29&version=<ver>&entity_id=<serial>&hardware_version=2.0.0
```

- `platform=29` = AD5M Pro. `hardware_version=2.0.0`. `entity_id` = the printer serial
  (a string, not a cloud id, which is why the check needs no cloud account). `38`/`29`
  are the `checkUpdate` immediates next to the USB VID `0x2B71` / PID `0x0024`.
- The stock UI checks four component packages, each with its own `app_id` + version:
  `app_id=35` is the main firmware (carries the `v5.1.x` release), `36/37/38` are
  control/library/software (e.g. software=`38` reports a `2.1.x` version). The boot log
  showed only the `38` check because the forge-x `/etc/hosts` blackhole
  (`update.voxelshare.com → 127.0.0.1`, rewritten each boot by the mod's `S00init`) failed
  that first connect fast and the rest never ran.

Server answer (the firmware package, `app_id=35`/`platform=29`):

```json
{"code":0,"message":"OK","data":{"list":[{"version":"v5.1.4",
  "detail":[{"language":"zh-CN","changelist":"…"},{"language":"en","changelist":"…Flash Studio…"}],
  "force_update":0,"update_type":0}]}}
```

So the latest AD5M Pro firmware is `v5.1.4`: querying `app_id=35` with `version` ≤ 5.1.3
returns it (`update_available`), with 5.1.4+ returns `code 1306` ("Latest release version not
found" = up to date). The version axis is the `5.1.x` build (the `/opt/PROGRAM/software/<ver>`
dir). `app_id=38` (software, the one the boot check logged first) has no release, hence
1306; that result came from the wrong package id, not from a missing header. Legacy
`update[.cn].sz3dp.com:10443` + `hz.sz3dp.com:11002` are unreachable (refused). Companion
tool: `check-ff-update.py --model ad5m-pro` (presets `app_id=35 platform=29 hw=2.0.0`).
