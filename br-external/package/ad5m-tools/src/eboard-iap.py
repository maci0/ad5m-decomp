#!/usr/bin/env python3
"""eboard-iap: Clean-room open-source replacement for FlashForge's IAPCommand
(Intel-HEX parser + XMODEM-1K serial IAP flasher for the Eboard N32G455).

Speaks the verified stock FlashForge Eboard IAP wire protocol (115200 8E1):
  - Sync: host sends 'C' (0x43) -> bootloader replies ACK (0x06) or HD (0x07).
  - Frames (1,030 bytes each, written sequentially from 0x08010000):
      0x01 (SOH) | seq (uint8) | valid_len (uint16 LE) |
      data (1024 B, 0xFF-padded) | crc16_ccitt (uint16 LE, poly 0x1021, init 0)
    Bootloader replies ACK (0x06) or NAK (0x15). Retry ONLY on explicit NAK.
  - Finish: host sends EOT (0x04) -> ACK (0x06), then 'A' (0x41) -> ACK (0x06).

Supports both stock positional invocation (`IAPCommand <firmware.hex> /dev/ttyS1`)
and explicit CLI flags (`--dry-run`, `--port`, `--baud`, `--no-boot`).

See docs/board-notes/eboard-iap-bootloader.md for the full protocol specification.

License: MIT
"""

from __future__ import annotations

import argparse
from dataclasses import dataclass
import os
from pathlib import Path
import select
import struct
import sys
import termios
import time
from typing import Protocol, Sequence

DEFAULT_PORT = "/dev/ttyS1"
DEFAULT_BAUD = 115200
FRAME_DATA_SIZE = 1024
FRAME_TOTAL_SIZE = 1030  # SOH(1) + seq(1) + valid_len(2) + data(1024) + crc16(2)

APP_FLASH_BASE = 0x08010000
APP_FLASH_END = 0x08080000

CMD_SOH = 0x01
CMD_EOT = 0x04
CMD_ACK = 0x06
CMD_HD = 0x07
CMD_NAK = 0x15
CMD_BOOT = 0x41  # 'A'
CMD_SYNC = 0x43  # 'C'

_BAUD_MAP = {
    9600: termios.B9600,
    19200: termios.B19200,
    38400: termios.B38400,
    57600: termios.B57600,
    115200: termios.B115200,
    230400: termios.B230400,
}


def _positive_int(s: str, name: str) -> int:
    try:
        v = int(s, 0)
    except ValueError:
        raise argparse.ArgumentTypeError(f"{name} must be a positive integer, got {s!r}") from None
    if v <= 0:
        raise argparse.ArgumentTypeError(f"{name} must be a positive integer, got {s!r}")
    return v


def _supported_baud(s: str) -> int:
    v = _positive_int(s, "baud")
    if v not in _BAUD_MAP:
        raise argparse.ArgumentTypeError(
            f"baud must be one of {sorted(_BAUD_MAP)}, got {v}"
        )
    return v


class IAPError(RuntimeError):
    """Raised on Intel-HEX parse error, CRC16 mismatch, or serial NAK/timeout."""


class Transport(Protocol):
    def write(self, data: bytes) -> int: ...
    def read_exact(self, length: int, timeout: float = 5.0) -> bytes: ...
    def flush_input(self) -> None: ...
    def close(self) -> None: ...


@dataclass(frozen=True)
class IntelHexImage:
    """Parsed Intel-HEX firmware image."""

    segments: list[tuple[int, bytes]]
    start_addr: int | None = None

    @property
    def base_addr(self) -> int:
        if not self.segments:
            raise IAPError("Intel-HEX image contains no data records")
        return min(addr for addr, _ in self.segments)

    @property
    def end_addr(self) -> int:
        if not self.segments:
            raise IAPError("Intel-HEX image contains no data records")
        return max(addr + len(data) for addr, data in self.segments)

    def to_flat_bytes(self, fill: int = 0xFF) -> tuple[int, bytes]:
        """Flatten all segments into a single contiguous buffer from base_addr."""
        base = self.base_addr
        total = self.end_addr - base
        buf = bytearray([fill & 0xFF]) * total
        for addr, data in self.segments:
            rel = addr - base
            buf[rel : rel + len(data)] = data
        return base, bytes(buf)


