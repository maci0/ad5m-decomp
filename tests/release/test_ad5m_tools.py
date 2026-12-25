"""Host unit and protocol tests for Phase 1 ad5m-tools and stock splash generator."""

from __future__ import annotations

import hashlib
import importlib.util
from pathlib import Path
import signal
import struct
import subprocess
import sys
import tempfile
import time
import unittest


ROOT = Path(__file__).resolve().parents[2]
PKG_DIR = ROOT / "br-external" / "package" / "ad5m-tools"
SRC_DIR = PKG_DIR / "src"
SPLASH_SCRIPT = ROOT / "tools" / "build" / "generate-stock-splashes.py"


def _load_module(name: str, path: Path):
    spec = importlib.util.spec_from_file_location(name, path)
    assert spec is not None and spec.loader is not None
    mod = importlib.util.module_from_spec(spec)
    sys.modules[name] = mod
    spec.loader.exec_module(mod)
    return mod


NATIONS = _load_module("nations_isp", SRC_DIR / "nations-isp.py")
EBOARD = _load_module("eboard_iap", SRC_DIR / "eboard-iap.py")
SPLASH = _load_module("generate_stock_splashes", SPLASH_SCRIPT)


def _ihex_record(addr: int, rec_type: int, data: bytes) -> str:
    body = bytes([len(data), (addr >> 8) & 0xFF, addr & 0xFF, rec_type]) + data
    csum = (-sum(body)) & 0xFF
    return ":" + (body + bytes([csum])).hex().upper()


class TestBuildrootPackaging(unittest.TestCase):
    def test_config_in_and_mk_present(self):
        cfg = (PKG_DIR / "Config.in").read_text(encoding="utf-8")
        mk = (PKG_DIR / "ad5m-tools.mk").read_text(encoding="utf-8")
        self.assertIn("config BR2_PACKAGE_AD5M_TOOLS", cfg)
        self.assertIn("$(eval $(generic-package))", mk)
        for token in (
            "ffstartup-compat.c",
            "ad5m-chime.c",
            "nations-isp.py",
            "eboard-iap.py",
            "LICENSE",
            "ffstartup-arm",
            "NationsCommand",
            "IAPCommand",
        ):
            self.assertIn(token, mk)
        self.assertTrue((SRC_DIR / "LICENSE").is_file())


