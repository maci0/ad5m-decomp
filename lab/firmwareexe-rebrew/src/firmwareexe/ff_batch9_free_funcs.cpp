#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <sys/wait.h>
#include <unwind.h>
#include <string>

// ============================================================
// TU layout (all -O2): distinct original TUs retained in one file,
// each block self-contained below (block order is load-bearing:
// rebrew file-test sizes/section layout depend on it -- VA-sorting
// the blocks regresses pthreadM105/qrc_language; do not reorder):
//   qrc_language.cpp    0x272360..0x2723c3  qInit/qCleanupResources_language
//   SerialObject.cpp    0x0bd690            pthreadM105 (SerialObject
//                       thread helper; STT_FILE SerialObject.cpp,
//                       not a free-standing TU)
//   CrashBacktrace.cpp  0x0cd2e8            unwindCallback (static;
//                       anchor $t @0xcd1c4 CrashBacktrace.cpp, block
//                       0xcd1c4..0xcd3ec; libgcc-unwind note below is
//                       about the helper's role, not its TU)
//   Tool.cpp fragment   0x15be60            vpclose only (vpopen
//                       @0x15bd2c, its writer, lives in its own TU;
//                       anchor $t @0x15bb90 Tool.cpp: vpclose/vpopen
//                       are Tool.cpp TU bodies, not a popen.cpp TU)
// Consolidation review 2026-12-14 (STT_FILE + .symtab + toml):
// all six rows share plain -O2 (no -std override, no -fPIC);
// splitting into per-original-TU files (qrc_language.cpp,
// SerialObject fragment, Tool.cpp fragment) would need a
// `rebrew source rehome` per VA, but `source binding rebind`
// on this file errors "replacement is outside the target/shared
// source discovery roots" (verified dry-run) and `source
// rehome` reports the .cpp definition not found, so no VA can
// move without hand-editing rebrew-functions.toml (forbidden).
// Blocks stay consolidated here in load-bearing order; do not
// merge -O0 ffsdk TUs or -O2 -std=gnu++11 struct-dtor TUs
// (ff_batch9_struct_dtors2.cpp) into this file.
// moc_NetworkHot / moc_ExtruderTypeInfo qt_static_metacall blocks
// (0x26af2c / 0x2701c8) consolidated into ff_batch7_moc.cpp at their
// VA slots (with their inline QString stub hoisted there) and
// re-proven RELOC there
// (`--no-promote`); their toml rows remain file-less verdicts
// pending owner rebind (`orphans drop` + `source register` +
// single-VA test restore) -- do not rebind by hand.
// Keep the qrc_language VA block contiguous; bindings name this file.
// Registered RELOC (140/140B, 170/170B) via promoting rebrew test.
// Attribution: qInit/qCleanupResources_language and the
// __dest_class__ dtor in this TU are stock Qt 4.8.6 rcc-generated code
// (qrc_language.cpp, LIBRARY in upstream terms); their
// rebrew-functions.toml rows are kind="FUNCTION" (mistagged, must be
// retagged LIBRARY by toml owner; byte matching unaffected).
// unwindCallback @0xcd2e8 is libgcc/eglibc _Unwind helper code
// (LIBRARY upstream), likewise row kind="FUNCTION" (mistagged).
// `library bind-source` refuses .cpp (C-only) and `library adopt`
// needs a stock-archive match, so neither CLI retags these rows;
// `source binding rebind` errors "outside discovery roots" on this
// file. Retag needs a toml-capable CLI verb. All remaining rows are
// first-party FUNCTION (see DEPENDENCIES.md s.1). The
// NetworkHot/ExtruderTypeInfo qt_static_metacall rows @0x0026af2c/
// @0x002701c8 (first-party moc fragments, RELOC 140B/170B) moved to
// ff_batch7_moc.cpp; their toml rows were file-less verdicts.
// Verified via `rebrew match-lib --dry-run --json` (archive
// recheck lane-27, in-tree Linaro 4.9.4 archives):
// libstdc++.a 5 (3 EXACT, 2 RELOC, 170B: _Rep_M_dispose part.2/.3,
// _Sp_counted_base _M_destroy, ctype do_widen/do_narrow);
// libc_nonshared.a 5 (1 EXACT, 4 RELOC, 96B: __libc_csu_init/fini,
// __stat/__fstat/stat64 -- archive symbols bind firmwareExe names
// stat/__fstat/stat64; __stat target name is stat).
// Source-dir dry-runs (2026-12-14 note, re-runnable over
// initialized third_party/ submodules): zlib 7 (1 EXACT,
// 6 RELOC, 60B; all 7 already LIBRARY-tomled), libqrencode 32
// (3 EXACT, 29 RELOC, 3350B; 2 LIBRARY-tomled + 30 file-less
// LIBRARY verdicts), librtmp 56 (21 EXACT, 35 RELOC, 6798B;
// 28 LIBRARY-tomled + 28 file-less LIBRARY verdicts); paho-mqtt-c
// re-verified 2026-12-15 (dry-run --json): 73 (41 EXACT, 32 RELOC,
// 3408B): 38 LIBRARY with file=, 27 file-less LIBRARY verdicts,
// 9 still FUNCTION in toml (MQTTAsyncUtils, 1454B in 9 rows, in
// paho_mqtt_c.c; retag is toml-owner via `match-lib --apply`).
// paho-mqtt-c --flag-grid winner -O3 -fPIC matches 156 (38 EXACT,
// 118 RELOC, 22264B) -- upstream flags, distinct from bound TUs.
// paho-mqtt-cpp source-dir matches 0 over the default -O2
// single-flag probe (its bound TUs use per-file flags/includes,
// so 0 here is a probe result, not absence).
// libgcc.a, libgcc_eh.a and libsupc++.a exist in the pinned
// Linaro 4.9.4 tree but match 0 (dry-run, archive recheck lane-27):
// there is no libgcc match to record via `match-lib --apply`.
// Toml state (verified 2026-12-14): the three _Rep/_Sp rows are already
// sourceless LIBRARY rows noted "libstdc++ (GCC 4.9.4)"; the two
// ctype rows (@0x5dbd0 do_widen 4B EXACT, @0x1f3370 do_narrow 4B
// EXACT, weak W) are sourceless LIBRARY but mis-noted "Qt 4.8.6" --
// they are std::ctype<char> weak defs from libstdc++, not Qt;
// retag is the toml owner's via `match-lib --apply`, which refuses to
// clobber existing rows, so it needs a toml-capable CLI verb.
// The five libc_nonshared rows are still absent from the toml
// (sourceless candidates); `match-lib --apply` writes
// rebrew-functions.toml (toml owner's scope, not this TU). No
// binding change here; byte matching of this TU is unaffected.
// ============================================================

