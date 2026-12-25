#define QT_NO_EXCEPTIONS 1
#if defined(__has_include) && __has_include(<QtCore/QDebug>)
#define FF_HAVE_REAL_QT 1
#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#else
#define FF_HAVE_REAL_QT 0
#endif
#include <stdint.h>
#include <stddef.h>
#include <unistd.h>
#include <string>
#include <termios.h>
#include <time.h>
#include <vector>
#include <pthread.h>
#include <cerrno>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// OrcaMulticast sockopt bodies below emit qCritical() chains
// ("../source/httplib/orcaMulticast.cpp", function, message,
// strerror(errno)): real Qt 4.8.6 headers (QT_NO_EXCEPTIONS,
// stock qdebug.h try/catch compiled out) at top; the stub
// QMetaObject/QObject below (needed for the D1Ev/moc bodies)
// is guarded by QOBJECT_H so the Qt build uses real QObject.
// All 12 rows carry -O2 -std=gnu++11 + Qt -I per
// rebrew-functions.toml (rebrew compiles per-VA; see flag split
// below for the sole -ffunction-sections row). Only 5 are
// toml-bound (file=/kind=FUNCTION); the other 7 are size/cflags-only
// rows pending `rebrew source register` backfill (never
// library-attributed: first-party Serial/OrcaMulticast bodies;
// register emits kind="FUNCTION" but demangled placeholder symbols
// like `_Serial::close` -- not the mangled _ZN6Serial5closeEi -- so
// backfill needs a symbol correction after register).
// TU layout (consolidated): Serial::close(int) 0x000b2ed0 plus
// D1Ev owning-destructor cluster
// 0x000b30c8..0x000ccb18 (Serial/QtLog), 0x0015a3a8..0x0015aac0
// (ffupserver CheckParam/DownloadParam), 0x0020ffd4..0x00216920
// OrcaMulticast (dtor + 5 sockopt accessors, stock VA order;
// setBindStatus 0x00210118 / setConnectMode 0x0021032c are
// single-homed in ff_batch7_net.cpp -- byte-identical duplicate
// definitions of both setters formerly here were removed so each
// VA has exactly one ADDRESS definition tree-wide), plus the
// moc_GlobalDomainManager.cpp qt_static_metacall
// 0x00270040 (VA-adjacent to HttpCmdManager qt_metacall 0x00270000
// in moc_metacall.cpp). Flag split per rebrew-functions.toml
// verification cflags: 11 rows are -O2 -std=gnu++11 + Qt -I (no
// -ffunction-sections), incl. Serial::close(int) 0x000b2ed0;
// 0x00270040 alone adds -ffunction-sections.
// Bodies in strict stock VA order (0x000b2ed0..0x00270040, no
// inversions). GDM qt_static stays here: its toml row
// (0x00270040, -O2 -std=gnu++11 -ffunction-sections + Qt -I) has no
// file=/name= binding (rebrew source rehome: no function row), so it
// cannot be rehomed by VA, and moc_metacall.cpp rows are plain -O2
// (flag-incompatible). Verified: rebrew test --no-promote here 12/12
// RELOC, and ff_batch7_net.cpp 29/29 (28 RELOC + 1 EXACT) incl.
// both setters.
// See ff_batch10_net_cloud.cpp header. Do not merge -O0 TUs.
// Qt linkage note: with real Qt headers this TU references
// QObject::metaObject() const (_ZNK7QObject10metaObjectEv), which
// has no defined symbol in firmwareExe (stock defines only
// _ZTI7QObject @0x6a14d8 for QObject; metaObject is a DT_NEEDED
// libQtCore.so.4 import). RELOC compare masks reloc targets, so
// the reference verifies byte-wise; do not define it here.
// Consolidation plan (cpp_elf_import.py consolidate, read-only,
// 2026-12-13): Serial.cpp -> serial.cpp movable here: 0xb2ed0 (close),
// 0xb30c8 (D1); companions in ff_batch10_serial_qtlog.cpp (5),
// ff_batch7_controllers.cpp (2), ff_batch8_app_helpers.cpp (2),
// flashforge_ui.cpp (1), ff_batch7_dtors.cpp (1) -- all -O2, cflags
// variants differ only in -std=gnu++11/-ffunction-sections (pick one
// canonical set per VA at rehome time). moc_Serial.cpp already home
// in moc_serial.cpp (0 movable). Actual move needs rebrew source
// rehome 0x000b2ed0/0x000b30c8 into new serial.cpp plus body move --
// blocked here because destination and rebrew-functions.toml are
// outside this lane writable scope.
// TU boundary (consolidation review): cohesive D1Ev owning-dtor TU
// (5 toml file= rows + 7 ADDRESS-only rows verified below; flags per
// split above, VA order per comment above). Original STT_FILE
// provenance (tu-coverage.txt): Serial.cpp 0xb2ed0/0xb30c8, QtLog.cpp
// 0xccb18, UpdateManager.cpp 0x15a3a8/0x15aac0 (ffupserver::*Param
// dtors), orcaMulticast.cpp 0x20ffd4-0x216920, moc_GlobalDomainManager.cpp
// 0x270040. Split needs toml source-bound rebind (rebrew tooling,
// never hand-edit toml) plus rehome. Sections:
// Serial/QtLog, ffupserver CheckParam/DownloadParam, OrcaMulticast,
// GlobalDomainManager qt_static_metacall. Do not split per-class or
// merge -O0 SDK TUs; cross-file rehome needs rebrew source rehome
// (toml write for the 7 unbound rows plus destination TUs;
// companions in ff_batch10_serial_qtlog.cpp are
// -ffunction-sections, in ff_batch8_structs.cpp are -O0, in
// ff_batch7_*.cpp plain -O2 -- flag-incompatible with the
// -std=gnu++11 + Qt -I group here).
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero LIBRARY rows bound here (5 file= FUNCTION rows + 7 size/cflags-only rows, all first-party Serial/QtLog/ffupserver/OrcaMulticast/GlobalDomainManager bodies, never LIBRARY);
// toolchain-archive probes (libstdc++.a 5/170B already LIBRARY,
// libc_nonshared.a 5/96B untomled, libgcc.a 0; upstream source-dir
// dry-runs zlib 29/-O3, libqrencode 32/-O2, librtmp 56/-O2,
// paho-mqtt-c 156/-O3 -fPIC -- all already LIBRARY) touch none of
// this TU's VAs. Do not hand-edit toml.
#if !FF_HAVE_REAL_QT
struct QMetaObject {
    // Qt 4.8.6 QMetaObject is 16B in stock (every
    // _ZN<Class>16staticMetaObjectE in firmwareExe .symtab is OBJECT
    // 16 .rodata: superdata, stringdata, data, extraData). Canonical
    // stub per moc_metacall.cpp / moc_serial_object.cpp; an empty
    // stub would type staticMetaObject as 1B and misstate its size.
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extraData;
    // Full Qt 4.8.6 qobjectdefs.h Call order (10 values, upstream
    // third_party/qt qobjectdefs.h:458 CreateInstance last); prior
    // 9-value stub truncated CreateInstance (value 9). Only
    // InvokeMetaMethod is compared by bodies below, so completing
    // the enum is codegen-neutral (verified by rebrew test).
    enum Call { InvokeMetaMethod = 0, ReadProperty = 1, WriteProperty = 2,
                ResetProperty = 3, QueryPropertyDesignable = 4,
                QueryPropertyScriptable = 5, QueryPropertyStored = 6,
                QueryPropertyEditable = 7, QueryPropertyUser = 8,
                CreateInstance = 9 };
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};

