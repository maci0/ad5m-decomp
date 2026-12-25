#!/usr/bin/env python3
"""nations-isp: Clean-room open-source replacement for FlashForge's
NationsCommand (Nationstech N32G45x USART ROM bootloader ISP flasher).

Implements the standard Nationstech N32G45x / AN3155 USART ROM bootloader
protocol on /dev/ttyS5 @ 230400 baud with sysfs GPIO boot0/reset sequencing,
flash erase, 256-byte page writes, and STM32/N32 hardware CRC32 verification.

Compatible with both modern CLI flags and stock `NationsCommand` invocations:
    nations-isp -c -d --fn Mainboard-20230831.bin --v -r

License: MIT
"""

from __future__ import annotations

import argparse
import os
from pathlib import Path
import select
import struct
import sys
import termios
import time
import zlib
from typing import Protocol, Sequence

DEFAULT_PORT = "/dev/ttyS5"
DEFAULT_BAUD = 230400
DEFAULT_FLASH_BASE = 0x08000000
DEFAULT_CHUNK_SIZE = 256

SYNC_BYTE = 0x7F
ACK = 0x79
NACK = 0x1F

CMD_GET = 0x00
CMD_GET_VERSION = 0x01
CMD_GET_ID = 0x02
CMD_READ_MEM = 0x11
CMD_GO = 0x21
CMD_WRITE_MEM = 0x31
CMD_ERASE = 0x43
CMD_EXT_ERASE = 0x44

_BAUD_MAP = {
    9600: termios.B9600,
    19200: termios.B19200,
    38400: termios.B38400,
    57600: termios.B57600,
    115200: termios.B115200,
    230400: termios.B230400,
}
# termios.B460800 is absent on some platforms (e.g. macOS); silencing that
# by substituting B230400 would run the UART at half the requested speed.
if hasattr(termios, "B460800"):
    _BAUD_MAP[460800] = termios.B460800


class ISPError(RuntimeError):
    """Raised on ISP framing, checksum, timeout, or NACK errors."""


class Transport(Protocol):
    def write(self, data: bytes) -> int: ...
    def read_exact(self, length: int, timeout: float = 2.0) -> bytes: ...
    def flush_input(self) -> None: ...
    def close(self) -> None: ...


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


def _u32(s: str) -> int:
    try:
        v = int(s, 0)
    except ValueError:
        raise argparse.ArgumentTypeError(f"address must be a 32-bit unsigned integer, got {s!r}") from None
    if not 0 <= v <= 0xFFFFFFFF:
        raise argparse.ArgumentTypeError(f"address must be a 32-bit unsigned integer, got {s!r}")
    return v


def xor_checksum(data: bytes) -> int:
    """Compute single-byte XOR checksum over data."""
    acc = 0
    for b in data:
        acc ^= b
    return acc & 0xFF


def encode_command(cmd: int) -> bytes:
    """Encode an ISP command byte followed by its bitwise complement."""
    c = cmd & 0xFF
    return bytes([c, c ^ 0xFF])


def encode_address(addr: int) -> bytes:
    """Encode a 32-bit big-endian target address with trailing XOR checksum."""
    raw = struct.pack(">I", addr & 0xFFFFFFFF)
    return raw + bytes([xor_checksum(raw)])


def encode_write_block(data: bytes) -> bytes:
    """Encode a Write Memory data frame: (N-1) + payload + XOR checksum."""
    if not (1 <= len(data) <= 256):
        raise ValueError(f"Write block length must be 1..256, got {len(data)}")
    header = bytes([len(data) - 1])
    body = header + data
    return body + bytes([xor_checksum(body)])


def encode_read_length(length: int) -> bytes:
    """Encode a Read Memory length byte (N-1) and its bitwise complement."""
    if not (1 <= length <= 256):
        raise ValueError(f"Read length must be 1..256, got {length}")
    n = (length - 1) & 0xFF
    return bytes([n, n ^ 0xFF])


def encode_ext_erase_pages(pages: Sequence[int] | None = None) -> bytes:
    """Encode an Extended Erase (0x44) payload.

    When `pages` is None, encodes a Global Mass Erase (0xFFFF + 0x00).
    Otherwise encodes big-endian (N-1) followed by 16-bit page numbers and XOR.
    """
    if pages is None:
        return bytes([0xFF, 0xFF, 0x00])
    if not pages:
        raise ValueError("Page list must not be empty")
    if len(pages) > 0x10000 or any(not (0 <= p <= 0xFFFF) for p in pages):
        raise ValueError("Page numbers must be 0..0xFFFF and count at most 65536")
    buf = bytearray(struct.pack(">H", len(pages) - 1))
    for p in pages:
        buf.extend(struct.pack(">H", p))
    buf.append(xor_checksum(bytes(buf)))
    return bytes(buf)


