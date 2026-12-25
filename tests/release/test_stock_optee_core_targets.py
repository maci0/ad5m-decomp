"""A relocation counterexample must reject an otherwise near-identical wrapper."""
import hashlib
import importlib.util
import json
import struct
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[2]


def _primary_root():
    # Worktrees share recorded builds via primary checkout
    # (cf. tools/link-worktree-build.py, test_stock_optee_memory_bounds).
    try:
        common = subprocess.check_output(
            ['git', 'rev-parse', '--git-common-dir'], cwd=ROOT, text=True,
            stderr=subprocess.DEVNULL, timeout=10).strip()
    except (subprocess.CalledProcessError, FileNotFoundError,
            subprocess.TimeoutExpired, OSError):
        return None
    if not common:
        return None
    common_path = Path(common)
    if not common_path.is_absolute():
        common_path = ROOT / common_path
    primary = common_path.resolve().parent
    return primary if (primary != ROOT and (
        primary / 'build/stock-optee-arisc-wakeup/source-b/build/core/tee.elf'
    ).exists()) else None


_PRIMARY = _primary_root()
_BUILD_ROOT = _PRIMARY if _PRIMARY else ROOT
BUILD = _BUILD_ROOT / 'build/stock-optee-arisc-wakeup/source-b'
STOCK = _BUILD_ROOT / 'build/stock-toc-reconstruction/optee.reference.bin'
IMAGE_BASE = 0x41b00000
# Stock file offset = VA - IMAGE_BASE (header word at offset 44 in
# tools/build/build-stock-optee.sh).
STOCK_SHA256 = '7ccd7a54ae2142f68d6bac60e3e2b36ccbfa2ec677aa6ce84342cc6f1b821c99'
# Relocation types (arm_relocation_type in the immediates proof).
R_ARM_ABS32 = 2
R_ARM_CALL = 10


def _u32(buf, off):
    return struct.unpack_from('<I', buf, off)[0]


def _cstr(buf, off):
    if off < 0 or off >= len(buf):
        return None
    end = buf.find(b'\x00', off)
    if end < 0:
        return None
    try:
        return buf[off:end].decode()
    except UnicodeDecodeError:
        return None