class TestFFStartupCompat(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls._tmp = tempfile.TemporaryDirectory()
        cls.bin_path = Path(cls._tmp.name) / "ffstartup-compat"
        res = subprocess.run(
            [
                "gcc",
                "-std=c11",
                "-O2",
                "-Wall",
                "-Wextra",
                "-Werror",
                str(SRC_DIR / "ffstartup-compat.c"),
                "-o",
                str(cls.bin_path),
            ],
            capture_output=True,
            text=True,
            check=False,
            timeout=60,
        )
        assert res.returncode == 0, f"gcc failed:\n{res.stderr}"

    @classmethod
    def tearDownClass(cls):
        cls._tmp.cleanup()

    def _make_program_tree(self, root: Path) -> None:
        for comp, vers in (
            ("kernel", ("2.1.6", "2.10.0", "2.2.0")),
            ("control", ("2.2.3", "2.2.10")),
            ("library", ("2.5.0", "2.5.12")),
            ("software", ("5.2.0", "5.10.1", "3.2.5")),
        ):
            for v in vers:
                (root / comp / v).mkdir(parents=True, exist_ok=True)

        (root / "library" / "2.5.12" / "env.cfg").write_text(
            "# comment line\n"
            "export BASE_TAG=ad5m_open\n"
            'LD_LIBRARY_PATH="${AD5M_LIBRARY_DIR}/lib:/opt/lib"\n'
            "COMBINED=$BASE_TAG/v2\n",
            encoding="utf-8",
        )
        (root / "ffstartup.cfg").write_text(
            "[General]\n"
            "target = my_ui\n"
            "restart_on_crash = true\n"
            "restart_delay_ms = 25\n"
            "max_restarts = 4\n",
            encoding="utf-8",
        )

    def test_config_and_semantic_version_resolution(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            self._make_program_tree(root)
            res = subprocess.run(
                [str(self.bin_path), "--root", str(root), "--resolve"],
                capture_output=True,
                text=True,
                check=True,
                timeout=30,
            )
            kv = dict(
                line.split("=", 1) for line in res.stdout.strip().splitlines() if "=" in line
            )
            self.assertEqual(kv["KERNEL_DIR"], str(root / "kernel" / "2.10.0"))
            self.assertEqual(kv["CONTROL_DIR"], str(root / "control" / "2.2.10"))
            self.assertEqual(kv["LIBRARY_DIR"], str(root / "library" / "2.5.12"))
            self.assertEqual(kv["SOFTWARE_DIR"], str(root / "software" / "5.10.1"))
            self.assertEqual(kv["TARGET"], str(root / "software" / "5.10.1" / "my_ui"))
            self.assertEqual(kv["RESTART_DELAY_MS"], "25")
            self.assertEqual(kv["MAX_RESTARTS"], "4")
            self.assertEqual(
                kv["ENV:LD_LIBRARY_PATH"],
                f"{root / 'library' / '2.5.12'}/lib:/opt/lib",
            )
            self.assertEqual(kv["ENV:COMBINED"], "ad5m_open/v2")

    def test_pinned_version_override(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            self._make_program_tree(root)
            (root / "ffstartup.cfg").write_text(
                "software_version = 5.2.0\ntarget = custom_ui\n",
                encoding="utf-8",
            )
            res = subprocess.run(
                [str(self.bin_path), "--root", str(root), "--resolve"],
                capture_output=True,
                text=True,
                check=True,
                timeout=30,
            )
            kv = dict(
                line.split("=", 1) for line in res.stdout.strip().splitlines() if "=" in line
            )
            self.assertEqual(kv["SOFTWARE_DIR"], str(root / "software" / "5.2.0"))
            self.assertEqual(kv["TARGET"], str(root / "software" / "5.2.0" / "custom_ui"))

    def test_supervises_and_restarts_on_crash(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            self._make_program_tree(root)
            counter = root / "runs.txt"
            env_dump = root / "env_dump.txt"
            ui = root / "software" / "5.10.1" / "my_ui"
            ui.write_text(
                "#!/bin/sh\n"
                f'printf "x" >> "{counter}"\n'
                f'printf "%s" "$COMBINED" > "{env_dump}"\n'
                f'count=$(wc -c < "{counter}")\n'
                'if [ "$count" -lt 3 ]; then exit 7; fi\n'
                "exit 0\n",
                encoding="utf-8",
            )
            ui.chmod(0o755)

            res = subprocess.run(
                [str(self.bin_path), "--root", str(root), "--restart-delay-ms", "10"],
                capture_output=True,
                text=True,
                timeout=10,
                check=False,
            )
            self.assertEqual(res.returncode, 0, res.stderr)
            self.assertEqual(len(counter.read_text(encoding="utf-8")), 3)
            self.assertEqual(env_dump.read_text(encoding="utf-8"), "ad5m_open/v2")

    def test_max_restarts_and_sigterm_shutdown(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            self._make_program_tree(root)
            ui = root / "software" / "5.10.1" / "my_ui"
            ui.write_text("#!/bin/sh\nexit 42\n", encoding="utf-8")
            ui.chmod(0o755)

            res = subprocess.run(
                [
                    str(self.bin_path),
                    "--root",
                    str(root),
                    "--restart-delay-ms",
                    "5",
                    "--max-restarts",
                    "2",
                ],
                capture_output=True,
                text=True,
                timeout=10,
                check=False,
            )
            self.assertEqual(res.returncode, 42)

            # Verify SIGTERM terminates supervisor cleanly.
            ui.write_text("#!/bin/sh\nsleep 30\n", encoding="utf-8")
            ui.chmod(0o755)
            with subprocess.Popen(
                [str(self.bin_path), "--root", str(root)],
                stdout=subprocess.PIPE,
                stderr=subprocess.PIPE,
            ) as proc:
                time.sleep(0.1)
                proc.send_signal(signal.SIGTERM)
                try:
                    rc = proc.wait(timeout=5)
                except subprocess.TimeoutExpired:
                    # Kill so Popen.__exit__ cannot block forever on a
                    # supervisor that ignored SIGTERM.
                    proc.kill()
                    rc = proc.wait(timeout=5)
            self.assertEqual(rc, 0)


class _MockNationsBootloader:
    """In-memory mock of Nationstech N32G45x USART ROM bootloader."""

    def __init__(self, base_addr: int = 0x08000000, flash_size: int = 4096):
        self.base_addr = base_addr
        self.flash = bytearray(b"\xFF" * flash_size)
        self.rx_buf = bytearray()
        self.tx_buf = bytearray()
        self.erased = False
        self.jumped_to: int | None = None
        self._state = "IDLE"
        self._pending_addr = 0

    def flush_input(self) -> None:
        self.tx_buf.clear()

    def close(self) -> None:
        pass

    def write(self, data: bytes) -> int:
        self.rx_buf.extend(data)
        self._process()
        return len(data)

    def read_exact(self, length: int, timeout: float = 2.0) -> bytes:
        del timeout
        if len(self.tx_buf) < length:
            raise NATIONS.ISPError("Mock bootloader underflow")
        out = bytes(self.tx_buf[:length])
        del self.tx_buf[:length]
        return out

    def _process(self) -> None:
        while self.rx_buf:
            if self._state == "IDLE":
                if self.rx_buf[0] == NATIONS.SYNC_BYTE:
                    del self.rx_buf[0]
                    self.tx_buf.append(NATIONS.ACK)
                    continue
                if len(self.rx_buf) < 2:
                    return
                cmd, comp = self.rx_buf[0], self.rx_buf[1]
                del self.rx_buf[:2]
                if (cmd ^ comp) != 0xFF:
                    self.tx_buf.append(NATIONS.NACK)
                    continue
                if cmd == NATIONS.CMD_GET:
                    cmds = [
                        NATIONS.CMD_GET,
                        NATIONS.CMD_GET_ID,
                        NATIONS.CMD_READ_MEM,
                        NATIONS.CMD_GO,
                        NATIONS.CMD_WRITE_MEM,
                        NATIONS.CMD_EXT_ERASE,
                    ]
                    self.tx_buf.extend(
                        [NATIONS.ACK, len(cmds), 0x31, *cmds, NATIONS.ACK]
                    )
                elif cmd == NATIONS.CMD_GET_ID:
                    self.tx_buf.extend([NATIONS.ACK, 1, 0x04, 0x14, NATIONS.ACK])
                elif cmd == NATIONS.CMD_EXT_ERASE:
                    self.tx_buf.append(NATIONS.ACK)
                    self._state = "EXT_ERASE"
                elif cmd == NATIONS.CMD_WRITE_MEM:
                    self.tx_buf.append(NATIONS.ACK)
                    self._state = "WRITE_ADDR"
                elif cmd == NATIONS.CMD_READ_MEM:
                    self.tx_buf.append(NATIONS.ACK)
                    self._state = "READ_ADDR"
                elif cmd == NATIONS.CMD_GO:
                    self.tx_buf.append(NATIONS.ACK)
                    self._state = "GO_ADDR"
                else:
                    self.tx_buf.append(NATIONS.NACK)
            elif self._state == "EXT_ERASE":
                if len(self.rx_buf) < 3:
                    return
                pkt = bytes(self.rx_buf[:3])
                del self.rx_buf[:3]
                if pkt == b"\xFF\xFF\x00":
                    self.flash[:] = b"\xFF" * len(self.flash)
                    self.erased = True
                    self.tx_buf.append(NATIONS.ACK)
                else:
                    self.tx_buf.append(NATIONS.NACK)
                self._state = "IDLE"
            elif self._state in ("WRITE_ADDR", "READ_ADDR", "GO_ADDR"):
                if len(self.rx_buf) < 5:
                    return
                addr_raw = bytes(self.rx_buf[:4])
                csum = self.rx_buf[4]
                del self.rx_buf[:5]
                if NATIONS.xor_checksum(addr_raw) != csum:
                    self.tx_buf.append(NATIONS.NACK)
                    self._state = "IDLE"
                    continue
                (self._pending_addr,) = struct.unpack(">I", addr_raw)
                self.tx_buf.append(NATIONS.ACK)
                if self._state == "WRITE_ADDR":
                    self._state = "WRITE_DATA"
                elif self._state == "READ_ADDR":
                    self._state = "READ_LEN"
                else:
                    self.jumped_to = self._pending_addr
                    self._state = "IDLE"
            elif self._state == "WRITE_DATA":
                count = self.rx_buf[0] + 1
                if len(self.rx_buf) < count + 2:
                    return
                body = bytes(self.rx_buf[: count + 1])
                csum = self.rx_buf[count + 1]
                del self.rx_buf[: count + 2]
                if NATIONS.xor_checksum(body) != csum:
                    self.tx_buf.append(NATIONS.NACK)
                else:
                    rel = self._pending_addr - self.base_addr
                    self.flash[rel : rel + count] = body[1:]
                    self.tx_buf.append(NATIONS.ACK)
                self._state = "IDLE"
            elif self._state == "READ_LEN":
                if len(self.rx_buf) < 2:
                    return
                n, comp = self.rx_buf[0], self.rx_buf[1]
                del self.rx_buf[:2]
                if (n ^ comp) != 0xFF:
                    self.tx_buf.append(NATIONS.NACK)
                else:
                    rel = self._pending_addr - self.base_addr
                    self.tx_buf.append(NATIONS.ACK)
                    self.tx_buf.extend(self.flash[rel : rel + n + 1])
                self._state = "IDLE"


class TestNationsISP(unittest.TestCase):
    def test_crc_and_framing_primitives(self):
        self.assertEqual(NATIONS.ieee_crc32(b"123456789"), 0xCBF43926)
        # STM32 hardware CRC32 of a single zero word (0x00000000) with init 0xFFFFFFFF
        self.assertEqual(NATIONS.stm32_crc32(b"\x00\x00\x00\x00"), 0xC704DD7B)
        # Unaligned input pads with 0xFF to 4-byte boundary
        self.assertEqual(
            NATIONS.stm32_crc32(b"\x12\x34"),
            NATIONS.stm32_crc32(b"\x12\x34\xFF\xFF"),
        )
        self.assertEqual(NATIONS.encode_command(0x31), b"\x31\xCE")
        self.assertEqual(NATIONS.encode_address(0x08000000), b"\x08\x00\x00\x00\x08")
        blk = NATIONS.encode_write_block(b"\xAA\x55\x0F")
        self.assertEqual(blk, bytes([2, 0xAA, 0x55, 0x0F, 2 ^ 0xAA ^ 0x55 ^ 0x0F]))
        self.assertEqual(NATIONS.encode_ext_erase_pages(None), b"\xFF\xFF\x00")
        pages_pkt = NATIONS.encode_ext_erase_pages([0, 1])
        self.assertEqual(pages_pkt[:-1], b"\x00\x01\x00\x00\x00\x01")
        self.assertEqual(pages_pkt[-1], NATIONS.xor_checksum(pages_pkt[:-1]))

    def test_gpio_sequencing_mock_sysfs(self):
        with tempfile.TemporaryDirectory() as td:
            sysfs = Path(td)
            for pin in (10, 11):
                (sysfs / f"gpio{pin}").mkdir()
                (sysfs / f"gpio{pin}" / "direction").write_text("in\n", encoding="ascii")
                (sysfs / f"gpio{pin}" / "value").write_text("0\n", encoding="ascii")
            gpio = NATIONS.GpioController(10, 11, sysfs_root=sysfs, delay_s=0.0)
            gpio.enter_bootloader()
            self.assertEqual((sysfs / "gpio10" / "direction").read_text(), "out\n")
            self.assertEqual((sysfs / "gpio10" / "value").read_text(), "1\n")
            self.assertEqual((sysfs / "gpio11" / "value").read_text(), "1\n")
            gpio.reset_to_app()
            self.assertEqual((sysfs / "gpio10" / "value").read_text(), "0\n")
            self.assertEqual((sysfs / "gpio11" / "value").read_text(), "1\n")

    def test_full_mock_isp_protocol_session(self):
        mock = _MockNationsBootloader(base_addr=0x08000000, flash_size=2048)
        client = NATIONS.NationsISPClient(mock)
        client.sync()
        ver, cmds = client.get_info()
        self.assertEqual(ver, 0x31)
        self.assertIn(NATIONS.CMD_EXT_ERASE, cmds)
        self.assertEqual(client.get_chip_id(), 0x0414)

        client.mass_erase(extended=True)
        self.assertTrue(mock.erased)

        payload = bytes((i * 37 + 13) & 0xFF for i in range(600))
        client.write_memory(0x08000000, payload)
        ok, exp_crc, act_crc = client.verify_memory(0x08000000, payload)
        self.assertTrue(ok)
        self.assertEqual(exp_crc, act_crc)

        # Corrupt one byte in flash and verify CRC32 catches it.
        mock.flash[123] ^= 0xFF
        ok2, exp2, act2 = client.verify_memory(0x08000000, payload)
        self.assertFalse(ok2)
        self.assertNotEqual(exp2, act2)

        client.go(0x08000000)
        self.assertEqual(mock.jumped_to, 0x08000000)

    def test_stock_cli_flags_dry_run(self):
        with tempfile.TemporaryDirectory() as td:
            fw = Path(td) / "Mainboard.bin"
            fw.write_bytes(b"\x01\x02\x03\x04" * 64)
            rc = NATIONS.main(["-c", "-d", "--fn", str(fw), "--v", "-r", "--dry-run"])
            self.assertEqual(rc, 0)


class _MockEboardIAP:
    """In-memory mock of FlashForge Eboard N32G455 115200 8E1 XMODEM-1K IAP bootloader."""

    def __init__(self, inject_nak_once: bool = True, hd_skip: bool = False):
        self.rx = bytearray()
        self.tx = bytearray()
        self.received_data = bytearray()
        self.synced = False
        self.eot_received = False
        self.booted = False
        self._nak_pending = inject_nak_once
        self._hd_skip = hd_skip

    def flush_input(self) -> None:
        self.tx.clear()

    def close(self) -> None:
        pass

    def write(self, data: bytes) -> int:
        self.rx.extend(data)
        self._process()
        return len(data)

    def read_exact(self, length: int, timeout: float = 5.0) -> bytes:
        del timeout
        if len(self.tx) < length:
            raise EBOARD.IAPError("Mock IAP underflow")
        out = bytes(self.tx[:length])
        del self.tx[:length]
        return out

    def _process(self) -> None:
        while self.rx:
            lead = self.rx[0]
            if not self.synced:
                del self.rx[0]
                if lead == EBOARD.CMD_SYNC:
                    if self._hd_skip:
                        self.tx.append(EBOARD.CMD_HD)
                    else:
                        self.synced = True
                        self.tx.append(EBOARD.CMD_ACK)
                continue

            if lead == EBOARD.CMD_SOH:
                if len(self.rx) < EBOARD.FRAME_TOTAL_SIZE:
                    return
                raw = bytes(self.rx[: EBOARD.FRAME_TOTAL_SIZE])
                del self.rx[: EBOARD.FRAME_TOTAL_SIZE]
                seq, valid_len, payload = EBOARD.decode_frame(raw)
                if self._nak_pending and seq == 1:
                    self._nak_pending = False
                    self.tx.append(EBOARD.CMD_NAK)
                    continue
                self.received_data.extend(payload[:valid_len])
                self.tx.append(EBOARD.CMD_ACK)
            elif lead == EBOARD.CMD_EOT:
                del self.rx[0]
                self.eot_received = True
                self.tx.append(EBOARD.CMD_ACK)
            elif lead == EBOARD.CMD_BOOT:
                del self.rx[0]
                self.booted = True
                self.tx.append(EBOARD.CMD_ACK)
            else:
                del self.rx[0]


class TestEboardIAP(unittest.TestCase):
    def test_crc16_ccitt_vectors(self):
        self.assertEqual(EBOARD.crc16_ccitt(b"123456789", init=0x0000), 0x31C3)
        self.assertEqual(EBOARD.crc16_ccitt(b"123456789", init=0xFFFF), 0x29B1)

    def test_intel_hex_parsing_and_validation(self):
        data_a = bytes(range(16))
        data_b = bytes(range(16, 32))
        ihex = "\n".join(
            [
                _ihex_record(0x0000, 0x04, b"\x08\x01"),          # ELA 0x08010000
                _ihex_record(0x0000, 0x00, data_a),               # 0x08010000..0x0801000F
                _ihex_record(0x0010, 0x00, data_b),               # 0x08010010..0x0801001F
                _ihex_record(0x0000, 0x05, b"\x08\x01\x00\x01"),  # Start Linear Addr
                _ihex_record(0x0000, 0x01, b""),                  # EOF
            ]
        )
        img = EBOARD.parse_intel_hex(ihex)
        self.assertEqual(img.base_addr, 0x08010000)
        self.assertEqual(img.end_addr, 0x08010020)
        self.assertEqual(img.start_addr, 0x08010001)
        base, flat = img.to_flat_bytes()
        self.assertEqual(base, 0x08010000)
        self.assertEqual(flat, data_a + data_b)

        # Corrupt checksum must raise IAPError
        bad = ihex.replace("00010203", "FF010203")
        with self.assertRaises(EBOARD.IAPError):
            EBOARD.parse_intel_hex(bad)

        # Missing EOF must raise IAPError
        no_eof = "\n".join(ihex.splitlines()[:-1])
        with self.assertRaises(EBOARD.IAPError):
            EBOARD.parse_intel_hex(no_eof)

    def test_frame_codec_and_mock_iap_transfer(self):
        frame = EBOARD.encode_frame(7, b"hello-eboard")
        self.assertEqual(len(frame), 1030)
        seq, valid_len, padded = EBOARD.decode_frame(frame)
        self.assertEqual((seq, valid_len), (7, len(b"hello-eboard")))
        self.assertEqual(padded[:valid_len], b"hello-eboard")
        self.assertEqual(padded[valid_len:], b"\xFF" * (1024 - valid_len))

        corrupted = bytearray(frame)
        corrupted[-1] ^= 0x01
        with self.assertRaises(EBOARD.IAPError):
            EBOARD.decode_frame(bytes(corrupted))

        # 2,500 bytes -> 3 frames (1024 + 1024 + 452), with NAK injected on seq=1
        fw_bytes = bytes((i * 19 + 5) & 0xFF for i in range(2500))
        lines = [_ihex_record(0x0000, 0x04, b"\x08\x01")]
        for off in range(0, len(fw_bytes), 16):
            lines.append(_ihex_record(off, 0x00, fw_bytes[off : off + 16]))
        lines.append(_ihex_record(0x0000, 0x05, b"\x08\x01\x00\x00"))
        lines.append(_ihex_record(0x0000, 0x01, b""))
        img = EBOARD.parse_intel_hex("\n".join(lines))

        mock = _MockEboardIAP(inject_nak_once=True)
        client = EBOARD.EboardIAPClient(mock)
        written = client.flash_image(img, boot_after=True)
        self.assertEqual(written, len(fw_bytes))
        self.assertEqual(bytes(mock.received_data), fw_bytes)
        self.assertTrue(mock.synced)
        self.assertTrue(mock.eot_received)
        self.assertTrue(mock.booted)

        # Verify 0x07 (HD skip) returns 0 cleanly
        mock_hd = _MockEboardIAP(hd_skip=True)
        self.assertEqual(EBOARD.EboardIAPClient(mock_hd).flash_image(img), 0)

        # Verify base address guard refuses 0x08000000 images (protects 64-KiB IAP)
        bad_base_ihex = "\n".join(
            [
                _ihex_record(0x0000, 0x04, b"\x08\x00"),
                _ihex_record(0x0000, 0x00, b"\x00\x00\x02\x20"),
                _ihex_record(0x0000, 0x01, b""),
            ]
        )
        bad_img = EBOARD.parse_intel_hex(bad_base_ihex)
        with self.assertRaises(EBOARD.IAPError):
            EBOARD.EboardIAPClient(_MockEboardIAP()).flash_image(bad_img)

        # Positional CLI dry-run compatibility
        with tempfile.TemporaryDirectory() as td:
            hex_path = Path(td) / "Eboard.hex"
            hex_path.write_text("\n".join(lines) + "\n", encoding="ascii")
            rc = EBOARD.main([str(hex_path), "/dev/ttyS1", "--dry-run"])
            self.assertEqual(rc, 0)



class TestAD5MChime(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls._tmp = tempfile.TemporaryDirectory()
        cls.bin_path = Path(cls._tmp.name) / "ad5m-chime"
        res = subprocess.run(
            [
                "gcc",
                "-std=c11",
                "-O2",
                "-Wall",
                "-Wextra",
                "-Werror",
                str(SRC_DIR / "ad5m-chime.c"),
                "-o",
                str(cls.bin_path),
            ],
            capture_output=True,
            text=True,
            check=False,
            timeout=60,
        )
        assert res.returncode == 0, f"gcc failed:\n{res.stderr}"

    @classmethod
    def tearDownClass(cls):
        cls._tmp.cleanup()

    def test_wav_output_and_buzzer_sysfs(self):
        with tempfile.TemporaryDirectory() as td:
            wav_path = Path(td) / "chime.wav"
            subprocess.run(
                [str(self.bin_path), "--wav", str(wav_path), "--note-ms", "20"],
                check=True,
                timeout=30,
            )
            raw = wav_path.read_bytes()
            self.assertGreater(len(raw), 44)
            self.assertEqual(raw[0:4], b"RIFF")
            self.assertEqual(raw[8:12], b"WAVE")
            self.assertEqual(raw[12:16], b"fmt ")
            self.assertEqual(raw[36:40], b"data")
            (data_bytes,) = struct.unpack_from("<I", raw, 40)
            self.assertEqual(len(raw), 44 + data_bytes)
            # Ensure synthesized PCM is non-silent.
            samples = struct.unpack(f"<{data_bytes // 2}h", raw[44:])
            self.assertGreater(max(abs(s) for s in samples), 5000)

            # Buzzer sysfs test
            buzzer = Path(td) / "brightness"
            buzzer.write_text("0", encoding="ascii")
            subprocess.run(
                [str(self.bin_path), "--buzzer-sysfs", str(buzzer), "--note-ms", "5"],
                check=True,
                timeout=30,
            )
            self.assertEqual(buzzer.read_text(encoding="ascii"), "0")


class TestGenerateStockSplashes(unittest.TestCase):
    def test_exact_sizes_formats_and_determinism(self):
        with tempfile.TemporaryDirectory() as td1, tempfile.TemporaryDirectory() as td2:
            out1 = Path(td1)
            out2 = Path(td2)
            res1 = SPLASH.generate_all(out1)
            res2 = SPLASH.generate_all(out2)

            expected_bmps = ("bootlogo.bmp", "fastbootlogo.bmp")
            expected_fbs = ("boot.img", "start.img", "end.img", "mcu.img")
            self.assertEqual(set(res1.keys()), set(expected_bmps + expected_fbs))

            digests: set[str] = set()
            for name in expected_bmps:
                path1, sha1, sz1 = res1[name]
                _, sha2, sz2 = res2[name]
                self.assertEqual(sz1, 1_152_054)
                self.assertEqual(sz2, 1_152_054)
                self.assertEqual(sha1, sha2, f"{name} is not deterministic")
                digests.add(sha1)

                data = path1.read_bytes()
                self.assertEqual(len(data), 1_152_054)
                magic, bf_size, r1, r2, bf_off = struct.unpack_from("<2sIHHI", data, 0)
                self.assertEqual((magic, bf_size, r1, r2, bf_off), (b"BM", 1_152_054, 0, 0, 54))
                (
                    bi_size,
                    bi_w,
                    bi_h,
                    bi_planes,
                    bi_bpp,
                    bi_comp,
                    bi_img_sz,
                ) = struct.unpack_from("<IIIHHII", data, 14)
                self.assertEqual(
                    (bi_size, bi_w, bi_h, bi_planes, bi_bpp, bi_comp, bi_img_sz),
                    (40, 800, 480, 1, 24, 0, 1_152_000),
                )
                # Ensure image is not blank/uniform
                self.assertGreater(len(set(data[54:54 + 800 * 3 * 200])), 2)

            for name in expected_fbs:
                path1, sha1, sz1 = res1[name]
                _, sha2, sz2 = res2[name]
                self.assertEqual(sz1, 3_072_000)
                self.assertEqual(sz2, 3_072_000)
                self.assertEqual(sha1, sha2, f"{name} is not deterministic")
                digests.add(sha1)

                data = path1.read_bytes()
                self.assertEqual(len(data), 3_072_000)
                # Double-buffer symmetry: front buffer == back buffer
                half = 1_536_000
                self.assertEqual(data[:half], data[half:])
                # Alpha byte is 0xFF
                self.assertEqual(data[3], 0xFF)
                self.assertEqual(data[half - 1], 0xFF)
                self.assertGreater(len(set(data[:half:4])), 2)

            # All 6 splashes are visually distinct
            self.assertEqual(len(digests), 6)

    def test_cli_invocation_and_manifest(self):
        with tempfile.TemporaryDirectory() as td:
            out = Path(td) / "splashes"
            res = subprocess.run(
                [sys.executable, str(SPLASH_SCRIPT), "--out-dir", str(out), "--manifest"],
                capture_output=True,
                text=True,
                check=True,
                timeout=60,
            )
            self.assertIn("bootlogo.bmp", res.stdout)
            manifest = (out / "SHA256SUMS").read_text(encoding="ascii")
            self.assertEqual(len(manifest.strip().splitlines()), 6)
            for line in manifest.strip().splitlines():
                sha, fname = line.split()
                actual = hashlib.sha256((out / fname).read_bytes()).hexdigest()
                self.assertEqual(sha, actual)


class TestFormat3Hygiene(unittest.TestCase):
    """Format-3 hygiene gates (docs/gauntlet-prompts/hygiene-and-gate-review.md)."""

    def test_no_forbidden_format3_comments_in_lab_sources(self):
        import re

        # Allow only the LIBRARY address anchor (LIBRARY + FIRMWAREEXE VA); ban all other KEY: pins (spelled without literals to stay grep-clean).
        forbidden = re.compile(
            r"(?:(?://|/\*)\s*|^\s*\*\s*)(?:SIZE|STATUS|CFLAGS|ORIGIN|FUNCTION|STUB)\s*:"
            r"|(?:(?://|/\*)\s*|^\s*\*\s*)LIBRARY\s*:(?!.*\bFIRMWAREEXE\s+0x[0-9a-fA-F]+)"
        )
        for lab in ("firmwareexe-rebrew", "mcu-rebrew"):
            src = ROOT / "lab" / lab / "src"
            for path in sorted(src.rglob("*")):
                if path.suffix not in {".c", ".cpp", ".h", ".S", ".s"}:
                    continue
                for lineno, line in enumerate(
                    path.read_text(encoding="utf-8", errors="ignore").splitlines(), 1
                ):
                    self.assertIsNone(
                        forbidden.search(line),
                        f"forbidden format-3 comment: {path.relative_to(ROOT)}:{lineno}: {line.strip()}",
                    )

    def test_no_hardcoded_home_paths_in_lab_toolchains(self):
        tracked = subprocess.run(
            ["git", "ls-files", "lab/*/toolchains/*.toml", "lab/*/rebrew-project.toml"],
            cwd=ROOT,
            capture_output=True,
            text=True,
            check=True,
            timeout=30,
        ).stdout.splitlines()
        for rel in tracked:
            text = (ROOT / rel).read_text(encoding="utf-8", errors="ignore")
            self.assertNotIn("/home/", text, f"hardcoded /home/ path in {rel}")

    def test_no_hardcoded_home_paths_in_tools_scripts(self):
        tracked = subprocess.run(
            ["git", "ls-files", "tools/"],
            cwd=ROOT,
            capture_output=True,
            text=True,
            check=True,
            timeout=30,
        ).stdout.splitlines()
        for rel in tracked:
            if not rel.endswith((".py", ".sh")):
                continue
            text = (ROOT / rel).read_text(encoding="utf-8", errors="ignore")
            self.assertNotIn("/home/", text, f"hardcoded /home/ path in {rel}")

    def test_no_naked_or_opcode_blob_fakes_in_lab_sources(self):
        import re

        # Spelled without literals so this file stays grep-clean.
        naked_attr = "__attribute__" + r"\s*\(\(\s*nak" + "ed"
        blob_pat = r"\.(?:wo" + "rd|by" + "te|hwo" + "rd|sh" + r"ort)\s+(?:0x[0-9a-fA-F]+|\d+)"
        naked = re.compile(naked_attr)
        blob = re.compile(blob_pat)
        # Ban column-0 raw asm directives (reconstruct as C); allow symbol-label and CMSIS instruction asm.
        toplevel_asm = re.compile(r"^(?:__as" + r"m__|as" + r"m)\s*\(")
        # CMSIS boot handlers in armcm_boot.c are the sole legitimate
        # naked uses (Reset_Handler/Default_Handler/_init/_fini); the
        # spec permits standard CMSIS instructions there, and
        # make test-mcu pins them byte-identical.
        allowed_naked = {ROOT / "lab/mcu-rebrew/src/mcu/armcm_boot.c"}
        # Inline asm gate (spelled without literals): firmwareexe allows only
        # (a) Qt 4.8.6 qatomic_armv6 ldrex/strex stubs (__atomic breaks size in
        # print_ui.cpp / ff_batch7_moc.cpp), (b) Paho TreeRemoveKey 4B short
        # tail branch (movs r2,#0 + b.n TreeRemoveKeyIndex @0x3974ec), and
        # (c) symbol-label/register naming pins. MCU CMSIS asm is permitted.
        inline_asm = re.compile(r"\b(?:__as" + r"m__|as" + r"m)\s+(?:volatile\s*)?\(")
        label_str = re.compile(r'\s*"[A-Za-z0-9_.$]+"')
        for lab in ("firmwareexe-rebrew", "mcu-rebrew"):
            src = ROOT / "lab" / lab / "src"
            for path in sorted(src.rglob("*")):
                if path.suffix not in {".c", ".cpp", ".h"}:
                    continue
                lines = path.read_text(encoding="utf-8", errors="ignore").splitlines()
                for lineno, line in enumerate(lines, 1):
                    if lab == "firmwareexe-rebrew":
                        for _m in inline_asm.finditer(line):
                            _cpos = line.find("//")
                            if _cpos != -1 and _m.start() > _cpos:
                                continue
                            if label_str.match(line[_m.end() :]):
                                continue
                            # Documented jump-pin: movs + short branch
                            # to a named symbol only (no data operands).
                            if (
                                path.name == "paho_mqtt_c.c"
                                and "movs r2, #0" in line
                                and "b.n TreeRemoveKeyIndex" in line
                            ):
                                continue
                            window = "\n".join(lines[lineno - 1 : lineno + 7])
                            self.assertTrue(
                                "ldre" + "x" in window
                                or "TreeRemoveKeyIndex" in window,
                                f"undocumented inline asm: {path.relative_to(ROOT)}:{lineno}: {line.strip()}",
                            )
                    self.assertIsNone(
                        blob.search(line),
                        f"inline opcode blob: {path.relative_to(ROOT)}:{lineno}: {line.strip()}",
                    )
                    if path not in allowed_naked:
                        self.assertIsNone(
                            naked.search(line),
                            f"naked fake: {path.relative_to(ROOT)}:{lineno}: {line.strip()}",
                        )
                    self.assertIsNone(
                        toplevel_asm.search(line),
                        f"toplevel asm directive: {path.relative_to(ROOT)}:{lineno}: {line.strip()}",
                    )

    def test_no_tracked_proprietary_binaries(self):
        tracked = subprocess.run(
            ["git", "ls-files"],
            cwd=ROOT,
            capture_output=True,
            text=True,
            check=True,
            timeout=30,
        ).stdout.splitlines()
        forbidden_names = {
            "Mainboard-20230831.bin",
            "Eboard-20231012.hex",
            "optee.bin",
            "dsp0.elf",
        }
        for rel in tracked:
            parts = Path(rel).parts
            self.assertNotIn(
                "firmwareExe", parts, f"tracked proprietary binary: {rel}"
            )
            self.assertNotIn(
                Path(rel).name,
                forbidden_names,
                f"tracked proprietary binary: {rel}",
            )
            self.assertFalse(
                rel.startswith("build/"), f"tracked build/ artifact: {rel}"
            )

    def test_firmwareexe_toml_symbols_are_mangled_not_demangled(self):
        # `rebrew test --all` extracts by verbatim toml `symbol=`; demangled
        # symbols yield EXTRACT_ERROR. Pin known-stale set so new regressions
        # fail; repair via rebrew CLI (never hand-edit rebrew-functions.toml).
        import tomllib

        known_stale = {
            "FIRMWAREEXE.0x000bbc28",
            "FIRMWAREEXE.0x000bbdd4",
            "FIRMWAREEXE.0x000bbf80",
            "FIRMWAREEXE.0x00112750",
            "FIRMWAREEXE.0x0013b0bc",
            "FIRMWAREEXE.0x00154824",
            "FIRMWAREEXE.0x0019a7ec",
            "FIRMWAREEXE.0x001b1a24",
            "FIRMWAREEXE.0x0026b120",
            "FIRMWAREEXE.0x0026b1d4",
            "FIRMWAREEXE.0x0037b1b0",
            "FIRMWAREEXE.0x0037b1d8",
        }
        toml_path = ROOT / "lab/firmwareexe-rebrew/rebrew-functions.toml"
        with toml_path.open("rb") as fh:
            rows = tomllib.load(fh)
        stale = set()
        for key, row in rows.items():
            if not isinstance(row, dict) or "symbol" not in row:
                continue
            sym = str(row["symbol"])
            if "::" in sym or "~" in sym or sym == "_on_coolRightFanDec_clicked":
                stale.add(key)
        self.assertEqual(
            stale,
            known_stale,
            f"demangled/stale toml symbols drifted: new={sorted(stale - known_stale)} "
            f"fixed={sorted(known_stale - stale)} (update known_stale only when fixing via rebrew CLI)",
        )


if __name__ == "__main__":
    unittest.main()
