#define _LARGEFILE64_SOURCE 1
#define _FILE_OFFSET_BIT 64 /* sic, upstream ioapi.h: plain fopen stays fopen */
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

typedef void *voidp;
typedef const void *voidpc;
typedef void *voidpf;
typedef void *unzFile;
typedef void *zipFile;
typedef unsigned long uLong;
typedef uint64_t ZPOS64_T;

// z_errmsg: 40B GLOBAL OBJECT .rodata (sec 15) @0x61542c in
// firmwareExe .symtab (10 pointers; entries 2 and 9 point at the
// empty string @0x3a7d10). C linkage: element type fixes 4B stride.
extern const char *const z_errmsg[10];
extern unzFile unzOpenInternal(const void *path, void *pzlib_filefunc64_32_def, int is64bitOpenFunction);
extern int zipCloseFileInZipRaw(zipFile file, uLong uncompressed_size, uLong crc32);
extern zipFile zipOpen3(const void *pathname, int append, void *globalcomment, void *pzlib_filefunc64_32_def);
extern int unzOpenCurrentFile3(unzFile file, int *method, int *level, int raw, const char *password);
extern int unzSetOffset64(unzFile file, ZPOS64_T pos);
extern ZPOS64_T unzGetOffset64(unzFile file);

// Stock unzip.c crypt build (rebrew match-lib probe, 6.154.0;
// re-verified 2026-12-15, dry-run only): pinned zlib 1.2.11
// unzip.c forces NOUNCRYPT, shrinking
// unzOpenCurrentFile3/unzReadCurrentFile/unzOpenInternal at -O0 to
// 638B/888B/1384B vs stock 894B/1010B/1388B. Stock includes the
// password crypt path (decrypt_byte/update_keys calls), so stock
// used a variant without the forced NOUNCRYPT; that variant at
// -O0 matches all three RELOC (3292B). Reproduction needs crypt.h
// on the include path (copying unzip.c alone compiles the crypt
// path out and yields 834B/964B instead). Registration still needs
// match-lib --apply (toml lane, out of scope here): as of the
// recheck, unzOpenCurrentFile3 @0x002a9058 and unzReadCurrentFile
// @0x002a949c have no row, and unzOpenInternal @0x002a798c is a
// kind-less RELOC row (99.56%, updated_by=test), not LIBRARY.
// Wrappers in this TU stay bound either way.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only; this TU's wrappers stay bound
// either way, no --apply taken here): zlib --flag-grid 29 matched (13 EXACT + 16 RELOC,
// 15,392B, -O3 winning) -- pinned unzip.c:71-73 forces NOUNCRYPT, so the stock crypt
// variant above is the only -O0 shape matching unzOpenCurrentFile3/unzReadCurrentFile/
// unzOpenInternal RELOC (3292B); libstdc++.a 5/170B already LIBRARY, libc_nonshared.a
// 5/96B untomled, libgcc.a 0; libqrencode 32/-O2, librtmp 56/-O2, paho-mqtt-c 156/-O3 -fPIC
// already LIBRARY; paho-mqtt-cpp source-dir 0 (needs configured includes/defines).

// TU boundary (consolidation review, re-verified 2026-12-15):
// wrap-only LIBRARY TU (see layout note below), per-function
// bindings in rebrew-functions.toml: zutil.c wrappers
// @0x002a61f0..0x002a621c at -O2, minizip unzip/zip/ioapi wrappers
// @0x002a7f90..0x002ad3b0 at -O0. Canonical class-owned homes exist
// (zutil.c/unzip.c/zip.c/ioapi.c in this directory) but their toml
// rows bind elsewhere / stay sourceless (unzip.c header notes the
// unzOpen* wrappers bound here; ioapi.c holds only call_*/fill_
// 64_32 bodies @0x002acfe0..0x002ad0e4), so splitting this TU into
// those homes needs toml-owner rehome/bind-source writes plus
// edits to out-of-scope canonical files -- neither taken here.
// Do not merge the -O2 zutil group with the -O0 minizip group, and
// do not merge across that -O2/-O0 boundary. Bodies stay put.
//
// TU layout: LIBRARY wrappers in VA order grouped by upstream TU:
// zutil.c (zlibVersion/zError/zcalloc/zcfree), unzip.c (unzOpen*,
// unzOpenCurrentFile*, unzGetOffset/unzSetOffset), zip.c (zipOpen*,
// zipCloseFileInZip), ioapi.c (*_file_func). Each wrapper is a thin
// forwarder to the Internal/64 variant in its upstream TU; keep
// LIBRARY attribution (rebrew-functions.toml kind=LIBRARY).

