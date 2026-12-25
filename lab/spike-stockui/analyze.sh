#!/usr/bin/env bash
# Static analysis of extracted firmwareExe: ELF metadata, Klipper socket/JSON-RPC/custom objects,
# Qt4 display requirements, NIM/RTMP/OpenSSL deps, and C++ class summary.
# Usage: lab/spike-stockui/analyze.sh  (requires file, readelf, strings, nm, c++filt, python3)
# LIBRARY re-audit 2026-12-15: spike binds no LIBRARY rows; Qt/libstdc++ attribution via rebrew match-lib (toml lane) only.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
EXTRACTED="${SCRIPT_DIR}/extracted"
FW_EXE="${EXTRACTED}/firmwareExe"

die() { echo "ERROR: $*" >&2; exit 1; }
h1()  { echo ""; echo "##############################################################################"; echo "## $*"; echo "##############################################################################"; }
h2()  { echo ""; echo "--- $* ---"; }

for tool in file readelf strings nm c++filt python3; do
    command -v "${tool}" >/dev/null 2>&1 || die "required tool not found on PATH: ${tool} (install binutils / file)"
done

[ -f "${FW_EXE}" ] || die "firmwareExe not found at ${FW_EXE} — run extract.sh first."

echo "============================================================"
echo " firmwareExe Static Analysis"
echo " Source: ${FW_EXE}"
echo " Date  : $(date -u '+%Y-%m-%dT%H:%M:%SZ')"
echo "============================================================"

h1 "1. ELF METADATA"
h2 "File type"
file "${FW_EXE}"

h2 "ELF header (arch/ABI)"
readelf -h "${FW_EXE}" 2>/dev/null | grep -E '(Class|Data|Version|OS/ABI|Machine|Flags)' || true

h2 "Dynamic interpreter"
readelf -l "${FW_EXE}" 2>/dev/null | grep -E 'interpreter|INTERP' | head -5 || true

h2 "NEEDED shared libraries"
readelf -d "${FW_EXE}" 2>/dev/null | grep NEEDED | awk '{print $5}' | tr -d '[]' | sort | while read -r lib; do
    echo "  ${lib}"
done || true

h1 "2. KLIPPY API SOCKET + PROTOCOL"
h2 "Socket path candidates (/tmp/* , uds)"
strings "${FW_EXE}" | grep -E '(/tmp/[a-zA-Z0-9_]+|\.sock|uds)' | grep -vE '(Bash|curl|http|rtmp|pid|lock|wpa)' | sort -u || true

h2 "Klipper startup detection"
strings "${FW_EXE}" | grep -iE '(klipper.*start|start.*klipper|start\.sh|readyKlipper|checkKlipper|pthreadCheck)' | grep -vE '_ZN|_ZTV|_ZTI|_ZTS' | sort -u || true

h2 "JSON-RPC methods used"
strings "${FW_EXE}" | grep -E '"method"' | sort -u || true

h2 "Full objects/query payload (the canonical klippy objects firmwareExe needs)"
strings "${FW_EXE}" | grep '"objects/query"' | head -5 || true

h2 "gcode/script calls"
strings "${FW_EXE}" | grep '"gcode/script"' | head -10 || true

h2 "Other API calls"
strings "${FW_EXE}" | grep -iE '(gcode/subscribe_output|gcode/restart|gcode/firmware_restart)' | sort -u || true

h1 "3. KLIPPY OBJECTS REQUIRED (from objects/query payload)"
h2 "Objects in the canonical status query"
strings "${FW_EXE}" | grep '"objects/query"' | python3 -c "
import sys, json, re
for line in sys.stdin:
    m = re.search(r'\"objects\":\s*(\{[^}]+\})', line)
    if m:
        try:
            objs = json.loads(m.group(1))
            for name, fields in sorted(objs.items()):
                print(f'  [{name}]  fields={fields}')
        except Exception as e:
            print(f'  parse error: {e}')
            print(f'  raw: {line[:200]}')
" 2>/dev/null || true

h2 "Config sections referenced in gcode/startup patterns"
strings "${FW_EXE}" | grep -E '^\[(temperature_sensor|fan_generic|filament_switch_sensor|gcode_button|heater_bed|extruder|toolhead|pause_resume|print_stats|virtual_sdcard|webhooks)([[:space:]]|\])' | sort -u || true

h1 "4. FLASHFORGE CUSTOM OBJECTS (the gap vs upstream klippy)"
h2 "weightValue references"
strings "${FW_EXE}" | grep -iE '(weightValue|weight.?sensor|load.?cell)' | grep -vE '_ZN|_ZT' | sort -u || true

