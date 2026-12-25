// Consolidated class TU: two distinct original units, kept in
// one file only because rebrew bindings for these rows live here:
//   Serial  0x000b2dc8-0x000b3720 (ctor, static open(path,flags)
//   @0xb3568 defined below, open())
//   QtLog   0x000cc98c-0x000cccd0
// QtLog/ctor/open() rows -O2 -std=gnu++11 -ffunction-sections (verified in
// rebrew-functions.toml); static open(path,flags) @0xb3568 needs the staged
// Qt include + -DQT_NO_EXCEPTIONS flags (qWarning EINTR loop). Its toml
// row now exists (440B RELOC, Qt -I cflags recorded in
// rebrew-functions.toml), so whole-file test binds it; without Qt -I the
// FF_SERIAL_QT_QDEBUG=0 fallback compiles the EINTR retry without the
// qWarning() call, so the body is shorter than the 440B stock function
// -- do not cite the fallback build as a match.
// Per-VA verify 2026-12-14 (rebrew 6.154.0): rebrew test this file
// --va 0xb3568 --size 440 with row cflags plus Qt -I paths
// (../../build/upstream-libs/qt-4.8.6/include{,/QtCore,/QtGui}) ->
// RELOC-NORMALIZED MATCH 440/440B (30 relocs), --no-promote; without
// Qt -I it is SIZE_MISMATCH (40B stub branch).
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only, at
// -O2 -std=gnu++11 -ffunction-sections; lane-13 re-verified):
// 5 RELOC (1214B) = 4 bound FUNCTION rows here (Serial ctor/open,
// QtLog ctor/shiftFiles) + 1 already-sourceless LIBRARY
// (_ZNSs4_Rep10_M_disposeERKSaIcE.part.0 @0x000325a0; toml note
// reads 'Qt 4.8.6' -- toml-lane retag to libstdc++). 0 new LIBRARY rows:
// Serial/QtLog bodies are first-party FUNCTION, never LIBRARY; the
// remaining weak std helpers from this TU are already recorded.
// VA ranges are non-adjacent distinct classes. Splitting to serial.cpp/qtlog.cpp
// needs `rebrew source rehome` for the 4 VAs; do not hand-edit the toml.
// _ZTV6Serial 0x3d7b80 56B; QtLog canonical in ff_batch9_dtors_extra.cpp/ff_batch9_utils_app.cpp.
// Consolidation re-verified 2026-12-13: QtLog openLog/closeLog/getFileSize
// (0x000ccc10/0x000ccc60/0x000ccc80, bound in ff_batch9_utils_app.cpp) form
// one contiguous original TU with ctor/shiftFiles here (0x000cc98c+396=
// ~QtLog 0x000ccb18, +248=openLog, +78=closeLog, +30=getFileSize, +78=
// shiftFiles) and match byte-identically under this TU's -ffunction-sections
// cflags (per-VA rebrew test), but `source rehome` refuses C++ method names
// and `source binding rebind` refuses .cpp targets (see
// ff_batch8_singletons.cpp header), so keep bindings split; do not
// duplicate bodies (anchor conflict).
// Consolidation re-verified 2026-12-14 (rebrew 6.154.0): `source
// rehome <VA>=<this-file>` still refuses qualified C++ names
// (Serial::Serial) and bare :NAME corrupts name/symbol; `source
// binding rebind` still refuses .cpp targets. Cross-file merge
// into serial.cpp/qtlog.cpp therefore remains blocked; this
// file stays the single binding home for its 4 VAs, VA-ordered.
// Live recheck 2026-12-14 (rebrew 6.154.0, --dry-run): rehome to
// self still errors "does not define Serial::Serial" (moc09 twin:
// "does not define License::qt_static_metacall"); anchored VAs
// stay strictly VA-ordered, flags uniform -O2 -std=gnu++11
// -ffunction-sections. No body move.
// Consolidation recheck 2026-12-15 (rebrew 6.154.0): planner
// (cpp_elf_import.py consolidate) maps Serial.cpp->serial.cpp
// (13 matched, 5 bound here, -O2) and QtLog.cpp->qtlog.cpp
// (6 matched, 2 bound here, -O2); rehome for 0xb2dc8 to this file
// (bare and :_ZN6SerialC2ERKSsS1_S1_) still errors "does not
// define Serial::Serial"/"_ZN6SerialC2ERKSsS1_S1_", and the
// destinations serial.cpp/qtlog.cpp are not writable here, so
// no split; 7 anchors VA-ordered, per-file test 7 RELOC.
// Lane-13 recheck 2026-12-15 (rebrew 6.154.0): planner unchanged
// (Serial.cpp->serial.cpp 13 matched/12 movable all -O2,
// QtLog.cpp->qtlog.cpp 6/6 all -O2, no conflict); live rehome
// 0xb2dc8 to this file still errors "does not define
// Serial::Serial" and destinations serial.cpp/qtlog.cpp stay
// outside this lane's writable scope, so bodies stay grouped
// by class (Serial 0xb2dc8..0xb3720, QtLog 0xcc98c..0xcccd0)
// VA-ordered here. Per-file test: 7 RELOC, unchanged.
// Hygiene recheck 2026-12-15 (rebrew 6.154.0, --dry-run): per-file
// test still 7 RELOC (Serial ctor/read/write/open(path)/open,
// QtLog ctor/shiftFiles), superseding the stale "4 VAs" counts
// above; no body/binding change.
// LIBRARY audit 2026-12-15 (lane-9, rebrew 6.154.0, --dry-run):
// match-lib (-O2 -std=gnu++11 -ffunction-sections) 5 RELOC (1214B)
// = 4 bound FUNCTION rows + _ZNSs4_Rep10_M_dispose.part.0
// @0x000325a0 LIBRARY (toml note reads 'Qt 4.8.6', not
// 'libstdc++ (GCC 4.9.4)' as written above -- toml-lane fix).
// Per-file test 7 RELOC unchanged; no new LIBRARY row.
// Consolidation recheck 2026-12-15 (lane-9, rebrew 6.154.0):
// planner (filtered Serial/QtLog): Serial.cpp->serial.cpp
// 13 matched/12 movable/1 home, QtLog.cpp->qtlog.cpp 6/6/0,
// all -O2, 0 conflicts, 0 duplicate VAs; this file listed
// conflict-free emptied only if every movable VA rehomes.
// Live rehome probes (--dry-run, bare VA and :NAME forms) still
// error "does not define Serial::Serial" and Serial::open(path)
// row lacks canonical name/file, so toml rebinding stays blocked;
// destinations serial.cpp/qtlog.cpp + sibling holders are outside
// writable scope. Bodies stay grouped by class (Serial
// 0xb2dc8..0xb3720, QtLog 0xcc98c..0xcccd0) VA-ordered; 7 anchors,
// per-file test 7 RELOC, zero inline asm. No VA/body moved.
// Consolidation recheck 2026-12-15 (lane-9b, rebrew 6.154.0):
// live self-rehome probes (--dry-run) 0xb2dc8/0xcc98c to this
// file still error "does not define Serial::Serial"/"QtLog::QtLog"
// (and mangled-name form likewise); serial.cpp/qtlog.cpp
// destinations + toml stay outside writable scope. TU-coverage:
// Serial.cpp 10/20, QtLog.cpp 6/9 (distinct STT_FILEs, -O2).
// Bodies stay class-grouped VA-ordered here; 7 anchors, 7 RELOC.
#ifndef QT_NO_EXCEPTIONS
#define QT_NO_EXCEPTIONS 1
#endif
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string>
#include <cerrno>

// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as moc_serial_object.cpp/ff_batch9_moc10.cpp);
// stub fallback below preserves RELOC matches under the default
// no-Qt cflags recorded in rebrew-functions.toml (-ffunction-sections
// rows). Real Q_OBJECT declares metaObject/qt_metacast/qt_metacall
// in stock slot order on QObject, so stub signatures match.
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>) && __has_include(<QtCore/QString>) && __has_include(<QtCore/QDebug>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QDebug>
#define FF_SERIAL_QT_QDEBUG 1
#else
#define FF_SERIAL_QT_QDEBUG 0
struct QMetaObject {
    // Stock Qt 4.8.6 QMetaObject is 16B (.symtab: every
    // _ZN<Class>16staticMetaObjectE OBJECT 16 .rodata, e.g.
    // _ZN6Serial16staticMetaObjectE @0x3d7ae8 = {superdata
    // _ZN7QObject16staticMetaObjectE @0x6a14b8, stringdata
    // _ZL25qt_meta_stringdata_Serial @0x3d7af8, data
    // _ZL19qt_meta_data_Serial @0x3d7b1c, extradata
    // _ZN6Serial25staticMetaObjectExtraDataE @0x3d7bb8}); cf.
    // moc_metacast.cpp / ff_batch9_utils_app.cpp. Empty stub
    // typed staticMetaObject as 1B.
    const QMetaObject *superdata;   // +0x00
    const char *stringdata;         // +0x04
    const uint32_t *data;           // +0x08
    const void *extradata;          // +0x0c (qobjectdefs.h private struct d)
    // Qt 4.8.6 qobjectdefs.h QMetaObject::Call enumerators in order
    // (moc02/moc03/moc10/moc_serial_object stubs; was
    // InvokeMetaMethod-only here, same truncation fixed in moc09).
    enum Call {
        InvokeMetaMethod = 0,
        ReadProperty,
        WriteProperty,
        ResetProperty,
        QueryPropertyDesignable,
        QueryPropertyScriptable,
        QueryPropertyStored,
        QueryPropertyEditable,
        QueryPropertyUser,
        CreateInstance
    };
};

class QEvent;
class QTimerEvent;
class QChildEvent;

// Real Qt 4.8.6 QString: single Data* d (4B ARM32, qstring.h);
// needed for Serial::sig_bedMesh(QString) decl below (moc_serial_object
// canonical stub). Full Data per moc_serial_object.cpp/moc_metacast.cpp
// (sizeof(Data)==20 matches _ZN7QString11shared_nullE OBJECT 20
// .bss @0x6a1598); was incomplete struct Data;. Declared-only here;
// no QString object is touched in this TU, so codegen is unchanged.
class QString {
public:
    struct Data {
        int ref;
        int alloc, size;
        unsigned short *data;
        unsigned short clean : 1;
        unsigned short simpletext : 1;
        unsigned short righttoleft : 1;
        unsigned short asciiCache : 1;
        unsigned short capacity : 1;
        unsigned short reserved : 11;
        unsigned short array[1]; // Qt 4.8.6 qstring.h Data tail
    };
    Data *d; // +0x00
    QString(const QString &);
    ~QString();
};

class QObject {
public:
    // Slot order per _ZTV6Serial (0x3d7b80, 56B; cf. _ZTV11PolarClient
    // in polar_flash_client.cpp): metaObject, qt_metacast,
    // qt_metacall, D1, D0, then inherited QObject slots event,
    // eventFilter, timerEvent, childEvent, customEvent,
    // connectNotify, disconnectNotify -- without them the stub
    // emitted a 28B Serial vtable instead of the stock 56B.
    // vptr (+0x00) + d_ptr (+0x04) keep m_fd at +0x08 below.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    virtual bool event(QEvent *);
    virtual bool eventFilter(QObject *, QEvent *);
    virtual void timerEvent(QTimerEvent *);
    virtual void childEvent(QChildEvent *);
    virtual void customEvent(QEvent *);
    virtual void connectNotify(const char *);
    virtual void disconnectNotify(const char *);
    // Real Qt 4.8.6 QObject: QScopedPointer<QObjectData> d_ptr +0x04
    // (qobject.h; 4B ptr-sized wrapper, same offset/size as the
    // former void* spelling; moc_serial_object/moc10 canonical).
    // Declared-only: QObject ctor is undefined here, so no d_ptr
    // init is emitted in this TU; Serial m_fd stays at +0x08.
    struct QObjectData;
    struct QScopedPointer { QObjectData *d; };
    QScopedPointer d_ptr; // +0x04
    QObject(QObject *parent = 0);
};
#endif

// Canonical Serial layout, cross-checked across TUs (offsets unchanged):
//   +0x08 m_fd        ff_batch7_controllers.cpp / ff_batch8_app_helpers.cpp Serial::close
//   +0x0c..0x17 strs  ctor params (dev, s2, s3); ff_batch9_dtors_extra.cpp s0/s1/s2
//   +0x18 m_oldTermios 60B, restored by Serial::close (ff_batch8_app_helpers.cpp)
//   +0x54 m_newTermios 60B, programmed by Serial::open below
//   +0x90 m_buf       char[] buffer (new char[] here, delete[] in ~Serial TU)
//   +0x94 m_bufSize   init 4096 below
//   +0x98 m_bufPos    consumed offset into m_buf: Serial::recv
//                     @0xb41f0 ldr/str [r4,#0x98] (advance by consumed
//                     string length @0xb42fa, reset with m_bufLen on
//                     wrap @0xb4260); ctor zero @0xb2e14
//   +0x9c m_bufLen    buffered length: recv ldr [r4,#0x9c]
//                     @0xb424c/@0xb428c, read(fd,m_buf+m_bufLen,
//                     m_bufSize-m_bufLen) @0xb4294, store after read
//                     @0xb42b8; ctor zero @0xb2e18
//   +0xa0 m_fdSet0    recvLine @0xb3844: add.w sb,r0,#0xa0 then
//                     ldm sb,{r0,r1}/stm.w @0xb38b4 copies this pair
//                     as its local fd_set; init 5 in ctor @0xb2e40
//   +0xa4 m_fdSet1    second word of that pair; ctor zero @0xb2e44
//   +0xa8 m_shutDown  flashforge_ui.cpp Serial::setShutDown(bool): m_shutDown = flag
// Names above are role-evidenced (recv/recvLine asm), not guessed
// original identifiers.
// GCC 4.9.4 pools __func__ string addresses (ldr [pc]) for
// qWarning() users once an anchor __func__ array exists in the TU;
// without it the first pooled user materializes via movw/movt and
// misses stock by one pool word (see ff_batch10_camera.cpp).
static const char *__attribute__((used)) s_serial_rodata_anchor_fn() { return __func__; }

class Serial : public QObject {
public:
    // Stock SMO _ZN6Serial16staticMetaObjectE @0x3d7ae8 (16B .rodata
    // sec15 OBJECT GLOBAL): {super _ZN7QObject16staticMetaObjectE
    // @0x6a14b8 (16B .bss sec26), stringdata
    // _ZL25qt_meta_stringdata_Serial @0x3d7af8 (34B LOCAL),
    // data _ZL19qt_meta_data_Serial @0x3d7b1c (80B LOCAL: header
    // word4 methodCount=1, word5 methodsOffset=14, word13
    // signalCount=1; sole method flags 0x05 signal,
    // `sig_bedMesh(QString)` at meta word14 name offset 12; `msg`
    // at stringdata offset 8 is that record's tag string, word15),
    // extradata _ZN6Serial25staticMetaObjectExtraDataE @0x3d7bb8
    // (8B GLOBAL HIDDEN .rodata: {0, qt_static_metacall @0x268cc8},
    // word1 thumb 0x268cc9 per .rodata dump). _ZTI6Serial @0x3d7b74
    // (12B __si_class_type_info, name _ZTS6Serial @0x3d7b6c 8B)
    // base _ZTI7QObject @0x6a14d8 (8B .bss sec26, TI word2 dump);
    // _ZTV6Serial @0x3d7b80 (56B:
    // offset-to-top 0, _ZTI, D1/D0, then 7 inherited QObject slots
    // -- metaObject/qt_metacast/qt_metacall are slots 0-2 before
    // the dtors in the address-point layout). Decl only here
    // (ctor TU, cf. moc_meta_object.cpp metaObject()): definition
    // owned by moc TU.
    static const QMetaObject staticMetaObject;
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall} sec15 @0x3d7bb8 GLOBAL HIDDEN (SMO word3); cf. include/classes/Serial.h
    int m_fd;                    // +0x08
    std::string m_dev;           // +0x0c
    std::string m_s2;            // +0x10
    std::string m_s3;            // +0x14
    struct termios m_oldTermios; // +0x18 (60B)
    struct termios m_newTermios; // +0x54 (60B)
    char *m_buf;                 // +0x90
    int m_bufSize;               // +0x94
    int m_bufPos;                // +0x98 (recv consumed offset, see header)
    int m_bufLen;                // +0x9c (recv buffered length)
    int m_fdSet0;                // +0xa0 (recvLine fd_set word 0, init 5)
    int m_fdSet1;                // +0xa4 (recvLine fd_set word 1)
    int m_shutDown;              // +0xa8

    Serial(const std::string &dev, const std::string &s2, const std::string &s3);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~Serial();
    // _ZN6Serial4openEPKci (0xb3568, 440B, .text): static overload
    // (path, flags) with no `this` -- entry r0=path preserved in r8,
    // r1=flags|O_CLOEXEC -> ::open(path, flags|O_CLOEXEC, 0x777) EINTR
    // loop, qWarning() << fn << "IOBase: open interrupted, open
    // again" (strings @0x3a720c/@0x3a729c; sibling static close(int)
    // @0xb2ed0 in ff_batch9_dtors_extra.cpp).
    static int open(const char *path, int flags);
    int open();
    // _ZN6Serial4readEiPvj (0xb31e8, 448B) / _ZN6Serial5writeEiPKvj
    // (0xb33a8, 448B): static ::read/::write wrappers, EINTR retry
    // with qWarning() << fn << "IOBase: <op> interrupted, <op> again"
    // (strings @0x3a71fc/@0x3a724c read, @0x3a7208/@0x3a7274 write).
    static ssize_t read(int fd, void *buf, size_t count);
    static ssize_t write(int fd, const void *buf, size_t count);
    // Sole Qt4 signal per SMO above (signalCount=1, method flags
    // 0x05): _ZN6Serial11sig_bedMeshE7QString @0x00268d44 (30B),
    // definition owned by moc_ui_signals.cpp. Declared-only here
    // (non-virtual signal adds no vtable slot/member), so ctor/open
    // codegen is unchanged; was documented in SMO note but undeclared.
    void sig_bedMesh(QString _t1);
};