def parse_intel_hex(text: str) -> IntelHexImage:
    """Parse an Intel-HEX string with strict checksum and record validation."""
    raw_chunks: list[tuple[int, bytes]] = []
    upper_addr = 0
    start_addr: int | None = None
    saw_eof = False

    for lineno, raw_line in enumerate(text.splitlines(), start=1):
        line = raw_line.strip()
        if not line:
            continue
        if not line.startswith(":"):
            raise IAPError(f"Line {lineno}: missing leading ':'")
        hex_body = line[1:]
        if len(hex_body) < 10 or len(hex_body) % 2 != 0:
            raise IAPError(f"Line {lineno}: invalid record length")
        try:
            rec = bytes.fromhex(hex_body)
        except ValueError as exc:
            raise IAPError(f"Line {lineno}: invalid hex characters") from exc

        byte_count = rec[0]
        addr16 = (rec[1] << 8) | rec[2]
        rec_type = rec[3]
        if len(rec) != byte_count + 5:
            raise IAPError(
                f"Line {lineno}: byte count {byte_count} does not match record length {len(rec)}"
            )
        if (sum(rec) & 0xFF) != 0:
            raise IAPError(f"Line {lineno}: Intel-HEX checksum mismatch")

        payload = rec[4 : 4 + byte_count]
        if rec_type == 0x00:
            raw_chunks.append((upper_addr + addr16, payload))
        elif rec_type == 0x01:
            saw_eof = True
            # Trailing non-empty lines after EOF are ignored today; reject
            # them so appended/corrupt records cannot pass silently.
            trailing = [ln.strip() for ln in text.splitlines()[lineno:] if ln.strip()]
            if trailing:
                raise IAPError(f"Line {lineno + 1}: record after EOF (0x01) record")
            break
        elif rec_type == 0x02:
            if byte_count != 2:
                raise IAPError(f"Line {lineno}: invalid extended segment address record")
            upper_addr = ((payload[0] << 8) | payload[1]) << 4
        elif rec_type == 0x04:
            if byte_count != 2:
                raise IAPError(f"Line {lineno}: invalid extended linear address record")
            upper_addr = ((payload[0] << 8) | payload[1]) << 16
        elif rec_type == 0x05:
            if byte_count != 4:
                raise IAPError(f"Line {lineno}: invalid start linear address record")
            (start_addr,) = struct.unpack(">I", payload)
        else:
            raise IAPError(f"Line {lineno}: unsupported Intel-HEX record type 0x{rec_type:02x}")

    if not saw_eof:
        raise IAPError("Intel-HEX stream ended without EOF (0x01) record")

    raw_chunks.sort(key=lambda item: item[0])
    merged: list[tuple[int, bytes]] = []
    for addr, data in raw_chunks:
        if not data:
            continue
        if merged:
            prev_addr, prev_data = merged[-1]
            prev_end = prev_addr + len(prev_data)
            if addr < prev_end:
                # Overlapping records previously flattened last-wins,
                # silently flashing bytes the file order did not intend.
                raise IAPError(
                    f"Overlapping Intel-HEX data at 0x{addr:x} (previous segment ends 0x{prev_end:x})"
                )
            if prev_end == addr:
                merged[-1] = (prev_addr, prev_data + data)
                continue
        merged.append((addr, data))

    return IntelHexImage(segments=merged, start_addr=start_addr)


def crc16_ccitt(data: bytes, init: int = 0x0000) -> int:
    """Compute CRC-16/CCITT (XMODEM, poly 0x1021, MSB-first, init 0x0000)."""
    crc = init & 0xFFFF
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            if crc & 0x8000:
                crc = ((crc << 1) ^ 0x1021) & 0xFFFF
            else:
                crc = (crc << 1) & 0xFFFF
    return crc


def encode_frame(seq: int, chunk: bytes) -> bytes:
    """Encode a 1,030-byte FlashForge IAP XMODEM-1K frame:
    SOH(1) | seq(1) | valid_len(2 LE) | data(1024, 0xFF-padded) | crc16(2 LE)
    """
    if not (0 <= seq <= 0xFF):
        raise ValueError(f"Frame sequence must be 0..255, got {seq}")
    if not (0 < len(chunk) <= FRAME_DATA_SIZE):
        raise ValueError(f"Chunk length must be 1..{FRAME_DATA_SIZE}, got {len(chunk)}")
    padded = chunk.ljust(FRAME_DATA_SIZE, b"\xFF")
    crc = crc16_ccitt(padded, init=0x0000)
    frame = struct.pack("<BBH", CMD_SOH, seq, len(chunk)) + padded + struct.pack("<H", crc)
    assert len(frame) == FRAME_TOTAL_SIZE
    return frame


