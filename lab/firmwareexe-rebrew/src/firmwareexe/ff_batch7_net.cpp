// TU layout (consolidated in place; no bodies moved across files):
// -O2 net/clients remainder cluster, bodies in firmwareExe
// VA order grouped by owning class (ClientAPI 0x00150994,
// PolarClient/DownLoadFile 0x0016af54, AppClient threads +
// AppNetworkManager/HttpCmdManager/GlobalDomainManager
// 0x001b9920..0x001e4f68, VideoNetwork 0x0020f914,
// OrcaMulticast 0x0020fe64..0x0021032c,
// RTMPControl get/setIsConnect
// 0x00226594/0x002265b0 before X264Encode 0x002265d0; OrcaMulticast
// setters in VA order setBindStatus 0x00210118 before
// setConnectMode 0x0021032c; urlEncode @0x001deb48 tail-hosted
// after X264Encode in its Qt-gated block below, VA inversion
// tolerated as a flag-group boundary). Per-class companions (moc trio,
// destructors, slots) are bound in moc_metacast.cpp /
// ff_batch7_dtors.cpp / ff_batch7_moc.cpp and class TUs elsewhere - not
// moved here. Compiler flags are NOT uniform: the 22 rows bound
// here (file= this TU) use the default -O2 cflags, while 7 of the
// remaining 8 anchored rows are size-only (no file=/symbol= in the
// toml) -- startRead/startWrite/startOpen/setBindStatus/
// setConnectMode carry Qt-gated per-row cflags (-O2 -std=gnu++11
// with the Qt include path, + -ffunction-sections for the
// ClientAPI trio) and nextRandom/X264Encode carry no cflags
// override (default -O2); urlEncode @0x001deb48 is source-bound
// (source= this TU, Qt-gated -O2 -std=gnu++11 -ffunction-sections
// per-row cflags) but carries no file= row. Bodies unchanged; do
// not merge with -O0 ffsdk TUs.
// Attribution audit (match-lib): all 30 anchored bodies here are
// first-party FUNCTION (ClientAPI/AppNetworkManager/HttpCmdManager/
// GlobalDomainManager/VideoNetwork/OrcaMulticast/RTMPControl); none
// is a third-party LIBRARY symbol (this TU calls librtmp/Qt
// QMutex/curl only via UND refs, defines no RTMP_*/std::/QList
// symbols). The Nim*CB callbacks formerly here now live in
// nim_manager.cpp (7 rows bound to that file in the toml; the 7
// size-only rows above plus urlEncode resolve via ADDRESS anchors,
// and the 22 rows bound to this file are the default -O2 rows above).
// nextRandom @0x001df264 and X264Encode @0x002265d0 are size-only
// rows (68B/154B) that byte-match (EXACT/RELOC) via their ADDRESS
// anchors below; startRead @0x001509d4 (452B), startWrite
// @0x00150b98 (448B) and startOpen @0x00150d58 (516B) are Qt-gated
// below (RELOC at stock sizes once startRead/startWrite are
// declared static -- stock saves r0/r1/r2 with no this-pointer, see
// the declaration below); never hand-edit the toml. Toolchain
// match-lib (Linaro 4.9.4, dry-run re-verified this run):
// libstdc++.a yields exactly 5 hits (3 EXACT + 2 RELOC, 170B), all
// already recorded as LIBRARY, so it would add 0 bytes;
// libsupc++.a yields 0. libc_nonshared.a (Toolchain archive path:
// libc/usr/lib/libc_nonshared.a) yields 5 further hits
// (1 EXACT + 4 RELOC, 96B: __libc_csu_init @0x003975d0/64B RELOC,
// __libc_csu_fini @0x00397610/2B EXACT, __stat @0x00397614/10B,
// __fstat @0x00397620/10B, stat64 @0x0039762c/10B) with no toml
// rows; recording them needs a match-lib apply run (toml-owning
// lane, not done from this TU). Four std:: rows are mis-noted
// "Qt 4.8.6" in the toml (ctype do_widen/narrow @0x0005dbd0/
// @0x001f3370, _S_construct @0x000b2d5c, _M_dispose.part.0
// @0x000325a0); the fix is `rebrew metadata <va> --note
// 'libstdc++ (GCC 4.9.4)'` (toml-owning lane, not done from this TU).
// Re-verified 2026-12-15 (rebrew 6.154.0, --dry-run --json):
// libstdc++.a matched=5 (3 EXACT + 2 RELOC, 170B:
// _M_dispose.part.2 @0x33054/76B RELOC, .part.3 @0x33184/76B
// RELOC, _M_destroy @0x42fec/10B EXACT, do_widen @0x5dbd0/4B
// EXACT, do_narrow @0x1f3370/4B EXACT), each already a LIBRARY
// row (--apply adds 0 bytes); libgcc.a/libsupc++.a matched=0.
// libc_nonshared.a matched=5 (1 EXACT + 4 RELOC, 96B) as
// above, still no toml rows (--apply pending toml lane). The
// 4 mis-noted rows remain note="Qt 4.8.6" in the toml
// (grep-verified this run); no row bound here is first-party.
// Consolidation re-probed 2026-12-15 (rebrew 6.154.0, --dry-run):
// same-file `source rehome 0x150994=ff_batch7_net.cpp` refuses
// "does not define ClientAPI::clientClose" (C++-method barrier,
// cf. ff_batch10_o0_sdk2.cpp), and moving urlEncode
// @0x001deb48 into VA order (before VideoNetwork) breaks the
// ClientAPI trio (SIZE_MISMATCH startRead/startWrite, verified
// this run and reverted): the tail-hosted Qt-gated block is
// load-bearing. Keep all 30 anchors here exactly once.

// Stock clientAPI.cpp was built against Qt configured with
// QT_NO_EXCEPTIONS (qglobal.h: QT_TRY/QT_CATCH become if/else, so
// the inlined ~QDebug has cleanup-only landing pads and no
// __cxa_begin_catch pads; asm 0x1509d4..0x150b94). Define it before
// any Qt header (QMutex below pulls qglobal.h first) so the
// Qt-include cflags need no extra -D; harmless under the default
// no-Qt cflags (macro unused there).
#ifndef QT_NO_EXCEPTIONS
#define QT_NO_EXCEPTIONS
#endif
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <string>
#include <pthread.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <fcntl.h>
#include <cerrno>
#include <cstddef>
#include <vector>