// ADDRESS: FIRMWAREEXE 0x000b2dc8
// SYMBOL: _ZN6SerialC2ERKSsS1_S1_
Serial::Serial(const std::string &dev, const std::string &s2, const std::string &s3)
    : QObject(0), m_fd(-1), m_dev(dev), m_s2(s2), m_s3(s3)
{
    m_buf = 0;
    m_bufSize = 4096;
    m_bufPos = 0;
    m_bufLen = 0;
    memset(&m_oldTermios, 0, sizeof(m_oldTermios));
    memset(&m_newTermios, 0, sizeof(m_newTermios));
    m_buf = new char[m_bufSize];
    m_fdSet0 = 5;
    m_fdSet1 = 0;
}

// ADDRESS: FIRMWAREEXE 0x000b31e8
// SYMBOL: _ZN6Serial4readEiPvj
ssize_t Serial::read(int fd, void *buf, size_t count)
{
#if FF_SERIAL_QT_QDEBUG
    static const char fn[] = "read";
#endif
    while (1) {
        ssize_t ret = ::read(fd, buf, count);
        if (ret >= 0 || errno != EINTR) {
            return ret;
        }
#if FF_SERIAL_QT_QDEBUG
        qWarning() << fn << "IOBase: read interrupted, read again";
#endif
    }
}

