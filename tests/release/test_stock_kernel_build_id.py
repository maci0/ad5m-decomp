#!/usr/bin/env python3
"""Tests for stock kernel link-time GNU Build ID plumbing and SHA-1 model."""
import importlib.util
from io import BytesIO
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
BUILD_SCRIPT = ROOT / 'tools/build/build-bsp-kernel-stock.sh'
CALC_SCRIPT = ROOT / 'tools/build/calculate-stock-build-id.py'
PATCH_SCRIPT = ROOT / 'tools/build/patch-stock-kernel-build-id.py'
STOCK_BUILD_ID = '07002ca89d308edcf17b1bdca56d38bc46972263'

SPEC = importlib.util.spec_from_file_location('calc_build_id', CALC_SCRIPT)
CALC = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(CALC)
if CALC is not None and getattr(CALC, 'ELFFile', None) is None:
    # calculate-stock-build-id.py sets ELFFile=None if pyelftools is absent; retry from system dist-packages (cf. compare-stock-module.py).
    import sys as _sys
    for _candidate in (
            f'/usr/lib/python{_sys.version_info.major}.{_sys.version_info.minor}/dist-packages',
            f'/usr/lib/python{_sys.version_info.major}/dist-packages',
            f'/usr/local/lib/python{_sys.version_info.major}.{_sys.version_info.minor}/dist-packages',
            '/usr/lib/python3/dist-packages'):
        if _candidate not in _sys.path and Path(_candidate, 'elftools').is_dir():
            _sys.path.append(_candidate)
            break
    else:
        CALC = None
    if CALC is not None:
        # Re-exec into a fresh module so the ELFFile=None fallback left by
        # the first exec does not leak into the retry.
        CALC = importlib.util.module_from_spec(SPEC)
        SPEC.loader.exec_module(CALC)


def _find_linaro_cross():
    candidates = [
        # Honour $VAR/~ in CROSS_COMPILE like the build scripts and
        # canonical helpers (test_stock_optee_cpu_off._find_cross);
        # an unexpanded literal would silently fall through to the
        # in-tree toolchain and run the gate against the wrong prefix.
        os.path.expandvars(os.path.expanduser(os.environ.get('CROSS_COMPILE', ''))),
        str(ROOT / 'vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'),
        str(ROOT / 'build/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'),
        str(ROOT / 'build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'),
    ]
    for prefix in candidates:
        if not prefix:
            continue
        # PATH-relative CROSS_COMPILE (e.g. "arm-linux-gnueabi-") has no
        # slash; Path(prefix+'ld').is_file() alone would miss it and
        # silently skip the linker test. Same guard as standby tests.
        if shutil.which(prefix + 'ld') and shutil.which(prefix + 'as'):
            return prefix
    return None


CROSS = _find_linaro_cross()