extern bool qRegisterResourceData(int version, const unsigned char *tree,
                                  const unsigned char *name, const unsigned char *data);
extern bool qUnregisterResourceData(int version, const unsigned char *tree,
                                    const unsigned char *name, const unsigned char *data);

// Stock rcc lang set is LOCAL .rodata (sec15): _ZL16qt_resource_name
// @0x60a4a4 size 664 and _ZL18qt_resource_struct @0x60a73c size 238
// are .symtab OBJECT LOCAL entries. The data blob @0x597e28 has no
// OBJECT symbol (only a $d marker; next OBJECT _ZL16qt_resource_name
// @0x60a4a4): size 0x7267a (468602 = gap 0x7267c minus its 2-byte
// alignment padding; previously misread as decimal 468858 = 0x7277a).
// Same gap-derived sizing as the res set's data blob @0x3e8330.
// The res set shares these three mangled names as distinct LOCAL
// symbols (@0x3e8330/0x593a88/0x596554, ff_batch9_utils_app.cpp);
// VA distinguishes the two sets in .symtab.
// No qt_resource_*_lang globals exist in .symtab and no other TU
// references these names, so keep them TU-local (mirrors res set in
// ff_batch9_utils_app.cpp): external linkage invented GLOBAL
// _Z23qt_resource_data_lang etc. absent from firmwareExe.
static const unsigned char qt_resource_data_lang[468602] = { 1 };
static const unsigned char qt_resource_name_lang[664] = { 4 };
static const unsigned char qt_resource_struct_lang[238] = { 5 };