// Real Qt 4.8.6 QMutex (single QMutexData* d, 4B on ARM32; qmutex.h)
// when built with the Qt include path; stub fallback preserves RELOC
// matches under the default no-Qt cflags. RTMPControl : public QObject
// (_ZTI11RTMPControl @0x3e5d1c base _ZTI7QObject, _ZTV11RTMPControl
// @0x3e5d28 56B; canonical spelling in camera_ui.cpp/main_window.cpp/
// moc_meta_object.cpp). Real QObject is 8B (vptr+d_ptr), identical to
// the former 8B m_pad_head8, so m_isConnect +0x455 / mutex +0x458 are
// unchanged (get/setIsConnect byte-identical, verified); the stub
// below (gate on QMetaObject/QObject include path, nim_manager.cpp
// precedent) keeps the no-Qt build emitting no vtable in this TU
// (key function metaObject lives in moc_meta_object.cpp).
#if defined(__has_include) && __has_include(<QtCore/QMutex>)
#include <QtCore/QMutex>
#else
// Stub fallback: explicit QMutexData* d matches real Qt 4.8.6 qmutex.h
// layout (single 4B pointer on ARM32), so RTMPControl::m_mutex stays
// at +0x458 and sizeof(QMutex)==4; lock()/unlock() are out-of-line
// (_ZN6QMutex4lockEv/_ZN6QMutex6unlockEv UND Qt), so codegen unchanged.
class QMutexData;
class QMutex {
public:
    void lock();
    void unlock();
private:
    QMutexData *d;
};
#endif

#if defined(__has_include) && __has_include(<QtCore/QString>)
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtCore/QDebug>
#include <QtCore/QByteArray>
#include <QtCore/QUrl>
#else
class QString {
public:
    struct Data;
    Data *d;
    static QString fromAscii(const char *str, int size = -1);
    static void free(Data *x);
};
class QByteArray {
public:
    struct Data;
    Data *d;
    QByteArray &realloc(int alloc);
    const char *data() const;
};
namespace QIODevice {
enum OpenModeFlag {
    NotOpen = 0x0000,
    ReadOnly = 0x0001,
    WriteOnly = 0x0002,
    ReadWrite = ReadOnly | WriteOnly,
    Append = 0x0004,
    Truncate = 0x0008,
    Text = 0x0010,
    Unbuffered = 0x0020
};
template <typename Enum>
class QFlags {
    int i;
public:
    inline QFlags(Enum f) : i(f) {}
    inline QFlags(int f = 0) : i(f) {}
};
typedef QFlags<OpenModeFlag> OpenMode;
}
class QTextStream {
public:
    char storage[8];
    QTextStream(QString *string, QIODevice::OpenMode openMode);
    ~QTextStream();
    QTextStream &operator<<(const QString &s);
    QTextStream &operator<<(char c);
};
enum QtMsgType { QtDebugMsg = 0, QtWarningMsg = 1, QtCriticalMsg = 2 };
class QDebug {
    struct Stream {
        Stream(QtMsgType t);
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    QDebug(QtMsgType t);
    ~QDebug();
    QDebug &maybeSpace();
    QDebug &operator<<(const char *t);
    QDebug &operator<<(char t);
    QDebug &operator<<(const QString &t);
};
inline QDebug qDebug() { return QDebug(QtDebugMsg); }
void qt_message_output(QtMsgType msgType, const char *buf);
#endif

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    void lock();
    void unlock();
};

class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *m);
    ~MutexLocker();
};
}

// Canonical AppClient layout per app_client.cpp (sole owner of the
// +0x204..+0x441 interior; _ZTI9AppClient @0x3e4c60 base
// _ZTI7QObject @0x6a14d8, staticMetaObject @0x3e3770 super QObject).
// Flat 8B QObject head kept (this TU's other classes spell it flat;
// offsets identical to the _public QObject spelling there). This TU
// touches only m_localFileUpdateStatus +0x3ec (appLocalFileListThread
// below; setLocalFileUpdateStatus strb [r0,#0x3ec] @0x1b19d4), carved
// at its canonical offset; the typed members keep sizeof canonical
// (0x442) without changing either thread body's codegen. NimManager/
// MqttManager pointees are forward-declared only (app_client.cpp
// prefixes them the same way); AppDelayVideoInfo is spelled here
// because it is a by-value member (names from the "m_delayVideoInfo.*"
// debug strings in setDelayVideoInfo @0x1c21b8, app_client.cpp).
class NimManager;
class MqttManager;
class HttpCmdManager;
class GlobalDomainManager;
struct AppDelayVideoInfo {
    std::string jobID;      // +0x00 (app_client.cpp AppDelayVideoInfo)
    std::string authToken;  // +0x04
    std::string deviceId;   // +0x08
    std::string s_3;        // +0x0c (copied @0x1c2224, never logged)
    std::string s_4;        // +0x10 (ctor-init only @0x1b558a)
};
class AppClient {
public:
    uint8_t pad0[0x08];                 // QObject head (vtable + d_ptr)
    bool m_isCnt;                       // +0x08 (ff_batch8_ui_dialogs.cpp)
    uint8_t pad0a[0x204 - 0x09];
    AppDelayVideoInfo m_delayVideoInfo; // +0x204 (size 0x14 -> 0x218)
    uint8_t pad0b[0x268 - 0x218];
    bool m_nimBind;                     // +0x268 (ff_batch8_ui_dialogs.cpp)
    bool m_nimOnline;                   // +0x269 (ff_batch8_ui_dialogs.cpp)
    uint8_t pad0c[0x270 - 0x26a];
    NimManager *m_nimManager;           // +0x270
    uint8_t pad0d[0x24];
    MqttManager *m_mqttManager;         // +0x298
    HttpCmdManager *m_httpCmdManager;   // +0x29c (fwd decl below)
    uint8_t pad1[0x28];
    std::string m_strUploadStatus;      // +0x2c8 (checkNeedUploadStatus)
    std::string m_str2cc;               // +0x2cc
    uint8_t pad1b[0x04];
    int m_downloadProgress;             // +0x2d4
    uint8_t pad2[0x04];
    bool m_quickPost;                   // +0x2dc
    uint8_t pad2b[0x03];
    std::string m_baseUrl;              // +0x2e0
    pthread_mutex_t m_baseUrlMutex;     // +0x2e4 (size 0x18 -> 0x2fc)
    GlobalDomainManager *m_domainMgr;   // +0x2fc (fwd decl below)
    uint8_t pad3[0x04];
    pthread_mutex_t m_regMutex;         // +0x304 (size 0x18 -> 0x31c)
    uint8_t pad4[0x18];
    pthread_mutex_t m_quickPostMutex;   // +0x334 (size 0x18 -> 0x34c)
    uint8_t pad5[0x34];
    pthread_mutex_t m_downloadMutex;    // +0x380 (size 0x18 -> 0x398)
    uint8_t pad5b[0x18];
    ffsdk::Mutex m_jobMutex;            // +0x3b0 (size 0x18 -> 0x3c8)
    std::string m_jobId;                // +0x3c8
    uint8_t pad5c[0x04];
    std::string m_sliceTaskId;          // +0x3d0
    uint8_t pad6[0x3ec - 0x3d4];
    bool m_localFileUpdateStatus;       // +0x3ec (setLocalFileUpdateStatus
                                        // strb [r0,#0x3ec] @0x1b19d4;
                                        // appLocalFileListThread below)
    uint8_t pad6b[0x400 - 0x3ed];
    int m_retryTimes;                   // +0x400 (ff_batch8_ui_dialogs.cpp)
    bool m_postStatusThreadExit;        // +0x404
    uint8_t pad7[0x03];
    ffsdk::Mutex m_postStatusMutex;     // +0x408 (size 0x18 -> 0x420)
    uint8_t pad8[0x20];
    bool m_connected;                   // +0x440 (app_client.cpp)
    bool m_getUserInfoRunning;          // +0x441 (app_client.cpp)
    void doExistOut();
    void doLocalFileUpdate();
};

