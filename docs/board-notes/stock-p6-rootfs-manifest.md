# Stock FlashForge 5.2.0 OTA and `p6` rootfs 1:1 manifest

Inventory of the files, ELF binaries, shared libraries and scripts needed for a 1:1 byte-identical rebuild of the stock FlashForge Adventurer 5M / 5M Pro `p6` (`rootfs.ext4`) userspace and 5.2.0 OTA payload in `ad5m-decomp`.

Modernized and clean-room OS replacements are in ReForge OS. This manifest tracks exact stock parity for `ad5m-decomp`.

---

## 1. Stock 5.2.0 OTA archive inventory (`Adventurer5MPro-5.2.0` and `Adventurer5M-5.2.0`)

### 1.1 Top-level OTA payload (13 files in Pro, 14 in 5M)

| File | Size (B) | SHA-256 (12) | Installed target path | Pro vs 5M |
|---|---:|---|---|---|
| `Cube-PLA-Test.gx` | 134,662 | `c8d167832293` | `/data/` and `/root/` | Identical |
| `boot.img` | 3,072,000 | `b721deddbb0e` | `/opt/boot.img` (800×480×4 BGRA raw splash) | Identical |
| `start.img` | 3,072,000 | `01cb6eb1d0ba` | Written to `/dev/fb0` at OTA start | Identical |
| `end.img` | 3,072,000 | `9eaeb9e47757` | Written to `/dev/fb0` at OTA end | Identical |
| `flashforge_init.sh` | 6,266 | `7494f9f0b71e` | Executed in-place from `/data/update/` or `/mnt/` | Differs (5M: `6,436 B`, `ed7a262d53bb`) |
| `freecach.sh` | n/a | n/a | `/opt/freecach.sh` | 5M only (`363 B`) |
| `inittab` | 1,284 | `52030eb5a9e0` | `/etc/inittab` | Identical |
| `shadow` | 273 | `2b1a715816c9` | `/etc/shadow` | Identical |
| `mencoder` | 20,487,189 | `7141547bc9e8` | `/opt/mencoder` | Identical |
| `play` | 39,085 | `39bc9ad3f764` | Executed in-place at OTA end (`$WORK_DIR/play`) | Identical |
| `control-2.2.3.tar.xz` | 3,276,800 | `c39d4f708e4c` | `/opt/PROGRAM/control/2.2.3/` | 0 inner file diffs |
| `kernel-2.1.6.tar.xz` | 10,014,720 | `ab1c32f650d1` | `/opt/PROGRAM/kernel/2.1.6/` | 0 inner file diffs |
| `library-2.5.0.tar.xz` | 13,895,680 | `d16f2a14dcbf` | `/opt/PROGRAM/library/2.5.0/` | 0 inner file diffs |
| `software-5.2.0.tar.xz` | 11,591,680 | `74979bf6bd17` | `/opt/PROGRAM/software/5.2.0/` | 4 file diffs (`auto_run.sh`, `run.sh`, `firmwareExe`, `md5sum.list`) |

### 1.2 Contents of the inner tarballs

- `control-2.2.3.tar.xz` (8 files, 0 Pro/5M diffs): `Mainboard-20230831.bin` (`38,812 B`, rebuilt byte-identically), `Eboard-20231012.hex` (`94,590 B`, rebuilt byte-identically), `NationsCommand`, `IAPCommand`, `mcu.img`, `Update`, `run.sh`, `md5sum.list`.
- `kernel-2.1.6.tar.xz` (9 files, 0 Pro/5M diffs): `uImage` (`5,195,072 B`, rebuilt byte-identically), `sunxi.dtb` (`55,093 B`, rebuilt byte-identically), `8821cu.ko` (`2,441,368 B`, rebuilt byte-identically), `bootlogo.bmp` and `fastbootlogo.bmp` (identical), `rcS`, `udhcpd.conf`, `run.sh`, `md5sum.list`.
- `library-2.5.0.tar.xz` (7 files + 68 inside `nim.tar`, 0 Pro/5M diffs): `ffstartup-arm`, `ffstartup.cfg`, `env.cfg`, `create-rsa.sh`, `nim.tar` (66 NetEase Yunxin IM headers + `libnim.so` + `libnim_chatroom.so`), `run.sh`, `md5sum.list`.
- `software-5.2.0.tar.xz` (26 files, 4 Pro/5M diffs): `firmwareExe` (`9,946,238 B` Pro / `9,941,432 B` 5M), `auto_run.sh`, `rcS` (identical to `kernel/rcS`), `run.sh`, `ntpclient`, `serial-test`, `zip`, `network/{hostapd,iwlist,wifi_reconnect}`, `config/server.json`, `client/*` (13 HTTP web UI assets), `firstVersion`, `md5sum.list`.

