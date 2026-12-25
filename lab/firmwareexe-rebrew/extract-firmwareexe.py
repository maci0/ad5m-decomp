#!/usr/bin/env python3
"""Extract FlashForge firmwareExe from a stock OTA tarball (.tgz/.tar/.zip).

Writes to original/firmwareexe-rebrew/firmwareExe by default (gitignored) and
verifies the pinned SHA-256 for Adventurer5MPro-5.2.0.tgz (or any known
release when --allow-any-sha256 is not set).
"""

from __future__ import annotations

import argparse
import hashlib
import io
import os
import re
import sys
import tarfile
import zipfile
from pathlib import Path

_archive_errors: tuple[type[BaseException], ...] = (
    tarfile.TarError,
    zipfile.BadZipFile,
    EOFError,
    OSError,
    RuntimeError,
    ValueError,
)
_mod = None
for _mod_name, _exc_name in (("lzma", "LZMAError"), ("zlib", "error")):
    try:
        _mod = __import__(_mod_name)
    except ImportError:  # pragma: no cover - stdlib module absent in minimal builds
        continue
    _archive_errors += (getattr(_mod, _exc_name),)
del _mod_name, _exc_name, _mod

PINNED_SHA256 = {
    "Adventurer5MPro-5.2.0": "7cb00b58d26910948049ce7535f0b9fc30f1f7206572a73a7c4796f964e0c100",
    "Adventurer5M-5.2.0": "0a3543529ff38e0b8b5c30f4f4483d61cc0a46c790c43db85c9e978b61711f3b",
    "Adventurer5MPro-3.1.3": "473c0aa21ae37c551353644caa4959437bc6f494f61ac4ec44dc4650f4266c76",
    "Adventurer5MPro-2.3.1": "d90f10771960118ab8c606275e9acc54884a997b8972a2bc9b337ca0ac37f8b6",
}

DEFAULT_EXPECTED_SHA256 = PINNED_SHA256["Adventurer5MPro-5.2.0"]


_SOFTWARE_MEMBER_RE = re.compile(
    r"software(?:-[0-9A-Za-z._-]+)?\.(?:tar(?:\.(?:xz|gz|bz2))?|tgz)",
    re.IGNORECASE,
)
_INNER_ARCHIVE_SUFFIXES = (".tgz", ".tar", ".tar.gz", ".tar.xz", ".tar.bz2")
# Bound archive nesting depth and decompressed member size against crafted bombs.
_MAX_NESTING_DEPTH = 32
_MAX_MEMBER_BYTES = 512 * 1024 * 1024


def _read_capped(fh, label: str = "archive member") -> bytes:
    chunks: list[bytes] = []
    total = 0
    while True:
        chunk = fh.read(1024 * 1024)
        if not chunk:
            break
        total += len(chunk)
        if total > _MAX_MEMBER_BYTES:
            raise ValueError(f"{label} exceeds {_MAX_MEMBER_BYTES}-byte cap")
        chunks.append(chunk)
    return b"".join(chunks)


def _zip_read_capped(zf: zipfile.ZipFile, name: str) -> bytes:
    with zf.open(name) as fh:
        return _read_capped(fh, name)


def _extract_from_software_member(tar_obj: tarfile.TarFile, sw_member: tarfile.TarInfo) -> bytes:
    sw_fh = tar_obj.extractfile(sw_member)
    if sw_fh is None:
        raise RuntimeError(f"Could not read {sw_member.name} from OTA archive")

    # Stock FlashForge software-*.tar.xz archives are often uncompressed GNU tar.
    sw_bytes = _read_capped(sw_fh, sw_member.name)
    with tarfile.open(fileobj=io.BytesIO(sw_bytes), mode="r:*") as sw_tar:
        for member in sw_tar.getmembers():
            if os.path.basename(member.name) == "firmwareExe" and member.isfile():
                fh = sw_tar.extractfile(member)
                if fh is None:
                    continue
                data = _read_capped(fh, member.name)
                if not data:
                    continue
                return data
    raise FileNotFoundError(f"firmwareExe not found inside {sw_member.name}")


def _extract_from_ota_tar(tar_obj: tarfile.TarFile) -> bytes:
    sw_members = [
        member
        for member in tar_obj.getmembers()
        if member.isfile() and _SOFTWARE_MEMBER_RE.fullmatch(os.path.basename(member.name))
    ]
    if not sw_members:
        raise FileNotFoundError("No software-*.tar* member found in OTA archive")

    errors: list[str] = []
    for sw_member in sw_members:
        try:
            return _extract_from_software_member(tar_obj, sw_member)
        except Exception as exc:  # noqa: BLE001 - record and try next candidate
            errors.append(f"{sw_member.name}: {exc}")
            continue
    raise FileNotFoundError(
        "firmwareExe not found in any software archive: " + "; ".join(errors)
    )