class HttpCmdManager {
public:
    // Canonical layout per ff_batch10_net_cloud.cpp HttpCmdManager
    // (_ZTI14HttpCmdManager @0x3e4d50 base _ZTI7QObject @0x6a14d8;
    // AckItem = the five std::string ackMsg args; request strings
    // from start() stores @0x1dada4). Flat 8B QObject head as above;
    // this TU defines only httpCmdThread (calls threadLoop), so
    // codegen is unchanged and sizeof stays canonical (0x58;
    // m_net ends +0x54, rounded to 8-alignment from the u64
    // members -- include/classes/HttpCmdManager.h assert).
    struct AckItem {
        std::string a;
        std::string b;
        std::string c;
        std::string d;
        std::string e;
    };
    uint8_t pad0[0x08];                 // QObject head (vtable + d_ptr)
    bool m_stop;                        // +0x08
    volatile bool m_mqttOnline;         // +0x09 (volatile per
                                        // ff_batch11_serial_app.cpp)
    uint8_t pad1[0x02];
    pthread_t m_thread;                 // +0x0c
    bool m_threadStarted;               // +0x10
    uint8_t pad2[0x03];
    QMutex m_mutex;                     // +0x14 (4B QMutex)
    std::vector<AckItem> m_acks;        // +0x18 (size 0x0c -> 0x24)
    std::string m_baseUrl;              // +0x24 (start() arg1)
    std::string m_authToken;            // +0x28 (start() arg2)
    std::string m_clientId;             // +0x2c (start() arg3)
    uint64_t m_cmdLastMsgId;            // +0x30 (start() 4th arg)
    // Tail names per include/classes/HttpCmdManager.h / ctor
    // @0x1d5a40 (str 3 @+0x38, strd 0 @+0x40/+0x48) and threadLoop
    // @0x1dd80c (ldr +0x38 subs #1 cmp #600 @0x1dd966..0x1dd96a;
    // ldrd/strd +0x40/+0x48 under m_mutex): u32 countdown/interval,
    // two u64 idle timestamps. Former m_u38/m_u40/m_u48 unnamed.
    uint32_t m_pollIntervalSec;         // +0x38 (ctor 3)
    uint64_t m_lastPullMs;              // +0x40 (ldrd/strd @0x1ddc24)
    uint64_t m_lastHeartbeatMs;         // +0x48 (ldrd @0x1dd938)
    class AppNetworkManager *m_net;     // +0x50 (canonical ff_batch10_net_cloud.cpp
                                        // HttpCmdManager::m_net, ctor new
                                        // AppNetworkManager(10) @0x1d5a40; typed
                                        // pointer vs former void* keeps 4B slot)
    void threadLoop();
    static void *httpCmdThread(void *arg);
};

// Canonical region_domains per global_domain_manager.cpp /
// ff_batch10_net_cloud.cpp (Config::setRegionDomains @0xf47e0 JSON
// keys appUrl/sliceWeb/web/version/report at +0x00..+0x10). Named
// region_domains (not region_domains_gdm) to match the canonical
// type name in ff_batch9_struct_dtors.cpp / ff_batch10_net_cloud.cpp;
// this TU's flat (non-QObject) GlobalDomainManager keeps the same
// member offsets, so codegen is unchanged.
struct region_domains {
    std::string appUrl;   // +0x00
    std::string sliceWeb; // +0x04
    std::string web;      // +0x08
    std::string version;  // +0x0c
    std::string report;   // +0x10
};

class GlobalDomainManager {
public:
    // Canonical typed prefix per global_domain_manager.cpp /
    // ff_batch10_net_cloud.cpp (QObject 8B head kept flat, as in
    // this TU's other classes; member offsets are type-derived and
    // identical to the _public QObject spelling there). This TU
    // defines only nextRandom (m_rngState +0x50, ldrd/strd
    // [r0,#0x50] @0x1df264) and domainThread, neither of which
    // constructs/destroys the strings, so codegen is unchanged.
    uint8_t m_pad_head[0x08];       // QObject head +0x00..+0x07
    volatile bool m_stop;           // +0x08
    volatile pthread_t m_thread;    // +0x0c
    bool m_threadStarted;           // +0x10
    QMutex m_mutex;                 // +0x14 (pad +0x11..+0x13 implicit)
    std::string m_s18;              // +0x18 (name not evidenced)
    std::string m_deviceId;         // +0x1c ("sn=" arg in doPullOnce)
    std::string m_model;            // +0x20 ("model=" arg in doPullOnce)
    std::string m_fwVersion;        // +0x24 ("fw_version=" arg)
    region_domains m_domains;       // +0x28 (5 strings, 0x14B -> +0x3c)
    bool m_forceRefresh;            // +0x3c
    bool m_accelerate;              // +0x3d (setAccelerate @0x1e0068)
    bool m_keepAlive;               // +0x3e (setKeepAlive @0x1e0334)
    // Explicit alignment pads per canonical global_domain_manager.cpp /
    // ff_batch10_net_cloud.cpp / include/classes/GlobalDomainManager.h
    // (m_pad3f aligns m_failCount +0x40; m_pad44[4] aligns
    // m_nextRefreshMs +0x48). Formerly implicit via alignment; explicit
    // spelling is offset-identical and unaccessed here (nextRandom
    // touches m_rngState +0x50 only).
    uint8_t m_pad3f;              // +0x3f
    uint32_t m_failCount;         // +0x40
    uint8_t m_pad44[4];           // +0x44..+0x47
    uint64_t m_nextRefreshMs;     // +0x48
    uint64_t m_rngState;            // +0x50 (advanced by nextRandom; ctor zeroes it)
    // Canonical trailing members per global_domain_manager.cpp /
    // ff_batch10_net_cloud.cpp (ctor 0x1dec3c: m_emptyDataCount=0,
    // m_net=new AppNetworkManager(10); dtor 0x1dfb24 deletes m_net).
    // Declared only (forward-declared pointee): this TU defines only
    // nextRandom (+0x50) and domainThread, neither touches +0x58/+0x5c,
    // so codegen is unchanged; they keep sizeof canonical (0x60).
    uint32_t m_emptyDataCount;      // +0x58 (resetEmptyDataCount)
    class AppNetworkManager *m_net; // +0x5c, owned; deleted in ~GlobalDomainManager
    void threadLoop();
    uint64_t nextRandom();
    static void *domainThread(void *arg);
};

