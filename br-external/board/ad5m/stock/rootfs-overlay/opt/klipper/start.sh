#!/bin/sh
# /opt/klipper/start.sh: Launch Klipper host (klippy.py) on AD5M / 5M Pro.

KLIPPER_DIR="/opt/klipper"
KLIPPY_PY="${KLIPPER_DIR}/klippy/klippy.py"
PRINTER_CFG="/opt/config/printer.cfg"
API_SOCKET="/tmp/uds"
LOG_DIR="/data/logFiles"
LOG_FILE="${LOG_DIR}/klippy.log"

mkdir -p "$LOG_DIR"

# Support both Profile A (/opt/Python-3.7.11 + legacy libs) and system Python 3.
EXTRA_LIB_PATH=""
if [ -d /opt/openssl-1.0.2d/lib ]; then
    EXTRA_LIB_PATH="/opt/openssl-1.0.2d/lib"
fi
if [ -d /opt/libffi-3.4.4/lib ]; then
    EXTRA_LIB_PATH="${EXTRA_LIB_PATH:+${EXTRA_LIB_PATH}:}/opt/libffi-3.4.4/lib"
fi
if [ -n "$EXTRA_LIB_PATH" ]; then
    export LD_LIBRARY_PATH="${EXTRA_LIB_PATH}${LD_LIBRARY_PATH:+:${LD_LIBRARY_PATH}}"
fi

if [ -x /opt/Python-3.7.11/bin/python3.7 ]; then
    PYTHON_BIN="/opt/Python-3.7.11/bin/python3.7"
    export PATH="/opt/Python-3.7.11/bin:${PATH}"
else
    PYTHON_BIN="$(command -v python3 || true)"
fi

if [ -z "$PYTHON_BIN" ] || [ ! -f "$KLIPPY_PY" ]; then
    echo "klipper/start.sh: python3 or $KLIPPY_PY not found" >&2
    exit 1
fi

exec "$PYTHON_BIN" "$KLIPPY_PY" "$PRINTER_CFG" -a "$API_SOCKET" -l "$LOG_FILE"