---

## 2. The 14 ELF binaries and shared libraries in the stock 5.2.0 OTA

All 14 ELFs are ARM 32-bit LSB (`EM_ARM`, EABI5). Except for Go (`ffstartup-arm`) and the kernel module (`8821cu.ko`), all use soft-float ABI (`0x5000202` / `0x5000200`) and `/lib/ld-linux.so.3`.

| # | Path | Size (B) | SHA-256 (12) | Type | Toolchain (`.comment`) | `.symtab` / DWARF | Upstream and rebuild status |
|---|---|---:|---|---|---|---|---|
| 1 | `sub-kernel/8821cu.ko` | 2,441,368 | `7c0a03672622` | `REL` | Linaro GCC 5.3.1 | 11,815 / yes | Byte-identical (`7c0a0367…`) |
| 2 | `sub-software/firmwareExe` | 9,946,238 | `7cb00b58d269` | `EXEC` | Linaro GCC 4.9.4 | 60,204 / yes | In progress with Rebrew (`lab/firmwareexe-rebrew/`) |
| 3 | `mencoder` | 20,487,189 | `7141547bc9e8` | `EXEC` static | Linaro GCC 4.9.4 | 36,108 / yes | Built and verified (MPlayer/MEncoder 1.2.1 + static zlib, `0x5000202`, `qemu-arm -ovc/-of/-oac help` output identical) via [`build-stock-opt-libs.sh`](../../tools/build/build-stock-opt-libs.sh) |
| 4 | `play` | 39,085 | `39bc9ad3f764` | `EXEC` | Linaro GCC 4.9.4 | 545 / yes | 0 diffs (`.text`/`.rodata`/`.data`/`.bss`, 106/106 functions) in [`lab/tools-rebrew/play/`](../../lab/tools-rebrew/play/) |
| 5 | `sub-control/IAPCommand` | 18,666 | `87007f226836` | `EXEC` | Linaro GCC 4.9.4 | 201 / yes | 0 diffs (`.text`/`.rodata`/`.data`/`.bss`, 26/26 functions) in [`lab/tools-rebrew/iapcommand/`](../../lab/tools-rebrew/iapcommand/) |
| 6 | `sub-control/NationsCommand` | 40,343 | `0743e57d8cef` | `EXEC` | Linaro GCC 4.9.4 | 340 / yes | 0 diffs (`.text`/`.rodata`/`.data`, 78/78 functions) in [`lab/tools-rebrew/nationscommand/`](../../lab/tools-rebrew/nationscommand/) |
| 7 | `sub-library/ffstartup-arm` | 2,781,568 | `0c7a45215de7` | `EXEC` static | Go `go1.10.4` | 4,055 / yes | 37/37 functions EXACT (`qemu-arm` PASS) in [`lab/tools-rebrew/ffstartup-arm/`](../../lab/tools-rebrew/ffstartup-arm/) |
| 8 | `sub-software/serial-test` | 26,347 | `b2574f188da0` | `EXEC` | Linaro GCC 4.9.4 | 242 / yes | 0 diffs (`.text`/`.rodata`/`.data`, 24/24 functions) in [`lab/tools-rebrew/serial-test/`](../../lab/tools-rebrew/serial-test/) |
| 9 | `sub-software/ntpclient` | 18,268 | `7e91deed8081` | `EXEC` | Linaro GCC 4.9.4 | stripped | Built and ABI-verified (`0x5000202`, `/lib/ld-linux.so.3`) via [`build-stock-opt-libs.sh`](../../tools/build/build-stock-opt-libs.sh) |
| 10 | `sub-software/zip` | 165,861 | `d4d2e30f37f7` | `EXEC` | Linaro GCC 4.9.4 | 726 / yes | Built and ABI-verified (Info-ZIP Zip 3.0, GCC 4.9.4, `0x5000202`) via [`build-stock-opt-libs.sh`](../../tools/build/build-stock-opt-libs.sh) |
| 11 | `sub-software/network/hostapd` | 1,004,676 | `287a1859ca2e` | `EXEC` | stripped (Linux 3.2 ABI) | stripped | Built and ABI-verified (`hostapd 2.7` + `libnl-3.2.25` + OpenSSL 1.0.2d, `0x5000202`) via [`build-stock-opt-libs.sh`](../../tools/build/build-stock-opt-libs.sh) |
| 12 | `sub-software/network/iwlist` | 49,456 | `c8f631d5a922` | `EXEC` | Linaro GCC 5.3.1 | 417 / yes | Built and ABI-verified (`wireless_tools.29`, `0x5000202`) via [`build-stock-opt-libs.sh`](../../tools/build/build-stock-opt-libs.sh) |
| 13 | `sub-library/nim/.../libnim.so` | 5,658,009 | `82d9959c12e0` | `DYN` | Linaro GCC 4.9.4 | 38,636 / yes | In progress: closed-source NetEase NIM SDK v9.1.15; a clean-room ABI stub (`15/15` `nim_*` symbols) is built and verified in [`build-stock-opt-libs.sh`](../../tools/build/build-stock-opt-libs.sh) |
| 14 | `sub-library/nim/.../libnim_chatroom.so` | 4,733,953 | `9b586fc164f3` | `DYN` | Linaro GCC 4.9.4 | 32,441 / yes | In progress: closed-source NetEase NIM Chatroom SDK; a clean-room ABI stub is built and verified in [`build-stock-opt-libs.sh`](../../tools/build/build-stock-opt-libs.sh) |