// --- zutil.c ---
// ADDRESS: FIRMWAREEXE 0x002a61f0
// SYMBOL: zlibVersion
const char *zlibVersion(void)
{
    return "1.2.11";
}

// ADDRESS: FIRMWAREEXE 0x002a6200
// SYMBOL: zError
const char *zError(int err)
{
    return z_errmsg[2 - err];
}

// ADDRESS: FIRMWAREEXE 0x002a6214
// SYMBOL: zcalloc
voidpf zcalloc(voidpf opaque, unsigned items, unsigned size)
{
    (void)opaque;
    return malloc((size_t)items * (size_t)size);
}

// ADDRESS: FIRMWAREEXE 0x002a621c
// SYMBOL: zcfree
void zcfree(voidpf opaque, voidpf ptr)
{
    (void)opaque;
    free(ptr);
}

// --- unzip.c ---
// ADDRESS: FIRMWAREEXE 0x002a7f90
// SYMBOL: unzOpen
unzFile unzOpen(const char *path)
{
    return unzOpenInternal(path, NULL, 0);
}

// ADDRESS: FIRMWAREEXE 0x002a7fac
// SYMBOL: unzOpen64
unzFile unzOpen64(const void *path)
{
    return unzOpenInternal(path, NULL, 1);
}

// ADDRESS: FIRMWAREEXE 0x002a93d8
// SYMBOL: unzOpenCurrentFile
int unzOpenCurrentFile(unzFile file)
{
    return unzOpenCurrentFile3(file, NULL, NULL, 0, NULL);
}

// ADDRESS: FIRMWAREEXE 0x002a93fc
// SYMBOL: unzOpenCurrentFilePassword
int unzOpenCurrentFilePassword(unzFile file, const char *password)
{
    return unzOpenCurrentFile3(file, NULL, NULL, 0, password);
}

// ADDRESS: FIRMWAREEXE 0x002a9420
// SYMBOL: unzOpenCurrentFile2
int unzOpenCurrentFile2(unzFile file, int *method, int *level, int raw)
{
    return unzOpenCurrentFile3(file, method, level, raw, NULL);
}

// ADDRESS: FIRMWAREEXE 0x002a9c10
// SYMBOL: unzGetOffset
uLong unzGetOffset(unzFile file)
{
    ZPOS64_T offset64;
    if (file == NULL)
        return 0;
    offset64 = unzGetOffset64(file);
    return (uLong)offset64;
}

// ADDRESS: FIRMWAREEXE 0x002a9cb8
// SYMBOL: unzSetOffset
int unzSetOffset(unzFile file, uLong pos)
{
    return unzSetOffset64(file, pos);
}

// --- zip.c ---
// ADDRESS: FIRMWAREEXE 0x002ab390
// SYMBOL: zipOpen
zipFile zipOpen(const char *pathname, int append)
{
    return zipOpen3((const void *)pathname, append, NULL, NULL);
}

// ADDRESS: FIRMWAREEXE 0x002ab3b0
// SYMBOL: zipOpen64
zipFile zipOpen64(const void *pathname, int append)
{
    return zipOpen3(pathname, append, NULL, NULL);
}

// ADDRESS: FIRMWAREEXE 0x002ac8c4
// SYMBOL: zipCloseFileInZip
int zipCloseFileInZip(zipFile file)
{
    return zipCloseFileInZipRaw(file, 0, 0);
}

