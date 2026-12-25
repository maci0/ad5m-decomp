# Stock First-Party Userspace ELF Tools (`lab/tools-rebrew/`)

Clean-room C/C++/Go decompilations of FlashForge's 5 standalone unstripped first-party ELF utilities from the stock 5.2.0 OTA.

| Tool | Language & Toolchain | TUs / Packages | Functions Matched | `.text` / Binary Match | `.rodata` / `.data` | Build & Verify |
|---|---|---|---|---|---|---|
| [`play/`](play/) | C++ (`-O0 -pthread`, Linaro GCC 4.9.4) | 2 (`buzzer.cpp`, `main.cpp`) | **106 / 106 (100%)** | **7,592 / 7,592 B (0 diffs)** | **1,388 B / 44 B (0 diffs)** | `python3 lab/tools-rebrew/play/build.py` |
| [`serial-test/`](serial-test/) | C++ (`-O0`, Linaro GCC 4.9.4) | 3 (`Serial.cpp`, `Print.cpp`, `Main.cpp`) | **24 / 24 (100%)** | **5,216 / 5,216 B (0 diffs)** | **740 B / 108 B (0 diffs)** | `python3 lab/tools-rebrew/serial-test/build.py` |
| [`nationscommand/`](nationscommand/) | C++ (`-O2 -Wl,-O1`, Linaro GCC 4.9.4) | 6 (`main`, `Serial`, `ParseInputParam`, `ISPCommand`, `Gpio`, `N32Isp`) | **78 / 78 (100%)** | **15,432 / 15,432 B (0 diffs)** | **2,856 B / 8 B (0 diffs)** | `python3 lab/tools-rebrew/nationscommand/build.py` |
| [`iapcommand/`](iapcommand/) | C (`-O3 -std=gnu99`, Linaro GCC 4.9.4) | 6 (`main`, `hexfile`, `memmap`, `serial`, `stm32`, `gpio`) | **25 / 26 EXACT (96.2%)** *(26/26 exact VA & size)* | `3,439 / 3,584 B` *(only `stm32Write` GCC `cse2`/`jump2` diff)* | **972 B / 8 B (0 diffs)** | `python3 lab/tools-rebrew/iapcommand/build.py` |
| [`ffstartup-arm/`](ffstartup-arm/) | Go (`go1.10.4`, `GOARCH=arm GOARM=5 CGO_ENABLED=0`) | 3 pkgs / 6 files (`main`, `logger`, `core`) + `goconfig` | **37 / 37 EXACT (100%)** | `2,781,621 B` vs `2,781,568 B` (`+53 B` DWARF path) | `qemu-arm` stock `ffstartup.cfg` + `env.cfg` PASS | `python3 lab/tools-rebrew/ffstartup-arm/build.py` |

**Combined:** **270 / 271 functions (99.63%)** matched; **4 of 5** binaries **100.00% EXACT** (`play`, `serial-test`, `NationsCommand`, `ffstartup-arm`).

Run all five build & verification checks at once:

```bash
make test-tools-rebrew
```