// NimManager stub removed: its only bodies here (Nim*CB free
// callbacks @0x2551b0/@0x255360) moved to nim_manager.cpp.

// Canonical PolarClient (polar_flash_client.cpp): QObject head
// 8B, m_downloadProgress +0x28, m_videoMutex +0x44,
// m_sendingVideo +0xf4 (set/getSendingVideoFlag @0x15ef00 locks
// +0x44, strb/ldrb [r?,#0xf4]), m_networkTimer +0xf8, client
// shared_ptr @+0x104..+0x110. This TU's polarUpdateStatus @0x16af54
// touches no fields (calls statusUpdate/polarPictureUpdate), so
// the field-less projection keeps identical codegen.
class PolarClient {
public:
    void statusUpdate();
    void polarPictureUpdate();
};

class QClientApiBase {
public:
    uint8_t m_pad0[8]; // QObject head (vtable + d_ptr), ctor @0x1508a8
};

// Canonical layout per ff_batch8_ui_dialogs.cpp ClientAPI ctor
// 0x1508a8: fd=-1 @+0x08, buf=new char[4096] @+0x0c, bufSize=4096
// @+0x10, len/pos zeroed @+0x14/+0x18, m_str empty-string @+0x1c.
// This TU defines clientClose/clientSend (default cflags) plus
// the Qt-gated static startRead/startWrite and startOpen below;
// clientRecv is declared only (body in the canonical TU).
class ClientAPI : public QClientApiBase {
public:
    int m_fd;        // +0x08 (ctor str -1 @0x1508c4)
    char *m_buf;     // +0x0c (ctor new char[m_bufSize] @0x1508e0)
    int m_bufSize;   // +0x10 (ctor str 4096 @0x1508d2; was pad1)
    int m_len;       // +0x14 (ctor str 0 @0x1508d6; clientClose zeroes)
    int m_pos;       // +0x18 (ctor str 0 @0x1508d8; clientClose zeroes)
    std::string m_str; // +0x1c (ctor empty-rep @0x1508ce)
    void clientClose();
    int clientSend(std::string data);
    int clientRecv(void *buf, int count);
    // Static: stock saves r0/r1/r2 (fd/buf/count) with no this-
    // pointer (@0x1509de mov r7,r0; mov r8,r1; mov r9,r2), so a
    // non-static declaration shifts every argument by one register
    // (NEAR_MATCHING bytes 10/12/14: mov r7,r1/r8,r2/r9,r3).
    static int startRead(int fd, void *buf, unsigned int count);
    static int startWrite(int fd, const void *buf, unsigned int count);
    int startOpen();
};

class DownLoadFile {
public:
    long m_timeout;               // +0
    long m_connectTime;           // +4
    // pthread_mutex_t kept verbatim: ctor @0x16c21c ads #8/#0x20 ->
    // pthread_mutex_init; get/setTimeout @0x16bdb4/@0x16bdd0 lock +8,
    // get/setConnectTime @0x16bded/@0x16be08 lock +0x20 via direct
    // pthread_mutex_lock calls, so a typed ffsdk::Mutex member would
    // change codegen (verified: compile error + PLT diff). Same shape
    // for AppNetworkManager/VideoNetwork below (+4, ctor ads #4).
    pthread_mutex_t m_timeoutMtx; // +8 (24 bytes)
    pthread_mutex_t m_connectMtx; // +32 (24 bytes)

    static size_t write_func_buf(void *ptr, size_t size, size_t nmemb, void *userdata);
    long getTimeout();
    int setTimeout(long timeout);
    long getConnectTime();
    int setConnectTime(long timeout);
};

class AppNetworkManager {
public:
    long m_timeout;        // +0
    pthread_mutex_t m_mtx; // +4
    long getTimeout();
    int setTimeout(long timeout);
};

class VideoNetwork {
public:
    long m_timeout;        // +0
    pthread_mutex_t m_mtx; // +4
    long getTimeout();
    int setTimeout(long timeout);
};

class OrcaMulticast {
public:
    // Values evidenced by statusCode() (ff_batch7_app.cpp @0x0020ff14):
    // compares m_status against 1, 2, 3; 0 is the fallthrough return.
    // Enumerator names are not in qt_meta strings / nm output, so they
    // are deliberately not invented here.
    enum ConnectStatus {};
    std::string m_printerName;    // +0x00 (printerName/setPrinterName pass this as the string object)
    // Canonical spells per ff_batch9_dtors_extra.cpp OrcaMulticast
    // (joinMulticast @0x210398 uses s3 as recvbuf, leaveMulticast
    // @0x2102a8 compares s1/s2 directly -- this TU's setters do not
    // touch +0x04..+0x1f, so typing the pad is codegen-neutral here):
    // strings +0x04/+0x08/+0x0c, eight u16 sockopt words +0x10..+0x1f.
    std::string s1;               // +0x04
    std::string s2;               // +0x08
    std::string s3;               // +0x0c
    // Canonical names/types per ff_batch9_dtors_extra.cpp OrcaMulticast
    // (mcastSock ldrh @0x215c60, bcastSock ldrh @0x212a66; other slots
    // ctor strh only, offset-named there too -- not guessed here).
    uint16_t m_u16_10;            // +0x10 (ctor strh @0x210ddc)
    uint16_t m_mcastSock;         // +0x12 (mcastSock ldrh @0x215c60)
    uint16_t m_bcastSock;         // +0x14 (bcastSock ldrh @0x212a66)
    uint16_t m_u16_16;            // +0x16 (ctor strh @0x210df4)
    uint16_t m_u16_18;            // +0x18 (ctor strh @0x210df8)
    uint16_t m_u16_1a;            // +0x1a (ctor strh @0x210dfc)
    uint16_t m_u16_1c;            // +0x1c (ctor strh @0x210dfe, dup arg)
    uint16_t m_u16_1e;            // +0x1e (ctor strh @0x210e00, dup arg)
    uint8_t m_connectMode;        // +0x20 (getConnectMode: ldrb [r4,#0x20] @0x0020fe64)
    uint8_t m_bindStatus;         // +0x21 (getBindStatus ldrb @0x20fe84; setBindStatusEh strb.w raw @0x210266, no bool normalization)
    uint8_t m_pad1[2];              // +0x22..+0x23
    mutable ffsdk::Mutex m_mutex; // +0x24 (MutexLocker(this+0x24) in every accessor; 0x18 -> ends +0x3c)
    pthread_t m_tid;              // +0x3c (stop: ldr [r0,#0x3c] @0x0020ff48)
    int m_fd1;                    // +0x40 (stop)
    int m_fd2;                    // +0x44 (stop)
    int m_fd3;                    // +0x48 (stop)
    int m_fd4;                    // +0x4c (stop)
    ConnectStatus m_status;       // +0x50 (status: ldr [r4,#0x50] @0x0020fed4; statusCode: ldr [r4,#0x50])