def _extract_from_zip_bytes(data: bytes, _depth: int = 0) -> bytes:
    """Extract firmwareExe from raw zip bytes (nested-zip OTA bundles)."""
    if _depth > _MAX_NESTING_DEPTH:
        raise ValueError("archive nesting too deep")
    with zipfile.ZipFile(io.BytesIO(data), "r") as zf:
        errors: list[str] = []
        for name in sorted(
            n for n in zf.namelist() if n.lower().endswith(_INNER_ARCHIVE_SUFFIXES)
        ):
            try:
                return _extract_from_tar_bytes(_zip_read_capped(zf, name), _depth)
            except Exception as exc:  # noqa: BLE001 - record and try next candidate
                errors.append(f"{name}: {exc}")
                continue
        for name in zf.namelist():
            if name.lower().endswith(".zip"):
                try:
                    return _extract_from_zip_bytes(_zip_read_capped(zf, name), _depth + 1)
                except Exception as exc:  # noqa: BLE001 - record and try next candidate
                    errors.append(f"{name}: {exc}")
                    continue
            if os.path.basename(name) == "firmwareExe":
                payload = _zip_read_capped(zf, name)
                if payload:
                    return payload
    detail = ": " + "; ".join(errors) if errors else ""
    raise FileNotFoundError(f"firmwareExe not found in nested zip archive{detail}")


def _extract_from_tar_bytes(data: bytes, _depth: int = 0) -> bytes:
    """Extract firmwareExe from raw tar/tgz bytes (stock OTA nesting)."""
    if _depth > _MAX_NESTING_DEPTH:
        raise ValueError("archive nesting too deep")
    with tarfile.open(fileobj=io.BytesIO(data), mode="r:*") as tf:
        ota_error: str | None = None
        try:
            return _extract_from_ota_tar(tf)
        except FileNotFoundError as exc:
            # Preserve specific software-archive failure across fallback retries.
            ota_error = str(exc)
        # Software tar carried directly (zip>software-*.tar shape).
        for member in tf.getmembers():
            if member.isfile() and _SOFTWARE_MEMBER_RE.fullmatch(
                os.path.basename(member.name)
            ):
                try:
                    return _extract_from_software_member(tf, member)
                except Exception:  # noqa: BLE001 - fall through to nested retry
                    continue
        # One extra nesting level (e.g. tar{inner.tgz{software-*}}):
        # retry each archive member as its own OTA tar.
        nested_errors: list[str] = []
        for member in tf.getmembers():
            if not member.isfile() or not member.name.lower().endswith(
                _INNER_ARCHIVE_SUFFIXES
            ):
                continue
            fh = tf.extractfile(member)
            if fh is None:
                continue
            # Close reader before recursing; record failures and try next candidate.
            try:
                with fh:
                    nested = _read_capped(fh, member.name)
            except Exception as exc:  # noqa: BLE001 - record and try next
                nested_errors.append(f"{member.name}: {exc}")
                continue
            try:
                return _extract_from_tar_bytes(nested, _depth + 1)
            except Exception as exc:  # noqa: BLE001 - record and try next
                nested_errors.append(f"{member.name}: {exc}")
                continue
        for member in tf.getmembers():
            if member.isfile() and os.path.basename(member.name) == "firmwareExe":
                fh = tf.extractfile(member)
                if fh is not None:
                    payload = _read_capped(fh, member.name)
                    if payload:
                        return payload
        if nested_errors:
            raise FileNotFoundError("; ".join(nested_errors)) from None
        if ota_error is not None and "not found in any software archive" in ota_error:
            raise FileNotFoundError(ota_error) from None
        raise FileNotFoundError("firmwareExe not found in nested archive")