class QEvent;
class QTimerEvent;
class QChildEvent;
class QObject {
public:
    // Real QObject slot order (ff_batch10_serial_qtlog.cpp /
    // mqtt_update_mgr.cpp): metaObject, qt_metacast, qt_metacall,
    // D1, D0, then event/eventFilter/timerEvent/childEvent/
    // customEvent/connectNotify/disconnectNotify on _ZTV6Serial
    // and _ZTV19GlobalDomainManager (both OBJECT 56 .rodata in
    // firmwareExe .symtab: 2 header words + 12 slots; slots 5-11
    // are the QObject UND dynsyms _ZN7QObject5eventEP6QEvent,
    // 12eventFilterEPS_P6QEvent, 10timerEventEP11QTimerEvent,
    // 10childEventEP11QChildEvent, 11customEventEP6QEvent,
    // 13connectNotifyEPKc, 16disconnectNotifyEPKc). Spelling all
    // slots makes this TU emit the full 56B vtables instead of a
    // truncated 28B stub vtable; bodies here dispatch none of
    // slots 5-11. vptr (+0x00) + d_ptr (+0x04) put Serial::m_fd
    // at +0x08.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    virtual bool event(QEvent *);
    virtual bool eventFilter(QObject *, QEvent *);
    virtual void timerEvent(QTimerEvent *);
    virtual void childEvent(QChildEvent *);
    virtual void customEvent(QEvent *);
    virtual void connectNotify(const char *);
    virtual void disconnectNotify(const char *);
    void *d_ptr;
};
#endif
// Canonical Serial layout per ff_batch10_serial_qtlog.cpp (ctor
// Serial(dev,s2,s3)): m_fd +0x08, m_dev/m_s2/m_s3 +0x0c/+0x10/+0x14,
// m_oldTermios/m_newTermios 60B each +0x18/+0x54, m_buf +0x90.
// Full tail (+0x94..+0xa8) named per ff_batch10_serial_qtlog.cpp
// header evidence (recv/recvLine asm: m_bufSize init 4096, m_bufPos
// +0x98, m_bufLen +0x9c, fd_set pair +0xa0/+0xa4 init 5/0, m_shutDown
// +0xa8); ~Serial/m_buf here do not touch the tail, so spelling it
// documents sizeof (0xac) with no codegen change.
class Serial : public QObject {
public:
    // Stock SMO _ZN6Serial16staticMetaObjectE @0x3d7ae8 16B .rodata
    // {super _ZN7QObject16staticMetaObjectE @0x6a14b8, stringdata
    // _ZL25qt_meta_stringdata_Serial @0x3d7af8 34B, data
    // _ZL19qt_meta_data_Serial @0x3d7b1c 80B (rev6, 1 method,
    // signalCount=1: sig_bedMesh(QString) idx0 flags 0x05),
    // extra _ZN6Serial25staticMetaObjectExtraDataE @0x3d7bb8 8B
    // {0,0x268cc9}}; canonical ff_batch10_serial_qtlog.cpp /
    // include/classes/Serial.h. Decl-only; no body here touches it.
    static const QMetaObject staticMetaObject;
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    int m_fd;                    // +0x08
    std::string m_dev;           // +0x0c
    std::string m_s2;            // +0x10
    std::string m_s3;            // +0x14
    struct termios m_oldTermios; // +0x18 (60B)
    struct termios m_newTermios; // +0x54 (60B)
    char *m_buf;                 // +0x90
    int m_bufSize;               // +0x94 (ctor init 4096)
    int m_bufPos;                // +0x98 (recv consumed offset)
    int m_bufLen;                // +0x9c (recv buffered length)
    int m_fdSet0;                // +0xa0 (fd_set word 0, init 5)
    int m_fdSet1;                // +0xa4 (fd_set word 1)
    int m_shutDown;              // +0xa8

