#!/usr/bin/env python3
"""Pack the AD5M's three-member, unencrypted sunxi-package TOC1 container."""
import argparse
import os
from pathlib import Path
import stat
import struct


HEADER = struct.Struct('<16s12I')
ITEM = struct.Struct('<64s76I')
STAMP = 0x5f0a6c39
# Mirrors _verify_toc1 (build-stock-disk-image.py); refuse oversized containers before allocating.
MAX_LENGTH = 8 * 1024 * 1024


def align(length, boundary):
    # Require strict ints (bool is an int subclass) and positive power-of-two boundary.
    if isinstance(length, bool) or not isinstance(length, int):
        raise TypeError('length must be an int')
    if isinstance(boundary, bool) or not isinstance(boundary, int):
        raise TypeError('alignment boundary must be an int')
    if boundary <= 0 or boundary & (boundary - 1):
        raise ValueError('alignment boundary must be a positive power of two')
    if length < 0:
        raise ValueError('length must be nonnegative')
    return (length + boundary - 1) & -boundary


def pack(uboot, optee, dtb):
    payloads = (uboot, optee, dtb)
    if any(not isinstance(payload, (bytes, bytearray, memoryview))
           for payload in payloads):
        raise TypeError('all three TOC1 payloads must be bytes-like')
    if any(not payload for payload in payloads):
        raise ValueError('all three TOC1 payloads must be nonempty')
    # Reject non-byte or multi-dimensional memoryviews (len() != byte length).
    if any(isinstance(p, memoryview) and (p.itemsize != 1 or p.ndim != 1)
           for p in payloads):
        raise TypeError('all three TOC1 payloads must be byte-like buffers')
    # Refuse oversized payloads before allocating the result buffer:
    # total aligned length is at least header+items plus payloads.
    if sum(len(payload) for payload in payloads) > MAX_LENGTH:
        raise ValueError(
            f'TOC1 payloads exceed the {MAX_LENGTH}-byte maximum')
    offset = align(HEADER.size + 3 * ITEM.size, 2048)
    offsets = []
    for payload in payloads:
        offsets.append(offset)
        offset = align(offset + len(payload), 2048)
    length = align(offset, 16384)
    if length > MAX_LENGTH:
        raise ValueError(
            f'TOC1 length {length} exceeds the {MAX_LENGTH}-byte maximum')
    result = bytearray(length)
    HEADER.pack_into(result, 0, b'sunxi-package', 0x89119800, STAMP,
                     0, 0, 3, length, 0, 0, 0, 0, 0, 0x3b45494d)
    # private_toc.h: unencrypted binary, no explicit run address/index, reserved zero.
    for index, (name, payload, start) in enumerate(zip(
            (b'u-boot', b'optee', b'dtb'), payloads, offsets)):
        ITEM.pack_into(result, HEADER.size + index * ITEM.size, name,
                       start, len(payload), 0, 3, 0, 0, *([0] * 69), 0x3b454949)
        result[start:start + len(payload)] = payload
    checksum = sum(word[0] for word in struct.iter_unpack('<I', result)) & 0xffffffff
    struct.pack_into('<I', result, 20, checksum)
    return result


def _read_regular(path):
    # O_NONBLOCK+fstat rejects FIFO/device without blocking; cap read at MAX_LENGTH+1.
    fd = os.open(path, os.O_RDONLY | os.O_NONBLOCK)
    try:
        if not stat.S_ISREG(os.fstat(fd).st_mode):
            raise ValueError(f'{path}: must be a regular file')
        with os.fdopen(fd, 'rb') as stream:
            fd = -1
            return stream.read(MAX_LENGTH + 1)
    finally:
        if fd >= 0:
            os.close(fd)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('uboot', type=Path)
    parser.add_argument('optee', type=Path)
    parser.add_argument('dtb', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    output = None
    try:
        packed = pack(*(_read_regular(path) for path in (args.uboot, args.optee, args.dtb)))
        # 'xb' ensures we only unlink files created by this run on failure.
        with args.output.open('xb') as output:
            output.write(packed)
    except (OSError, ValueError, TypeError, struct.error, MemoryError) as exc:
        if output is not None:
            try:
                args.output.unlink()
            except OSError:
                pass
        parser.exit(1, f'{parser.prog}: error: {exc}\n')


if __name__ == '__main__':
    main()