h2 "tvocValue references"
strings "${FW_EXE}" | grep -iE '(tvocValue|tvoc)' | grep -vE '_ZN|_ZT|\.png|\.gif|background' | sort -u || true

h2 "gcode_button btn_power references"
strings "${FW_EXE}" | grep -iE '(btn_power|gcode_button.btn)' | sort -u || true

h2 "QUERY_BUTTON check_level_pin references"
strings "${FW_EXE}" | grep -iE '(check_level_pin|QUERY_BUTTON)' | sort -u || true

h2 "Custom config sections (from printer.cfg includes)"
strings "${FW_EXE}" | grep -E '^\[(fan_generic (pcb_fan|internal_fan|external_fan|level_pin|fanM106|chamber_fan)|filament_switch_sensor e[01]_sensor)(\]|[[:space:]])' | sort -u || true

h2 "SET_FAN_SPEED gcode commands (verify fan names)"
strings "${FW_EXE}" | grep -E '^SET_FAN_SPEED' | sort -u || true

h2 "Serial port references (eboard)"
strings "${FW_EXE}" | grep -E '(/dev/tty|bootserial|eboard)' | grep -vE '_ZN|_ZT' | sort -u || true

h1 "5. QT EMBEDDED DISPLAY REQUIREMENTS"
h2 "Qt display backend (from env.cfg)"
grep -E '(QWS|QT|TSLIB|LD_PRELOAD|LD_LIBRARY)' "${SCRIPT_DIR}/extracted/env.cfg" 2>/dev/null | grep -v '^#' | head -30 || true

h2 "Launch arguments (from ffstartup.cfg AppArgs)"
grep -E '(AppArgs|AppName|EnvFile)' "${SCRIPT_DIR}/extracted/ffstartup.cfg" 2>/dev/null || true

h2 "Required devices"
echo "  /dev/fb0         — framebuffer (LinuxFB backend, 480×800 portrait)"
echo "  /dev/input/event0 — touchscreen (tslib calibration via TSLIB_TSDEVICE)"
echo ""
echo "  NOTE: env.cfg declares QT_QPA_PLATFORM=linuxfb:tty=/dev/fb0:size=480x800"
echo "  (device is 480 wide x 800 tall portrait, rotated by hardware)"
echo "  Our qemu virtio-gpu fb is 800x480 landscape — rotation mismatch."
echo "  QWS_DISPLAY=transformed:rot0:LinuxFB:... suggests no rotation applied,"
echo "  meaning the app was designed for a 480x800 physical screen."
echo "  If qemu fb is 800x480 the UI may render upside-down / clipped."

h1 "6. ADDITIONAL DEPENDENCIES"
h2 "NIM SDK (Netease IM — cloud chat SDK)"
strings "${FW_EXE}" | grep -iE '(nim_client|nim_subscribe|AppClient|appclient url)' | grep -vE '_ZN|_ZT' | sort -u | head -10 || true
echo "  (libnim.so, libnim_chatroom.so = Netease IM cloud SDK for live camera/chat)"

h2 "RTMP / FFmpeg camera streaming"
strings "${FW_EXE}" | grep -E '(rtmp://|libav|ffmpeg|mjpg|:8080)' | grep -vE '_ZN|_ZT' | sort -u | head -10 || true

h2 "SSL/Crypto (OpenSSL 1.0.x)"
readelf -d "${FW_EXE}" 2>/dev/null | grep NEEDED | grep -E '(ssl|crypto)' | awk '{print $5}' | tr -d '[]' || true
echo "  (requires OpenSSL 1.0.x — incompatible with modern 1.1/3.x default builds)"

h1 "7. KLIPPY SOCKET DISCOVERY MECHANISM"
h2 "Socket existence check"
strings "${FW_EXE}" | grep -E '/bin/ls /tmp/' | sort -u || true
echo "  firmwareExe does: /bin/ls /tmp/printer (probe) then connects to /tmp/uds"
echo "  The socket at /tmp/uds is created by klippy.py -a /tmp/uds"
echo "  (confirmed from stock start.sh: python3.7 klippy.py printer.cfg -l ... -a /tmp/uds)"

h1 "8. SYMBOL TABLE SUMMARY (key classes)"
h2 "Key C++ classes in symbol table"
nm "${FW_EXE}" 2>/dev/null | grep -iE '(MainWindow|SerialObject|AppClient|KlipperThread|WeightAdjust|PrintObject|CloudClient|PolarClient|FlashClient)' | grep ' T \| t ' | awk '{print $3}' | c++filt 2>/dev/null | grep '::' | sed 's/::.*//' | sort -u | head -20 || true

echo ""
echo "============================================================"
echo " Analysis complete."
echo "============================================================"