// ADDRESS: FIRMWAREEXE 0x000b33a8
// SYMBOL: _ZN6Serial5writeEiPKvj
ssize_t Serial::write(int fd, const void *buf, size_t count)
{
#if FF_SERIAL_QT_QDEBUG
    static const char fn[] = "write";
#endif
    while (1) {
        ssize_t ret = ::write(fd, buf, count);
        if (ret >= 0 || errno != EINTR) {
            return ret;
        }
#if FF_SERIAL_QT_QDEBUG
        qWarning() << fn << "IOBase: write interrupted, write again";
#endif
    }
}

// ADDRESS: FIRMWAREEXE 0x000b3568
// SYMBOL: _ZN6Serial4openEPKci
int Serial::open(const char *path, int flags)
{
#if FF_SERIAL_QT_QDEBUG
    static const char fn[] = "open";
#endif
    while (1) {
        int ret = ::open(path, flags | O_CLOEXEC, 0x777);
        if (ret >= 0 || errno != EINTR) {
            return ret;
        }
#if FF_SERIAL_QT_QDEBUG
        qWarning() << fn << "IOBase: open interrupted, open again";
#endif
    }
}

// ADDRESS: FIRMWAREEXE 0x000b3720
// SYMBOL: _ZN6Serial4openEv
int Serial::open()
{
    if (m_fd >= 0) {
        puts("Serial: device already opened");
        return 0;
    }
    int fd = open(m_dev.c_str(), O_RDWR);
    if (fd < 0) {
        printf("Serial: serial (%s) open fail, %s\n", m_dev.c_str(), strerror(errno));
        return -errno;
    }
    if (tcgetattr(fd, &m_oldTermios) < 0) {
        printf("Serial: tcgetattr error, %s\n", strerror(errno));
        return -errno;
    }
    m_newTermios = m_oldTermios;
    m_newTermios.c_oflag &= ~ONLCR;
    m_newTermios.c_iflag &= ~ICRNL;
    m_newTermios.c_lflag &= ~(ICANON | ECHO);
    m_newTermios.c_cc[VMIN] = 0;
    m_newTermios.c_cc[VTIME] = 0;
    cfsetispeed(&m_newTermios, B230400);
    cfsetospeed(&m_newTermios, B230400);
    if (tcsetattr(fd, TCSANOW, &m_newTermios) < 0) {
        printf("Serial: tcsetattr error, %s\n", strerror(errno));
        return -errno;
    }
    m_fd = fd;
    return 0;
}

