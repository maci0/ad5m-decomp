#!/usr/bin/env python3
"""Deterministic, rootless ext4 partition builders for AD5M p6 (rootfs) and p7 (UDISK).

Builds:
  - rootfs.ext4 (p6): exact 1,342,177,280 B (2,621,440 sectors = 1,280 MiB)
  - udisk.ext4  (p7): exact 6,363,784,704 B (12,429,267 sectors ~ 6,069 MiB),
    pre-populated with the factory /data/ directory skeleton.

Uses Linux 5.4.61-compatible ext4 feature flags (^metadata_csum_seed,^orphan_file),
fixed filesystem UUIDs and HTree hash seeds, root_owner=0:0, and E2FSPROGS_FAKE_TIME
for reproducible output without root privileges or loop mounts, followed by e2fsck -fn.
"""

from __future__ import annotations

import argparse
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import uuid


SECTOR_SIZE = 512
DEFAULT_BLOCK_SIZE = 4096

# Exact GPT partition sizes matching tools/build/build-stock-reserved-gpt.py
# and docs/board-notes/partition-map.md
ROOTFS_SECTORS = 2621440  # LBA 219148..2840587 inclusive
ROOTFS_SIZE = ROOTFS_SECTORS * SECTOR_SIZE  # 1,342,177,280 bytes (1,280 MiB)

UDISK_SECTORS = 12429267  # LBA 2840588..15269854 inclusive
UDISK_SIZE = UDISK_SECTORS * SECTOR_SIZE  # 6,363,784,704 bytes

# Deterministic default UUIDs (overridable via CLI)
DEFAULT_ROOTFS_UUID = "5f0a6c39-0006-4ad5-8000-000000000006"
DEFAULT_UDISK_UUID = "5f0a6c39-0007-4ad5-8000-000000000007"
DEFAULT_FAKE_TIME = 1700000000

# Linux 5.4.61-safe ext4 feature flags: disable features introduced/enabled by
# newer e2fsprogs (1.47+) that Linux 5.4.61 does not support.
LINUX_5_4_EXT4_FEATURES = "^metadata_csum_seed,^orphan_file"
FORBIDDEN_5_4_FEATURES = frozenset({"metadata_csum_seed", "orphan_file"})

# Factory /data/ directory skeleton expected by auto_run.sh, Klipper, and UI (§3.6)
UDISK_FACTORY_DIRS = (
    "3mf/model",
    "3mf/temp",
    "3mf/thum",
    "3mf/usb",
    "3mf/usb/thum",
    "camera/jpeg",
    "camera/jpeg-video",
    "camera/video",
    "logFiles",
    "queue",
    "uploadThumbnail",
)


def find_tool(name: str, env_var: str | None = None) -> str:
    """Locate an e2fsprogs binary, preferring system /usr/sbin and /sbin over SDK shims."""
    if env_var and os.environ.get(env_var):
        override = os.environ[env_var]
        candidate = shutil.which(override)
        if candidate:
            return candidate
        # Explicit override must not silently fall back to a system tool.
        raise FileNotFoundError(
            f"{env_var}={override!r} does not resolve to an executable"
        )
    for prefix in ("/usr/sbin", "/sbin", "/usr/bin", "/bin"):
        candidate = Path(prefix) / name
        if candidate.is_file() and os.access(candidate, os.X_OK):
            return str(candidate)
    found = shutil.which(name)
    if not found:
        raise FileNotFoundError(f"Required tool {name!r} not found in PATH or /sbin")
    return found


def normalize_tree_timestamps(root: Path, timestamp: int) -> None:
    """Set deterministic mtime/atime on all entries in a staged directory tree."""
    for dirpath, dirnames, filenames in os.walk(root, topdown=False, followlinks=False):
        dp = Path(dirpath)
        for fname in filenames:
            p = dp / fname
            if p.is_symlink():
                try:
                    os.utime(p, (timestamp, timestamp), follow_symlinks=False)
                except (NotImplementedError, OSError):
                    pass
            else:
                os.utime(p, (timestamp, timestamp))
        for dname in dirnames:
            dpath = dp / dname
            # os.walk(followlinks=False) lists symlinked dirs; follow_symlinks=False avoids mutating outside targets.
            try:
                os.utime(dpath, (timestamp, timestamp), follow_symlinks=False)
            except (NotImplementedError, OSError):
                if not dpath.is_symlink():
                    raise
    os.utime(root, (timestamp, timestamp))


