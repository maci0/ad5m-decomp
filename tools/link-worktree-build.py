#!/usr/bin/env python3
"""Symlink untracked original/ (reference binaries) and build/ (toolchains, staged Qt 4.8.6 headers)
from the primary git checkout into a git worktree (e.g. gauntlet --jobs N lanes).

Safe and idempotent: no-op in the primary checkout or when directories already exist.
"""

from __future__ import annotations

import subprocess
import sys
from pathlib import Path


def _backfill_missing(local_dir: Path, primary_dir: Path) -> int:
    # Symlink primary entries missing from a real local dir (scaffold).
    # Empty scaffold must not mask primary toolchains/Qt/original.
    linked = 0
    try:
        entries = list(primary_dir.iterdir())
    except OSError:
        return 0
    for entry in entries:
        dest = local_dir / entry.name
        if dest.exists() or dest.is_symlink():
            continue
        try:
            dest.symlink_to(entry, target_is_directory=entry.is_dir())
            linked += 1
        except OSError:
            pass
    return linked


def _link_dir(repo_root: Path, primary_root: Path, name: str, hint: str) -> int:
    if repo_root == primary_root:
        if not (repo_root / name).is_dir():
            print(
                f"SKIP: primary checkout {name}/ not found at {repo_root / name} ({hint})",
                file=sys.stderr,
            )
            return 0
        print(f"OK: {repo_root / name} already present (primary checkout)")
        return 0
    local_dir = repo_root / name
    primary_dir = primary_root / name
    if local_dir.is_symlink():
        try:
            target = local_dir.readlink()
        except OSError:
            target = Path("")
        if not target.is_absolute():
            target = (local_dir.parent / target)
        try:
            resolved = target.resolve(strict=False)
        except (OSError, RuntimeError):
            resolved = target
        if resolved == primary_dir:
            if local_dir.exists() and local_dir.is_dir():
                print(f"OK: {local_dir} already present")
                return 0
            if not primary_dir.is_dir():
                # a1bd164 intent: preserve a correct-pointing symlink even
                # when its target is (temporarily) missing; it becomes
                # valid again when the primary checkout gains the dir.
                print(
                    f"SKIP: primary checkout {name}/ not found at {primary_dir} ({hint})",
                    file=sys.stderr,
                )
                return 0
            print(f"WARN: {local_dir} is a broken symlink to {target}; removing it", file=sys.stderr)
            local_dir.unlink()
        elif not primary_dir.is_dir():
            # Only a correct-pointing symlink is preserved while the primary
            # checkout is missing (handled above). A symlink to anywhere
            # else (or a loop) would silently bind builds to the wrong
            # directory once the primary appears, so drop it and let the
            # SKIP below report the missing primary.
            print(f"WARN: {local_dir} is a symlink to {target}, not {primary_dir}; removing it", file=sys.stderr)
            local_dir.unlink()
        elif local_dir.exists() and local_dir.is_dir():
            print(f"WARN: {local_dir} is a symlink to {target}, not {primary_dir}; removing it", file=sys.stderr)
            local_dir.unlink()
        else:
            print(f"WARN: {local_dir} is a broken symlink to {target}; removing it", file=sys.stderr)
            local_dir.unlink()
    if local_dir.exists():
        if not local_dir.is_dir():
            print(f"ERR: {local_dir} exists but is not a directory", file=sys.stderr)
            return 1
        if primary_dir.is_dir():
            n = _backfill_missing(local_dir, primary_dir)
            if n:
                print(f"OK: {local_dir} already present (linked {n} entr{'y' if n == 1 else 'ies'} from {primary_dir})")
                return 0
            print(f"OK: {local_dir} already present")
            return 0
        # Scaffold exists but primary missing: an empty scaffold masks
        # missing toolchains/Qt/original; report SKIP honestly. A
        # populated scaffold (e.g. lane-local symlinks into /tmp or a
        # deps checkout) already satisfies callers: report OK.
        if any(e.is_symlink() or e.is_file() for e in local_dir.rglob("*")):
            print(f"OK: {local_dir} already present (primary checkout {name}/ absent)")
            return 0
        print(
            f"SKIP: primary checkout {name}/ not found at {primary_dir} ({hint}); "
            f"local scaffold at {local_dir} left untouched",
            file=sys.stderr,
        )
        return 0

    if not primary_dir.is_dir():
        print(
            f"SKIP: primary checkout {name}/ not found at {primary_dir} ({hint})",
            file=sys.stderr,
        )
        return 0

    try:
        local_dir.symlink_to(primary_dir, target_is_directory=True)
    except FileExistsError:
        if local_dir.is_dir():
            _backfill_missing(local_dir, primary_dir)
            print(f"OK: {local_dir} already present")
            return 0
        print(f"ERR: {local_dir} appeared while linking to {primary_dir}", file=sys.stderr)
        return 1
    print(f"OK: linked {local_dir} -> {primary_dir}")
    return 0


def main() -> int:
    repo_root = Path(__file__).resolve().parent.parent
    try:
        common_dir = subprocess.check_output(
            ["git", "rev-parse", "--git-common-dir"],
            cwd=repo_root,
            text=True,
            stderr=subprocess.DEVNULL,
        ).strip()
    except (subprocess.CalledProcessError, FileNotFoundError) as exc:
        print(f"ERR: git rev-parse --git-common-dir failed: {exc}", file=sys.stderr)
        return 1

    common_path = Path(common_dir)
    if not common_path.is_absolute():
        common_path = repo_root / common_path
    primary_root = common_path.resolve().parent
    rc = 0
    rc |= _link_dir(
        repo_root,
        primary_root,
        "original",
        "install reference binaries via ad5m-decomp-deps/install.sh or extract scripts",
    )
    rc |= _link_dir(
        repo_root,
        primary_root,
        "build",
        "run 'make setup' in primary checkout first",
    )
    rc |= _link_dir(
        repo_root,
        primary_root,
        ".venv",
        "run 'make setup-tools' in primary checkout first",
    )
    return rc


if __name__ == "__main__":
    raise SystemExit(main())