def stm32_crc32(data: bytes, init: int = 0xFFFFFFFF) -> int:
    """Compute STM32 / Nationstech N32G45x hardware CRC-32 (MPEG-2 style).

    Polynomial 0x04C11DB7, MSB-first, no input/output reflection, no final XOR.
    Processes 32-bit little-endian words (matching Cortex-M4 Flash layout);
    if `data` is not 4-byte aligned, pads with 0xFF bytes to a word boundary.
    """
    if len(data) % 4 != 0:
        data = data + (b"\xFF" * (4 - (len(data) % 4)))
    crc = init & 0xFFFFFFFF
    for offset in range(0, len(data), 4):
        (word,) = struct.unpack_from("<I", data, offset)
        crc ^= word
        for _ in range(32):
            if crc & 0x80000000:
                crc = ((crc << 1) ^ 0x04C11DB7) & 0xFFFFFFFF
            else:
                crc = (crc << 1) & 0xFFFFFFFF
    return crc


def ieee_crc32(data: bytes) -> int:
    """Standard IEEE 802.3 CRC-32."""
    return zlib.crc32(data) & 0xFFFFFFFF


class SerialTransport:
    """Pure-stdlib POSIX termios UART transport."""

    def __init__(self, port: str, baud: int = DEFAULT_BAUD, parity: str = "even"):
        if baud not in _BAUD_MAP:
            raise ValueError(f"Unsupported baud rate: {baud}")
        self.fd = os.open(port, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
        try:
            attrs = termios.tcgetattr(self.fd)
            # Raw mode
            attrs[0] = termios.IGNBRK
            attrs[1] = 0
            attrs[2] = termios.CS8 | termios.CREAD | termios.CLOCAL
            if parity == "even":
                attrs[2] |= termios.PARENB
            elif parity == "odd":
                attrs[2] |= termios.PARENB | termios.PARODD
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
                raise ISPError("Serial write timed out")
            n = os.write(self.fd, view[sent:])
            if n <= 0:
                raise ISPError("Serial write returned 0 bytes")
            sent += n
        return sent

    def read_exact(self, length: int, timeout: float = 2.0) -> bytes:
        deadline = time.monotonic() + timeout
        out = bytearray()
        while len(out) < length:
            remaining = deadline - time.monotonic()
            if remaining <= 0:
                raise ISPError(
                    f"Serial read timed out (got {len(out)}/{length} bytes)"
                )
            readable, _, _ = select.select([self.fd], [], [], remaining)
            if not readable:
                raise ISPError(
                    f"Serial read timed out (got {len(out)}/{length} bytes)"
                )
            chunk = os.read(self.fd, length - len(out))
            if not chunk:
                raise ISPError("Serial EOF before expected byte count")
            out.extend(chunk)
        return bytes(out)

    def flush_input(self) -> None:
        termios.tcflush(self.fd, termios.TCIFLUSH)

    def close(self) -> None:
        if self.fd >= 0:
            os.close(self.fd)
            self.fd = -1


class GpioController:
    """Linux sysfs GPIO controller for MCU boot0 / reset sequencing."""

    def __init__(
        self,
        boot0_gpio: int | None = None,
        reset_gpio: int | None = None,
        sysfs_root: str | Path = "/sys/class/gpio",
        delay_s: float = 0.05,
    ):
        self.boot0_gpio = boot0_gpio
        self.reset_gpio = reset_gpio
        self.sysfs_root = Path(sysfs_root)
        self.delay_s = delay_s

    def _pin_dir(self, pin: int) -> Path:
        return self.sysfs_root / f"gpio{pin}"

    def _ensure_output(self, pin: int) -> Path:
        pin_dir = self._pin_dir(pin)
        if not pin_dir.exists():
            export_path = self.sysfs_root / "export"
            export_path.write_text(f"{pin}\n", encoding="ascii")
            # Kernel creates gpio<N>/ asynchronously after export; poll
            # briefly instead of racing the direction write.
            deadline = time.monotonic() + 2.0
            while not pin_dir.exists() and time.monotonic() < deadline:
                time.sleep(0.01)
            if not pin_dir.exists():
                raise OSError(f"GPIO {pin} directory did not appear after export")
        (pin_dir / "direction").write_text("out\n", encoding="ascii")
        return pin_dir

    def set_pin(self, pin: int, value: int) -> None:
        pin_dir = self._ensure_output(pin)
        (pin_dir / "value").write_text(f"{1 if value else 0}\n", encoding="ascii")

    def enter_bootloader(self) -> None:
        """Assert BOOT0=1 and pulse NRST low->high to enter ROM ISP."""
        if self.boot0_gpio is not None:
            self.set_pin(self.boot0_gpio, 1)
            time.sleep(self.delay_s)
        if self.reset_gpio is not None:
            self.set_pin(self.reset_gpio, 0)
            time.sleep(self.delay_s)
            self.set_pin(self.reset_gpio, 1)
            time.sleep(self.delay_s)

    def reset_to_app(self) -> None:
        """Deassert BOOT0=0 and pulse NRST low->high to boot user firmware."""
        if self.boot0_gpio is not None:
            self.set_pin(self.boot0_gpio, 0)
            time.sleep(self.delay_s)
        if self.reset_gpio is not None:
            self.set_pin(self.reset_gpio, 0)
            time.sleep(self.delay_s)
            self.set_pin(self.reset_gpio, 1)
            time.sleep(self.delay_s)


class NationsISPClient:
    """Protocol driver for the Nationstech N32G45x USART ROM bootloader."""

    def __init__(self, transport: Transport, timeout: float = 2.0):
        self.transport = transport
        self.timeout = timeout

    def _expect_ack(self, context: str, timeout: float | None = None) -> None:
        resp = self.transport.read_exact(1, timeout=timeout or self.timeout)
        byte = resp[0]
        if byte == ACK:
            return
        if byte == NACK:
            raise ISPError(f"Received NACK during {context}")
        raise ISPError(f"Unexpected response 0x{byte:02x} during {context}")

    def _send_cmd(self, cmd: int, context: str) -> None:
        self.transport.write(encode_command(cmd))
        self._expect_ack(context)

    def sync(self, retries: int = 5) -> None:
        last_err: Exception | None = None
        for _ in range(retries):
            self.transport.flush_input()
            self.transport.write(bytes([SYNC_BYTE]))
            try:
                self._expect_ack("sync")
                return
            except ISPError as exc:
                last_err = exc
        raise ISPError(f"Failed to sync with bootloader: {last_err}")

    def get_info(self) -> tuple[int, list[int]]:
        self._send_cmd(CMD_GET, "CMD_GET")
        n = self.transport.read_exact(1, timeout=self.timeout)[0]
        payload = self.transport.read_exact(n + 1, timeout=self.timeout)
        self._expect_ack("CMD_GET end")
        return payload[0], list(payload[1:])

    def get_chip_id(self) -> int:
        self._send_cmd(CMD_GET_ID, "CMD_GET_ID")
        n = self.transport.read_exact(1, timeout=self.timeout)[0]
        raw = self.transport.read_exact(n + 1, timeout=self.timeout)
        self._expect_ack("CMD_GET_ID end")
        return int.from_bytes(raw, "big")

    def mass_erase(self, extended: bool = True, timeout: float = 15.0) -> None:
        if extended:
            self._send_cmd(CMD_EXT_ERASE, "CMD_EXT_ERASE")
            self.transport.write(encode_ext_erase_pages(None))
            self._expect_ack("CMD_EXT_ERASE global", timeout=timeout)
        else:
            self._send_cmd(CMD_ERASE, "CMD_ERASE")
            self.transport.write(bytes([0xFF, 0x00]))
            self._expect_ack("CMD_ERASE global", timeout=timeout)

    def write_memory(self, base_addr: int, data: bytes) -> None:
        offset = 0
        while offset < len(data):
            chunk = data[offset : offset + DEFAULT_CHUNK_SIZE]
            self._send_cmd(CMD_WRITE_MEM, "CMD_WRITE_MEM")
            self.transport.write(encode_address(base_addr + offset))
            self._expect_ack("CMD_WRITE_MEM addr")
            self.transport.write(encode_write_block(chunk))
            self._expect_ack("CMD_WRITE_MEM block")
            offset += len(chunk)

    def read_memory(self, base_addr: int, length: int) -> bytes:
        out = bytearray()
        offset = 0
        while offset < length:
            chunk_len = min(DEFAULT_CHUNK_SIZE, length - offset)
            self._send_cmd(CMD_READ_MEM, "CMD_READ_MEM")
            self.transport.write(encode_address(base_addr + offset))
            self._expect_ack("CMD_READ_MEM addr")
            self.transport.write(encode_read_length(chunk_len))
            self._expect_ack("CMD_READ_MEM len")
            out.extend(self.transport.read_exact(chunk_len, timeout=self.timeout))
            offset += chunk_len
        return bytes(out)

    def verify_memory(self, base_addr: int, expected: bytes) -> tuple[bool, int, int]:
        actual = self.read_memory(base_addr, len(expected))
        exp_crc = stm32_crc32(expected)
        act_crc = stm32_crc32(actual)
        return (actual == expected and exp_crc == act_crc), exp_crc, act_crc

    def go(self, addr: int = DEFAULT_FLASH_BASE) -> None:
        self._send_cmd(CMD_GO, "CMD_GO")
        self.transport.write(encode_address(addr))
        self._expect_ack("CMD_GO addr")


def build_arg_parser() -> argparse.ArgumentParser:
    p = argparse.ArgumentParser(
        prog="nations-isp",
        description="Clean-room Nationstech N32G45x USART ROM bootloader ISP flasher.",
    )
    p.add_argument("-p", "--port", default=DEFAULT_PORT, help="UART device path")
    p.add_argument(
        "-b",
        "--baud",
        type=_supported_baud,
        default=DEFAULT_BAUD,
        help="UART baud rate",
    )
    p.add_argument(
        "--parity", choices=("even", "none", "odd"), default="even", help="UART parity"
    )
    p.add_argument(
        "--fn", "--file", dest="firmware", help="Firmware .bin file to flash/verify"
    )
    p.add_argument(
        "--addr",
        type=_u32,
        default=DEFAULT_FLASH_BASE,
        help="Target flash base address (default: 0x08000000)",
    )
    p.add_argument("-c", "--erase", action="store_true", help="Erase flash before write")
    p.add_argument("-d", "--download", action="store_true", help="Write firmware image")
    p.add_argument(
        "--v", "-v", "--verify", dest="verify", action="store_true", help="Verify via CRC32"
    )
    p.add_argument("-r", "--reset", action="store_true", help="Reset/boot app after flash")
    p.add_argument(
        "--boot0-gpio",
        type=lambda s: _positive_int(s, "boot0-gpio"),
        default=None,
        help="Linux GPIO number for BOOT0",
    )
    p.add_argument(
        "--reset-gpio",
        type=lambda s: _positive_int(s, "reset-gpio"),
        default=None,
        help="Linux GPIO number for NRST",
    )
    p.add_argument("--gpio-root", default="/sys/class/gpio", help="GPIO sysfs root")
    p.add_argument(
        "--dry-run", action="store_true", help="Validate image & compute CRC32 without UART"
    )
    return p


def main(argv: Sequence[str] | None = None) -> int:
    parser = build_arg_parser()
    args = parser.parse_args(argv)

    image: bytes | None = None
    if args.firmware:
        fw_path = Path(args.firmware)
        if not fw_path.is_file():
            print(f"nations-isp: firmware not found: {fw_path}", file=sys.stderr)
            return 2
        try:
            image = fw_path.read_bytes()
        except OSError as exc:
            print(f"nations-isp: cannot read {fw_path}: {exc}", file=sys.stderr)
            return 2

    if args.dry_run:
        if image is None:
            print("nations-isp: --dry-run requires --fn/--file", file=sys.stderr)
            return 2
        print(
            f"nations-isp dry-run: file={args.firmware} size={len(image)} "
            f"addr=0x{args.addr:08x} stm32_crc32=0x{stm32_crc32(image):08x} "
            f"ieee_crc32=0x{ieee_crc32(image):08x}"
        )
        return 0

    gpio = GpioController(args.boot0_gpio, args.reset_gpio, args.gpio_root)
    try:
        gpio.enter_bootloader()
    except OSError as exc:
        print(f"nations-isp: GPIO sequencing failed: {exc}", file=sys.stderr)
        return 2

    try:
        transport = SerialTransport(args.port, args.baud, parity=args.parity)
    except (OSError, ValueError) as exc:
        print(f"nations-isp: cannot open {args.port}: {exc}", file=sys.stderr)
        return 2
    try:
        client = NationsISPClient(transport)
        client.sync()
        ver, cmds = client.get_info()
        chip_id = client.get_chip_id()
        print(
            f"nations-isp: synced bootloader=0x{ver:02x} chip_id=0x{chip_id:04x} "
            f"cmds={[hex(c) for c in cmds]}"
        )
        if args.erase:
            client.mass_erase(extended=(CMD_EXT_ERASE in cmds))
        if args.download:
            if image is None:
                raise ISPError("--download requires --fn/--file")
            client.write_memory(args.addr, image)
        if args.verify:
            if image is None:
                raise ISPError("--verify requires --fn/--file")
            ok, exp_crc, act_crc = client.verify_memory(args.addr, image)
            if not ok:
                raise ISPError(
                    f"CRC32 verification failed: expected=0x{exp_crc:08x} actual=0x{act_crc:08x}"
                )
            print(f"nations-isp: verified OK (stm32_crc32=0x{act_crc:08x})")
        if args.reset:
            if args.boot0_gpio is not None or args.reset_gpio is not None:
                gpio.reset_to_app()
            else:
                client.go(args.addr)
    except ISPError as exc:
        print(f"nations-isp: {exc}", file=sys.stderr)
        return 1
    except OSError as exc:
        print(f"nations-isp: {exc}", file=sys.stderr)
        return 2
    finally:
        transport.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