def _escape_debugfs_path(path_str: str) -> str:
    """Quote a path for a debugfs script (lib/ss doubles `"` instead of backslash-escaping; reject CR/LF)."""
    if "\n" in path_str or "\r" in path_str:
        raise ValueError(f"debugfs cannot address paths containing newline: {path_str!r}")
    return '"' + path_str.replace('"', '""') + '"'


def normalize_ext4_ctimes(
    image_path: Path,
    source_dir: Path,
    timestamp: int,
    env: dict[str, str],
    debugfs_bin: str | None = None,
) -> None:
    """Clamp all inode ctime/ctime_extra and uid/gid to timestamp/0:0 via debugfs -w (mke2fs -d copies host values)."""
    debugfs = debugfs_bin or find_tool("debugfs", "DEBUGFS")
    ts = int(timestamp)
    cmds: list[str] = [
        f"set_inode_field / ctime @{ts}",
        "set_inode_field / ctime_extra 0",
        "set_inode_field / uid 0",
        "set_inode_field / gid 0",
    ]
    for dirpath, dirnames, filenames in os.walk(source_dir, followlinks=False):
        rel = Path(dirpath).relative_to(source_dir)
        for name in sorted(dirnames) + sorted(filenames):
            ext4_path = "/" + (rel / name).as_posix() if rel != Path(".") else "/" + name
            qpath = _escape_debugfs_path(ext4_path)
            cmds.append(f"set_inode_field {qpath} ctime @{ts}")
            cmds.append(f"set_inode_field {qpath} ctime_extra 0")
            cmds.append(f"set_inode_field {qpath} uid 0")
            cmds.append(f"set_inode_field {qpath} gid 0")

    with tempfile.NamedTemporaryFile(
        mode="w", encoding="utf-8", prefix="ad5m-debugfs-", suffix=".cmd", delete=False
    ) as cf:
        cf.write("\n".join(cmds) + "\n")
        cmd_file = Path(cf.name)

    try:
        res = subprocess.run(
            [debugfs, "-w", "-f", str(cmd_file), str(image_path)],
            env=env,
            capture_output=True,
            text=True,
            check=False,
            timeout=120,
        )
        # debugfs exits 0 on parse/lookup errors; treat stderr diagnostics as fatal.
        diag = res.stderr.strip()
        if res.returncode != 0 or "Unbalanced" in diag or "not found" in diag.lower():
            raise RuntimeError(
                f"debugfs ctime normalization failed on {image_path} (rc={res.returncode}):\n"
                f"{res.stdout}\n{res.stderr}"
            )
    finally:
        cmd_file.unlink(missing_ok=True)


def populate_udisk_skeleton(target_dir: Path, fake_time: int | None = None) -> None:
    """Create the factory /data/ directory skeleton inside target_dir."""
    target_dir.mkdir(parents=True, exist_ok=True)
    for rel in UDISK_FACTORY_DIRS:
        d = target_dir / rel
        d.mkdir(parents=True, exist_ok=True)
        os.chmod(d, 0o755)
    if fake_time is not None:
        normalize_tree_timestamps(target_dir, fake_time)