    Serial(const std::string &dev, const std::string &s2, const std::string &s3);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~Serial();
    // Static per canonical ff_batch10_serial_qtlog.cpp (asm
    // r0=path, no `this` @0xb3568); decl-only here.
    static int open(const char *path, int flags);
    int open();
    int close();
    static int close(int fd);
    int reopen();
    void tcflush();
    std::string errmsg();
    void setShutDown(bool flag);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a); // @0x00268cc8 (124B)
    void sig_bedMesh(QString _t1); // sole Qt4 signal, canonical ff_batch10_serial_qtlog.cpp
};

// ADDRESS: FIRMWAREEXE 0x000b2ed0
// SYMBOL: _ZN6Serial5closeEi
int Serial::close(int fd)
{
    while (1) {
        int ret = ::close(fd);
        if (ret >= 0 || errno != EINTR) {
            return ret;
        }
        qWarning() << "close" << "IOBase: close interrupted, close again";
    }
}

// ADDRESS: FIRMWAREEXE 0x000b30c8
// SYMBOL: _ZN6SerialD1Ev
Serial::~Serial()
{
    if (m_buf) {
        delete m_buf; // stock calls _ZdlPv although the ctor allocates with new[]
    }
    close();
}

class QtLog {
public:
    // Layout per ctor TU ff_batch10_serial_qtlog.cpp (QtLog(dir,name,maxSize,maxFiles)):
    // +0x00/+0x04 dir/name strings, +0x08 maxSize, +0x0c maxFiles, +0x10 fd, +0x14 path.
    std::string m_dir;    // +0x00
    std::string m_name;   // +0x04
    int m_maxSize;        // +0x08
    int m_maxFiles;       // +0x0c
    int m_fd;             // +0x10
    std::string m_path;   // +0x14