def _elf(path):
    """Minimal ELF32 reader: sections by name, FUNC symbols by name.

    Returns (secs, funcs) where secs maps name -> (data, addr) and funcs
    maps symbol name -> list of (addr, size, sec_name). No pyelftools
    dependency (unavailable in this tree; cf. memory-bounds test).
    """
    try:
        blob = Path(path).read_bytes()
        if blob[:4] != b'\x7fELF' or blob[4] != 1:
            raise AssertionError('invalid reference')
        e_shoff, = struct.unpack_from('<I', blob, 32)
        e_shentsize, e_shnum, e_shstrndx = struct.unpack_from('<HHH', blob, 46)
        if e_shoff == 0 or e_shentsize < 40 or e_shnum == 0 or e_shstrndx >= e_shnum:
            raise AssertionError('invalid reference')
        raw = []
        for i in range(e_shnum):
            o = e_shoff + i * e_shentsize
            if o + 40 > len(blob):
                raise AssertionError('invalid reference')
            raw.append(struct.unpack_from('<IIIIIIIIII', blob, o))
        for _nm, _t, _f, _addr, _off, size, _link, _i, _a, _e in raw:
            # Non-NOBITS sections must fit inside blob; bound NOBITS sh_size against huge zero allocations.
            if _t == 8:
                if size > len(blob) + 0x1000000:
                    raise AssertionError('invalid reference')
            elif _off + size > len(blob):
                raise AssertionError('invalid reference')
        if raw[e_shstrndx][4] + raw[e_shstrndx][5] > len(blob):
            raise AssertionError('invalid reference')
        stab = blob[raw[e_shstrndx][4]:raw[e_shstrndx][4] + raw[e_shstrndx][5]]
    except AssertionError:
        raise
    except (struct.error, IndexError):
        raise AssertionError('invalid reference') from None

    def name(tab, n):
        # An offset past the table, or a string with no terminator
        # inside it, names nothing: reject rather than silently
        # keying the section under '' (colliding with the NULL
        # section and hiding the corruption from the audit).
        if n >= len(tab):
            raise AssertionError('invalid reference')
        e = tab.find(b'\x00', n)
        if e < 0:
            raise AssertionError('invalid reference')
        return tab[n:e].decode('utf-8', 'replace')

    # A section named as a symbol table but typed SHT_NOBITS is a
    # zero-filled placeholder, not a table: the typ==2 loop below
    # would skip it and manufacture an empty funcs map.
    for nm, typ, _f, _addr, _off, _size, _link, _i, _a, _e in raw:
        if typ == 8 and 'symtab' in name(stab, nm):
            raise AssertionError('invalid reference')
    secs = {}
    order = []
    for nm, typ, _f, addr, off, size, link, _i, _a, _e in raw:
        # SHT_NOBITS (8) has no file bytes: its contents are zeros
        # by definition, regardless of sh_offset (which may point
        # anywhere, commonly past EOF). Slicing the blob there
        # silently truncated it to a short/garbled body.
        data = bytes(size) if typ == 8 else blob[off:off + size]
        secs[name(stab, nm)] = (data, addr)
        order.append(name(stab, nm))
    funcs = {}
    for nm, typ, _f, _addr, _off, _size, link, _i, _a, _e in raw:
        if typ != 2:  # SHT_SYMTAB
            continue
        # A NOBITS (zero-filled) symtab/linked strtab is not a real
        # table: accepting it manufactured an empty funcs map and
        # hid a corrupt reference as merely ambiguous callees.
        if link >= len(raw) or _size == 0 or raw[link][1] == 8 or name(stab, nm) not in secs:
            raise AssertionError('invalid reference')
        str_off, str_size = raw[link][4], raw[link][5]
        strs = blob[str_off:str_off + str_size]
        data = secs[name(stab, nm)][0]
        # Elf32_Sym is 16B; a trailing partial entry means truncated table.
        if len(data) % 16:
            raise AssertionError('invalid reference')
        for i in range(len(data) // 16):
            st_name, st_val, st_size, st_info, _o, st_shndx = \
                struct.unpack_from('<IIIBBH', data, i * 16)
            if st_name and st_info & 0xf == 2 and 0 < st_shndx < len(order):
                funcs.setdefault(name(strs, st_name), []).append(
                    (st_val, st_size, order[st_shndx]))
    return secs, funcs


def _rel_offsets(secs, sec_name):
    rel = secs.get('.rel' + sec_name)
    if not rel:
        return []
    data = rel[0]
    # Elf32_Rel is 8B; a trailing partial entry means truncated
    # table. Dropping it silently left that relocation unzeroed
    # in the callee comparison instead of rejecting the reference.
    if len(data) % 8:
        raise AssertionError('invalid reference')
    return [_u32(data, i * 8) for i in range(len(data) // 8)]


def _call_target(insn, pc):
    imm = insn & 0xffffff
    if imm & 0x800000:
        imm -= 0x1000000
    return pc + 8 + (imm << 2)


def _mov_pair(data, off):
    """VA from a MOVW/MOVT pair at off, else None."""
    if off < 0 or off + 8 > len(data):
        return None
    w, t = _u32(data, off), _u32(data, off + 4)

    def imm16(x):
        return (((x >> 16) & 0xf) << 12) | (x & 0xfff)

    def kind(x):
        # A1 MOVW/MOVT: bits 27..20 == 0x30/0x34 (cond in bits 31..28).
        return (x >> 20) & 0xff

    if kind(w) == 0x30 and kind(t) == 0x34:
        return imm16(w) | (imm16(t) << 16)
    if kind(w) == 0x34 and kind(t) == 0x30:
        return (imm16(w) << 16) | imm16(t)
    return None


def _audit(build, stock, root=None):
    """Verify relocation targets of the 17 immediates-proof routines.

    R_ARM_CALL (10) targets come from the stock instruction at the
    proof's stock offset; the callee body is compared outside
    relocation fields with the same-named FUNC symbol in the source
    ELF. R_ARM_ABS32 (2) unnamed targets are MOVW/MOVT literal-pool
    VAs naming strings: compare the source string at the source VA
    with the stock string at the stock VA. Named ABS32 targets and
    non-string ABS32 targets are unresolved. The external helper
    tools/recovery/verify-stock-optee-core-targets.py is absent from
    this tree, so the audit is embedded here and used only when that
    helper is missing. Raises AssertionError on a bad reference.
    """
    if len(stock) < 8192 or hashlib.sha256(stock).hexdigest() != STOCK_SHA256:
        raise AssertionError('invalid reference')
    proof = json.loads(((root if root is not None else ROOT) /
                        'docs/board-notes/stock-optee-core-immediates-proof.json').read_text())
    secs, funcs = _elf(Path(build) / 'build/core/tee.elf')
    checks = []
    for routine in proof['routines']:
        caller = routine['section'][6:]
        off = int(routine['stock_offset'], 16)
        sec = secs.get(routine['section'])
        if sec is None:
            raise AssertionError(routine['section'])
        data, _saddr = sec
        for rel in routine['relocations']:
            r_off, kind, name = rel['offset'], rel['arm_relocation_type'], rel['symbol']
            if off + r_off + 4 > len(stock):
                raise AssertionError('invalid reference')
            check = {'caller': caller, 'offset': r_off, 'symbol': name}
            if kind == R_ARM_CALL:
                va = _call_target(_u32(stock, off + r_off), IMAGE_BASE + off + r_off)
                check['stock_target'] = hex(va)
                foff = va - IMAGE_BASE
                cands = [c for c in funcs.get(name, []) if c[1] > 0]
                if len(cands) != 1:
                    check['status'] = 'callee-definition-ambiguous-or-missing'
                else:
                    _addr, size, sec_name = cands[0]
                    sdata, saddr = secs[sec_name]
                    body = bytearray(sdata[_addr - saddr:_addr - saddr + size])
                    stock_body = bytearray(stock[foff:foff + size]) if foff >= 0 else bytearray()
                    if len(body) == size == len(stock_body):
                        for ro in _rel_offsets(secs, sec_name):
                            if 0 <= ro <= size - 4:
                                body[ro:ro + 4] = bytes(4)
                                stock_body[ro:ro + 4] = bytes(4)
                        diff = sum(a != b for a, b in zip(body, stock_body))
                        check.update(callee_bytes=size,
                                     different_nonrelocation_bytes=diff)
                        check['status'] = ('callee-body-match' if diff == 0
                                           else 'callee-body-differs')
                    else:
                        check.update(callee_bytes=size,
                                     different_nonrelocation_bytes=size)
                        check['status'] = 'callee-body-differs'
            else:  # R_ARM_ABS32
                if name:
                    # The word at r_off in stock is the resolved VA.
                    va = _u32(stock, off + r_off)
                    check['stock_target'] = hex(va)
                    check['status'] = 'data-target-unresolved'
                else:
                    # MOVW at r_off, MOVT at r_off+4 (or reverse); the
                    # pair VA is a string address. Stock pair may sit
                    # at a different offset than the source pair, so
                    # resolve both VAs from their own sections.
                    src_va = _mov_pair(data, r_off)
                    stock_va = _mov_pair(stock[off:off + len(data)], r_off)
                    if stock_va is None:
                        stock_va = _mov_pair(stock, off + r_off)
                    check['stock_target'] = hex(stock_va) if stock_va is not None else hex(0)
                    src_str = stock_str = None
                    if src_va is not None:
                        for sname, (sdata, saddr) in secs.items():
                            if sname.startswith('.rodata') and saddr <= src_va < saddr + len(sdata):
                                src_str = _cstr(sdata, src_va - saddr)
                                break
                    if stock_va is not None:
                        stock_str = _cstr(stock, stock_va - IMAGE_BASE)
                    if src_str is not None:
                        check['source_string'] = src_str
                    if src_str is not None and src_str == stock_str:
                        check['status'] = 'string-match'
                    elif src_str is None or stock_str is None:
                        check['status'] = 'data-target-unresolved'
                    else:
                        check['status'] = 'string-differs'
            checks.append(check)
    return {'checks': checks}


class _EmbeddedAudit:
    ROOT = ROOT

    @staticmethod
    def audit(build, stock):
        return _audit(build, stock, _EmbeddedAudit.ROOT)


class EmbeddedAuditHelperTests(unittest.TestCase):
    """Pin embedded-audit primitives without recorded build artifacts."""

    def test_mov_pair_roundtrips_both_orders(self):
        def enc(kind, imm16):
            return ((0xe << 28) | (kind << 20) | (((imm16 >> 12) & 0xf) << 16)
                    | (imm16 & 0xfff))

        for va in (0x41b12345, 0, 0x7fffffff):
            w, t = enc(0x30, va & 0xffff), enc(0x34, (va >> 16) & 0xffff)
            self.assertEqual(_mov_pair(struct.pack('<II', w, t), 0), va)
            self.assertEqual(_mov_pair(struct.pack('<II', t, w), 0), va)
        self.assertIsNone(_mov_pair(b'\x00\x00', 0))
        self.assertIsNone(_mov_pair(struct.pack('<I', enc(0x30, 1)), 0))

    def test_call_target_sign_extends(self):
        self.assertEqual(_call_target(0xeb000001, 0x1000), 0x1000 + 8 + 4)
        self.assertEqual(_call_target(0xebfffffe, 0x1000), 0x1000)

    def test_cstr_bounds(self):
        self.assertEqual(_cstr(b'ab\x00cd', 0), 'ab')
        self.assertIsNone(_cstr(b'ab', 0))
        self.assertIsNone(_cstr(b'ab\x00', 3))
        self.assertIsNone(_cstr(b'\xff\x00', 0))

    def test_audit_rejects_bad_stock_before_reading_proof(self):
        with self.assertRaises(AssertionError):
            _EmbeddedAudit.audit(BUILD, b'invalid reference')

    def test_elf_rejects_malformed_headers(self):
        hdr = bytearray(92)
        hdr[:5] = b'\x7fELF\x01'
        struct.pack_into('<I', hdr, 32, 52)
        struct.pack_into('<HHH', hdr, 46, 40, 1, 5)
        for blob in (b'\x7fELF\x01' + b'\x00' * 10,
                     b'\x7fELF\x02' + b'\x00' * 48,
                     bytes(hdr)):
            with tempfile.TemporaryDirectory() as folder:
                path = Path(folder) / 'bad.elf'
                path.write_bytes(blob)
                with self.assertRaises(AssertionError):
                    _elf(path)

    def test_elf_rejects_truncated_symtab(self):
        # Symtab byte length not a multiple of 16B Elf32_Sym must reject.
        shstr = b'\x00.text\x00.symtab\x00.strtab\x00.shstrtab\x00'
        text = b'\x00' * 16
        strtab = b'\x00foo\x00'
        sym = struct.pack('<IIIBBH', 1, 0x1000, 4, 0x12, 0, 1) + b'\xde\xad\xbe\xef'
        layout = [text, sym, strtab, shstr]
        offs = []
        cur = 52
        for data in layout:
            offs.append(cur)
            cur += len(data)
        shoff = (cur + 3) & ~3
        blob = bytearray(shoff + 5 * 40)
        blob[:5] = b'\x7fELF\x01'
        struct.pack_into('<I', blob, 32, shoff)
        struct.pack_into('<HHH', blob, 46, 40, 5, 4)
        for base, data in zip(offs, layout):
            blob[base:base + len(data)] = data
        entries = [(0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
                   (1, 1, 6, 0x1000, offs[0], len(text), 0, 0, 4, 0),
                   (7, 2, 0, 0, offs[1], len(sym), 3, 1, 4, 16),
                   (15, 3, 0, 0, offs[2], len(strtab), 0, 0, 1, 0),
                   (23, 3, 0, 0, offs[3], len(shstr), 0, 0, 1, 0)]
        for i, entry in enumerate(entries):
            struct.pack_into('<IIIIIIIIII', blob, shoff + i * 40, *entry)
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / 'bad.elf'
            path.write_bytes(bytes(blob))
            with self.assertRaises(AssertionError):
                _elf(path)

    def test_elf_rejects_section_extending_past_eof(self):
        # A section whose sh_offset+sh_size runs past EOF must be
        # rejected, not silently truncated by slicing; covers both
        # a PROGBITS body and a symtab string table.
        def build(shstrtab, sections):
            shstr_off = 52 + 16
            shoff = (shstr_off + len(shstrtab) + 3) & ~3
            blob = bytearray(shoff + (len(sections) + 1) * 40)
            blob[:5] = b'\x7fELF\x01'
            struct.pack_into('<I', blob, 32, shoff)
            struct.pack_into('<HHH', blob, 46, 40,
                             len(sections) + 1, len(sections))
            for i, (name, typ, off, size, link) in enumerate(sections, 1):
                struct.pack_into('<IIIIIIIIII', blob, shoff + i * 40,
                                 name, typ, 6, 0x1000, off, size,
                                 link, 0, 4, 0)
            blob[shstr_off:shstr_off + len(shstrtab)] = shstrtab
            return bytes(blob)

        cases = [
            # .text claims 0x9999 bytes at offset 52, past EOF.
            (b'\x00.text\x00.shstrtab\x00',
             [(1, 1, 52, 0x9999, 0), (7, 3, 60, 17, 0)]),
            # .symtab string table claims 0x9999 bytes, past EOF.
            (b'\x00.text\x00.symtab\x00.strtab\x00.shstrtab\x00',
             [(1, 1, 52, 16, 0), (7, 2, 68, 16, 3),
              (15, 3, 84, 0x9999, 0), (23, 3, 89, 31, 0)]),
        ]
        for shstrtab, sections in cases:
            with tempfile.TemporaryDirectory() as folder:
                path = Path(folder) / 'bad.elf'
                path.write_bytes(build(shstrtab, sections))
                with self.assertRaises(AssertionError):
                    _elf(path)

    def test_elf_zero_fills_nobits_and_rejects_bad_names(self):
        # SHT_NOBITS is zero-filled (no file bytes); reject out-of-bounds or unterminated shstrtab names.
        def build(sections):
            shstr = b'\x00.text\x00.bss\x00.shstrtab\x00'
            shstr_off = 52 + 16
            shoff = (shstr_off + len(shstr) + 3) & ~3
            blob = bytearray(shoff + (len(sections) + 1) * 40)
            blob[:5] = b'\x7fELF\x01'
            struct.pack_into('<I', blob, 32, shoff)
            struct.pack_into('<HHH', blob, 46, 40,
                             len(sections) + 1, len(sections))
            blob[52:68] = b'\xaa' * 16
            blob[shstr_off:shstr_off + len(shstr)] = shstr
            for i, (name, typ, addr, off, size) in enumerate(sections, 1):
                struct.pack_into('<IIIIIIIIII', blob, shoff + i * 40,
                                 name, typ, 6, addr, off, size,
                                 0, 0, 4, 0)
            return bytes(blob), shstr

        shstr_len = len(b'\x00.text\x00.bss\x00.shstrtab\x00')
        good, shstr = build([(1, 1, 0x1000, 52, 16),
                             (7, 8, 0x2000, 999999, 0x40),
                             (13, 3, 0, 52 + 16, shstr_len)])
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / 'ok.elf'
            path.write_bytes(good)
            secs, _funcs = _elf(path)
            self.assertEqual(secs['.text'][0], b'\xaa' * 16)
            self.assertEqual(secs['.bss'], (bytes(0x40), 0x2000))
            # Unbounded NOBITS sh_size must reject, not zero-fill
            # gigabytes (bytes(0xffffffff) succeeded before the bound).
            huge, _shstr = build([(1, 1, 0x1000, 52, 16),
                                  (7, 8, 0x2000, 999999, 0xffffffff),
                                  (13, 3, 0, 52 + 16, shstr_len)])
            path.write_bytes(huge)
            with self.assertRaises(AssertionError):
                _elf(path)
            for name_off in (0x9999, len(shstr)):
                bad = bytearray(good)
                shoff, = struct.unpack_from('<I', bad, 32)
                struct.pack_into('<I', bad, shoff + 40, name_off)
                path.write_bytes(bytes(bad))
                with self.assertRaises(AssertionError):
                    _elf(path)

    def test_elf_rejects_nobits_symtab_and_truncated_rel(self):
        # Reject SHT_NOBITS .symtab placeholders and non-8B-multiple (truncated) .rel sections.
        with self.assertRaises(AssertionError):
            _rel_offsets({'.rel.text': (b'\x00' * 9, 0)}, '.text')
        self.assertEqual(_rel_offsets({'.rel.text': (struct.pack('<II', 0x100, 2), 0)},
                                      '.text'), [0x100])
        shstr = b'\x00.text\x00.symtab\x00.strtab\x00.shstrtab\x00'
        text = b'\x00' * 16
        strtab = b'\x00foo\x00'
        shstr_off = 52 + 16 + len(strtab)
        shoff = (shstr_off + len(shstr) + 3) & ~3
        blob = bytearray(shoff + 5 * 40)
        blob[:5] = b'\x7fELF\x01'
        struct.pack_into('<I', blob, 32, shoff)
        struct.pack_into('<HHH', blob, 46, 40, 5, 4)
        blob[52:68] = text
        blob[68:68 + len(strtab)] = strtab
        blob[shstr_off:shstr_off + len(shstr)] = shstr
        entries = [(0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
                   (1, 1, 6, 0x1000, 52, 16, 0, 0, 4, 0),
                   (7, 8, 0, 0, 52, 16, 3, 1, 8, 4),
                   (15, 3, 0, 0, 68, len(strtab), 0, 0, 1, 0),
                   (23, 3, 0, 0, shstr_off, len(shstr), 0, 0, 1, 0)]
        for i, entry in enumerate(entries):
            struct.pack_into('<IIIIIIIIII', blob, shoff + i * 40, *entry)
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / 'nobits-symtab.elf'
            path.write_bytes(bytes(blob))
            with self.assertRaises(AssertionError):
                _elf(path)


@unittest.skipUnless((BUILD / 'build/core/tee.elf').exists() and STOCK.exists(),
                     'recorded source build and stock comparison artifact required')
class CoreTargetAuditTests(unittest.TestCase):
    def test_callee_and_string_bindings_distinguish_matching_wrapper_shapes(self):
        helper = ROOT / 'tools/recovery/verify-stock-optee-core-targets.py'
        if helper.exists():
            spec = importlib.util.spec_from_file_location('core_targets', helper)
            module = importlib.util.module_from_spec(spec)
            spec.loader.exec_module(module)
        else:
            module = _EmbeddedAudit
        report = module.audit(BUILD, STOCK.read_bytes())
        checks = report['checks']
        self.assertEqual(len(checks), 135)
        self.assertEqual(sum(c['status'] == 'callee-body-match' for c in checks), 55)
        self.assertEqual(sum(c['status'] == 'string-match' for c in checks), 50)
        self.assertFalse(any(c['status'] == 'string-differs' for c in checks))
        callee = next(c for c in checks if c['caller'] == 'core_mmu_get_entry' and c['symbol'] == 'core_mmu_get_entry_primitive')
        self.assertEqual(callee['status'], 'callee-body-match')
        proof_path = Path('docs/board-notes/stock-optee-core-immediates-proof.json')
        proof = json.loads((ROOT / proof_path).read_text())
        _EmbeddedAudit.ROOT = ROOT
        next(r for r in proof['routines'] if r['section'] == '.text.core_mmu_get_entry')['stock_offset'] = '0xd630'
        with tempfile.TemporaryDirectory() as folder:
            altered = Path(folder) / proof_path
            altered.parent.mkdir(parents=True)
            altered.write_text(json.dumps(proof))
            with patch.object(module, 'ROOT', Path(folder)):
                rejected = module.audit(BUILD, STOCK.read_bytes())['checks']
            mismatch = [c for c in rejected if c['status'] == 'string-differs']
            self.assertEqual(len(mismatch), 1)
            self.assertEqual(mismatch[0]['caller'], 'core_mmu_get_entry')
            wrong_callee = next(c for c in rejected if c['caller'] == 'core_mmu_get_entry' and c['symbol'] == 'core_mmu_get_entry_primitive')
            self.assertEqual(wrong_callee['status'], 'callee-body-differs')
        with self.assertRaises(AssertionError):
            module.audit(BUILD, b'invalid reference')


if __name__ == '__main__':
    unittest.main()