def decode_frame(raw: bytes) -> tuple[int, int, bytes]:
    """Decode and validate a 1,030-byte FlashForge IAP XMODEM-1K frame.

    Returns (seq, valid_len, padded_1024_data).
    """
    if len(raw) != FRAME_TOTAL_SIZE:
        raise IAPError(f"Invalid frame length: expected {FRAME_TOTAL_SIZE}, got {len(raw)}")
    soh, seq, valid_len = struct.unpack_from("<BBH", raw, 0)
    if soh != CMD_SOH:
        raise IAPError(f"Invalid SOH byte: 0x{soh:02x}")
    if not (1 <= valid_len <= FRAME_DATA_SIZE):
        raise IAPError(f"Invalid frame data length: {valid_len}")
    payload = raw[4 : 4 + FRAME_DATA_SIZE]
    (wire_crc,) = struct.unpack_from("<H", raw, 4 + FRAME_DATA_SIZE)
    calc_crc = crc16_ccitt(payload, init=0x0000)
    if wire_crc != calc_crc:
        raise IAPError(
            f"Frame CRC16 mismatch: wire=0x{wire_crc:04x} calc=0x{calc_crc:04x}"
        )
    return seq, valid_len, payload


class SerialTransport:
    """Pure-stdlib POSIX termios UART transport (default 115200 8E1, INPCK clear)."""

    def __init__(self, port: str, baud: int = DEFAULT_BAUD, even_parity: bool = True):
        if baud not in _BAUD_MAP:
            raise ValueError(f"Unsupported baud rate: {baud}")
        self.fd = os.open(port, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
        try:
            attrs = termios.tcgetattr(self.fd)
            attrs[0] = 0  # raw iflag, INPCK clear (matches stock IAPCommand)
            attrs[1] = 0
            cflag = termios.CS8 | termios.CREAD | termios.CLOCAL
            if even_parity:
                cflag |= termios.PARENB
            attrs[2] = cflag
            attrs[3] = 0
            speed = _BAUD_MAP[baud]
            attrs[4] = speed
            attrs[5] = speed
            attrs[6][termios.VMIN] = 0
            attrs[6][termios.VTIME] = 0
            termios.tcsetattr(self.fd, termios.TCSANOW, attrs)
            self.flush_input()
        except BaseException:
            os.close(self.fd)
            self.fd = -1
            raise

    def write(self, data: bytes) -> int:
        view = memoryview(data)
        sent = 0
        while sent < len(data):
            _, writable, _ = select.select([], [self.fd], [], 2.0)
            if not writable:
                raise IAPError("Serial write timed out")
            n = os.write(self.fd, view[sent:])
            if n <= 0:
                raise IAPError("Serial write returned 0 bytes")
            sent += n
        return sent

    def read_exact(self, length: int, timeout: float = 5.0) -> bytes:
        deadline = time.monotonic() + timeout
        out = bytearray()
        while len(out) < length:
            remaining = deadline - time.monotonic()
            if remaining <= 0:
                raise IAPError(f"Serial read timed out ({len(out)}/{length} bytes)")
            readable, _, _ = select.select([self.fd], [], [], remaining)
            if not readable:
                raise IAPError(f"Serial read timed out ({len(out)}/{length} bytes)")
            chunk = os.read(self.fd, length - len(out))
            if not chunk:
                raise IAPError("Serial EOF before expected byte count")
            out.extend(chunk)
        return bytes(out)

    def flush_input(self) -> None:
        termios.tcflush(self.fd, termios.TCIFLUSH)

    def close(self) -> None:
        if self.fd >= 0:
            os.close(self.fd)
            self.fd = -1


class EboardIAPClient:
    """Verified stock-compatible XMODEM-1K serial IAP flasher client."""

    def __init__(
        self,
        transport: Transport,
        timeout: float = 5.0,
        sync_retries: int = 15,
        nak_retries: int = 10,
    ):
        self.transport = transport
        self.timeout = timeout
        self.sync_retries = sync_retries
        self.nak_retries = nak_retries

    def sync(self) -> int:
        """Poll with 'C' (0x43) until bootloader replies ACK (0x06) or HD (0x07)."""
        last_err: Exception | None = None
        for _ in range(self.sync_retries):
            self.transport.flush_input()
            self.transport.write(bytes([CMD_SYNC]))
            try:
                resp = self.transport.read_exact(1, timeout=1.0)[0]
                if resp in (CMD_ACK, CMD_HD):
                    return resp
                last_err = IAPError(f"Unexpected sync reply: 0x{resp:02x}")
            except IAPError as exc:
                last_err = exc
        raise IAPError(f"IAP sync failed after {self.sync_retries} attempts: {last_err}")

    def _send_frame(self, seq: int, chunk: bytes) -> None:
        frame = encode_frame(seq, chunk)
        for attempt in range(self.nak_retries):
            self.transport.write(frame)
            # Only retry on explicit NAK (0x15); never resend on timeout
            # because a lost ACK would double-write the block in stock IAP.
            resp = self.transport.read_exact(1, timeout=self.timeout)[0]
            if resp == CMD_ACK:
                return
            if resp == CMD_NAK:
                continue
            raise IAPError(f"Unexpected reply 0x{resp:02x} for frame {seq} (attempt {attempt + 1})")
        raise IAPError(f"Frame {seq} rejected with NAK {self.nak_retries} times")

    def boot_app(self) -> None:
        """Send 'A' (0x41) to jump to application at 0x08010000."""
        self.transport.write(bytes([CMD_BOOT]))
        resp = self.transport.read_exact(1, timeout=self.timeout)[0]
        if resp != CMD_ACK:
            raise IAPError(f"Unexpected boot reply: 0x{resp:02x} (expected ACK 0x06)")

    def flash_image(self, image: IntelHexImage, boot_after: bool = True) -> int:
        base_addr, flat = image.to_flat_bytes()
        if base_addr != APP_FLASH_BASE:
            raise IAPError(
                f"Refusing to flash image with base 0x{base_addr:08x} "
                f"(Eboard IAP requires 0x{APP_FLASH_BASE:08x})"
            )
        if base_addr + len(flat) > APP_FLASH_END:
            raise IAPError(
                f"Image exceeds Eboard flash end (0x{base_addr + len(flat):08x} > 0x{APP_FLASH_END:08x})"
            )

        sync_reply = self.sync()
        if sync_reply == CMD_HD:
            return 0

        seq = 0
        for offset in range(0, len(flat), FRAME_DATA_SIZE):
            chunk = flat[offset : offset + FRAME_DATA_SIZE]
            self._send_frame(seq, chunk)
            seq = (seq + 1) & 0xFF

        self.transport.write(bytes([CMD_EOT]))
        eot_resp = self.transport.read_exact(1, timeout=self.timeout)[0]
        if eot_resp != CMD_ACK:
            raise IAPError(f"Unexpected EOT reply: 0x{eot_resp:02x} (expected ACK 0x06)")

        if boot_after:
            self.boot_app()
        return len(flat)


def build_arg_parser() -> argparse.ArgumentParser:
    p = argparse.ArgumentParser(
        prog="eboard-iap",
        description="Clean-room Eboard N32G455 Intel-HEX serial IAP flasher (115200 8E1 XMODEM-1K).",
    )
    p.add_argument("firmware", help="Path to Intel-HEX (.hex) firmware file")
    p.add_argument(
        "port_pos",
        nargs="?",
        default=None,
        help=f"Optional positional UART device path (default: {DEFAULT_PORT})",
    )
    p.add_argument("-p", "--port", default=None, help=f"UART device path (default: {DEFAULT_PORT})")
    p.add_argument("-b", "--baud", type=_supported_baud, default=DEFAULT_BAUD, help="UART baud rate (default: 115200)")
    p.add_argument(
        "--no-boot",
        action="store_true",
        help="Do not send 'A' after EOT (for IFS-style auto-boot targets)",
    )
    p.add_argument(
        "--dry-run", action="store_true", help="Parse Intel-HEX & print image summary only"
    )
    return p


def main(argv: Sequence[str] | None = None) -> int:
    parser = build_arg_parser()
    args = parser.parse_args(argv)
    port = args.port or args.port_pos or DEFAULT_PORT

    fw_path = Path(args.firmware)
    if not fw_path.is_file():
        print(f"eboard-iap: firmware not found: {fw_path}", file=sys.stderr)
        return 2

    try:
        image = parse_intel_hex(fw_path.read_text(encoding="ascii"))
    except (IAPError, UnicodeDecodeError, OSError) as exc:
        print(f"eboard-iap: {exc}", file=sys.stderr)
        return 2
    try:
        base_addr, flat = image.to_flat_bytes()
    except IAPError as exc:
        print(f"eboard-iap: {exc}", file=sys.stderr)
        return 2
    img_crc = crc16_ccitt(flat)

    if args.dry_run:
        start_s = f"0x{image.start_addr:08x}" if image.start_addr is not None else "none"
        print(
            f"eboard-iap dry-run: file={fw_path} base=0x{base_addr:08x} "
            f"size={len(flat)} start={start_s} crc16=0x{img_crc:04x}"
        )
        return 0

    try:
        transport = SerialTransport(port, args.baud, even_parity=True)
    except (OSError, ValueError) as exc:
        print(f"eboard-iap: cannot open {port}: {exc}", file=sys.stderr)
        return 2
    try:
        client = EboardIAPClient(transport)
        written = client.flash_image(image, boot_after=not args.no_boot)
        print(
            f"eboard-iap: flashed {written} bytes to {port} @ 0x{base_addr:08x} "
            f"(crc16=0x{img_crc:04x})"
        )
    except IAPError as exc:
        print(f"eboard-iap: {exc}", file=sys.stderr)
        return 1
    finally:
        transport.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