def extract_firmwareexe(archive_path: Path) -> bytes:
    if zipfile.is_zipfile(archive_path):
        with zipfile.ZipFile(archive_path, "r") as zf:
            tgz_names = sorted(
                n for n in zf.namelist() if n.lower().endswith(_INNER_ARCHIVE_SUFFIXES)
            )
            # Try candidates in order, skipping non-tar entries on error.
            errors: list[str] = []
            for name in tgz_names:
                try:
                    return _extract_from_tar_bytes(_zip_read_capped(zf, name))
                except Exception as exc:  # noqa: BLE001 - record and try next
                    errors.append(f"{name}: {exc}")
                    continue
            # Fall back to a nested zip carrying the OTA bundle.
            for name in zf.namelist():
                if name.lower().endswith(".zip"):
                    try:
                        return _extract_from_zip_bytes(_zip_read_capped(zf, name))
                    except Exception as exc:  # noqa: BLE001 - record and try next
                        errors.append(f"{name}: {exc}")
                        continue
            # Fall back to a firmwareExe carried directly in the zip.
            for name in zf.namelist():
                if os.path.basename(name) == "firmwareExe":
                    data = _zip_read_capped(zf, name)
                    if data:
                        return data
            if not tgz_names and not errors:
                raise FileNotFoundError(f"No inner .tgz/.tar or firmwareExe found inside {archive_path}")
            raise FileNotFoundError(
                f"firmwareExe not found in any inner archive of {archive_path}: "
                + "; ".join(errors)
            )

    # Cap outer archive reads too before nested extraction.
    with archive_path.open("rb") as fh:
        return _extract_from_tar_bytes(_read_capped(fh, str(archive_path)))


def main(argv: list[str] | None = None) -> int:
    repo_root = Path(__file__).resolve().parents[2]
    default_out = repo_root / "original" / "firmwareexe-rebrew" / "firmwareExe"

    parser = argparse.ArgumentParser(
        description="Extract software/firmwareExe from a FlashForge OTA tarball into original/firmwareexe-rebrew/."
    )
    parser.add_argument(
        "ota_archive",
        type=Path,
        help="Path to stock OTA archive (e.g. Adventurer5MPro-5.2.0.tgz)",
    )
    parser.add_argument(
        "-o",
        "--output",
        type=Path,
        default=default_out,
        help=f"Output path (default: {default_out})",
    )
    parser.add_argument(
        "--expected-sha256",
        default=None,
        help="Expected SHA-256 hex digest (defaults to pinned digest for known archives, or Adventurer5MPro-5.2.0)",
    )
    parser.add_argument(
        "--allow-any-sha256",
        action="store_true",
        help="Skip SHA-256 verification (for inspecting other stock releases)",
    )
    args = parser.parse_args(argv)

    if not args.ota_archive.is_file():
        print(f"error: archive not found: {args.ota_archive}", file=sys.stderr)
        return 2

    # Validate digest syntax before extracting (even with --allow-any-sha256).
    expected = args.expected_sha256
    if expected is not None:
        expected = expected.strip().lower()
        if not re.fullmatch(r"[0-9a-f]{64}", expected):
            print(f"error: --expected-sha256 must be 64 hex characters: {args.expected_sha256!r}", file=sys.stderr)
            return 2

    try:
        data = extract_firmwareexe(args.ota_archive)
    except _archive_errors as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 1
    digest = hashlib.sha256(data).hexdigest()

    if expected is None and not args.allow_any_sha256:
        stem = args.ota_archive.name
        for suffix in (".tar.gz", ".tar.xz", ".tar.bz2", ".tgz", ".tar", ".zip"):
            if stem.lower().endswith(suffix):
                stem = stem[: -len(suffix)]
                break
        else:
            stem = args.ota_archive.stem
        expected = PINNED_SHA256.get(stem, DEFAULT_EXPECTED_SHA256)

    if not args.allow_any_sha256 and digest != expected:
        print(
            f"error: SHA-256 mismatch for {args.ota_archive.name}\n"
            f"  got:      {digest}\n"
            f"  expected: {expected}\n"
            f"Pass --expected-sha256 <hex> or --allow-any-sha256 for other releases.",
            file=sys.stderr,
        )
        return 1

    try:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        # Atomic sibling temp + replace preserves any existing binary on failure.
        tmp = args.output.with_suffix(args.output.suffix + ".tmp")
        try:
            tmp.write_bytes(data)
            os.chmod(tmp, 0o755)
            os.replace(tmp, args.output)
        except OSError:
            tmp.unlink(missing_ok=True)
            raise
    except OSError as exc:
        print(f"error: cannot write {args.output}: {exc}", file=sys.stderr)
        return 1
    print(f"Extracted {len(data):,} bytes -> {args.output}")
    print(f"SHA-256: {digest} (verified)" if not args.allow_any_sha256 else f"SHA-256: {digest}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
