# `firmwareExe` dependency and library inventory (AD5M Pro 5.2.0)

Inventory of every statically linked library and dynamically linked (`DT_NEEDED`) shared library in FlashForge's `firmwareExe` (`9,946,238 B`, SHA-256 `7cb00b58d26910948049ce7535f0b9fc30f1f7206572a73a7c4796f964e0c100`), together with Rebrew's `LIBRARY` vs `FUNCTION` attribution convention.

---

## 1. Rebrew library attribution rules

These rules keep upstream open-source libraries separate from FlashForge's own application code in the decompilation metrics:

- First-party FlashForge code (`../source/*.cpp`, `moc_*.cpp`, `qrc_*.cpp`): marked with Rebrew `FUNCTION` (`// FUNCTION: FWEXE 0x<va>` and `kind = "FUNCTION"` in `rebrew-functions.toml`).
- Statically linked third-party libraries (`librtmp`, `libqrencode`, `zlib`/`minizip`, `paho-mqtt`, `aliyun-oss-cpp-sdk`/`jsoncpp`/`tinyxml2`, `eglibc`/CRT): marked with Rebrew `LIBRARY` (`// LIBRARY: FWEXE 0x<va>` and `kind = "LIBRARY"` in `rebrew-functions.toml`), with the library name and pinned version recorded in `note` (e.g. `libqrencode 4.0.2`).
- Dynamically linked libraries (`DT_NEEDED`): live outside `firmwareExe` in `/opt/` and `/lib/` and are built separately as part of the stock rootfs ([`docs/plans/2026-12-11-full-stock-os-rebuild-plan.md`](../../docs/plans/2026-12-11-full-stock-os-rebuild-plan.md)).

---

## 2. Internal code breakdown (`.symtab`, `23,553` non-zero `FUNC`, `4,020,366 B`)

Measured directly from `firmwareExe`'s unstripped `.symtab` (`readelf -sW`):

| Category | Rebrew Kind | Functions | % Funcs | `.text` Bytes | % `.text` |
|---|---|---:|---:|---:|---:|
| FlashForge application (first-party) | `FUNCTION` | 5,209 | 22.1% | 2,482,496 B | 61.7% |
| Alibaba Cloud OSS C++ SDK + `jsoncpp` / `tinyxml2` | `LIBRARY` | 10,094 | 42.9% | 769,420 B | 19.1% |
| `libstdc++` / STL inline and weak templates | `LIBRARY` | 6,327 | 26.9% | 390,698 B | 9.7% |
| Eclipse Paho MQTT C `1.3.13` + C++ (`mqttpp`) `1.2` | `LIBRARY` | 656 | 2.8% | 166,108 B | 4.1% |
| Boost `1.58.0` inline and weak templates | `LIBRARY` | 840 | 3.6% | 125,900 B | 3.1% |
| `zlib 1.2.11` + `minizip` | `LIBRARY` | 130 | 0.6% | 44,872 B | 1.1% |
| `librtmp` | `LIBRARY` | 114 | 0.5% | 20,654 B | 0.5% |
| `libqrencode 4.0.2` | `LIBRARY` | 107 | 0.5% | 12,338 B | 0.3% |
| Qt `4.8.6` inline and weak templates | `LIBRARY` | 74 | 0.3% | 7,814 B | 0.2% |
| CRT / `eglibc 2.19` / `libgcc` | `LIBRARY` | 2 | 0.0% | 66 B | 0.0% |
| **Total (non-zero `FUNC`)** | n/a | **23,553** | **100.0%** | **4,020,366 B** | **100.0%** |

With `198` zero-byte symbols (mostly ARM/Thumb PLT and CRT stubs) added, `.symtab` has `23,751` defined `FUNC` entries in total.

---

## 3. Statically linked third-party dependencies (inside `firmwareExe`)

All compiled with Linaro GCC 4.9.4 (`4.9-2017.01`, `arm-linux-gnueabi`, `-mfloat-abi=soft -mthumb -O2`):

| Library | Pinned Version | Build Path Evidence in Binary | License | Upstream Source |
|---|---|---|---|---|
| Alibaba Cloud OSS C++ SDK | `master` (embeds `jsoncpp` and `tinyxml2`) | `/opt/AD4/tools/aliyun-oss-cpp-sdk-master` | Apache-2.0 / MIT | `github.com/aliyun/aliyun-oss-cpp-sdk` |
| Eclipse Paho MQTT C | `1.3.13` | `/opt/mqtt/paho.mqtt.c-1.3.13` | EPL-2.0 / EDL-1.0 | `github.com/eclipse-paho/paho.mqtt.c` |
| Eclipse Paho MQTT C++ (`mqttpp`) | `1.2` | `/opt/mqtt/paho.mqtt.cpp` | EPL-2.0 / EDL-1.0 | `github.com/eclipse-paho/paho.mqtt.cpp` |
| `zlib` + `minizip` | `1.2.11` | `zutil.c`, `adler32.c`, `crc32.c`, `zip.c`, `unzip.c`, `ioapi.c` | zlib | `zlib.net` / `github.com/madler/zlib` |
| `librtmp` | RTMPDump `2.4` era | `../source/librtmp/{amf,rtmp,hashswf,log,parseurl}.c` | LGPL-2.1 | `rtmpdump.mplayerhq.hu` |
| `libqrencode` | `4.0.2` (built with `-g -O2`) | `/opt/AD4/tools/qrencode-4.0.2` (17 DWARF CUs) | LGPL-2.1 | `github.com/fukuchi/libqrencode` |