// ============================================================
// QtLog (0x000cc98c-0x000cccd0) - distinct class from Serial above,
// separate original TU (non-adjacent VA), same -O2 flags.
// ============================================================

// Canonical QtLog layout, identical in ff_batch9_dtors_extra.cpp (~QtLog)
// and ff_batch9_utils_app.cpp (openLog/closeLog/getFileSize) — m_dir/m_name
// are the ctor dir/name params (_ZN5QtLogC2EPKcS1_ii below), m_path =
// dir + "/" + name below.
// Static-member evidence (.symtab): _ZN5QtLog7logTypeE OBJECT GLOBAL
// sec 25 (.data) 4B @0x6a0550, .data initial word 2 (QtCriticalMsg;
// `QtMsgType QtLog::logType = QtCriticalMsg` below restates it), TU
// anchor _GLOBAL__sub_I__ZN5QtLog7logTypeE @0x361d0 (80B .text
// sec13, thumb VA 0x361d1; this ctor TU). Sole
// stock reader onShowMsg @0x3b20c: ldr [0x6a0550]; cmp r0,r3; blt
// return — i.e. QtMsgType threshold (msg type < logType drops).
// Declared+defined here (ctor TU); sibling QtLog projections omit it.
// Real Qt headers (qglobal.h) already define QtMsgType with identical
// enumerators plus QtSystemMsg==QtCriticalMsg; guard the stub copy so
// the __has_include branch above compiles (stub path unchanged).
#ifndef QT_VERSION
enum QtMsgType {
    QtDebugMsg = 0,
    QtWarningMsg = 1,
    QtCriticalMsg = 2,
    QtFatalMsg = 3
};
#endif