---

## 3. Base `p6` `/opt/` runtime libraries required by `firmwareExe` (not in the OTA)

Taken from `sub-library/env.cfg`, `firmwareExe` `DT_NEEDED` (29 libs), and `stock-rootfs-provenance.md`; built and ABI-verified via [`tools/build/build-stock-opt-libs.sh`](../../tools/build/build-stock-opt-libs.sh):

| `/opt/` path on `p6` | Exact stock version | Libraries / role | Status (`build-stock-opt-libs.sh --verify`) |
|---|---|---|---|
| `/opt/qt-4.8.6/` | Qt Embedded (QWS) 4.8.6 | `libQtCore.so.4`, `libQtGui.so.4`, `libQtNetwork.so.4`, fonts, plugins | Built and ABI-verified (out-of-tree from `third_party/qt`, `0x5000202`) |
| `/opt/tslib-1.12/` | tslib 1.12 | `libts.so.0`, `ts.conf`, `pointercal` (`LD_PRELOAD` in `env.cfg`) | Built and ABI-verified (`libts.so.0`, `0x5000202`) |
| `/opt/openssl-1.0.2d/` | OpenSSL 1.0.2d | `libssl.so.1.0.0`, `libcrypto.so.1.0.0`, `openssl` CLI | Built and ABI-verified (`libssl/libcrypto.so.1.0.0` + `openssl`, `0x5000202`) |
| `/opt/cloud/curl-7.55.1-https/` | cURL 7.55.1 | `libcurl.so.4` | Built and ABI-verified (`libcurl.so.4`, links OpenSSL 1.0.2d, `0x5000202`) |
| `/opt/cloud/boost/` | Boost 1.58.0 | `libboost_random/system/date_time.so.1.58.0` | Built and ABI-verified (3 `.so.1.58.0` libs, `0x5000202`) |
| `/opt/cloud/socketio/` | socket.io-client-cpp 1.6.1 | `libssioclient_arm.so.1` | Built and ABI-verified (`0x5000202`, 15/15 `ssio::` symbols match `firmwareExe`) |
| `/opt/ffmpeg-4.0.2/` | FFmpeg 4.0.2 | `libav{util,format,codec,device,filter}`, `libpostproc`, `libsw{resample,scale}` | Built and ABI-verified (all 8 `.so`s, links `libx264.so.148`, `0x5000202`) |
| `/opt/x264/` | x264 (API 148) | `libx264.so.148` | Built and ABI-verified (`libx264.so.148`, `0x5000202`) |
| `/opt/mjpg-streamer/` | mjpg-streamer | `mjpg_streamer`, `input_uvc.so`, `output_http.so`, `input_file.so`, `output_file.so` | Built and ABI-verified (5 ELFs, `0x5000202`, `/lib/ld-linux.so.3`) |
| `/opt/klipper/` | Klipper v0.11.0 (+ FF fork) | Printer host + `c_helper.so` | Built (`BR2_PACKAGE_AD5M_KLIPPER=y`) |
| `/opt/Python-3.7.11/` + `/opt/libffi-3.4.4/` | Python 3.7.11 + libffi 3.4.4 | Klipper host runtime | In progress: replaced by Buildroot Python 3 + `libffi` |