    ~QtLog();
};

// QtLog dtor (openLog/closeLog/getFileSize in ff_batch9_utils_app.cpp).
// ADDRESS: FIRMWAREEXE 0x000ccb18
// SYMBOL: _ZN5QtLogD1Ev
QtLog::~QtLog()
{
    if (m_fd >= 0) {
        close(m_fd);
    }
}

namespace ffupserver {

// Canonical layouts per ff_batch10_o0_sdk2.cpp / ff_batch8_structs.cpp
// (CheckParam ctor/operator=, getCheckParamJson JSON keys).
enum PackageType {
    PKG_KERNEL = 0,
    PKG_CONTROL = 1,
    PKG_LIBRARY = 2,
    PKG_SOFTWARE = 3
};

struct PkgVersionInfo {
    PackageType type; // +0x00
    int major;        // +0x04
    int minor;        // +0x08
    int patch;        // +0x0c
    int appId;        // +0x10
    int platform;     // +0x14
    time_t buildTime; // +0x18 (28B total -> ends +0x30 from CheckParam+0x14)
};

struct CheckParam {
    std::string sn;                       // +0x00
    std::string vid;                      // +0x04
    std::string pid;                      // +0x08
    std::string name;                     // +0x0c
    std::string oemName;                  // +0x10
    PkgVersionInfo hardwareVersion;       // +0x14 (28B -> ends 0x30)
    std::vector<PkgVersionInfo> versions; // +0x30

    ~CheckParam();
};

// ADDRESS: FIRMWAREEXE 0x0015a3a8
// SYMBOL: _ZN10ffupserver10CheckParamD1Ev
ffupserver::CheckParam::~CheckParam() {}

// PkgDownloadInfo dtor is bound in ff_batch9_struct_dtors.cpp; implicit
// here keeps DownloadParam::~DownloadParam codegen as matched.
struct PkgDownloadInfo {
    PackageType type;   // +0x00
    std::string ver;    // +0x04
    std::string url;    // +0x08
    std::string savePath; // +0x0c
};

struct DownloadParam {
    std::string vid;                   // +0x00
    std::string pid;                   // +0x04
    std::string sessionId;             // +0x08
    std::vector<PkgDownloadInfo> pkgs; // +0x0c

    ~DownloadParam();
};

// ADDRESS: FIRMWAREEXE 0x0015aac0
// SYMBOL: _ZN10ffupserver13DownloadParamD1Ev
ffupserver::DownloadParam::~DownloadParam() {}

} // namespace ffupserver

