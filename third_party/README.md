# Third-Party Upstream Submodules

Pinned shallow (`shallow = true`) upstream Git submodules for open-source libraries statically linked into FlashForge AD5M / AD5M Pro binaries (`firmwareExe` and N32G455 MCUs).

## Initializing Submodules

```bash
make setup              # recommended: init submodules, stage Qt 4.8.6 headers (syncqt), check env
make setup-submodules   # submodules only: git submodule sync --recursive && git submodule update --init --depth 1
```

## Pinned Submodule Inventory

| Path | Upstream | Pin | License | Used By |
|---|---|---|---|---|
| `third_party/aliyun-oss-cpp-sdk` | [`aliyun/aliyun-oss-cpp-sdk`](https://github.com/aliyun/aliyun-oss-cpp-sdk) | `1106f4c0` (`master`, embeds `jsoncpp` & `tinyxml2`) | Apache-2.0 / MIT | [`lab/firmwareexe-rebrew/`](../lab/firmwareexe-rebrew/README.md) (`rebrew match-lib`) |
| `third_party/paho.mqtt.c` | [`eclipse-paho/paho.mqtt.c`](https://github.com/eclipse-paho/paho.mqtt.c) | **`v1.3.13`** (`07a87578`) | EPL-2.0 / EDL-1.0 | [`lab/firmwareexe-rebrew/`](../lab/firmwareexe-rebrew/README.md) (`rebrew match-lib`) |
| `third_party/paho.mqtt.cpp` | [`eclipse-paho/paho.mqtt.cpp`](https://github.com/eclipse-paho/paho.mqtt.cpp) | **`v1.2.0`** (`33921c8b`) | EPL-2.0 / EDL-1.0 | [`lab/firmwareexe-rebrew/`](../lab/firmwareexe-rebrew/README.md) (`rebrew match-lib`) |
| `third_party/zlib` | [`madler/zlib`](https://github.com/madler/zlib) | **`v1.2.11`** (`cacf7f1d`, includes `contrib/minizip`) | zlib | [`lab/firmwareexe-rebrew/`](../lab/firmwareexe-rebrew/README.md) (`rebrew match-lib`) |
| `third_party/libqrencode` | [`fukuchi/libqrencode`](https://github.com/fukuchi/libqrencode) | **`v4.0.2`** (`59ee597f`) | LGPL-2.1 | [`lab/firmwareexe-rebrew/`](../lab/firmwareexe-rebrew/README.md) (`rebrew match-lib`) |
| `third_party/rtmpdump` | [`mirror/rtmpdump`](https://github.com/mirror/rtmpdump) | `6f6bb135` (`2.4` era `librtmp`) | LGPL-2.1 | [`lab/firmwareexe-rebrew/`](../lab/firmwareexe-rebrew/README.md) (`rebrew match-lib`) |
| `third_party/klipper` | [`Klipper3d/klipper`](https://github.com/Klipper3d/klipper) | **`v0.11.0`** (`e02b7256`) | GPL-3.0 | [`lab/mcu-rebrew/`](../lab/mcu-rebrew/README.md) (MCU core reference) |
| `third_party/n32g45x-sdk` | [`NSING-Community/N32G45x-SDK`](https://github.com/NSING-Community/N32G45x-SDK) | `6e6de862` | BSD-3-Clause | [`lab/mcu-rebrew/`](../lab/mcu-rebrew/README.md) (StdPeriph reference) |
| `third_party/qt` | [`qt/qt`](https://github.com/qt/qt) | **`v4.8.6`** (`343df131`) | LGPL-2.1 | [`lab/firmwareexe-rebrew/`](../lab/firmwareexe-rebrew/README.md) (Qt 4.8.6 headers & inline/template matching) |

## Binary Toolchains (Not Submodules)

Cross-toolchains (Linaro GCC `4.9.4`, `5.3.1`, `7.2.1`, `gcc-arm-none-eabi 10.3-2021.10`, Xtensa XCC `14.04`) are excluded from `.gitmodules` and fetched on demand into untracked `build/toolchains/` — see [`docs/REBUILDING-FROM-SOURCE.md`](../docs/REBUILDING-FROM-SOURCE.md).
