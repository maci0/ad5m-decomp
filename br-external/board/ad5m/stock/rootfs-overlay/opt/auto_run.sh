#!/bin/sh
# /opt/auto_run.sh — AD5M / 5M Pro userspace bring-up, USB recovery hook, and launcher.
# Clean open-source replacement for stock auto_run.sh:
#   1. fsck.ext4 + mount /dev/mmcblk0p7 -> /data
#   2. Load RTL8821CU Wi-Fi module (8821cu.ko)
#   3. Scan USB mass storage (/dev/sda*) for stock recovery hooks:
#        - Adventurer5M*.tgz (extracted to /data/update + flashforge_init.sh)
#        - bare flashforge_init.sh
#   4. Map MCU serial/USB devices (/opt/klipper/usb_map.sh)
#   5. Start Klipper host (/opt/klipper/start.sh)
#   6. Process pending MCU Update flag under /opt/PROGRAM/control/*/Update
#   7. Launch supervisor (/opt/PROGRAM/ffstartup-arm -> ffstartup-compat)

DATA_DEV="/dev/mmcblk0p7"
DATA_MNT="/data"
USB_MNT="/mnt"

# 1. Check and mount user data partition (p7 / UDISK) on /data.
mkdir -p "$DATA_MNT" "$USB_MNT"
if [ -b "$DATA_DEV" ]; then
    if command -v fsck.ext4 >/dev/null 2>&1; then
        fsck.ext4 -p "$DATA_DEV" >/dev/null 2>&1 || fsck.ext4 -y "$DATA_DEV" >/dev/null 2>&1 || true
    elif command -v e2fsck >/dev/null 2>&1; then
        e2fsck -p "$DATA_DEV" >/dev/null 2>&1 || e2fsck -y "$DATA_DEV" >/dev/null 2>&1 || true
    fi
    mount -t ext4 -o rw,noatime "$DATA_DEV" "$DATA_MNT" 2>/dev/null || true
fi

# Ensure factory /data skeleton directories exist.
mkdir -p \
    "$DATA_MNT/3mf/model" \
    "$DATA_MNT/3mf/temp" \
    "$DATA_MNT/3mf/thum" \
    "$DATA_MNT/3mf/usb/thum" \
    "$DATA_MNT/camera/jpeg" \
    "$DATA_MNT/camera/jpeg-video" \
    "$DATA_MNT/camera/video" \
    "$DATA_MNT/logFiles" \
    "$DATA_MNT/queue" \
    "$DATA_MNT/uploadThumbnail"

# 2. Load Realtek RTL8821CU Wi-Fi kernel module if present.
if [ -f /lib/modules/8821cu.ko ]; then
    insmod /lib/modules/8821cu.ko 2>/dev/null || true
elif [ -f /lib/modules/5.4.61/8821cu.ko ]; then
    insmod /lib/modules/5.4.61/8821cu.ko 2>/dev/null || true
fi

# 3. USB recovery hooks (RUNBOOK Path A: Adventurer5M*.tgz or bare flashforge_init.sh).
run_usb_recovery() {
    for dev in /dev/sda1 /dev/sda2 /dev/sda3 /dev/sda4 /dev/sda; do
        [ -b "$dev" ] || continue
        if ! mount -o ro "$dev" "$USB_MNT" 2>/dev/null; then
            continue
        fi

        # Hook A: Stock-format Adventurer5M*.tgz archive
        for pkg in "$USB_MNT"/Adventurer5M*.tgz; do
            [ -f "$pkg" ] || continue
            rm -rf "$DATA_MNT/update"
            mkdir -p "$DATA_MNT/update"
            # Reject absolute/parent paths, symlinks/hardlinks, and device/fifo entries (busybox tar runs as root without sandboxing -C).
            if tar -tzf "$pkg" 2>/dev/null | grep -Eq '(^/|(^|/)\.\.(/|$))' || \
               tar -tvzf "$pkg" 2>/dev/null | grep -Eq '^[lhpbcs]' || \
               tar -tvzf "$pkg" 2>/dev/null | grep -Eq ' (link to |-> )'; then
                echo "auto_run.sh: refusing USB archive with unsafe paths: $pkg" >&2
                umount "$USB_MNT" 2>/dev/null || true
                break
            fi
            if tar -xzf "$pkg" -C "$DATA_MNT/update"; then
                if [ -f "$DATA_MNT/update/flashforge_init.sh" ]; then
                    chmod +x "$DATA_MNT/update/flashforge_init.sh"
                    (cd "$DATA_MNT/update" && sh "$DATA_MNT/update/flashforge_init.sh")
                    sync
                fi
            fi
            break
        done

        # Hook B: Bare flashforge_init.sh on USB root
        if [ -f "$USB_MNT/flashforge_init.sh" ]; then
            (cd "$USB_MNT" && sh "$USB_MNT/flashforge_init.sh")
            sync
        fi

        umount "$USB_MNT" 2>/dev/null || true
        break
    done
}

run_usb_recovery

# 4. Prepare MCU serial/USB device mappings.
if [ -x /opt/klipper/usb_map.sh ]; then
    /opt/klipper/usb_map.sh || true
fi

# 5. Process pending MCU firmware Update flag if staged under /opt/PROGRAM/control/.
for flag in /opt/PROGRAM/control/*/Update; do
    [ -f "$flag" ] || continue
    ctrl_dir="$(dirname "$flag")"
    if [ -x "$ctrl_dir/run.sh" ]; then
        "$ctrl_dir/run.sh" && rm -f "$flag"
    fi
done

# 6. Start Klipper host daemon.
if [ -x /opt/klipper/start.sh ]; then
    /opt/klipper/start.sh &
fi

# 7. Launch process supervisor (ffstartup-compat via /opt/PROGRAM/ffstartup-arm).
if [ -x /opt/PROGRAM/ffstartup-arm ]; then
    exec /opt/PROGRAM/ffstartup-arm -c /opt/PROGRAM/ffstartup.cfg
fi
