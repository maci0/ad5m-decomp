# forge-x Boot Architecture (Mod Overlay on Stock AD5M)

Boot flow of DrA1ex/ff5m (forge-x) on stock AD5M, reverse-engineered from `/opt/config/mod/.shell/`.

## Layers & Storage
- **Stock:** Buildroot Linux on T113 + Qt UI `firmwareExe` + Klipper (`/opt/klipper`) + eboard MCU.
- **forge-x mod:** Buildroot chroot at `$MOD = /data/.mod/.forge-x` (`mmcblk0p7` → `/data`, fsck'd/mounted by `mount_data_partition`) running Moonraker (`:7125`), Mainsail, optional GuppyScreen, and `z*` CLI; keeps or replaces `firmwareExe`.
- `init_chroot` rbind-mounts `proc`/`sys`/`dev`/`run`/`tmp` (`dispose_chroot` unmounts); services launch via `chroot "$MOD" /opt/config/mod/.root/start.sh`.
- Key paths (`common.sh`): `SCRIPTS=/opt/config/mod/.shell`, `CMDS=$SCRIPTS/commands`, `MOD_DATA=/opt/config/mod_data`, `VAR_PATH=$MOD_DATA/variables.cfg`, `CFG_SCRIPT=zconf.sh`.

## `init.d` Boot Order
- **Stock:** `S01syslogd S02klogd S10udev S20urandom S30dbus S40network S50postgresql S50telnet S80dnsmasq`.
- **Mod (symlinks into `.shell/`):** `S00init` → `S55boot` → `S60dropbear` → `S98camera` → `S98zssh` → `S99root` (+ `K99root` on shutdown).

## `S00init` & `SKIP_MOD` Failsafe
1. `handle_special_boot_mode` → `boot/init_boot_flag.sh apply` scans USB + `/opt/config/mod/` for `Adventurer5M*.tgz` (`FIRMWARE_IMAGE`), `flashforge_init.sh` (`FIRMWARE_SCRIPT`), and flags `SKIP_MOD`, `SKIP_MOD_SOFT`, `REMOVE_MOD`, `REMOVE_MOD_SOFT`, `klipper_mod_skip`, `klipper_mod_remove`.
2. **LKG gate** (`handle_boot_options`): `BOOT_FLAG_SKIP` → `/tmp/SKIP_MOD_SOFT` (stock); `BOOT_FLAG_FAILURE` → `/tmp/SKIP_MOD_HARD` (stock). Failed boot sets failure flag → next boot reverts to stock; clean boot clears `BOOT_FAILURE_F` in `S99root`.
3. Otherwise paints splash (`xzcat load.img.xz > /dev/fb0`) and continues mod boot.
4. When any of `/tmp/SKIP_MOD`, `SKIP_MOD_SOFT`, `SKIP_MOD_HARD` is set, `S55boot`/`S98camera`/`S98zssh`/`S99root` bail early (`S55boot` reverts display to `STOCK`).

## `S55boot` (`boot.sh`)
- Ensures `S00init` symlink; `wifi_init` loads `8821cu.ko` + `modprobe 8821cu`, runs `wifi_connect.sh` (5 retries), starts `wifi_reconnect.sh` via `wpa_cli -B -a`, sets `MOD_CUSTOM_BOOT=1`; `ethernet_init` runs `ip link set eth0 up && udhcpc eth0`.
- `suppress_slicer_nag`: patches `/opt/config/Adventurer5M*.json` `"CheckAppFrist": true → false`.
- Configures display via `zdisplay.sh`, writes IP to `/tmp/net_ip`, runs `fstrim /root` and `/data`.

## `S99root` & Chroot Stack (`.root/start.sh`)
- Bails on `SKIP_MOD`. With `display=GUPPY`, draws splash, runs `kill -9 $PPID` (kills `firmwareExe`), optional MIDI sound; with `display=STOCK`, keeps `firmwareExe`.
- Bootstraps missing `moonraker-sql.db` (`migrate_db.sh`, `restore_ota.sh`), runs `chroot "$MOD" /opt/config/mod/.root/start.sh`, clears `BOOT_FAILURE_F`, sets `NOT_FIRST_LAUNCH_F`.
- Chroot services: `S45ntpd`, `S65moonraker` (`:7125`, unless `disable_moonraker=1`; waits for `curl localhost:7125`), `S70httpd` (Mainsail unless `disable_web=1`; patches `release_info.json` `project_owner=DrA1ex`, `version=v2.13.2`), and if `display=GUPPY`: `S35tslib` + `S80guppyscreen`. Klipper stays stock `/opt/klipper`.

## Config & `z*` CLI
- `variables.cfg` (`zconf.sh`): `display` (`STOCK`|`GUPPY`), `disable_moonraker`, `disable_web`, `use_swap` (`OFF`/`MMC`/`USB`/`ZRAM`), `zram_algo`, `sound`, `midi_on`, `camera`, print/tuning flags.
- `.shell/commands/`: `zconf`, `zmoon`, `zfs`, `zdisplay`, `zbackup`, `zcheck`, `zversion`, `zinit`, `zchanges`, `zmem`, `zhttp`, `zshaper`/`ztune_klipper`, `zsend`/`zprint`/`zclear`; `ff_run.sh` expands `%(var)s`/`%var%` env files.

## Stock-Rootfs Footprint
No bootloader/kernel/partition writes; `.shell/uninstall.sh` + `cfg_backup.py` restore modified files (verify removal before installing another mod; modded capture does not establish every path's factory origin).
- **Modified stock paths:** `/etc/init.d/S00init` (symlink → `.shell/S00init`; factory presence [unverified](stock-rootfs-provenance.md)), `/etc/init.d/S60dropbear`, `/etc/hosts` (blackholes `*.sz3dp`/voxelshare/flashforge/netease/polar → `127.0.0.1`), `/etc/motd`, `/opt/config/{printer.cfg,printer.base.cfg}`, `/opt/klipper/klippy/extras/*` (adds e.g. `gcode_shell_command.py`, edits klippy with `.bak`), `/root/{.profile,.zshrc}` (`exec zsh -l` when `SSH_TTY`).
- **Added init symlinks:** `S00fix`, `S55boot`, `S98camera`, `S98zssh`, `S99root`, `S99moon`, `K99root`, `K99moon`, `S50sshd`, `S55date` (+ `S00init`/`S60dropbear`).
- **Added binaries/data:** `/bin/{dropbear,dropbearmulti,dropbearkey,scp}`, `/etc/dropbear`; Entware-style `/opt/{bin,etc,home,lib,libexec,root,sbin,share,tmp,usr,var}`; `/usr/bin/audio`, `audio_midi.sh`, `python3.7/site-packages/{audio.py,mido}`; `/opt/config/{mod,mod_data}/`, `/data/.mod/.forge-x/`, `/root/{printer_data,.oh-my-zsh}`.

## ReForge Relevance
- `BOOT_FLAG_FAILURE → SKIP_MOD_HARD → stock` informs ReForge's LKG rollback model.
- `/data/.mod/...` chroot coexists with stock without reflashing.
- Cloud blackhole + `disable_moonraker`/`disable_web` define network exposure; WiFi = `8821cu.ko`; nag-disable + display switch are config patches.