namespace ffsdk {
class Mutex {
public:
    // Canonical ffsdk::Mutex (ffsdk.cpp:242, ff_batch7_controllers.cpp:78):
    // single pthread_mutex_t member, 0x18B on ARM32. Typed here (was
    // uint8_t[0x18]) so OrcaMulticast's layout reads as the evidenced
    // type; sizeof/offset unchanged, dtor codegen unchanged.
    pthread_mutex_t m_mutex; // +0x00 (0x18 -> ends +0x18)
    ~Mutex();
};

// ffsdk::MutexLocker (ff_batch7_net.cpp precedent: sole Mutex*
// word; ctor/dtor UND _ZN5ffsdk11MutexLockerC1E/D1E @0x278ea0/
// 0x278ee8). Declared here so the OrcaMulticast setters below
// emit the stock locker guard (add.w r1,this,#0x24; bl C1E ...;
// bl D1E at exit @0x210126/0x21026c in setBindStatus).
class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *m);
    ~MutexLocker();
};
}

// Canonical per ff_batch7_app.cpp/ff_batch7_net.cpp (evidenced
// offsets only): +0x00 std::string (printerName/setPrinterName);
// +0x20 m_connectMode, +0x21 m_bindStatus; +0x24 ffsdk::Mutex.
// Dtor @0x20ffd4 destroys strings at +0x00/+0x04/+0x08/+0x0c, so
// +0x04..+0x0f are std::string too; s1..s3 names stay offset-named
// (ctor @0x210d9c: adds r0,r4,#4 string-assign, then strh stores).
// +0x10..+0x1f are eight uint16_t ctor args (C1 mangled
// _ZN13OrcaMulticastC1ERKSstttttththS1_: string, t x6, h, t, h,
// string; strh [r4,#0x10/#0x12/#0x14/#0x16/#0x18/#0x1a/#0x1c/#0x1e]
// @0x210ddc..0x210e00; bcastSock ldrh +0x14 @0x212a66, mcastSock
// ldrh +0x12 @0x215c60). No semantic names in meta/nm, so slots
// stay offset-named; this TU's dtor body touches only +0x00..0x0c
// strings + mutex +0x24 via stop(), so typing is codegen-neutral.
// Canonical TUs keep pad0[0x1c] over +0x04..0x1f (no ctor body).
class OrcaMulticast {
public:
    enum ConnectStatus {};
    std::string m_printerName;    // +0x00
    std::string s1;               // +0x04
    std::string s2;               // +0x08
    std::string s3;               // +0x0c
    uint16_t m_u16_10;            // +0x10 (ctor strh @0x210ddc)
    uint16_t m_mcastSock;         // +0x12 (mcastSock ldrh @0x215c60; was m_u16_12)
    uint16_t m_bcastSock;         // +0x14 (bcastSock ldrh @0x212a66; was m_u16_14)
    uint16_t m_u16_16;            // +0x16 (ctor strh @0x210df4)
    uint16_t m_u16_18;            // +0x18 (ctor strh @0x210df8)
    uint16_t m_u16_1a;            // +0x1a (ctor strh @0x210dfc)
    uint16_t m_u16_1c;            // +0x1c (ctor strh @0x210dfe, dup arg)
    uint16_t m_u16_1e;            // +0x1e (ctor strh @0x210e00, dup arg)
    uint8_t m_connectMode;        // +0x20 (getConnectMode ldrb @0x20fe64)
    uint8_t m_bindStatus;         // +0x21 (getBindStatus ldrb @0x20fe84; setBindStatusEh strb.w raw @0x210266, no bool normalization)
    uint8_t pad22[2];             // +0x22..+0x23 alignment to m_mutex (was pad11; canonical ff_batch7_net.cpp m_pad1)
    // mutable per canonical ff_batch7_app.cpp/ff_batch7_net.cpp
    // (MutexLocker(this+0x24) in const accessors); this TU's dtor
    // body only calls stop(), so no codegen change here.
    mutable ffsdk::Mutex m_mutex; // +0x24 (0x18 -> ends +0x3c; dtor add.w +0x24 @0x20ffe6)
    pthread_t m_tid;              // +0x3c (stop ldr @0x20ff4c)
    int m_fd1;                    // +0x40
    int m_fd2;                    // +0x44
    int m_fd3;                    // +0x48
    int m_fd4;                    // +0x4c
    ConnectStatus m_status;       // +0x50