> All six statically linked libraries above are pinned as shallow Git submodules under [`../../third_party/`](../../third_party/README.md) (`git submodule update --init --depth 1`), so they can be passed to `rebrew match-lib --source-dir`.

---

## 4. Dynamically linked dependencies (`DT_NEEDED`, 29 shared libraries)

Extracted from `readelf -d firmwareExe` (`RPATH=/opt/Guider3Plus/qt4.8.6/lib`, `INTERP=/lib/ld-linux.so.3`). Runtime library paths on the printer are configured by `/opt/PROGRAM/library/<ver>/env.cfg`.

### A. Open-source `/opt/` product libraries (Linaro GCC 4.9.4, `arm-linux-gnueabi`)
| SONAME(s) | Package and Exact Version | Stock Runtime Path | License | Upstream Source |
|---|---|---|---|---|
| `libQtCore.so.4`, `libQtGui.so.4`, `libQtNetwork.so.4` | Qt Embedded (QWS) `4.8.6` | `/opt/qt-4.8.6/lib/` | LGPL-2.1 | [`github.com/qt/qt` (`v4.8.6`)](https://github.com/qt/qt/tree/v4.8.6) (pinned submodule [`../../third_party/qt`](../../third_party/README.md)) |
| `libts.so.0` | tslib `1.12` | `/opt/tslib-1.12/lib/` | LGPL-2.1 | `github.com/libts/tslib` |
| `libssl.so.1.0.0`, `libcrypto.so.1.0.0` | OpenSSL `1.0.2d` | `/opt/openssl-1.0.2d/lib/` | OpenSSL | `openssl.org` (`OpenSSL_1_0_2d`) |
| `libcurl.so.4` | cURL `7.55.1` (linked to OpenSSL 1.0.2d) | `/opt/cloud/curl-7.55.1-https/lib/` | curl (MIT-like) | `curl.se` (`curl-7_55_1`) |
| `libboost_random.so.1.58.0`, `libboost_system.so.1.58.0`, `libboost_date_time.so.1.58.0` | Boost `1.58.0` | `/opt/cloud/boost/lib/` | BSL-1.0 | `boost.org` (`boost_1_58_0`) |
| `libavutil.so.56`, `libavformat.so.58`, `libavcodec.so.58`, `libavdevice.so.58`, `libavfilter.so.7`, `libpostproc.so.55`, `libswresample.so.3`, `libswscale.so.5` | FFmpeg `4.0.2` | `/opt/ffmpeg-4.0.2/lib/` | GPL-2.0+ / LGPL-2.1+ | `ffmpeg.org` (`n4.0.2`) |
| `libx264.so.148` | x264 (API 148) | `/opt/x264/lib/` | GPL-2.0+ | `code.videolan.org/videolan/x264` |
| `libssioclient_arm.so.1` | socket.io-client-cpp | `/opt/cloud/socketio/lib/` | MIT | `github.com/socketio/socket.io-client-cpp` |

### B. Proprietary cloud SDK (closed-source, headers shipped in OTA `nim.tar`)
| SONAME(s) | Package | Stock Runtime Path | Notes |
|---|---|---|---|
| `libnim.so`, `libnim_chatroom.so` | NetEase Yunxin IM SDK | `/opt/nim/lib/` | Closed-source cloud messaging SDK; `nim/include/*.h` C headers are shipped inside `nim.tar`, which allows clean-room no-op stub `.so`s for offline builds. |

### C. System C / C++ runtime (`/lib/`, Linaro `eglibc 2.19` / GCC 4.9.4 ABI)
| SONAME(s) | Package | Notes |
|---|---|---|
| `ld-linux.so.3`, `libc.so.6`, `libm.so.6`, `libpthread.so.0`, `libdl.so.2` | glibc / eglibc (`2.19` build ABI, max `VERNEED` `GLIBC_2.17`) | Pure soft-float EABI (`-mfloat-abi=soft`). |
| `libstdc++.so.6`, `libgcc_s.so.1` | GCC 4.9.4 runtime (`GLIBCXX_3.4.20`, `CXXABI_1.3.5`) | Pre-GCC-5 C++98 string/list ABI (`_GLIBCXX_USE_CXX11_ABI=0`). |