    uint8_t getConnectMode();
    uint8_t getBindStatus();
    ConnectStatus status() const;
    void setStatus(ConnectStatus s);
    void setConnectMode(unsigned char mode);
    void setBindStatus(unsigned char bindStatus);
};
typedef OrcaMulticast::ConnectStatus OrcaConnectStatus;


// x264 types by storage shape only: firmwareExe links x264 as UND
// imports (x264_encoder_encode/x264_picture_init), so full upstream
// x264.h layouts are not needed to pin offsets. Evidenced accesses:
// X264Encode @0x2265d0 loads m_pic.plane[0]/[1]/[2] from this+0x3b4/
// +0x3b8/+0x3bc (pic base +0x378 + 0x3c) while picture_init is
// and again on a stack pic (sub sp,#0xcc, pic at sp+8, 0xc4B<=sizeof).
// X264Init @0x229ea8 strides NAL entries by 0x20 (add.w r8,r3,r4,lsl#5
// then ldr [r8,#4]/[r8,#0x14]) proving sizeof(x264_nal_t)==32.
// No upstream header is vendored in this TU's include path, so the
// 32B/192B stubs keep names of the upstream structs they project.
struct x264_nal_t { uint8_t m_pad[32]; };
struct x264_picture_t {
    uint8_t m_pad0[60];      // +0x00..+0x3b (i_csp etc; not named here)
    unsigned char *plane[3]; // +0x3c, +0x40, +0x44 (X264Encode ldr @+0x3b4/+0x3b8/+0x3bc)
    uint8_t m_pad1[120];     // +0x48..+0xbf (i_stride[i] etc; tail to 192B)
};
typedef x264_nal_t x264_nal_t_stub;
typedef x264_picture_t x264_picture_t_stub;

struct x264_param_t; // opaque: X264Init passes heap x264_param_t* @+0x18 to x264_param_default/apply_profile
typedef struct x264_param_t x264_param_t_stub;

extern "C" void x264_picture_init(x264_picture_t_stub *);
extern "C" int x264_encoder_encode(void *, x264_nal_t_stub **, int *, x264_picture_t_stub *, x264_picture_t_stub *);
// Stock X264Encode fail path @0x226658 loads "x264_encoder_encode"
// @0x3cbb70 (movw/movt r0) and calls PLT 0x2f6e0 = puts
// (GOT 0x69f124 R_ARM_JUMP_SLOT puts@GLIBC_2.4); there is no
// rtmpX264EncodeFailLog symbol in .symtab/.dynsym. The former
// invented extern + longer literal only matched under RELOC by
// size coincidence; declare the real import instead.
extern "C" int puts(const char *);

#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#else
struct QMetaObject {
    // Stock Qt 4.8.6 QMetaObject is 16B: _ZN11RTMPControl16staticMetaObjectE
    // @0x3e5cb0 OBJECT 16B .rodata = {superdata _ZN7QObject16staticMetaObjectE
    // @0x6a14b8, stringdata _ZL30qt_meta_stringdata_RTMPControl @0x3e5cc0
    // (13B), data _ZL24qt_meta_data_RTMPControl @0x3e5cd0 (60B), extraData
    // @0x3e5d60} (nim_manager.cpp 4-word stub spelling).
    const QMetaObject *superdata;   // +0x00
    const char *stringdata;         // +0x04
    const unsigned int *data;       // +0x08
    const void *extraData;          // +0x0c
    enum Call { InvokeMetaMethod = 0, ReadProperty, WriteProperty, ResetProperty,
                QueryPropertyDesignable, QueryPropertyScriptable, QueryPropertyStored,
                QueryPropertyEditable, QueryPropertyUser, CreateInstance };
};
class QObject {
public:
    // Slot order per raw _ZTV11RTMPControl words (0x3e5d28, 56B
    // .rodata sec15; header {0,_ZTI11RTMPControl@0x3e5d1c}):
    // funcslots 0..4 = metaObject@0x271555, qt_metacast@0x271569,
    // qt_metacall@0x271595, D1@0x227a21, D0@0x227c05 (moc18
    // precedent: ~QObject after the moc trio puts D1/D0 at
    // slots 3/4 and qt_metacall at slot 2, not D1-first).
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    void *d_ptr; // +0x04 (QObject size 0x08)
};
#endif