    void stop();
    ~OrcaMulticast();
    // Sockopt accessors (setBindStatus/setConnectMode bodies
    // single-homed in ff_batch7_net.cpp; remaining bodies below,
    // VA order 0x210ab8..0x216920; signedness/size per .symtab mangling:
    // setBindStatus/setConnectMode take unsigned char (Eh),
    // getTTL/getLoop/setTTL/setLoop take int (Ei/Eii/Eib),
    // leave takes (int, const std::string&)). Three strings
    // at +0x04/+0x08/+0x0c above (s1..s3) are the join/leave
    // group and interface strings (leave: inet_addr(s3.c_str())
    // via ldr r0,[r2] @0x216768; join @0x212578 same pattern).
    void setBindStatus(unsigned char mode);
    void setConnectMode(unsigned char mode);
    int setTTL(int fd, int ttl);
    int getTTL(int fd);
    int getLoop(int fd);
    int setLoop(int fd, bool loop);
    int leave(int fd, const std::string &group);
};

// ADDRESS: FIRMWAREEXE 0x0020ffd4
// SYMBOL: _ZN13OrcaMulticastD1Ev
OrcaMulticast::~OrcaMulticast()
{
    stop();
}

// OrcaMulticast sockopt accessors. Bodies in strict VA order
// (0x210ab8, 0x21337c, 0x215a4c, 0x216764, 0x216920);
// setBindStatus 0x00210118 / setConnectMode 0x0021032c are
// single-homed in ff_batch7_net.cpp (same -O2 -std=gnu++11 + Qt
// -I cflags, byte-identical bodies; duplicate definitions of
// both setters formerly here removed -- one ADDRESS definition
// per VA tree-wide). Recorded cflags for these rows are
// -O2 -std=gnu++11 plus the Qt include path, no
// -ffunction-sections (same as the D1Ev row above; see header).
// rebrew compiles per-VA with that VA's cflags, so sharing this
// TU is codegen-neutral for the dtor.