// ADDRESS: FIRMWAREEXE 0x00272360
// SYMBOL: _Z23qInitResources_languagev
int qInitResources_language()
{
    qRegisterResourceData(0x01, qt_resource_struct_lang, qt_resource_name_lang, qt_resource_data_lang);
    return 1;
}

// ADDRESS: FIRMWAREEXE 0x00272380
// SYMBOL: _Z26qCleanupResources_languagev
int qCleanupResources_language()
{
    qUnregisterResourceData(0x01, qt_resource_struct_lang, qt_resource_name_lang, qt_resource_data_lang);
    return 1;
}

struct qCleanupResources_language__dest_class__ {
    ~qCleanupResources_language__dest_class__();
};

// ADDRESS: FIRMWAREEXE 0x002723a0
// SYMBOL: _ZN40qCleanupResources_language__dest_class__D1Ev
qCleanupResources_language__dest_class__::~qCleanupResources_language__dest_class__()
{
    qUnregisterResourceData(0x01, qt_resource_struct_lang, qt_resource_name_lang, qt_resource_data_lang);
}

// ============================================================
// pthreadM105 (SerialObject thread helper; distinct TU
// fragment, self-contained QDebug/QObject/SerialObject stubs)
// ============================================================

// Stock Qt 4.8.6 qglobal.h enum QtMsgType { QtDebugMsg=0,
// QtWarningMsg=1, QtCriticalMsg=2, QtFatalMsg=3 } is the real param
// type of _ZN6QDebugC1E9QtMsgType @0x3cb6c in firmwareExe .symtab;
// QDebug(int) here mangles to a phantom absent from .symtab. The
// call site QDebug(2) below passes QtCriticalMsg (=2) unchanged.
// pthreadM105 uses this QDebug (68B orig); real Qt QDebug inlines to 140B.
enum QtMsgType { QtDebugMsg = 0, QtWarningMsg = 1, QtCriticalMsg = 2, QtFatalMsg = 3 };
// Stock Qt 4.8.6 QDebug (qdebug.h:62-74) is a single `Stream *stream`
// (Stream{ QTextStream ts; QString buffer; int ref; QtMsgType type;
// bool space/message_output; }). Only the pointer is touched via
// out-of-line ctor/dtor/operator<< here, so the pointee stays
// opaque; naming the nested type keeps the layout honest.
class QDebug {
public:
    struct Stream;
    Stream *stream; // +0x00 (only member, Qt 4.8.6 qdebug.h)
    QDebug(QtMsgType t);
    ~QDebug();
    QDebug &operator<<(const char *s);
};

// SerialObject : public QObject in moc_serial_object.cpp (29
// signals, staticMetaObject @0x3d7bc0, _ZTI12SerialObject@0x3d820c
// base _ZTI7QObject@0x6a14d8 in firmwareExe .rodata); only this
// slot is called here (pthreadM105 @0xbd690). Base declared for
// layout fidelity (vptr@+0x00, d_ptr@+0x04); the this-pointer
// passes through unchanged, so call-site codegen is unaffected.
// Minimal complete QObject head (vptr@+0x00, d_ptr@+0x04 per
// Qt 4.8.6 qobject.h; canonical field spelling per
// moc_meta_object.cpp QObjectData). No moc block follows in this
// TU (NetworkHot/ExtruderTypeInfo moc moved to ff_batch7_moc.cpp).
// Stock slot order (metaObject, qt_metacast, qt_metacall, D1, D0
// per _ZTV10MainWindow/_ZTV17GlobalApplication heads in
// firmwareExe .rodata; canonical stub ff_batch7_moc.cpp): the
// former dtor-first stub put D1/D0 at slots 0/1. No virtual call
// goes through this stub (hostHeartCheckTemperature is
// non-virtual) and no vtable is emitted here (key function
// metaObject lives in moc_meta_object.cpp), so anchored codegen
// is unchanged (verified byte-identical .o disasm).
// Canonical stub per ff_batch7_moc.cpp/moc_meta_object.cpp:
// stock 16B QMetaObject (superdata/stringdata/data/extraData) +
// full Call enum; d_ptr is QObjectData* (Qt 4.8.6 qobject.h), not
// void*. Decl-only (no moc body follows), so anchored codegen
// (pthreadM105 only) is unchanged.
struct QMetaObject {
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extraData;
    enum Call {
        InvokeMetaMethod, ReadProperty, WriteProperty, ResetProperty,
        QueryPropertyDesignable, QueryPropertyScriptable,
        QueryPropertyStored, QueryPropertyEditable, QueryPropertyUser,
        CreateInstance
    };
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
class QObjectData;
class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~QObject();
    QObjectData *d_ptr; // +0x04
};
class SerialObject : public QObject {
public:
    void hostHeartCheckTemperature();
};