class QtLog {
public:
    static QtMsgType logType;
    std::string m_dir;   // +0x00
    std::string m_name;  // +0x04
    int m_maxSize;       // +0x08
    int m_maxFiles;      // +0x0c
    int m_fd;            // +0x10
    std::string m_path;  // +0x14

    QtLog(const char *dir, const char *name, int maxSize, int maxFiles);
    int shiftFiles();
    int openLog();
    int closeLog();
    int getFileSize();
};

QtMsgType QtLog::logType = QtCriticalMsg;

// ADDRESS: FIRMWAREEXE 0x000cc98c
// SYMBOL: _ZN5QtLogC2EPKcS1_ii
QtLog::QtLog(const char *dir, const char *name, int maxSize, int maxFiles)
    : m_dir(dir), m_name(name), m_maxSize(maxSize), m_maxFiles(maxFiles), m_fd(-1)
{
    m_path = m_dir + "/" + m_name;
}

// ADDRESS: FIRMWAREEXE 0x000cccd0
// SYMBOL: _ZN5QtLog10shiftFilesEv
int QtLog::shiftFiles()
{
    char oldName[256];
    char newName[256];
    for (int i = m_maxFiles; i > 0; --i) {
        snprintf(oldName, 256, "%s.%d", m_path.c_str(), i);
        if (access(oldName, F_OK) != 0)
            continue;
        if (i == m_maxFiles) {
            if (unlink(oldName) < 0) {
                fprintf(stderr, "unlink file failed: %s\n", strerror(errno));
                return -errno;
            }
        } else {
            snprintf(newName, 256, "%s.%d", m_path.c_str(), i + 1);
            if (rename(oldName, newName) < 0) {
                fprintf(stderr, "rename file %s failed: %s\n", m_path.c_str(), strerror(errno));
                return -errno;
            }
        }
    }
    if (m_fd >= 0) {
        close(m_fd);
        m_fd = -1;
    }
    snprintf(newName, 256, "%s.1", m_path.c_str());
    if (rename(m_path.c_str(), newName) >= 0)
        return 0;
    fprintf(stderr, "rename file %s failed: %s\n", m_path.c_str(), strerror(errno));
    return -errno;
}