// RTMPControl : QObject (SMO _ZN11RTMPControl16staticMetaObjectE
// @0x3e5cb0 16B .rodata = {superdata _ZN7QObject16staticMetaObjectE
// @0x6a14b8, stringdata _ZL30qt_meta_stringdata_RTMPControl
// @0x3e5cc0 13B "RTMPControl", data _ZL24qt_meta_data_RTMPControl
// @0x3e5cd0 60B: rev6, 0 methods/0 signals -- no QMetaObject::activate
// in this TU, moc slots none}, vtable _ZTV11RTMPControl @0x3e5d28
// 56B slots metaObject/qt_metacast/qt_metacall/D1/D0 + QObject tail).
// QObject base (8B: vptr+d_ptr) replaces the former 8B pad head at
// identical offsets; see the QMutex-note above. Evidenced slots:
// ctor @0x226b4c stores 0 @+0x10/+0x374/+0x438/+0x440/+0x444/+0x454/
// +0x455/+0x460..+0x470 and builds QMutex @+0x458; X264Init @0x229ea8
// embedded x264_param_t at +0x18 (add.w sb,r5,#0x18 @0x229fc6 ->
// x264_param_default @0x229fd2; the 24B new() at entry is a
// throwaway QString), stores width 640 @+0x34,
// height 480 @+0x38, fps fields @+0x2c8.. etc inside pad0;
// X264Release @0x2275f0 closes encoder @+0x438 and picture @+0x378
// (x264_picture_close) then nulls +0x438/+0x374. Interior pad0 fields
// not accessed by this TU's three bodies stay as a single pad; only
// slots proven by ctor/X264Init/X264Release/X264Encode are named.
class RTMPControl : public QObject {
public:
    // +0x08 QString assigned by setStreamUrl(QString) @0x226805
    // (`add.w r0,r6,#8` + QString::operator= @0x2268fa; arg is
    // QString per mangled _ZN11RTMPControl14setStreamUrlE7QString).
    // Sized 4B (single Data* on ARM32) under both Qt and stub modes.
    QString m_streamUrl;       // +0x08
    // +0x0c QByteArray: ctor @0x226805 builds Data (shared_null
    // @0x6a1654) into [+0x08..] of the heap object then assigns via
    // this+0x0c; setStreamUrl @0x2268fa assigns QString @+0x08 only,
    // and @0x2268c4..0x2268d0 derefs Data via [+0x0c] (size @[+0xc],
    // bitflags @[+0x14]) then [+0x08]. QByteArray Data* is 4B like
    // QString's, so offsets are unchanged; name kept m_data_c (no
    // meta-object string evidences a semantic name).
    QByteArray m_data_c;       // +0x0c (ctor @0x226805; deref @0x2268c4)
    uint32_t m_field_10;       // +0x10 (ctor zeroes @0x226b9e; name not evidenced)
    uint32_t m_field_14;       // +0x14 (no evidenced name; former new(24) claim refuted: entry new(24) in X264Init @0x229eb0 is a throwaway QString whose Data* lands at heap+8, never stored to this+0x14)
    x264_param_t_stub *m_param; // +0x18 embedded address (add.w sb,r5,#0x18 @0x229fc6 -> x264_param_default(sb); ptr spelling keeps 4B slot, param fields live in pad0 below)
    uint8_t m_pad0[0x374 - 0x1c]; // +0x1c..+0x373 (incl width@+0x34,height@+0x38,fps@+0x2c8)
    x264_nal_t_stub *m_nal;      // +0x374 (X264Init/X264Release nal array, stride 32)
    x264_picture_t_stub m_pic;  // +0x378 (X264Encode member pic; plane@+0x3b4)
    uint8_t m_pad1[0x438 - (0x378 + sizeof(x264_picture_t_stub))];
    void *m_x264Encoder;        // +0x438 (x264_encoder_open handle; X264Encode cbz @0x2265ea, Release closes it)
    uint8_t m_pad2a[0x04];      // +0x43c..+0x43f
    void *m_x264Param2;           // +0x440 (ctor zero @0x226cbc; X264Init nal loop new() result @0x22a3de; X264Release frees via operator delete)
    void *m_x264Param3;           // +0x444 (ctor zero @0x226cc0; X264Release frees @0x227780 then nulls, also nulls +0x44c)
    // +0x440/+0x448 pair proven in X264Init nal loop (@0x22a3ce):
    // r0=operator new(nal+0x18-4) -> [this,#0x440], sb=nal+0x18-4 ->
    // [this,#0x448] (param body ptr); mirror pair @0x22a3f2 ->
    // [this,#0x444]/[this,#0x44c]. Names evidence-backed, not guessed.
    void *m_x264Param2Body;      // +0x448 (sb stored @0x22a3e2 alongside new() -> +0x440 @0x22a3de)
    void *m_x264Param3Body;      // +0x44c (sb stored @0x22a406 alongside new() -> +0x444 @0x22a402)
    uint8_t m_pad2b[0x454 - 0x450]; // +0x450..+0x453
    bool m_encodeFlag;         // +0x454 (ctor strb 0 @0x226ca4; X264Encode ldrb [r0,#0x454])
    bool m_isConnect;          // +0x455 (ctor strb 0 @0x226cb0; get/setIsConnect lock @+0x458)
    uint8_t m_pad3[2];
    QMutex m_mutex;            // +0x458 (ctor QMutex(this+0x458) @0x226b98)
    uint8_t m_pad_tail[0x460 - 0x45c]; // +0x45c..+0x45f
    // Five pointer slots zeroed by ctor @0x226ccc..0x226cdc
    // (str.w 0 [r5,#0x460/#0x464/#0x468/#0x46c/#0x470]); no semantic
    // names evidenced (no body in this TU dereferences them).
    void *m_ptr460;            // +0x460
    void *m_ptr464;            // +0x464
    void *m_ptr468;            // +0x468
    void *m_ptr46c;            // +0x46c
    void *m_ptr470;            // +0x470

    int X264Encode(unsigned char *img, int *result);
    bool getIsConnect();
    void setIsConnect(bool v);
};

// ============================================================
// ClientAPI
// ============================================================

// ADDRESS: FIRMWAREEXE 0x00150994
// SYMBOL: _ZN9ClientAPI11clientCloseEv
void ClientAPI::clientClose()
{
    memset(m_buf, 0, 4096);
    m_len = 0;
    m_pos = 0;
    close(m_fd);
    m_fd = -1;
}

// ADDRESS: FIRMWAREEXE 0x001509b8
// SYMBOL: _ZN9ClientAPI10clientSendESs
int ClientAPI::clientSend(std::string data)
{
    return send(m_fd, data.c_str(), strlen(data.c_str()), 0);
}

#if defined(__has_include) && __has_include(<QtCore/QString>)
// ADDRESS: FIRMWAREEXE 0x001509d4
// SYMBOL: _ZN9ClientAPI9startReadEiPvj
int ClientAPI::startRead(int fd, void *buf, unsigned int count)
{
    int len;
    for (;;) {
        len = ::read(fd, buf, count);
        if (len >= 0)
            break;
        if (*__errno_location() != EINTR)
            break;
        qWarning() << __FUNCTION__ << "IOBase: read interrupted, read again";
    }
    return len;
}

// ADDRESS: FIRMWAREEXE 0x00150b98
// SYMBOL: _ZN9ClientAPI10startWriteEiPKvj
int ClientAPI::startWrite(int fd, const void *buf, unsigned int count)
{
    int len;
    for (;;) {
        len = ::write(fd, buf, count);
        if (len >= 0)
            break;
        if (*__errno_location() != EINTR)
            break;
        qWarning() << __FUNCTION__ << "IOBase: write interrupted, write again";
    }
    return len;
}

// ADDRESS: FIRMWAREEXE 0x00150d58
// SYMBOL: _ZN9ClientAPI9startOpenEv
int ClientAPI::startOpen()
{
    qDebug() << "../source/serial/clientAPI.cpp" << __FUNCTION__;
    int fd = socket(AF_UNIX, SOCK_STREAM, 0);
    int flags = fcntl(fd, F_GETFL);
    fcntl(fd, F_SETFL, flags | O_NONBLOCK);
    if (fd < 0) {
        qDebug("opening stream socket\n");
        return -1;
    }
    struct sockaddr_un addr;
    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, "/tmp/uds");
    while (connect(fd, reinterpret_cast<struct sockaddr *>(&addr), sizeof(addr)) != 0) {
        sleep(1);
    }
    qDebug("connect successful\n");
    return fd;
}
#endif

// ============================================================
// PolarClient (PolarClient.cpp) thread @0x0016af54
// Free polarUpdateStatus entry; default -O2 (file= this TU).
// ============================================================