class StockKernelBuildIdScriptTest(unittest.TestCase):
    def test_build_script_bash_syntax(self):
        result = subprocess.run(['bash', '-n', str(BUILD_SCRIPT)], capture_output=True, text=True, timeout=10)
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_build_script_exposes_link_natural_patch_modes_and_preserves_arm_ldflags(self):
        text = BUILD_SCRIPT.read_text()
        self.assertIn('KERNEL_BUILD_ID_MODE:-link', text)
        self.assertIn(f'KERNEL_BUILD_ID:-{STOCK_BUILD_ID}', text)
        self.assertIn('link|natural|patch', text)
        self.assertIn('LDFLAGS_vmlinux += --build-id=0x{bid}', text)

    def test_invalid_build_id_mode_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            dummy = root / 'dummy'
            dummy.write_bytes(b'x')
            out = root / 'fresh-out'
            result = subprocess.run(
                ['bash', str(BUILD_SCRIPT), str(dummy), str(dummy), str(dummy), str(dummy), str(out)],
                env={**os.environ, 'KERNEL_BUILD_ID_MODE': 'invalid', 'STOCK_UIMAGE': str(dummy)},
                capture_output=True,
                text=True,
                timeout=30,
            )
            self.assertNotEqual(result.returncode, 0)
            self.assertIn('KERNEL_BUILD_ID_MODE must be one of: link, natural, patch', result.stderr)
            self.assertFalse(out.exists())

    def test_invalid_hex_build_id_rejected_in_link_mode(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            dummy = root / 'dummy'
            dummy.write_bytes(b'x')
            out = root / 'fresh-out'
            result = subprocess.run(
                ['bash', str(BUILD_SCRIPT), str(dummy), str(dummy), str(dummy), str(dummy), str(out)],
                env={
                    **os.environ,
                    'KERNEL_BUILD_ID_MODE': 'link',
                    'KERNEL_BUILD_ID': 'not-a-40-hex-id',
                    'STOCK_UIMAGE': str(dummy),
                },
                capture_output=True,
                text=True,
                timeout=30,
            )
            self.assertNotEqual(result.returncode, 0)
            self.assertIn('KERNEL_BUILD_ID must be 40 hex characters', result.stderr)
            self.assertFalse(out.exists())


@unittest.skipUnless(CALC is not None and getattr(CALC, 'ELFFile', None) is not None and CROSS, 'requires pyelftools and Linaro 5.3.1/4.9.4 toolchain')
class StockKernelBuildIdLinkerTest(unittest.TestCase):
    def test_link_time_hex_build_id_overrides_default_and_preserves_layout(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            src = root / 'stub.s'
            obj = root / 'stub.o'
            elf_nat = root / 'natural.elf'
            elf_hex = root / 'linked.elf'
            src.write_text(
                '.syntax unified\n.arm\n.text\n.global _start\n_start:\n  mov r0, #0\n  bx lr\n'
                '.section .debug_str,"MS",%progbits,1\n.asciz "stock-kernel-debug-string"\n'
            )
            subprocess.run([CROSS + 'as', '-o', obj, src], check=True, capture_output=True, timeout=30)
            subprocess.run(
                [CROSS + 'ld', '--no-undefined', '-X', '--pic-veneer', '--build-id', '-o', elf_nat, obj],
                check=True,
                capture_output=True,
                timeout=30,
            )
            subprocess.run(
                [
                    CROSS + 'ld',
                    '--no-undefined',
                    '-X',
                    '--pic-veneer',
                    '--build-id',
                    f'--build-id=0x{STOCK_BUILD_ID}',
                    '-o',
                    elf_hex,
                    obj,
                ],
                check=True,
                capture_output=True,
                timeout=30,
            )

            nat_data = elf_nat.read_bytes()
            hex_data = elf_hex.read_bytes()

            # Natural link matches GNU ld 2.25 SHA-1 model exactly.
            nat_report = CALC.calculate(nat_data, include_headers=True)
            self.assertTrue(nat_report['matches'])
            self.assertEqual(len(nat_report['stored']), 40)

            # Link-time --build-id=0x... emits the exact target 20-byte GNU note with identical file size.
            hex_report = CALC.calculate(hex_data, include_headers=True)
            self.assertEqual(hex_report['stored'], STOCK_BUILD_ID)
            # The underlying hashed content is identical so calculate() computes the same SHA-1.
            self.assertEqual(hex_report['computed'], nat_report['computed'])
            self.assertEqual(len(nat_data), len(hex_data))

            # Only the 20-byte GNU build-ID descriptor differs between natural and hex-linked ELFs.
            diffs = [i for i, (a, b) in enumerate(zip(nat_data, hex_data)) if a != b]
            self.assertGreater(len(diffs), 0)
            self.assertLessEqual(len(diffs), 20)
            self.assertLessEqual(max(diffs) - min(diffs), 19)

            # Verify note section header & type directly via pyelftools.
            elf = CALC.ELFFile(BytesIO(hex_data))
            notes = [
                n
                for s in elf.iter_sections()
                if s['sh_type'] == 'SHT_NOTE'
                for n in s.iter_notes()
                if n['n_name'] == 'GNU' and n['n_type'] == 'NT_GNU_BUILD_ID'
            ]
            self.assertEqual(len(notes), 1)
            self.assertEqual(notes[0]['n_descsz'], 20)
            # pyelftools returns n_desc as hex str in some versions and raw
            # bytes in others (see calculate-stock-build-id.py); normalize.
            _desc = notes[0]['n_desc']
            if isinstance(_desc, (bytes, bytearray)):
                _desc = bytes(_desc).hex()
            self.assertEqual(_desc, STOCK_BUILD_ID)


if __name__ == '__main__':
    unittest.main()