def verify_ext4_image(
    image_path: Path,
    expected_size: int | None = None,
    expected_uuid: str | None = None,
    e2fsck_bin: str | None = None,
    dumpe2fs_bin: str | None = None,
) -> dict[str, object]:
    """Run e2fsck -fn and optional dumpe2fs metadata checks on an ext4 image."""
    if not image_path.is_file():
        raise FileNotFoundError(f"Ext4 image not found: {image_path}")

    actual_size = image_path.stat().st_size
    if expected_size is not None and actual_size != expected_size:
        raise ValueError(
            f"{image_path.name}: size mismatch: got {actual_size} B, expected {expected_size} B"
        )

    e2fsck = e2fsck_bin or find_tool("e2fsck", "E2FSCK")
    res = subprocess.run(
        [e2fsck, "-fn", str(image_path)],
        capture_output=True,
        text=True,
        check=False,
        timeout=120,
    )
    if res.returncode != 0:
        raise RuntimeError(
            f"e2fsck -fn failed on {image_path} (rc={res.returncode}):\n"
            f"{res.stdout}\n{res.stderr}"
        )

    info: dict[str, object] = {
        "path": str(image_path),
        "size_bytes": actual_size,
        "e2fsck_rc": res.returncode,
    }

    try:
        dumpe2fs = dumpe2fs_bin or find_tool("dumpe2fs", "DUMPE2FS")
    except FileNotFoundError:
        dumpe2fs = None

    if dumpe2fs:
        dump = subprocess.run(
            [dumpe2fs, "-h", str(image_path)],
            capture_output=True,
            text=True,
            check=True,
            timeout=30,
        )
        fields: dict[str, str] = {}
        for line in dump.stdout.splitlines():
            if ":" in line:
                k, v = line.split(":", 1)
                fields[k.strip()] = v.strip()

        fs_uuid = fields.get("Filesystem UUID", "")
        if expected_uuid and fs_uuid.lower() != expected_uuid.lower():
            raise ValueError(
                f"{image_path.name}: UUID mismatch: got {fs_uuid!r}, expected {expected_uuid!r}"
            )

        features = set(fields.get("Filesystem features", "").split())
        bad_features = sorted(features & FORBIDDEN_5_4_FEATURES)
        if bad_features:
            raise ValueError(
                f"{image_path.name}: incompatible Linux 5.4.61 ext4 features present: {bad_features}"
            )

        block_count = int(fields.get("Block count", "0"))
        free_blocks = int(fields.get("Free blocks", "0"))
        block_size = int(fields.get("Block size", str(DEFAULT_BLOCK_SIZE)))
        used_bytes = (block_count - free_blocks) * block_size
        free_bytes = free_blocks * block_size

        info.update(
            {
                "uuid": fs_uuid,
                "label": fields.get("Filesystem volume name", ""),
                "features": sorted(features),
                "block_size": block_size,
                "block_count": block_count,
                "free_blocks": free_blocks,
                "used_bytes": used_bytes,
                "free_bytes": free_bytes,
            }
        )

    return info


def build_ext4_image(
    source_dir: Path,
    output_path: Path,
    size_bytes: int,
    label: str,
    fs_uuid: str,
    fake_time: int = DEFAULT_FAKE_TIME,
    block_size: int = DEFAULT_BLOCK_SIZE,
    verify: bool = True,
    normalize_timestamps: bool = True,
    mke2fs_bin: str | None = None,
    e2fsck_bin: str | None = None,
    debugfs_bin: str | None = None,
) -> dict[str, object]:
    """Create a deterministic, sparse ext4 partition image of exact size_bytes."""
    if not source_dir.is_dir():
        raise FileNotFoundError(f"Source directory does not exist: {source_dir}")
    if isinstance(size_bytes, bool) or not isinstance(size_bytes, int) or size_bytes <= 0 or size_bytes % SECTOR_SIZE != 0:
        raise ValueError(f"size_bytes must be a positive multiple of {SECTOR_SIZE}: {size_bytes!r}")
    # Reject bool/float (e.g. 4096.0 == 4096, True == 1) before passing to mke2fs.
    if isinstance(block_size, bool) or not isinstance(block_size, int) or block_size not in (1024, 2048, 4096):
        raise ValueError(f"Unsupported ext4 block size: {block_size!r}")
    # ext4 volume labels are <=16 UTF-8 bytes; reject non-str or oversized labels.
    if not isinstance(label, str):
        raise ValueError(f"ext4 label must be a string: {label!r}")
    if len(label.encode("utf-8")) > 16:
        raise ValueError(f"ext4 label exceeds 16 bytes: {label!r}")
    # ext4 ctime is a 32-bit unsigned epoch; require strict int in 0..0xFFFFFFFF.
    if isinstance(fake_time, bool) or not isinstance(fake_time, int) or not 0 <= fake_time <= 0xFFFFFFFF:
        raise ValueError(f"fake_time out of range (0..4294967295): {fake_time!r}")

    # Validate UUID string before mutating source_dir timestamps.
    if not isinstance(fs_uuid, str):
        raise ValueError(f"UUID must be a string: {fs_uuid!r}")
    try:
        canonical_uuid = str(uuid.UUID(fs_uuid))
    except ValueError:
        raise ValueError(f"Invalid UUID: {fs_uuid!r}") from None

    if normalize_timestamps:
        try:
            normalize_tree_timestamps(source_dir, fake_time)
        except PermissionError:
            pass
    blocks_count = size_bytes // block_size
    if blocks_count < 64:
        raise ValueError(f"Filesystem too small ({blocks_count} blocks of {block_size} B)")

    mke2fs = mke2fs_bin or find_tool("mke2fs", "MKE2FS")
    output_path.parent.mkdir(parents=True, exist_ok=True)

    # Sparse unique temp file at exact partition size (preserves sub-block sectors, avoids collisions).
    fd, tmp_name = tempfile.mkstemp(
        prefix=output_path.name + ".", suffix=".tmp", dir=output_path.parent
    )
    os.close(fd)
    tmp_path = Path(tmp_name)

    env = os.environ.copy()
    env["E2FSPROGS_FAKE_TIME"] = str(int(fake_time))
    env["TZ"] = "UTC"
    env["LC_ALL"] = "C"

    cmd = [
        mke2fs,
        "-t", "ext4",
        "-F",
        "-q",
        "-b", str(block_size),
        "-L", label,
        "-U", canonical_uuid,
        "-O", LINUX_5_4_EXT4_FEATURES,
        "-E", f"root_owner=0:0,hash_seed={canonical_uuid}",
        "-d", str(source_dir),
        str(tmp_path),
        str(blocks_count),
    ]

    info: dict[str, object] | None = None
    try:
        with tmp_path.open("wb") as f:
            f.truncate(size_bytes)

        res = subprocess.run(cmd, env=env, capture_output=True, text=True, check=False, timeout=600)
        if res.returncode != 0:
            raise RuntimeError(
                f"mke2fs failed for {output_path} (rc={res.returncode}):\n"
                f"{res.stdout}\n{res.stderr}"
            )

        if normalize_timestamps:
            normalize_ext4_ctimes(
                tmp_path,
                source_dir,
                fake_time,
                env=env,
                debugfs_bin=debugfs_bin,
            )

        # Ensure exact GPT partition byte length (preserve trailing sub-block sectors if any)
        actual_size = tmp_path.stat().st_size
        if actual_size < size_bytes:
            with tmp_path.open("r+b") as f:
                f.truncate(size_bytes)
        elif actual_size > size_bytes:
            raise RuntimeError(
                f"mke2fs grew {output_path.name} beyond target size: {actual_size} > {size_bytes}"
            )

        # Verify before atomic publish so failed e2fsck cannot clobber a prior image.
        if verify:
            info = verify_ext4_image(
                tmp_path,
                expected_size=size_bytes,
                expected_uuid=canonical_uuid,
                e2fsck_bin=e2fsck_bin,
            )

        tmp_path.replace(output_path)
    except Exception:
        tmp_path.unlink(missing_ok=True)
        raise

    if info is not None:
        info["path"] = str(output_path)
        return info

    return {
        "path": str(output_path),
        "size_bytes": output_path.stat().st_size,
        "uuid": canonical_uuid,
        "label": label[:16],
    }