// ADDRESS: FIRMWAREEXE 0x0016af54
// SYMBOL: _Z17polarUpdateStatusPv
void *polarUpdateStatus(void *arg)
{
    PolarClient *c = static_cast<PolarClient *>(arg);
    while (true) {
        pthread_testcancel();
        c->statusUpdate();
        c->polarPictureUpdate();
        sleep(5);
    }
}

// ============================================================
// DownLoadFile (DownLoadFile.cpp) @0x0016bda0
// Default -O2 (toml file= this TU); layout projection above.
// ============================================================

// ADDRESS: FIRMWAREEXE 0x0016bda0
// SYMBOL: _ZN12DownLoadFile14write_func_bufEPvjjS0_
size_t DownLoadFile::write_func_buf(void *ptr, size_t size, size_t nmemb, void *userdata)
{
    size_t total = size * nmemb;
    memcpy(userdata, ptr, total);
    return total;
}

// ADDRESS: FIRMWAREEXE 0x0016bdb4
// SYMBOL: _ZN12DownLoadFile10getTimeoutEv
long DownLoadFile::getTimeout()
{
    pthread_mutex_lock(&m_timeoutMtx);
    long v = m_timeout;
    pthread_mutex_unlock(&m_timeoutMtx);
    return v;
}

// ADDRESS: FIRMWAREEXE 0x0016bdd0
// SYMBOL: _ZN12DownLoadFile10setTimeoutEl
int DownLoadFile::setTimeout(long timeout)
{
    pthread_mutex_lock(&m_timeoutMtx);
    m_timeout = timeout;
    pthread_mutex_unlock(&m_timeoutMtx);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0016bdec
// SYMBOL: _ZN12DownLoadFile14getConnectTimeEv
long DownLoadFile::getConnectTime()
{
    pthread_mutex_lock(&m_connectMtx);
    long v = m_connectTime;
    pthread_mutex_unlock(&m_connectMtx);
    return v;
}

// ADDRESS: FIRMWAREEXE 0x0016be08
// SYMBOL: _ZN12DownLoadFile14setConnectTimeEl
int DownLoadFile::setConnectTime(long timeout)
{
    pthread_mutex_lock(&m_connectMtx);
    m_connectTime = timeout;
    pthread_mutex_unlock(&m_connectMtx);
    return 0;
}

// ============================================================
// AppClient (appClient.cpp) threads @0x001b9920/0x001cd5b0
// Free thread entry points driving AppClient; both default -O2
// (toml file= this TU). Consumed-class layout is the AppClient
// projection above; canonical AppClient TU is app_client.cpp.
// ============================================================

// ADDRESS: FIRMWAREEXE 0x001b9920
// SYMBOL: _Z14existOutThreadPv
void *existOutThread(void *arg)
{
    static_cast<AppClient *>(arg)->doExistOut();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x001cd5b0
// SYMBOL: _Z22appLocalFileListThreadPv
void *appLocalFileListThread(void *arg)
{
    AppClient *c = static_cast<AppClient *>(arg);
    c->m_localFileUpdateStatus = false;
    c->doLocalFileUpdate();
    c->m_localFileUpdateStatus = true;
    return 0;
}

// ============================================================
// AppNetworkManager (AppNetworkManager.cpp) @0x001d37d4
// Default -O2 (toml file= this TU); layout projection above.
// ============================================================

// ADDRESS: FIRMWAREEXE 0x001d37d4
// SYMBOL: _ZN17AppNetworkManager10getTimeoutEv
long AppNetworkManager::getTimeout()
{
    pthread_mutex_lock(&m_mtx);
    long v = m_timeout;
    pthread_mutex_unlock(&m_mtx);
    return v;
}

// ADDRESS: FIRMWAREEXE 0x001d37ec
// SYMBOL: _ZN17AppNetworkManager10setTimeoutEl
int AppNetworkManager::setTimeout(long timeout)
{
    pthread_mutex_lock(&m_mtx);
    m_timeout = timeout;
    pthread_mutex_unlock(&m_mtx);
    return 0;
}

// ============================================================
// HttpCmdManager (HttpCmdManager.cpp) @0x001ddf80
// Default -O2 (toml file= this TU); layout projection above.
// ============================================================

// ADDRESS: FIRMWAREEXE 0x001ddf80
// SYMBOL: _ZN14HttpCmdManager13httpCmdThreadEPv
void *HttpCmdManager::httpCmdThread(void *arg)
{
    if (!arg)
        pthread_exit(0);
    static_cast<HttpCmdManager *>(arg)->threadLoop();
    pthread_exit(0);
}

// ============================================================
// GlobalDomainManager (GlobalDomainManager.cpp)
// @0x001df264 size-only default -O2 (pad4 alignment anchor
// below) / @0x001e4f68 file= this TU default -O2.
// ============================================================

// 68B stock body = 56B code + 4B pad + 8B pool; GCC 8-aligns the
// literal pool, so the pad appears only at 4 mod 8 (stock 0x1df264).
// httpCmdThread above ends 0 mod 8 here, so this TU-local pad
// anchor (2B body + inter-function alignment, cf. print_ui.cpp
// print_cool_dec_pad4) inserts the 4B pad; removing it shrinks
// nextRandom 68B->64B. Fragile to preceding sizes; recheck via
// rebrew test.
__attribute__((used, noinline)) static void ff_batch7_net_pad4() {}

// ADDRESS: FIRMWAREEXE 0x001df264
// SYMBOL: _ZN19GlobalDomainManager10nextRandomEv
uint64_t GlobalDomainManager::nextRandom()
{
    m_rngState = m_rngState * 0x5851f42d4c957f2dULL + 0x14057b7ef767814fULL;
    return m_rngState >> 33;
}

// ADDRESS: FIRMWAREEXE 0x001e4f68
// SYMBOL: _ZN19GlobalDomainManager12domainThreadEPv
void *GlobalDomainManager::domainThread(void *arg)
{
    if (!arg)
        pthread_exit(0);
    static_cast<GlobalDomainManager *>(arg)->threadLoop();
    pthread_exit(0);
}

// ============================================================
// VideoNetwork (videoNetwork.cpp) @0x0020f914
// Default -O2 (toml file= this TU); layout projection above.
// ============================================================

// ADDRESS: FIRMWAREEXE 0x0020f914
// SYMBOL: _ZN12VideoNetwork10getTimeoutEv
long VideoNetwork::getTimeout()
{
    pthread_mutex_lock(&m_mtx);
    long v = m_timeout;
    pthread_mutex_unlock(&m_mtx);
    return v;
}

// ADDRESS: FIRMWAREEXE 0x0020f92c
// SYMBOL: _ZN12VideoNetwork10setTimeoutEl
int VideoNetwork::setTimeout(long timeout)
{
    pthread_mutex_lock(&m_mtx);
    m_timeout = timeout;
    pthread_mutex_unlock(&m_mtx);
    return 0;
}

// ============================================================
// OrcaMulticast (orcaMulticast.cpp) @0x0020fe64
// Accessors default -O2 (file= this TU); setBindStatus/
// setConnectMode below are size-only Qt-gated (-O2 -std=gnu++11
// + Qt include path, toml): never merge with -O0 TUs.
// ============================================================

// ADDRESS: FIRMWAREEXE 0x0020fe64
// SYMBOL: _ZN13OrcaMulticast14getConnectModeEv
uint8_t OrcaMulticast::getConnectMode()
{
    ffsdk::MutexLocker locker(&m_mutex);
    return m_connectMode;
}

// ADDRESS: FIRMWAREEXE 0x0020fe84
// SYMBOL: _ZN13OrcaMulticast13getBindStatusEv
uint8_t OrcaMulticast::getBindStatus()
{
    ffsdk::MutexLocker locker(&m_mutex);
    return m_bindStatus;
}

// ADDRESS: FIRMWAREEXE 0x0020fed4
// SYMBOL: _ZNK13OrcaMulticast6statusEv
OrcaConnectStatus OrcaMulticast::status() const
{
    ffsdk::MutexLocker locker(&m_mutex);
    return m_status;
}

// ADDRESS: FIRMWAREEXE 0x0020fef4
// SYMBOL: _ZN13OrcaMulticast9setStatusENS_13ConnectStatusE
void OrcaMulticast::setStatus(OrcaMulticast::ConnectStatus s)
{
    ffsdk::MutexLocker locker(&m_mutex);
    m_status = s;
}

// setBindStatus @0x210118 (530B) / setConnectMode @0x21032c (528B):
// both RELOC under the Qt cflags in rebrew-functions.toml.
// setBindStatus differs from setConnectMode only in the field
// type: m_bindStatus is uint8_t (strb.w raw @0x210266, no bool
// normalization), matching ff_batch9_dtors_extra.cpp; a bool
// field made GCC 4.9 emit the normalization sequence
// (adds r5,#0 / it ne / movne r5,#1, +10B SIZE_MISMATCH).
// Stock pattern (asm): MutexLocker(this+0x24) at sp+4, qDebug() <<
// "../source/httplib/orcaMulticast.cpp" << __FUNCTION__ << "mode: "
// << (int)mode, then strb mode to +0x21/+0x20 after ~QDebug,
// ~MutexLocker last. Gated on the Qt include path like
// ClientAPI::startRead above; the four accessors above are
// unaffected under the default no-Qt cflags.
#if defined(__has_include) && __has_include(<QtCore/QString>)
// ADDRESS: FIRMWAREEXE 0x00210118
// SYMBOL: _ZN13OrcaMulticast13setBindStatusEh
void OrcaMulticast::setBindStatus(unsigned char bindStatus)
{
    ffsdk::MutexLocker locker(&m_mutex);
    qDebug() << "../source/httplib/orcaMulticast.cpp" << "setBindStatus" << "mode: " << (int)bindStatus;
    m_bindStatus = bindStatus;
}

// ADDRESS: FIRMWAREEXE 0x0021032c
// SYMBOL: _ZN13OrcaMulticast14setConnectModeEh
void OrcaMulticast::setConnectMode(unsigned char mode)
{
    ffsdk::MutexLocker locker(&m_mutex);
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __FUNCTION__ << "mode: " << (int)mode;
    m_connectMode = mode;
}

#endif

// ============================================================
// RTMPControl (RTMPControl.cpp) @0x00226594
// get/setIsConnect default -O2 (file= this TU); X264Encode
// @0x002265d0 size-only default -O2. Layout projection above.
// ============================================================

// ADDRESS: FIRMWAREEXE 0x00226594
// SYMBOL: _ZN11RTMPControl12getIsConnectEv
bool RTMPControl::getIsConnect()
{
    m_mutex.lock();
    bool v = m_isConnect;
    m_mutex.unlock();
    return v;
}

// ADDRESS: FIRMWAREEXE 0x002265b0
// SYMBOL: _ZN11RTMPControl12setIsConnectEb
void RTMPControl::setIsConnect(bool v)
{
    m_mutex.lock();
    m_isConnect = v;
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x002265d0
// SYMBOL: _ZN11RTMPControl10X264EncodeEPhPi
int RTMPControl::X264Encode(unsigned char *img, int *result)
{
    x264_picture_t_stub pic;
    if (m_encodeFlag)
        return 0;
    // i is the guard result (0 on the loop path); seeding the loop
    // variable from it is what the stock codegen does (moveq/movne
    // into r3, reused as the loop index). dst0[i-1] after i += 2
    // likewise matches the stock add.w/strb [lr,#-1] scheduling.
    int i = (!img || !result);
    if (i)
        return 0;
    if (!m_x264Encoder)
        return 0;
    {
        unsigned char *dst1 = m_pic.plane[1] - 1;
        unsigned char *dst2 = m_pic.plane[2] - 1;
        unsigned char *dst0 = m_pic.plane[0];
        unsigned char *src = img;
        do {
            dst0[i] = img[i << 1];
            src += 4;
            *++dst1 = src[-3];
            i += 2;
            dst0[i - 1] = src[-2];
            *++dst2 = src[-1];
        } while (i != 307200);
    }
    x264_picture_init(&pic);
    if (x264_encoder_encode(m_x264Encoder, &m_nal, result, &m_pic, &pic) >= 0)
        return 1;
    puts("x264_encoder_encode");
    return 0;
}

#if defined(__has_include) && __has_include(<QtCore/QUrl>)
// urlEncode @0x001deb48 (242B stock, GlobalDomainManager.cpp TU):
// QString::fromAscii(input.data(), input.length()) at sp+4, two
// default QByteArray() args at sp+8/sp+12 sharing the shared_null
// Data* @0x6a1654 (ref-inc'd twice), QUrl::toPercentEncoding into
// sp+0, then std::string(encoded.constData(), encoded.size()) into the
// hidden return slot. EH pads destroy in reverse (result, include,
// exclude, QString).
// Qt includes hoisted to the QString block at TU top (verified
// RELOC; mid-file placement of this block breaks startRead/
// startWrite codegen in rebrew whole-file compiles, so the
// body stays tail-hosted in VA-inverted position).
// ADDRESS: FIRMWAREEXE 0x001deb48
// SYMBOL: _ZL9urlEncodeRKSs
__attribute__((used)) static std::string urlEncode(const std::string &input)
{
    QByteArray encoded = QUrl::toPercentEncoding(QString::fromAscii(input.data(), static_cast<int>(input.length())));
    return std::string(encoded.constData(), encoded.size());
}
#endif

// NimDisconnectCB @0x2551b0 / NimLogoutCB @0x255360 consolidated
// into nim_manager.cpp (same nimManager.cpp TU, -O2); rehome
// rebinds their toml file= entries there. See nim_manager.cpp.
