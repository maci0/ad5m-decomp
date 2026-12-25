# forge-x boot architecture (mod overlay on stock AD5M)

Boot flow of DrA1ex/ff5m (forge-x) on a stock AD5M, reverse-engineered from `/opt/config/mod/.shell/`.

## Layers and storage
- Stock: Buildroot Linux on the T113, the Qt UI `firmwareExe`, Klipper (`/opt/klipper`) and the eboard MCU.
- forge-x mod: a Buildroot chroot at `$MOD = /data/.mod/.forge-x` (`mmcblk0p7`, checked with fsck and mounted at `/data` by `mount_data_partition`). It runs Moonraker (`:7125`), Mainsail, optional GuppyScreen, and the `z*` CLI, and keeps or replaces `firmwareExe`.
- `init_chroot` rbind-mounts `proc`/`sys`/`dev`/`run`/`tmp` and `dispose_chroot` unmounts them. Services start through `chroot "$MOD" /opt/config/mod/.root/start.sh`.
- Key paths (`common.sh`): `SCRIPTS=/opt/config/mod/.shell`, `CMDS=$SCRIPTS/commands`, `MOD_DATA=/opt/config/mod_data`, `VAR_PATH=$MOD_DATA/variables.cfg`, `CFG_SCRIPT=zconf.sh`.

## `init.d` boot order
- Stock: `S01syslogd S02klogd S10udev S20urandom S30dbus S40network S50postgresql S50telnet S80dnsmasq`.
- Mod (symlinks into `.shell/`), in this order: `S00init`, `S55boot`, `S60dropbear`, `S98camera`, `S98zssh`, `S99root` (plus `K99root` on shutdown).

## `S00init` and the `SKIP_MOD` failsafe
1. `handle_special_boot_mode` calls `boot/init_boot_flag.sh apply`, which scans USB and `/opt/config/mod/` for `Adventurer5M*.tgz` (`FIRMWARE_IMAGE`), `flashforge_init.sh` (`FIRMWARE_SCRIPT`), and the flags `SKIP_MOD`, `SKIP_MOD_SOFT`, `REMOVE_MOD`, `REMOVE_MOD_SOFT`, `klipper_mod_skip`, `klipper_mod_remove`.
2. The last-known-good (LKG) check, `handle_boot_options`, turns `BOOT_FLAG_SKIP` into `/tmp/SKIP_MOD_SOFT` and `BOOT_FLAG_FAILURE` into `/tmp/SKIP_MOD_HARD`; both boot stock. A failed boot sets the failure flag, so the next boot reverts to stock; a clean boot clears `BOOT_FAILURE_F` in `S99root`.
3. Otherwise it paints the splash (`xzcat load.img.xz > /dev/fb0`) and continues the mod boot.
4. When any of `/tmp/SKIP_MOD`, `SKIP_MOD_SOFT`, `SKIP_MOD_HARD` is set, `S55boot`/`S98camera`/`S98zssh`/`S99root` exit early (`S55boot` sets the display back to `STOCK`).

## `S55boot` (`boot.sh`)
- Makes sure the `S00init` symlink exists. `wifi_init` loads `8821cu.ko` + `modprobe 8821cu`, runs `wifi_connect.sh` (5 retries), starts `wifi_reconnect.sh` via `wpa_cli -B -a`, and sets `MOD_CUSTOM_BOOT=1`. `ethernet_init` runs `ip link set eth0 up && udhcpc eth0`.
- `suppress_slicer_nag` changes `"CheckAppFrist": true → false` in `/opt/config/Adventurer5M*.json`.
- Configures the display with `zdisplay.sh`, writes the IP to `/tmp/net_ip`, runs `fstrim /root` and the same for `/data`.

## `S99root` and the chroot stack (`.root/start.sh`)
- Exits if a `SKIP_MOD` flag is set. With `display=GUPPY` it draws the splash, runs `kill -9 $PPID` (which kills `firmwareExe`) and optionally plays a MIDI sound. With `display=STOCK` it keeps `firmwareExe`.
- Creates a missing `moonraker-sql.db` (`migrate_db.sh`, `restore_ota.sh`), runs `chroot "$MOD" /opt/config/mod/.root/start.sh`, clears `BOOT_FAILURE_F` and sets `NOT_FIRST_LAUNCH_F`.
- Chroot services: `S45ntpd`, `S65moonraker` (`:7125`, unless `disable_moonraker=1`; waits for `curl localhost:7125`), `S70httpd` (Mainsail unless `disable_web=1`; patches `release_info.json` `project_owner=DrA1ex`, `version=v2.13.2`), and with `display=GUPPY` also `S35tslib` and `S80guppyscreen`. Klipper stays the stock `/opt/klipper`.

## Config and `z*` CLI
- `variables.cfg` (`zconf.sh`): `display` (`STOCK`|`GUPPY`), `disable_moonraker`, `disable_web`, `use_swap` (`OFF`/`MMC`/`USB`/`ZRAM`), `zram_algo`, `sound`, `midi_on`, `camera`, print/tuning flags.
- `.shell/commands/`: `zconf`, `zmoon`, `zfs`, `zdisplay`, `zbackup`, `zcheck`, `zversion`, `zinit`, `zchanges`, `zmem`, `zhttp`, `zshaper`/`ztune_klipper`, `zsend`/`zprint`/`zclear`; `ff_run.sh` expands `%(var)s`/`%var%` env files.

## Stock rootfs footprint
The mod makes no bootloader, kernel or partition writes. `.shell/uninstall.sh` and `cfg_backup.py` restore the files it changed. Verify the removal before installing another mod: the modded capture does not establish the factory origin of every path.
- Modified stock paths: `/etc/init.d/S00init` (symlink to `.shell/S00init`; factory presence [unverified](stock-rootfs-provenance.md)), `/etc/init.d/S60dropbear`, `/etc/hosts` (blackholes `*.sz3dp`/voxelshare/flashforge/netease/polar to `127.0.0.1`), `/etc/motd`, `/opt/config/{printer.cfg,printer.base.cfg}`, `/opt/klipper/klippy/extras/*` (adds e.g. `gcode_shell_command.py`, edits klippy with `.bak`), `/root/{.profile,.zshrc}` (`exec zsh -l` when `SSH_TTY`).
- Added init symlinks: `S00fix`, `S55boot`, `S98camera`, `S98zssh`, `S99root`, `S99moon`, `K99root`, `K99moon`, `S50sshd`, `S55date` (+ `S00init`/`S60dropbear`).
- Added binaries and data: `/bin/{dropbear,dropbearmulti,dropbearkey,scp}`, `/etc/dropbear`; Entware-style `/opt/{bin,etc,home,lib,libexec,root,sbin,share,tmp,usr,var}`; `/usr/bin/audio`, `audio_midi.sh`, `python3.7/site-packages/{audio.py,mido}`; `/opt/config/{mod,mod_data}/`, `/data/.mod/.forge-x/`, `/root/{printer_data,.oh-my-zsh}`.

## What ReForge takes from this
- The `BOOT_FLAG_FAILURE → SKIP_MOD_HARD → stock` sequence informs ReForge's LKG rollback model.
- The `/data/.mod/...` chroot coexists with stock without reflashing.
- The cloud blackhole and `disable_moonraker`/`disable_web` define the network exposure. WiFi is `8821cu.ko`. The nag removal and the display switch are config patches.