---

## 4. Script and config diffs: stock OTA vs `br-external/board/ad5m/stock/rootfs-overlay/`

| Stock OTA file | Overlay path | Differences and actions for 1:1 parity |
|---|---|---|
| `sub-kernel/rcS` & `sub-software/rcS` | `etc/init.d/rcS` | Fixed `tinymix set "ADC3 Input MIC3 Boost Switch" 1`; stock also invokes `/etc/adb_conf.sh start &` |
| `inittab` | `etc/inittab` | Added stock `/dev/fd`, `/dev/stdin`, `/dev/stdout`, `/dev/stderr` symlinks; stock also runs `swapon -a` and leaves `ctrlaltdel` commented out |
| `sub-kernel/udhcpd.conf` | `etc/udhcpd.conf` | Stock: `192.168.0.2–230`, `max_leases 16`, `router 192.168.0.1`, `dns 8.8.8.8 114.114.114.114`, `lease_file /tmp/conf/udhcpd.leases` |
| `sub-software/auto_run.sh` | `opt/auto_run.sh` | Stock passes `-f /opt/PROGRAM/ffstartup.cfg &` (overlay uses `-c`), lets `firmwareExe` launch Klipper, and runs `reboot -f` after MCU `Update` |
| `sub-library/ffstartup.cfg` + `env.cfg` | `opt/PROGRAM/ffstartup.cfg` | Stock uses `[common]`/`[startup]`/`[env]` INI schema + `env.cfg`; overlay uses clean-room `[program]` schema for `ffstartup-compat.c` |
| `sub-library/create-rsa.sh` | `bin/create-rsa.sh` | Stock uses `/opt/openssl-1.0.2d/bin/openssl` and also writes DES3-encrypted `private.pem` |
| `shadow`, `config/server.json`, `client/*` | *(not in overlay)* | Missing from overlay; needed for 1:1 stock rootfs tree |

---

## 5. Order of work to reach 1:1

1. Finish the `firmwareExe` decompilation (`lab/firmwareexe-rebrew/`) to 100%.
2. Done in [`lab/tools-rebrew/`](../../lab/tools-rebrew/README.md): decompile the 5 small unstripped first-party ELF tools (`play` 39 KB, `IAPCommand` 18 KB, `NationsCommand` 40 KB, `serial-test` 26 KB, `ffstartup-arm` Go 1.10.4). All have full `.symtab` + DWARF.
3. Stage exact stock `/opt/` runtime libraries compiled with Linaro GCC 4.9.4 (`-D_GLIBCXX_USE_CXX11_ABI=0`): Qt 4.8.6 QWS, tslib 1.12, OpenSSL 1.0.2d, cURL 7.55.1, Boost 1.58.0, FFmpeg 4.0.2, x264, socket.io-client-cpp, `ntpclient`, `mencoder`, `zip 3.0`, `hostapd 2.7`.
4. Stage verbatim stock init scripts, configs and web assets (`rcS`, `inittab`, `auto_run.sh`, `udhcpd.conf`, `ffstartup.cfg`, `env.cfg`, `create-rsa.sh`, `client/*`) and match stock `mke2fs` parameters for `p6`/`p7`.