// ADDRESS: FIRMWAREEXE 0x00210ab8
// SYMBOL: _ZN13OrcaMulticast6setTTLEii
int OrcaMulticast::setTTL(int fd, int ttl)
{
    if (setsockopt(fd, IPPROTO_IP, IP_MULTICAST_TTL, &ttl, sizeof(ttl)) < 0) {
        qDebug() << "setsockopt IP_MULTICAST_TTL error: " << QString(strerror(errno));
        return -1;
    }
    qDebug() << "TTL: " << ttl;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0021337c
// SYMBOL: _ZN13OrcaMulticast6getTTLEi
int OrcaMulticast::getTTL(int fd)
{
    int ttl;
    socklen_t len = sizeof(ttl);
    if (getsockopt(fd, IPPROTO_IP, IP_MULTICAST_TTL, &ttl, &len) < 0) {
        qDebug() << "getsockopt IP_MULTICAST_TTL error: " << QString(strerror(errno));
        return -1;
    }
    return ttl;
}

// ADDRESS: FIRMWAREEXE 0x00215a4c
// SYMBOL: _ZN13OrcaMulticast7setLoopEib
int OrcaMulticast::setLoop(int fd, bool loop)
{
    int value = loop ? 1 : 0;
    if (setsockopt(fd, IPPROTO_IP, IP_MULTICAST_LOOP, &value, sizeof(value)) < 0) {
        qDebug() << "setsockopt IP_MULTICAST_LOOP error:" << QString(strerror(errno));
        return -1;
    }
    if (loop) {
        qDebug("enable loop");
        return 0;
    }
    qDebug("disable loop");
    return loop;
}

// ADDRESS: FIRMWAREEXE 0x00216764
// SYMBOL: _ZN13OrcaMulticast5leaveEiRKSs
int OrcaMulticast::leave(int fd, const std::string &group)
{
    struct ip_mreq mreq;
    mreq.imr_multiaddr.s_addr = inet_addr(group.c_str());
    mreq.imr_interface.s_addr = INADDR_ANY;
    if (setsockopt(fd, IPPROTO_IP, IP_DROP_MEMBERSHIP, &mreq, sizeof(mreq)) < 0) {
        qDebug() << "setsockopt IPPROTO_IP, IP_DROP_MEMBERSHIP error: " << QString(strerror(errno));
        return -1;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00216920
// SYMBOL: _ZN13OrcaMulticast7getLoopEi
int OrcaMulticast::getLoop(int fd)
{
    int loop;
    socklen_t len = sizeof(loop);
    if (getsockopt(fd, IPPROTO_IP, IP_MULTICAST_LOOP, &loop, &len) < 0) {
        qDebug() << "getsockopt IP_MULTICAST_LOOP error:" << QString(strerror(errno));
        return -1;
    }
    return loop;
}

// GlobalDomainManager qt_static_metacall (moc TU in stock layout;
// defined here alone - see ff_batch10_net_cloud.cpp - so GCC -O2
// inlines both std::string _M_dispose copies as in stock 232B body).
// QMetaObject is declared once at the top of this TU (above QObject).
// Meta/vtable verified vs firmwareExe .symtab/.rodata: SMO
// _ZN19GlobalDomainManager16staticMetaObjectE @0x3e4da0 OBJECT 16
// .rodata = {0x6a14b8, 0x3e4db0, 0x3e4e04, 0x3e4ec8} (super QObject
// SMO @0x6a14b8 OBJECT 16 .bss, stringdata 82B @0x3e4db0, data 100B
// @0x3e4e04, extraData OBJECT 8 @0x3e4ec8); qt_meta_data header
// [6,0,0,0,2,14,...] = revision 6, 2 methods, first-signal-param
// word 14 -- stringdata order sigDomainChanged (index 0) then
// sigAccountCleared (index 1) matches activate() indices below and
// out-of-line defs (sigDomainChanged @0x270128 in ff_batch7_moc.cpp,
// sigAccountCleared @0x270148 in moc_ui_signals.cpp; inlines here
// only so qt_static_metacall inlines as in stock). _ZTI19GlobalDomainManager
// @0x3e4e80 OBJECT 12 (base _ZTI7QObject), _ZTV19GlobalDomainManager
// @0x3e4e90 OBJECT 56 .rodata slots metaObject/qt_metacast/qt_metacall/
// D1/D0 then QObject event..disconnectNotify slots 5-11 -- matches
// the full QObject stub above (56B emitted vtable).
class GlobalDomainManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    // _ZN19GlobalDomainManager25staticMetaObjectExtraDataE @0x3e4ec8
    // 8B GLOBAL HIDDEN .rodata (SMO word3 extradata={0,0x270041}
    // = {0, qt_static_metacall Thumb+1}); real type per Qt 4.8.6
    // qobjectdefs.h is QMetaObjectExtraData {objects*, static_metacall}
    // (8B ARM32; ff_batch9_moc03.cpp precedent) -- a lone
    // `static const void*` would type it 4B. Decl-only here;
    // no body here touches it, codegen-neutral.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    inline void sigDomainChanged(std::string _t1)
    {
        void *_a[] = { 0, const_cast<void *>(reinterpret_cast<const void *>(&_t1)) };
        QMetaObject::activate(this, &staticMetaObject, 0, _a);
    }
    inline void sigAccountCleared() { QMetaObject::activate(this, &staticMetaObject, 1, 0); }
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    // Stock overrides (slots 0-2 of _ZTV19GlobalDomainManager
    // @0x3e4e90: metaObject @0x27002d, qt_metacast @0x270159,
    // qt_metacall @0x270185). Declared (not defined) so this TU's
    // emitted vtable carries the stock slot targets.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~GlobalDomainManager();
};

// ADDRESS: FIRMWAREEXE 0x00270040
// SYMBOL: _ZN19GlobalDomainManager18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void GlobalDomainManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        GlobalDomainManager *_t = static_cast<GlobalDomainManager *>(_o);
        switch (_id) {
        case 0: _t->sigDomainChanged((*reinterpret_cast<std::string *>(_a[1]))); break;
        case 1: _t->sigAccountCleared(); break;
        default: ;
        }
    }
}
