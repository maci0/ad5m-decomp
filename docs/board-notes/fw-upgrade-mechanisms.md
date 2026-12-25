# Stock firmware upgrade mechanisms

The five stock upgrade paths and the cloud OTA, each with its trigger, entry point and target. Taken from `/opt/auto_run.sh` and `/opt/PROGRAM/{control,software,kernel,library}/<ver>/run.sh`, cross-checked against the official `Adventurer5MPro-5.1.4.tgz` (a modded capture alone does not establish factory provenance).

## Single entry point: the end of `/etc/init.d/rcS`

The final line of `/etc/init.d/rcS` runs `/opt/auto_run.sh &` in the background while `inittab` spawns `getty` ([`boot.md`](https://github.com/maci0/reforge/blob/main/docs/boot.md) §4). There are three outcomes:
- Park (`sleep 100000`): USB paths that exit `0` prevent the stock UI launch.
- Reboot (`reboot -f`): the MCU-update path forces a power-on reset.
- Fall through (`ffstartup-arm`): the default boot when no update triggers.

## The five upgrade paths

| # | Mechanism | Trigger | Entry point | Target |
|---|---|---|---|---|
| 1 | USB host-FW tarball | `Adventurer5MPro-*.tgz` present on a FAT USB stick | `auto_run.sh` step 3a, then `flashforge_init.sh` inside the tarball | Host software, MCU, kernel/DTB and library updates, dispatched to paths #3, #4, #5 below |
| 2 | USB direct script | `flashforge_init.sh` present on a FAT USB stick (no tarball wrapper) | `auto_run.sh` step 3b, which runs `/mnt/flashforge_init.sh` directly | Whatever the script does. ReForge live mode uses this hook; the packaged installer uses path #1 |
| 3 | MCU firmware update | `/opt/PROGRAM/control/<latest>/Update` flag file exists | `auto_run.sh` step 5 → `/opt/PROGRAM/control/<latest>/run.sh` → `NationsCommand` (mainboard MCU) + `IAPCommand` (eboard MCU) | Flash the two N32G455 MCUs with `Mainboard-20230831.bin` and `Eboard-20231012.hex` from the same dir |
| 4 | Host software update | invoked from inside paths #1 or #2 | `/opt/PROGRAM/software/<latest>/run.sh` (inside a tarball; copied to disk during install) | Overwrite `/opt/auto_run.sh`, `/etc/init.d/rcS`, `/bin/zip`, `/sbin/iwlist`, `/bin/wifi_reconnect`, `/data/logFiles/firmwareExe`, `/opt/ntpclient` in place on the running rootfs |
| 5 | Kernel/library update | invoked from inside paths #1 or #2 | `/opt/PROGRAM/kernel/<latest>/run.sh` and `/opt/PROGRAM/library/<latest>/run.sh` | Kernel: update rootfs files and, when `uImage` is present, the active p1 kernel/DTB and splash images (details below). Library: overwrite the version dir in `/opt/PROGRAM/library/<ver>/` (OpenSSL/libffi/etc., used by Klipper) |
| (6) | Cloud OTA (not one of the five) | runs from `firmwareExe` (the QT UI) once the printer is booted | `/opt/cloud/` SDK | Push-update from FF cloud; uses the same `/opt/PROGRAM/*/run.sh` mechanism. ReForge live mode stops the stock UI; installed Mode 2a still runs it and retains this path. |

### Path #1 in detail: USB `.tgz` (the canonical FW upgrade)

```
USB stick contains:
  Adventurer5MPro-<ver>.tgz
    └── flashforge_init.sh         ← entry point
    └── control-<ver>.tar.xz       → unpacks to /opt/PROGRAM/control/<ver>/
    └── software-<ver>.tar.xz      → unpacks to /opt/PROGRAM/software/<ver>/
    └── kernel-<ver>.tar.xz        → unpacks to /opt/PROGRAM/kernel/<ver>/
    └── library-<ver>.tar.xz       → unpacks to /opt/PROGRAM/library/<ver>/
    └── md5sum.list                ← integrity check
```

`auto_run.sh` steps for this path:

```
1. mount /dev/sda<N> -t vfat → /mnt
2. UPDATEFILE=$(ls -1t /mnt/Adventurer5MPro-*.tgz | head -1)
3. cp ${UPDATEFILE} /data/
4. mkdir -p /data/update
5. tar -xvf /data/Adventurer5MPro-*.tgz -C /data/update/
6. /data/update/flashforge_init.sh Adventurer5MPro 0024
7. if exit 0:
     umount /mnt
     rm -rf /data/update
     sleep 100000             ← stock UI NEVER launches
   else:
     umount /mnt
     continue to next /dev/sda<N>
```

The `flashforge_init.sh` inside the tarball typically:

```
1. Verify md5sum.list
2. Extract each subpackage tar.xz
3. Run each subpackage's run.sh (paths #4, #5)
4. Set /opt/PROGRAM/control/<ver>/Update flag    ← schedules path #3 on next boot
5. Sync; exit 0
```

So a full firmware update takes two reboots. First the
`.tgz` install writes the new files and sets the `Update` flag; the next
boot's `auto_run.sh` runs path #3 (MCU update) and does its own `reboot -f`;
the boot after that runs the new stock UI.

### Path #2 in detail: USB bare `flashforge_init.sh`

Same as path #1 minus the tarball wrapper:

```
1. mount /dev/sda<N> -t vfat → /mnt
2. if -f /mnt/flashforge_init.sh:
     chmod a+x /mnt/flashforge_init.sh
     /mnt/flashforge_init.sh Adventurer5MPro 0024
3. on exit 0: umount /mnt; sleep 100000
```

The script runs directly from the USB stick; nothing is staged to
`/data/update/` first. ReForge live mode uses this hook
(`packaging/live/flashforge_init.sh` is exactly that file at the USB
root). The packaged ReForge installer uses the tarball hook, path #1
([deployment modes](https://github.com/maci0/reforge/blob/main/docs/deployment-modes.md)).

### Path #3 in detail: MCU firmware (the bin/hex flash)

```sh
# auto_run.sh, after the USB scan loop:
CONTROL_DIR=/opt/PROGRAM/control/
CONTROL_VERSION=`ls -1t ${CONTROL_DIR} | head -n 1`
CONTRIL_FLAG=${CONTROL_DIR}${CONTROL_VERSION}/Update
if [ -f ${CONTRIL_FLAG} ]; then
    cd ${CONTROL_DIR}${CONTROL_VERSION}
    ./run.sh
    reboot -f
fi
```

And `/opt/PROGRAM/control/2.2.3/run.sh` (the latest version on the live unit):

```sh
WORK_DIR=`dirname $0`
FIRMWARE_Board_M3=Mainboard-20230831.bin
FIRMWARE_Head_M3=Eboard-20231012.hex

cat $WORK_DIR/mcu.img > /dev/fb0                              # splash screen

# Mainboard MCU (N32G455, /dev/ttyS5, 230400)
$WORK_DIR/NationsCommand -c -d --fn $WORK_DIR/$FIRMWARE_Board_M3 --v -r

# Toolhead MCU (N32G455, /dev/ttyS1, 230400)
$WORK_DIR/IAPCommand $WORK_DIR/$FIRMWARE_Head_M3 /dev/ttyS1
sync
```

- `NationsCommand` is the Nations IAP loader, the command line flasher
  of Nations Technology, the manufacturer of the N32G455 part.
  It reaches the mainboard MCU over a board-internal serial bus.
- `IAPCommand` is a simpler / second-generation flasher used for the
  toolhead MCU. It is the same chip family, but the toolhead's serial
  is on `/dev/ttyS1` (the eboard UART).
- `mcu.img` is a 3 MB framebuffer image shown on the screen during the
  flash (the "do not power off" splash).

The trigger is the presence of an `Update` flag file. The path-#1 installer touches
this flag if it ships new MCU firmware; otherwise the flag stays absent and
the MCU update is skipped.

### Path #4 in detail: host software update

`/opt/PROGRAM/software/<ver>/run.sh` is invoked from inside a `.tgz`
installer (path #1). It overwrites files one by one on the live
running rootfs:

```sh
# Excerpts from /opt/PROGRAM/software/5.1.4/run.sh
cp_file $WORK_DIR/auto_run.sh /opt/                              # the dispatcher itself!
cp      $WORK_DIR/rcS         /etc/init.d/rcS                    # the boot dispatch script
cp      $WORK_DIR/network/iwlist        /sbin/
cp      $WORK_DIR/zip                   /bin/zip
cp      $WORK_DIR/ntpclient             /opt/
cp      $WORK_DIR/network/wifi_reconnect /bin/wifi_reconnect
cp      $WORK_DIR/firmwareExe           /data/logFiles/firmwareExe
sync
```

This update modifies its own scripts: `auto_run.sh` and `rcS` overwrite
themselves on the next boot. The `cp_file` helper retries until the MD5
matches, which guards against partial writes during power loss
mid-update.

`firmwareExe` lands in `/data/logFiles/firmwareExe` (NOT `/opt/PROGRAM/`),
a path the QT UI checks for and overlays at runtime. That lets FF
update the UI over the air without touching the read-mostly rootfs.

### <a id="path-5-in-detail--kernel--library-update"></a>Path #5 in detail: kernel and library update

`/opt/PROGRAM/kernel/<ver>/run.sh` updates the kernel and adjacent files. The
held official 5.1.4 package (SHA-256
`80e98c82b028c2c1bdcabaa970c22ada1ef943b88786f93123b961888c9f0f07`)
contains `kernel-2.1.6.tar.xz` (SHA-256
`85e4d1fd0040a37ec669c06dea7d16db791526c9a17cccdf7351a063b3b048f7`).
Its `run.sh` lines 78–92 mount `/dev/mmcblk0p1` at `/media` and copy the
following payloads when `uImage` is present:

```text
# Captured 5.1.4 package, kernel component 2.1.6
uImage          → /media/uImage                    (active kernel on p1)
sunxi.dtb        → /media/sunxi.dtb                 (device tree on p1)
bootlogo.bmp     → /media/bootlogo.bmp              (boot splash on p1)
fastbootlogo.bmp → /media/fastbootlogo.bmp          (fastboot splash on p1)
8821cu.ko        → /lib/modules/8821cu.ko           (WiFi driver)
udhcpd.conf      → /etc/udhcpd.conf                 (DHCP server)
rcS              → /etc/init.d/rcS
```

This is a captured stock-USB path for replacing the active `uImage` and
`sunxi.dtb` on FAT p1; it does not write p4 `boot.img`
([boot.md §1](https://github.com/maci0/reforge/blob/main/docs/boot.md#1-the-boot-chain-verified)). Recovery still requires
working userspace that reaches the updater, and the selected package must contain
the required payload. It cannot rescue a kernel failure that prevents startup.

`/opt/PROGRAM/library/<ver>/run.sh` updates `/opt/openssl-1.0.2d/`,
`/opt/libffi-3.4.4/`, etc., the FF-bundled libs that Klipper depends on.

### Path #6: cloud OTA (not one of the five)

`firmwareExe` (the stock QT UI) connects to FF's cloud over TLS using the
keys in `/opt/key.*` and the CA bundle in `/opt/cacert.pem`. The cloud
can push updates that appear on disk as `/opt/PROGRAM/*/<ver>/`
trees, then schedule a reboot. From there it works like paths #3
and #4, only started by the server instead of the user.

ReForge's image does not include the stock cloud SDK or keys, but an installed
Mode 2a chroot leaves the stock filesystem and UI running beside it. The cloud
path remains present there. Live mode blocks the stock UI launch; see the
[current closure table](https://github.com/maci0/reforge/blob/main/docs/security-findings.md#summary-table).

## What stock updates touch and what they leave alone

Paths #4 and #5 overwrite only a 6-file whitelist outside `/opt/` (plus `/data/logFiles/firmwareExe`); the rest of the Tina rootfs stays untouched:

| Path | Origin | Notes |
|---|---|---|
| `/etc/init.d/rcS` | Tina (FF-customized) | `S??` loop + `tinymix`, `libcrypto`/`libssl` symlinks, `/opt/auto_run.sh &` |
| `/bin/zip` | Buildroot `infozip` | FF-vendored build |
| `/bin/wifi_reconnect` | FF shim | 6-line `wpa_cli` logging stub that does not reconnect ([Footnote A](#footnote-a-binwifi_reconnect-is-a-misnomer)) |
| `/sbin/iwlist` | Buildroot `wireless-tools` | FF-vendored build |
| `/lib/modules/8821cu.ko` | Tina `drivers/staging/rtl8821cu/` | Vermagic-locked Wi-Fi driver |
| `/etc/udhcpd.conf` | Tina default | FF DHCP-server config |
| `/data/logFiles/firmwareExe` | FF UI overlay | Checked by UI at startup so OTA updates UI without touching `/opt/PROGRAM/` |

Stock OTAs do not touch `/bin/busybox` + symlinks, ~600 `/usr/bin/*` Tina tools, `/usr/lib/*`, `/usr/share/*`, other `/etc/init.d/S??*` scripts, base C/C++ runtime + HAL libs, `/system/` & `/Settings/`, `p4` `boot.img`, `boot0`/U-Boot, `p2`/`p3` U-Boot env (`fw_setenv` can write env from userspace, but with no external FEL, bad env requires eMMC reader Path B), and mod state (`/opt/config/mod`, `/data/.mod/.forge-x`, `/etc/init.d/S00init`).

For Mode 3, our own build already supplies every whitelisted file, so stock touchpoints outside `/opt/` are not a blocker.

#### Footnote A: `/bin/wifi_reconnect` is a misnomer

Both the stock and the forge-x script are passive `wpa_cli -B -a <script> -i wlan0` event listeners, not reconnectors (forge-x's real association/5-retry logic is `wifi_connect.sh` in `boot.sh::wifi_init`; `wpa_supplicant` maintains association):

| | Stock `/bin/wifi_reconnect` (116 B / 6 L) | forge-x `.shell/boot/wifi_reconnect.sh` (618 B / 27 L) |
|---|---|---|
| Shell / `common.sh` | `#!/bin/sh` / no | `#!/bin/bash` / yes (`$WIFI_CONNECTED_F`, `logged()`) |
| `CONNECTED` | `echo "connection established"` | `echo "Connection Established"` + `touch "$WIFI_CONNECTED_F"` |
| `DISCONNECTED` | `echo "connection lost"` | `echo "?? Connection Lost"` + `rm -f "$WIFI_CONNECTED_F"` |
| Catch-all / output | none / stdout | `echo "Received Wi-Fi signal: $@"` `\| logged "/data/logFiles/wifi.log"` |
| Reconnects? | no | no |

ReForge's `packaging/live/net-up.sh` handles association; a `wpa_cli -B -a` script that sets the `$WIFI_CONNECTED_F` marker is on the backlog.

## Cross-reference to ReForge

| Stock path | ReForge equivalent | Notes |
|---|---|---|
| #1 USB `.tgz` | USB `.tgz` installer ([`deployment-modes.md`](https://github.com/maci0/reforge/blob/main/docs/deployment-modes.md)) ; must be named `Adventurer5MPro-*.tgz` | Same hook (exit 0, then `sleep 100000`); writes `/data/.mod/.reforge/`, not `/opt/PROGRAM/*` |
| #2 Bare `flashforge_init.sh` | Live mode (`packaging/live/flashforge_init.sh`) | Blocks in `while true; do sleep; done` so stock flow never resumes |
| #3 MCU (`Update` flag) | Untouched today (runs on stock v0.11); reusable for v0.13 upgrades | Held binaries (`Mainboard-20230831.bin`, `Eboard-20231012.hex`, `NationsCommand`, `IAPCommand`, `mcu.img`) in [`2026-06-04-klipper-v0.11-fork-deltas.md`](https://github.com/maci0/reforge/blob/main/docs/research/2026-06-04-klipper-v0.11-fork-deltas.md) §4 |
| #4 Host software | Moonraker `update_manager` `.zip` bundles (`klipper`, `moonraker`, `guppyscreen`, `reforge`) + Mainsail `type: web` ([`ota.md`](https://github.com/maci0/reforge/blob/main/docs/ota.md)) | HTTPS pull into chroot `/opt/<component>` or `/mod` |
| #5 Kernel/library | Untouched in Mode 2; Mode 3 (Plan 5) owns the kernel but should keep the `.tgz` downgrade hook | Forward-compatibility requirement |
| #6 Cloud OTA | Absent in live mode & planned Modes 2b/3; present in Mode 2a (stock UI runs) | [Closure status](https://github.com/maci0/reforge/blob/main/docs/security-findings.md) |

## Mode 3 baseline

- Keep #1: the USB `Adventurer5MPro-*.tgz` emergency stock-reflash hook (brick-safety boundary from [`partition-map.md`](partition-map.md)).
- Keep #2: the live-launcher hook.
- Keep #3: the MCU update hook (`NationsCommand`/`IAPCommand`).
- Drop #4, #5 (FF `/opt/PROGRAM/*` layout; replaced by Moonraker `update_manager`) and #6 (cloud OTA, per spec).

## See also

[`boot.md`](https://github.com/maci0/reforge/blob/main/docs/boot.md) §4 · [`stock-rootfs-provenance.md`](stock-rootfs-provenance.md) · [`partition-map.md`](partition-map.md) · [`deployment-modes.md`](https://github.com/maci0/reforge/blob/main/docs/deployment-modes.md) · [`ota.md`](https://github.com/maci0/reforge/blob/main/docs/ota.md) · [`2026-06-04-klipper-v0.11-fork-deltas.md`](https://github.com/maci0/reforge/blob/main/docs/research/2026-06-04-klipper-v0.11-fork-deltas.md) §4