// --- ioapi.c ---
// Static *_file_func helpers (stock .symtab type t) + fill_* globals
// (type T), -O0 upstream ioapi.c. The 7 bodies between fread and
// fclose below were sourceless LIBRARY match-lib rows (no file= in
// rebrew-functions.toml) with no source anywhere; adding them here
// (VA order, matching the existing fread..ferror group) makes this
// TU the complete ioapi.c home. toml rows stay sourceless until a
// toml-owner `rebrew library bind-source 0x2ad150 <this file>
// --symbol _fopen_file_func` run (dry-run re-verified 2026-12-15:
// "Would bind 0x2ad150 to src/firmwareexe/lib_batch7_zlib_minizip.c
// (_fopen_file_func)"; plain symbol refuses, underscore native
// symbol required -- toml-owner write still pending, rows at
// 0x2ad150/0x2ad1c4/0x2ad2a4/... verified sourceless LIBRARY
// (no file=) this run); do not hand-edit.
// Mode/seek constants from upstream ioapi.h: READ=1 via
// READWRITEFILTER=3 mask, EXISTING=4, CREATE=8; SEEK_SET=0/CUR=1/END=2.
// fopen64_file_func uses fopen64 (glibc largefile alias, _LARGEFILE64);
// ftell64/fseek64 use ftello64/fseeko64 per upstream FTELLO/FSEEKO_FUNC.
// ADDRESS: FIRMWAREEXE 0x002ad150
// SYMBOL: fopen_file_func
static voidpf fopen_file_func(voidpf opaque, const char *filename, int mode)
{
    FILE *file = NULL;
    const char *mode_fopen = NULL;
    (void)opaque;
    if ((mode & 3) == 1)
        mode_fopen = "rb";
    else if (mode & 4)
        mode_fopen = "r+b";
    else if (mode & 8)
        mode_fopen = "wb";
    if ((filename != NULL) && (mode_fopen != NULL))
        file = fopen(filename, mode_fopen);
    return file;
}

// ADDRESS: FIRMWAREEXE 0x002ad1c4
// SYMBOL: fopen64_file_func
static voidpf fopen64_file_func(voidpf opaque, const void *filename, int mode)
{
    FILE *file = NULL;
    const char *mode_fopen = NULL;
    (void)opaque;
    if ((mode & 3) == 1)
        mode_fopen = "rb";
    else if (mode & 4)
        mode_fopen = "r+b";
    else if (mode & 8)
        mode_fopen = "wb";
    if ((filename != NULL) && (mode_fopen != NULL))
        file = fopen64((const char *)filename, mode_fopen);
    return file;
}