def build_rootfs_image(
    rootfs_dir: Path,
    output_path: Path,
    size_bytes: int = ROOTFS_SIZE,
    fs_uuid: str = DEFAULT_ROOTFS_UUID,
    fake_time: int = DEFAULT_FAKE_TIME,
    verify: bool = True,
) -> dict[str, object]:
    """Build deterministic p6 rootfs.ext4 (default 1,342,177,280 B)."""
    return build_ext4_image(
        source_dir=rootfs_dir,
        output_path=output_path,
        size_bytes=size_bytes,
        label="rootfs",
        fs_uuid=fs_uuid,
        fake_time=fake_time,
        verify=verify,
    )


def build_udisk_image(
    output_path: Path,
    udisk_dir: Path | None = None,
    populate_skeleton: bool = True,
    size_bytes: int = UDISK_SIZE,
    fs_uuid: str = DEFAULT_UDISK_UUID,
    fake_time: int = DEFAULT_FAKE_TIME,
    verify: bool = True,
) -> dict[str, object]:
    """Build deterministic p7 udisk.ext4 (default 6,363,784,704 B) with factory /data/ skeleton."""
    with tempfile.TemporaryDirectory(prefix="ad5m-udisk-stage-") as td:
        stage = Path(td) / "udisk"
        if udisk_dir is not None:
            shutil.copytree(udisk_dir, stage, symlinks=True)
        else:
            stage.mkdir(parents=True, exist_ok=True)

        if populate_skeleton:
            populate_udisk_skeleton(stage, fake_time=fake_time)
        else:
            normalize_tree_timestamps(stage, fake_time)

        return build_ext4_image(
            source_dir=stage,
            output_path=output_path,
            size_bytes=size_bytes,
            label="UDISK",
            fs_uuid=fs_uuid,
            fake_time=fake_time,
            verify=verify,
        )


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--rootfs-dir",
        type=Path,
        default=None,
        help="Staged rootfs directory to pack into rootfs.ext4",
    )
    parser.add_argument(
        "--rootfs-out",
        type=Path,
        default=None,
        help="Output path for rootfs.ext4 (requires --rootfs-dir)",
    )
    parser.add_argument(
        "--udisk-dir",
        type=Path,
        default=None,
        help="Optional existing directory to merge into udisk.ext4 (factory skeleton added by default)",
    )
    parser.add_argument(
        "--udisk-out",
        type=Path,
        default=None,
        help="Output path for udisk.ext4",
    )
    parser.add_argument(
        "--no-udisk-skeleton",
        action="store_true",
        help="Do not auto-populate the factory /data/ directory skeleton in udisk.ext4",
    )
    parser.add_argument(
        "--rootfs-size",
        type=int,
        default=ROOTFS_SIZE,
        help=f"Exact byte size of rootfs.ext4 (default: {ROOTFS_SIZE})",
    )
    parser.add_argument(
        "--udisk-size",
        type=int,
        default=UDISK_SIZE,
        help=f"Exact byte size of udisk.ext4 (default: {UDISK_SIZE})",
    )
    parser.add_argument(
        "--rootfs-uuid",
        default=DEFAULT_ROOTFS_UUID,
        help=f"Fixed UUID for rootfs.ext4 (default: {DEFAULT_ROOTFS_UUID})",
    )
    parser.add_argument(
        "--udisk-uuid",
        default=DEFAULT_UDISK_UUID,
        help=f"Fixed UUID for udisk.ext4 (default: {DEFAULT_UDISK_UUID})",
    )
    _sde = os.environ.get("SOURCE_DATE_EPOCH")
    try:
        _sde_default = int(_sde) if _sde is not None else DEFAULT_FAKE_TIME
    except ValueError:
        parser.error(f"SOURCE_DATE_EPOCH={_sde!r} is not a valid integer timestamp")
    if not 0 <= _sde_default <= 0xFFFFFFFF:
        parser.error(f"SOURCE_DATE_EPOCH={_sde!r} is out of range (0..4294967295)")
    parser.add_argument(
        "--fake-time",
        type=int,
        default=_sde_default,
        help=f"E2FSPROGS_FAKE_TIME Unix timestamp (default: SOURCE_DATE_EPOCH or {DEFAULT_FAKE_TIME})",
    )
    parser.add_argument(
        "--no-verify",
        action="store_true",
        help="Skip e2fsck -fn and dumpe2fs verification",
    )
    args = parser.parse_args(argv)

    if args.rootfs_out is None and args.udisk_out is None:
        parser.error("Specify at least one of --rootfs-out or --udisk-out")
    if args.rootfs_out is not None and args.rootfs_dir is None:
        parser.error("--rootfs-out requires --rootfs-dir")
    if not 0 <= args.fake_time <= 0xFFFFFFFF:
        parser.error(f"--fake-time={args.fake_time!r} is out of range (0..4294967295)")

    verify = not args.no_verify

    if args.rootfs_out is not None:
        info = build_rootfs_image(
            rootfs_dir=args.rootfs_dir,
            output_path=args.rootfs_out,
            size_bytes=args.rootfs_size,
            fs_uuid=args.rootfs_uuid,
            fake_time=args.fake_time,
            verify=verify,
        )
        used = info.get("used_bytes")
        used_str = f", used {used / (1024 * 1024):.1f} MiB" if isinstance(used, int) else ""
        verify_str = ", e2fsck OK" if verify else ", verification skipped"
        print(f"Wrote {args.rootfs_out} ({info['size_bytes']} B{used_str}{verify_str})")

    if args.udisk_out is not None:
        info = build_udisk_image(
            output_path=args.udisk_out,
            udisk_dir=args.udisk_dir,
            populate_skeleton=not args.no_udisk_skeleton,
            size_bytes=args.udisk_size,
            fs_uuid=args.udisk_uuid,
            fake_time=args.fake_time,
            verify=verify,
        )
        used = info.get("used_bytes")
        used_str = f", used {used / (1024 * 1024):.1f} MiB" if isinstance(used, int) else ""
        verify_str = ", e2fsck OK" if verify else ", verification skipped"
        print(f"Wrote {args.udisk_out} ({info['size_bytes']} B{used_str}{verify_str})")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
