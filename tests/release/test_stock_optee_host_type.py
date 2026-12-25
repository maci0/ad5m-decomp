"""Compare the recovered type reader and exercise every low-byte flag combination."""
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]


def _find_cross() -> str:
    """Pinned Linaro 5.3.1 prefix, honouring CROSS_COMPILE like the build scripts.

    Falls back to a toolchain staged under build/toolchains/ (the
    link-worktree-build layout) or the primary checkout (git common
    dir) so the test is not silently skipped in a worktree where
    vendor/toolchains/ was never fetched.
    """
    # Resolve bare PATH-relative CROSS_COMPILE via shutil.which (cf. build-stock-optee-standby.sh).
    env_cross = os.path.expandvars(os.path.expanduser(os.environ.get('CROSS_COMPILE', '')))
    if env_cross and '/' not in env_cross:
        found = shutil.which(env_cross + 'gcc')
        env_cross = str(Path(found).with_name(env_cross)) if found else ''
    elif env_cross:
        # A relative CROSS_COMPILE is written against the repo root
        # (as in build-stock-optee-standby.sh: abs_path before cd), not
        # the pytest cwd: resolve against ROOT when that hits a real
        # gcc, else keep cwd-relative resolution for cwd-staged tools.
        env_path = Path(env_cross)
        if not env_path.is_absolute() and Path(str(ROOT / env_path) + 'gcc').is_file():
            env_cross = str((ROOT / env_path).resolve())
        else:
            env_cross = str(env_path.resolve())
    candidates = [
        env_cross,
        str(ROOT / 'vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'),
        str(ROOT / 'build/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'),
    ]
    try:
        common = subprocess.check_output(
            ['git', 'rev-parse', '--git-common-dir'], cwd=ROOT, text=True,
            stderr=subprocess.DEVNULL, timeout=10).strip()
    except (subprocess.CalledProcessError, FileNotFoundError, subprocess.TimeoutExpired, OSError):
        common = ''
    if common:
        primary = (ROOT / common).resolve().parent if not Path(common).is_absolute() else Path(common).resolve().parent
        candidates.append(str(primary / 'vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'))
        candidates.append(str(primary / 'build/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'))
    for prefix in candidates:
        if prefix and Path(prefix + 'gcc').is_file():
            return prefix
    return candidates[1]


CROSS = _find_cross()
SOURCE = ROOT / 'vendor/optee/standby-host-src/type.S'


@unittest.skipUnless(shutil.which(CROSS + 'gcc') and shutil.which(CROSS + 'objcopy')
                     and shutil.which(CROSS + 'readelf') and shutil.which('qemu-arm'),
                     'pinned Linaro 5.3.1 (vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi) and qemu-arm required')
class HostTypeTests(unittest.TestCase):
    def test_instructions_flag_selection_and_diagnostic(self):
        with tempfile.TemporaryDirectory() as folder:
            out = Path(folder)
            subprocess.run([CROSS + 'gcc', '-c', SOURCE, '-o', out / 'type.o'], check=True, timeout=60)
            subprocess.run([CROSS + 'objcopy', '-O', 'binary', '-j', '.text.standby_host_get_type',
                            out / 'type.o', out / 'type.bin'], check=True, timeout=30)
            code = bytearray((out / 'type.bin').read_bytes())
            self.assertEqual(len(code), 52)
            relocations = subprocess.check_output([CROSS + 'readelf', '-rW', out / 'type.o'], text=True, timeout=30)
            self.assertEqual(relocations.count('R_ARM_'), 4)
            for offset, kind, target in [(0x16,'R_ARM_THM_CALL','trace_printf'),
                                         (0x28,'R_ARM_ABS32','standby_host_request'),
                                         (0x2c,'R_ARM_ABS32','.rodata.standby_host_get_type'),
                                         (0x30,'R_ARM_ABS32','.rodata.standby_host_get_type')]:
                row = next(line for line in relocations.splitlines() if line.startswith(f'{offset:08x} '))
                self.assertIn(kind, row); self.assertIn(target, row)
                code[offset:offset + 4] = bytes(4)
            self.assertEqual(hashlib.sha256(code).hexdigest(),
                             'f05d2d09e6a71401ebcb9ecd4874b2ceb312f93d5af3c819cda47a69579eb0c6')
            (out / 'test.c').write_text('''
#include <stdint.h>
#include <string.h>
#include <unistd.h>
extern unsigned standby_host_get_type(void);
// Link the real standby-state.c definitions (32-word request bitmap per
// standby-state.h) instead of a private [2] stub, so request/settings
// ABI drift fails here instead of passing against a divergent local copy.
#include "standby-state.h"
_Static_assert(sizeof(standby_host_request) == 128, "standby_host_request must be 32 words (1024 wake IRQ bits)");
static unsigned logs;
void trace_printf(const char *name, int line, int level, int prefix, const char *format, ...) {
    if (strcmp(name,"standby_type") || line != 72 || level != 3 || prefix != 1 ||
        strcmp(format,"AUDIO_STANDBY\\n")) _exit(90);
    ++logs;
}
int main(void) {
    unsigned i, k, expected;
    const uint32_t high[] = {0,0xffffff00,0x80000000,0x40000000};
    for (k = 0; k < 4; ++k) for (i = 0; i < 256; ++i) {
        standby_host_request[0] = 0x12345678;
        standby_host_request[1] = high[k] | i;
        logs = 0; expected = (i & 8) ? 2 : 1;
        if (standby_host_get_type() != expected || logs != expected - 1 ||
            standby_host_request[0] != 0x12345678 || standby_host_request[1] != (high[k] | i)) return 1;
    }
    return 0;
}
''')
            subprocess.run([CROSS + 'gcc', '-static', '-O2', '-Wall', '-Wextra',
                            '-I' + str(ROOT / 'vendor/optee/standby-host-src'),
                            out / 'test.c', SOURCE,
                            ROOT / 'vendor/optee/standby-host-src/standby-state.c',
                            '-o', out / 'test'], check=True, timeout=60)
            subprocess.run(['qemu-arm', out / 'test'], check=True, timeout=10)


if __name__ == '__main__':
    unittest.main()