// ADDRESS: FIRMWAREEXE 0x002ad238
// SYMBOL: fread_file_func
static uLong fread_file_func(voidpf opaque, voidpf stream, void *buf, uLong size)
{
    uLong ret;
    (void)opaque;
    ret = (uLong)fread(buf, 1, (size_t)size, (FILE *)stream);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002ad260
// SYMBOL: fwrite_file_func
static uLong fwrite_file_func(voidpf opaque, voidpf stream, const void *buf, uLong size)
{
    uLong ret;
    (void)opaque;
    ret = (uLong)fwrite(buf, 1, (size_t)size, (FILE *)stream);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002ad288
// SYMBOL: ftell_file_func
static long ftell_file_func(voidpf opaque, voidpf stream)
{
    long ret;
    (void)opaque;
    ret = ftell((FILE *)stream);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002ad2a4
// SYMBOL: ftell64_file_func
static ZPOS64_T ftell64_file_func(voidpf opaque, voidpf stream)
{
    ZPOS64_T ret;
    (void)opaque;
    ret = (ZPOS64_T)ftello64((FILE *)stream);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002ad2cc
// SYMBOL: fseek_file_func
static long fseek_file_func(voidpf opaque, voidpf stream, uLong offset, int origin)
{
    int fseek_origin = 0;
    long ret;
    (void)opaque;
    switch (origin) {
    case 1:
        fseek_origin = SEEK_CUR;
        break;
    case 2:
        fseek_origin = SEEK_END;
        break;
    case 0:
        fseek_origin = SEEK_SET;
        break;
    default: return -1;
    }
    ret = 0;
    if (fseek((FILE *)stream, offset, fseek_origin) != 0)
        ret = -1;
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002ad32c
// SYMBOL: fseek64_file_func
static long fseek64_file_func(voidpf opaque, voidpf stream, ZPOS64_T offset, int origin)
{
    int fseek_origin = 0;
    long ret;
    (void)opaque;
    switch (origin) {
    case 1:
        fseek_origin = SEEK_CUR;
        break;
    case 2:
        fseek_origin = SEEK_END;
        break;
    case 0:
        fseek_origin = SEEK_SET;
        break;
    default: return -1;
    }
    ret = 0;
    if (fseeko64((FILE *)stream, offset, fseek_origin) != 0)
        ret = -1;
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002ad394
// SYMBOL: fclose_file_func
static int fclose_file_func(voidpf opaque, voidpf stream)
{
    int ret;
    (void)opaque;
    ret = fclose((FILE *)stream);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002ad3b0
// SYMBOL: ferror_file_func
static int ferror_file_func(voidpf opaque, voidpf stream)
{
    int ret;
    (void)opaque;
    ret = ferror((FILE *)stream);
    return ret;
}

// fill_* globals (stock T): assign function pointers + NULL opaque.
// Structs mirror upstream ioapi.h field order (7 fn ptrs + opaque = 8 words).
typedef voidpf (*open_file_func_t)(voidpf, const char *, int);
typedef uLong (*read_file_func_t)(voidpf, voidpf, void *, uLong);
typedef uLong (*write_file_func_t)(voidpf, voidpf, const void *, uLong);
typedef long (*tell_file_func_t)(voidpf, voidpf);
typedef ZPOS64_T (*tell64_file_func_t)(voidpf, voidpf);
typedef long (*seek_file_func_t)(voidpf, voidpf, uLong, int);
typedef long (*seek64_file_func_t)(voidpf, voidpf, ZPOS64_T, int);
typedef int (*close_file_func_t)(voidpf, voidpf);
typedef int (*error_file_func_t)(voidpf, voidpf);
typedef struct zlib_filefunc_def_s2 {
    open_file_func_t zopen_file;
    read_file_func_t zread_file;
    write_file_func_t zwrite_file;
    tell_file_func_t ztell_file;
    seek_file_func_t zseek_file;
    close_file_func_t zclose_file;
    error_file_func_t zerror_file;
    void *opaque;
} zlib_filefunc_def2;
typedef struct zlib_filefunc64_def_s2 {
    voidpf (*zopen64_file)(voidpf, const void *, int);
    read_file_func_t zread_file;
    write_file_func_t zwrite_file;
    tell64_file_func_t ztell64_file;
    seek64_file_func_t zseek64_file;
    close_file_func_t zclose_file;
    error_file_func_t zerror_file;
    void *opaque;
} zlib_filefunc64_def2;

// ADDRESS: FIRMWAREEXE 0x002ad3cc
// SYMBOL: fill_fopen_filefunc
void fill_fopen_filefunc(zlib_filefunc_def2 *pzlib_filefunc_def)
{
    pzlib_filefunc_def->zopen_file = fopen_file_func;
    pzlib_filefunc_def->zread_file = fread_file_func;
    pzlib_filefunc_def->zwrite_file = fwrite_file_func;
    pzlib_filefunc_def->ztell_file = ftell_file_func;
    pzlib_filefunc_def->zseek_file = fseek_file_func;
    pzlib_filefunc_def->zclose_file = fclose_file_func;
    pzlib_filefunc_def->zerror_file = ferror_file_func;
    pzlib_filefunc_def->opaque = NULL;
}

// ADDRESS: FIRMWAREEXE 0x002ad438
// SYMBOL: fill_fopen64_filefunc
void fill_fopen64_filefunc(zlib_filefunc64_def2 *pzlib_filefunc_def)
{
    pzlib_filefunc_def->zopen64_file = fopen64_file_func;
    pzlib_filefunc_def->zread_file = fread_file_func;
    pzlib_filefunc_def->zwrite_file = fwrite_file_func;
    pzlib_filefunc_def->ztell64_file = ftell64_file_func;
    pzlib_filefunc_def->zseek64_file = fseek64_file_func;
    pzlib_filefunc_def->zclose_file = fclose_file_func;
    pzlib_filefunc_def->zerror_file = ferror_file_func;
    pzlib_filefunc_def->opaque = NULL;
}