// ADDRESS: FIRMWAREEXE 0x000bd690
// SYMBOL: _Z11pthreadM105Pv
void *pthreadM105(void *arg)
{
    SerialObject *obj = static_cast<SerialObject *>(arg);
    QDebug(QtCriticalMsg) << "../source/serial/SerialObject.cpp" << __FUNCTION__;
    while (true) {
        obj->hostHeartCheckTemperature();
        sleep(1);
    }
}

// ============================================================
// unwindCallback
// ============================================================

struct UnwindState {
    int fd;
    int depth;
};

// ADDRESS: FIRMWAREEXE 0x000cd2e8
// SYMBOL: _ZL14unwindCallbackP15_Unwind_ContextPv
static __attribute__((used)) _Unwind_Reason_Code unwindCallback(_Unwind_Context *context, void *arg)
{
    UnwindState *state = static_cast<UnwindState *>(arg);
    if (state->depth >= 64) {
        return _URC_END_OF_STACK;
    }
    uintptr_t ip = _Unwind_GetIP(context);
    dprintf(state->fd, "  #%-2d  0x%lx\n", state->depth, static_cast<unsigned int>(ip));
    state->depth++;
    return _URC_NO_REASON;
}

// ============================================================
// vpclose (Tool.cpp TU fragment; vpopen writer in its own TU)
// ============================================================

// Stock vpopen file-statics are LOCAL .bss in declaration order:
// _ZL7openmax @0x6a210c (4B), _ZL8childpid @0x6a2110 (pid_t*),
// _ZL5maxfd @0x6a2114 (4B) (.symtab sec26 OBJECT LOCAL 4B each; no
// `vpopen_statics` symbol exists). vpclose reads childpid via the
// 0x6a210c base +4, so keep the three as one extern block; the
// block's asm name is the stock base symbol _ZL7openmax, which
// reproduces stock [base+#4] addressing and 88/88B RELOC
// (separate asm-labelled externs compile 86/88B NEAR_MATCHING).
// openmax is `long` (not `int`) to match its definition TU
// (ff_batch8_app_helpers.cpp `static long openmax`, 4B on ARM32):
// GCC's `long` sysconf assignment/branch shape is what emits the
// stock open_max body; `int` here was a conflicting-TU type for
// the same 4B .bss symbol (size/section unchanged, layout same).
struct VpopenStatics {
    long openmax;
    pid_t *childpid;
    int maxfd;
};
extern VpopenStatics vpopen_statics asm("_ZL7openmax");

// ADDRESS: FIRMWAREEXE 0x0015be60
// SYMBOL: _Z7vpcloseP8_IO_FILE
int vpclose(FILE *fp)
{
    if (vpopen_statics.childpid == 0)
        return -1;
    int fd = fileno(fp);
    pid_t pid = vpopen_statics.childpid[fd];
    if (pid == 0)
        return -1;
    vpopen_statics.childpid[fd] = 0;
    if (fclose(fp) == EOF)
        return -1;
    int stat;
    while (waitpid(pid, &stat, 0) < 0) {
        if (errno != EINTR)
            return -1;
    }
    return stat;
}
