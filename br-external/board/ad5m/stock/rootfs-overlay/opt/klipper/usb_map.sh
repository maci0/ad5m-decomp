#!/bin/sh
# /opt/klipper/usb_map.sh: Ensure deterministic device permissions and symlinks
# for AD5M mainboard MCU (/dev/ttyS5) and toolhead Eboard MCU (/dev/ttyS1).

MAINBOARD_UART="/dev/ttyS5"
EBOARD_UART="/dev/ttyS1"

mkdir -p /dev/serial/by-id

if [ -c "$MAINBOARD_UART" ]; then
    chmod 0660 "$MAINBOARD_UART" 2>/dev/null || true
    ln -sf "$MAINBOARD_UART" /dev/serial/by-id/ad5m-mainboard
fi

if [ -c "$EBOARD_UART" ]; then
    chmod 0660 "$EBOARD_UART" 2>/dev/null || true
    ln -sf "$EBOARD_UART" /dev/serial/by-id/ad5m-eboard
fi
