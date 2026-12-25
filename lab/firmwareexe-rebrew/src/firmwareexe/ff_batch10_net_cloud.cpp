#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/time.h>
#include <iostream>
#include <memory>
#include <vector>

// TU layout (consolidated): -O2 -std=gnu++11 -ffunction-sections net/cloud
// STT_FILE provenance (cpp_elf_import.py tus): AppClient x9 +
// AppRegInfo copy-ctor -> appClient.cpp (../source/app/appClient.cpp
// per `rebrew source units`); UpdateManager x2 ->
// UpdateManager.cpp; DownLoadFile::postFormData ->
// DownLoadFile.cpp; HttpCmdManager ~HttpCmdManager ->
// HttpCmdManager.cpp; GlobalDomainManager x3 ->
// GlobalDomainManager.cpp; VideoNetwork::post ->
// videoNetwork.cpp; NimManager::sendP2PDataMsg ->
// nimManager.cpp (../source/app/nimManager.cpp);
// MqttManager::qt_static_metacall -> moc_mqttManager.cpp (moc
// unit, grouped separately below). Flags differ from class homes
// (app_client.cpp = plain -O2, no -ffunction-sections; camera/
// Qt TUs = Qt -O2), so AppClient must not fold there without
// re-testing under house flags; re-probed 2026-12-14 (rebrew
// 6.154.0): `source rehome` refuses C++ methods and
// `source binding rebind` refuses every .cpp (missing source_ext
// in project config, cf. ff_batch7_app.cpp). Bodies stay grouped
// by owning class below with shared stubs hoisted once.
// cluster (rebrew-functions.toml: 18 bound anchors sharing these
// cflags and verified RELOC; `rebrew test` on this TU checks all 18.
// (Was 19: verdict-only GDM ctor 0x001dec3c consolidated into
// global_domain_manager.cpp 2026-12-14, its class home.)
// Bound-flag probe 2026-12-14 (rebrew 6.154.0, at probe time 19
// anchors incl. 0x001dec3c verdict-only, whose toml row then lacked
// file/kind/name fields): match-lib --dry-run matches 24 (19 anchors
// + HttpCmdManager/GlobalDomainManager D0 dtors bound in
// ff_batch7_dtors.cpp + region_domains dtor bound in
// ff_batch9_struct_dtors.cpp + 2 weak libstdc++ helpers sourceless
// LIBRARY @0x0003288c note="boost 1.58.0" (stale: std::string rep,
// see ff_batch9_polish.cpp) and @0x0005dbd0 note="Qt 4.8.6"
// (stale: std::ctype, libstdc++). No first-party VA here is
// mis-tagged LIBRARY; toml note fixes are outside this TU.
// Re-probed 2026-12-14 (AUTO_FIX, rebrew 6.154.0, bound
// -O2 -std=gnu++11 -ffunction-sections): now 29 matched (1 EXACT +
// 28 RELOC, 9472B) = 18 bound anchors + HttpCmdManager D0
// @0x001d7d14 / GlobalDomainManager D0 @0x001dfe20 + dispose/ctype
// helpers above + MqttManager sig emitters @0x00268624..0x002689a4
// (canonical binds in mqtt_update_mgr.cpp, emit-only here). All
// already correctly tagged FUNCTION/LIBRARY in toml; 0 new.
// All class decls hoisted above in body/VA order (support decls
// FanRunInfo/ffsdk::Singleton<FanRunInfo>, AppNetworkManager/region_domains/nowMs
// interleaved at first use; decl text unchanged by the reorder).
// Anchored bodies emitted in VA order grouped by owning class
// (UpdateManager
// 0x156640..0x158ec8, DownLoadFile 0x16beb4, AppClient
// 0x1b0ccc..0x1c89a0, AppRegInfo 0x001d161c, HttpCmdManager 0x1d7a48,
// GlobalDomainManager 0x1df2a8..0x1dfb24 (ctor 0x1dec3c now in
// global_domain_manager.cpp), VideoNetwork 0x20fa80,
// NimManager 0x259fcc, MqttManager::qt_static_metacall 0x2686b8 moc unit).
// AppClient stays flat-headed per the note at its decl (do not derive
// from stub QObject here). moc bodies for these classes live in the
// moc_* TUs except the MqttManager static_metacall above. Companions
// bound elsewhere (GDM qt_static 0x00270040 in
// ff_batch9_dtors_extra.cpp, HttpCmdManager qt_static 0x0026fee0 in
// moc_metacall.cpp, MqttManager qt_metacall in mqtt_update_mgr.cpp)
// stay until rebind can discover .cpp sources. Bodies unchanged; do
// not merge with -O0 ffsdk/OSS library TUs or plain -O2 Qt TUs.
// Rehome re-probe 2026-12-15 (rebrew 6.154.0): short-name rehome
// dry-runs for calcNextRefreshMs -> global_domain_manager.cpp
// (staged body present), but a live short-name rehome rewrites the
// toml symbol to _calcNextRefreshMs and drops the mangled name,
// breaking extraction (STUB) until manually repaired -- the same
// barrier as global_domain_manager.cpp's staged-body note. The GDM
// members here (calcNextRefreshMs, ~GlobalDomainManager) therefore
// stay bound in this TU; only free-function rehome (domainsEqual)
// preserves symbols, and that still needs the source anchor removed
// atomically. No body moved this run.
extern "C" {
typedef void CURL;
struct curl_slist;
struct curl_httppost;
CURL *curl_easy_init(void);
void curl_easy_cleanup(CURL *curl);
int curl_easy_setopt(CURL *curl, int option, ...);
int curl_easy_perform(CURL *curl);
int curl_formadd(struct curl_httppost **httppost, struct curl_httppost **last_post, ...);
struct curl_slist *curl_slist_append(struct curl_slist *list, const char *string);
void curl_slist_free_all(struct curl_slist *list);
void curl_global_cleanup(void);
int curl_global_init(long flags);
}

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
    // Qt 4.8.6 QMetaObject is 16B on ARM32: struct {superdata,
    // stringdata, data, extradata} d (qobjectdefs.h:469-474); the
    // 4th word points at QMetaObjectExtraData (objects +
    // static_metacall), e.g. _ZN11MqttManager16staticMetaObjectE
    // @0x003d7398 word4=0x3d7640. Per .symtab every
    // staticMetaObject is 16B OBJECT in .rodata. Empty stub was 1B.
    const QMetaObject *superdata;
    const char *stringdata;
    const uint *data;
    const void *extradata;
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};

class QEvent;
class QTimerEvent;
class QChildEvent;
class QObject {
public:
    explicit QObject(QObject *parent = 0);
    // Qt4.8.6 QObject virtual order per stock 56B vtables
    // (_ZTV14HttpCmdManager/_ZTV19GlobalDomainManager, 12 slots):
    // metaObject, qt_metacast, qt_metacall, ~D1/D2, ~D0, event,
    // (slot3 raw word names HttpCmdManager D2 / GlobalDomainManager
    // D1 @0x3e4d60+20/@0x3e4e90+20; D1==D2 same VA, aliases)
    // eventFilter, timerEvent, childEvent, customEvent,
    // connectNotify, disconnectNotify. Declaring only ~QObject
    // emitted 16B vtables for HttpCmdManager/GlobalDomainManager
    // (2 slots) and put their dtors at slots 0/1 instead of 3/4.
    virtual const struct QMetaObject *metaObject() const;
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
    // d_ptr at +0x04 (after vptr at +0x00); declared after the
    // virtuals so it does not precede the vptr in source order.
    // Stock QObject is 8B (vptr + d_ptr); derived members start +0x08.
    // Real type is QScopedPointer<QObjectData> (qobject.h:320, 4B
    // wrapper); spelled as that wrapper here (was void*) -- same
    // size, d_ptr untouched in this TU.
    struct QObjectData;
    struct QScopedPointer { QObjectData *d; };
    QScopedPointer d_ptr;
};

typedef char netcloud_qobject_size[(sizeof(QObject) == 0x08) ? 1 : -1];
typedef char netcloud_qobject_dptr_off[(offsetof(QObject, d_ptr) == 0x04) ? 1 : -1];

// Real Qt 4.8.6 QMutex (single QMutexData* d, 4B on ARM32; qmutex.h)
// when built with the Qt include path; stub fallback preserves RELOC
// matches under the default no-Qt cflags recorded in
// rebrew-functions.toml. Stub member `void *d` matches the real header
// layout (sizeof(QMutex)==4), so m_mutex at +0x14 in
// GlobalDomainManager/HttpCmdManager below is unchanged either way.
#if defined(__has_include) && __has_include(<QtCore/QMutex>)
#include <QtCore/QMutex>
#if defined(__has_include) && __has_include(<QtCore/QMutexLocker>)
#include <QtCore/QMutexLocker>
#endif
#else
class QMutex {
public:
    enum RecursionMode { NonRecursive, Recursive };
    explicit QMutex(RecursionMode mode = NonRecursive);
    ~QMutex();
    // Real Qt 4.8.6 qmutex.h:98 `QMutexData *d;` (4B); named type
    // matches upstream (was void*), same size/codegen.
    struct QMutexData;
    QMutexData *d;
};
#endif

namespace ffsdk {
// Canonical per ffsdk.cpp: sole member is pthread_mutex_t (24B ARM32).
class Mutex {
public:
    pthread_mutex_t m_mutex; // +0x00 (was uint8_t pad[0x18], same size)
    void lock();
    void unlock();
};

class MutexLocker {
public:
    Mutex *m_mutex;
    explicit MutexLocker(Mutex *m);
    ~MutexLocker();
};
}

// _ZTI13UpdateManager @0x3de018 base _ZTI7QObject (0x6a14d8);
// canonical layout in ff_batch9_final_o2.cpp (QObject head 8B,
// ctor calls QObjectC2). This TU's bodies touch only m_packets.
class UpdateManager : public QObject {
public:
    struct download_packet_info {
        int type;
        std::string path;
        std::string url;
        std::string md5;
    };

    // 16B .rodata OBJECT @0x003ddf28 (_ZN13UpdateManager16staticMetaObjectE);
    // qt_meta_data @0x003ddf90: 3 signals (signalCount=3).
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2]; // _ZN13UpdateManager25staticMetaObjectExtraDataE @0x3de060 8B .rodata sec15 {0,qt_static_metacall@0x26c285} (SMO word3; lone void* would type it 4B)
    std::vector<download_packet_info> m_packets; // +8 (QObject base +0x00..+0x07)
    int getFileMD5SUM(std::string &path, std::string &md5);
    int checkPacketDamage(std::string &path, std::string &expectedMd5);
    int checkAllPacketDamage();
};

class DownLoadFile {
public:
    static size_t write_func_buf(void *ptr, size_t size, size_t nmemb, void *userdata);
    int postFormData(
        const std::string &key, const std::string &bucket, const std::string &acl,
        const std::string &alg, const std::string &cred, const std::string &date,
        const std::string &policy, const std::string &sig,
        std::string url, std::string filePath, char *outBuf);
};

struct AppRegInfo {
    // Canonical per ff_batch9_struct_dtors.cpp AppRegInfo (ff_batch8_app_helpers.cpp spelling s00..s40/u48/s50..s7c; offsets unchanged, implicit +0x44 pad before u48 alignment).
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c, s20, s24;
    int i28, i2c;
    std::string s30, s34, s38, s3c, s40;
    uint64_t u48; // +0x48
    std::string s50, s54, s58, s5c, s60, s64, s68, s6c, s70, s74, s78, s7c;

    AppRegInfo(const AppRegInfo &other);
};

struct AppPrintingInfo {
    std::string s0;        // +0x00
    std::string s1;        // +0x04
    std::string thumUrl;   // +0x08
    std::string s3;        // +0x0c
    float u0;              // +0x10
    int u1, u2, u3, u4, u5, u6; // +0x14..0x28
    float u7;              // +0x2c
    int u8, u9, u10, u11;  // +0x30..0x3c
    float u12, u13, u14;   // +0x40..0x48
    std::string s4;        // +0x4c
    std::string s5;        // +0x50
};

struct AppPostStatus {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c;
    std::string s20, s24, s28, s2c, s30, s34, s38, s3c;
    int i40, i44;
    float i48;
    int i4c, i50, i54, i58, i5c;
    int i60, i64, i68, i6c, i70, i74, i78, i7c;
    std::string s80, s84;
    int i88;
    float i8c;
    std::string s90, s94, s98, s9c, sa0, sa4, sa8;
    int iac;
    AppPrintingInfo printingInfo; // +0xb0..0x100
    bool b104;
    bool b105;
};

// Stock base is QObject (_ZTI9AppClient @0x3e4c60 -> _ZTI7QObject;
// ff_batch7_app.cpp), but this TU must NOT name it: with the stub
// QObject (vptr + d_ptr only, no complete dtor chain declared),
// deriving here makes initData/get*/set* emit base/member cleanup
// for the parts this TU does not model and breaks every match
// (verified: NEAR_MATCHING/SIZE_MISMATCH). Keep the flat head;
// offsets below already include the 8B QObject head.
struct AppDelayVideoInfo {
    // Canonical per app_client.cpp / ff_batch9_struct_dtors.cpp
    // (setDelayVideoInfo @0x1c21b8 debug strings: jobID @0x3c238c
    // loaded +0x204, authToken @0x3c23a8 +0x208, deviceId @0x3c23c8
    // +0x210-relative +0x204; +0x0c/+0x10 never logged, kept offset-named).
    std::string jobID;      // +0x00
    std::string authToken;  // +0x04
    std::string deviceId;   // +0x08
    std::string s_3;        // +0x0c (copied @0x1c2224, never logged)
    std::string s_4;        // +0x10 (no evidenced name)
};

class AppClient {
public:
    // Flat head (see note below: do not derive from stub QObject).
    // m_isCnt +0x08 carved per app_client.cpp (doNimDisconnected
    // strb [r5,#8]); offsets unchanged, no body here accesses it.
    uint8_t pad0[0x08]; // QObject head (flat, see below)
    bool m_isCnt;       // +0x08 (app_client.cpp canonical)
    uint8_t pad0a[0x07]; // +0x09..+0x0f
    AppRegInfo m_regInfo;           // +0x10 (size 0x80 -> 0x90)
    AppPostStatus m_postStatus;     // +0x90 (size 0x108 -> 0x198)
    std::string m_s198;             // +0x198
    std::string m_s19c;             // +0x19c
    std::string m_s1a0;             // +0x1a0
    uint8_t pad0b[0x0c];
    AppPrintingInfo m_printingInfo; // +0x1b0 (size 0x54 -> 0x204)
    AppDelayVideoInfo m_delayVideoInfo; // +0x204 (size 0x14 -> 0x218;
                                        // app_client.cpp canonical; was
                                        // m_s204..m_s214 strings)
    std::string m_s218, m_s21c, m_s220, m_s224;         // +0x218..0x224
    std::string m_s228, m_s22c, m_s230, m_s234;         // +0x228..0x234
    uint8_t pad0c[0x268 - 0x238];
    bool m_nimBind;                 // +0x268 (app_client.cpp/ff_batch8_ui_dialogs.cpp canonical)
    bool m_nimOnline;               // +0x269 (app_client.cpp/ff_batch8_ui_dialogs.cpp canonical)
    uint8_t pad0c2[0x270 - 0x26a];
    class NimManager *m_nimManager; // +0x270 (app_client.cpp/ff_batch8_ui_dialogs.cpp canonical)
    uint8_t pad0c3[0x04];           // +0x274..0x277
    std::string m_s278, m_s27c;     // +0x278..0x27c (initData-cleared strings)
    uint64_t m_u280;                // +0x280 (name not evidenced; cf. AppClient.h reserved_274_ span, typed here per initData use)
    std::string m_s288, m_s28c, m_s290; // +0x288..0x290 (initData-cleared strings)
    uint8_t pad0d[0x04];            // +0x294..0x297
    class MqttManager *m_mqttManager; // +0x298 (app_client.cpp/ff_batch8_ui_dialogs.cpp canonical)
    class HttpCmdManager *m_httpCmdManager; // +0x29c (app_client.cpp/ff_batch8_ui_dialogs.cpp canonical)
    std::string m_s2a0, m_s2a4, m_s2a8, m_s2ac, m_s2b0, m_s2b4; // +0x2a0..0x2b4
    uint8_t pad0e[0x04];
    std::string m_s2bc, m_s2c0;     // +0x2bc..0x2c0
    uint8_t pad1a[0x04];            // +0x2c4..0x2c7
    std::string m_strUploadStatus;  // +0x2c8 (AppClient.h canonical; was m_str2c8)
    std::string m_str2cc;           // +0x2cc (app_client.cpp/ff_batch8_ui_dialogs.cpp canonical)
    uint8_t pad1b[0x04];
    int m_downloadProgress;         // +0x2d4 (app_client.cpp/ff_batch8_ui_dialogs.cpp canonical)
    uint8_t pad1c[0x04];
    bool m_quickPost;               // +0x2dc (app_client.cpp/ff_batch8_ui_dialogs.cpp canonical)
    uint8_t pad1d[0x03];
    std::string m_baseUrl;          // +0x2e0 (app_client.cpp/ff_batch8_ui_dialogs.cpp canonical)
    pthread_mutex_t m_baseUrlMutex; // +0x2e4 (app_client.cpp canonical, 0x18B -> 0x2fc)
    class GlobalDomainManager *m_domainMgr; // +0x2fc (app_client.cpp/ff_batch8_ui_dialogs.cpp canonical)
    uint8_t pad1e[0x04];
    pthread_mutex_t m_regMutex;     // +0x304 (size 0x18 -> 0x31c)
    pthread_mutex_t m_postMutex;    // +0x31c (size 0x18 -> 0x334)
    pthread_mutex_t m_quickPostMutex; // +0x334 (app_client.cpp canonical, 0x18B -> 0x34c)
    uint8_t pad2a[0x380 - 0x34c];
    pthread_mutex_t m_downloadMutex; // +0x380 (app_client.cpp canonical, 0x18B -> 0x398)
    ffsdk::Mutex m_printingMutex;   // +0x398 (size 0x18 -> 0x3b0)
    ffsdk::Mutex m_jobMutex;        // +0x3b0 (app_client.cpp canonical, 0x18B -> 0x3c8)
    std::string m_jobId;            // +0x3c8 (app_client.cpp canonical)
    uint8_t pad3a[0x04];
    std::string m_sliceTaskId;      // +0x3d0 (app_client.cpp canonical)
    uint8_t pad3[0x400 - 0x3d4];
    int m_retryTimes;               // +0x400 (canonical app_client.cpp/
                                    // ff_batch8_ui_dialogs.cpp: ++ and
                                    // emitRetryTimes in doNimDisconnected)
    uint8_t pad4[0x20];
    std::string m_s424;             // +0x424

    void initData();
    void parseResponse(std::string msg, std::string src);
    int getAppRegInfo(AppRegInfo &info);
    int getAppPostStatus(AppPostStatus &status);
    int setAppPostStatus(AppPostStatus &status);
    void setPrintingInfo(AppPrintingInfo &info);
    std::string getLightStatus();
    void slotMqttMsg(std::string msg);
    void slotHttpCmdMsg(std::string msg);
};

// Stock getFanInfo() returns this (FanRunInfo*, _ZN10FanRunInfo10getFanInfoEv
// @0x184b70 sz28: MutexLocker(this+12) then mov r0,r4); there is no
// separate FanInfo type in .symtab. Canonical layout (ff_batch7_extra.cpp /
// ff_batch10_o0_sdk_o2.cpp FanRunInfo: 12 bools +0x00..+0x0b, mutex +12):
// evidenced names only -- chamberFan +0x02 (flashforge_ui.cpp/ff_batch11_dialogs.cpp
// getFanInfo()->chamberFan), light +0x04 (getLightStatus below reads it
// through this accessor), tvocFanOn +0x0a (serial_object.cpp FanRunInfo::tvocFanOn).
// Previous uint8_t pad hid the 12-bool block and made sizeof 0x24;
// Mutex at +12 now keeps sizeof == 0x24 (0x0c + 0x18). getLightStatus
// touches only light (+0x04), so codegen is unchanged.
class FanRunInfo {
public:
    bool b0;         // +0x00
    bool b1;         // +0x01
    bool chamberFan; // +0x02
    bool b3;         // +0x03
    bool light;      // +0x04
    bool b5;         // +0x05
    bool b6;         // +0x06
    bool b7;         // +0x07
    bool b8;         // +0x08
    bool b9;         // +0x09
    bool tvocFanOn;  // +0x0a
    bool b11;        // +0x0b
    ffsdk::Mutex m_mutex; // +0x0c (MutexLocker(this+12) in getFanInfo)
    FanRunInfo();
    ~FanRunInfo();
    FanRunInfo *getFanInfo();
};

// Stock singleton storage is ffsdk::Singleton<FanRunInfo>, not
// FanRunInfo members: firmwareExe .symtab (.bss sec26, UNIQUE)
// _ZN5ffsdk9SingletonI10FanRunInfoE7m_mutexE sz24 @0x6a189c,
// _ZN5ffsdk9SingletonI10FanRunInfoE10m_instanceE sz4 @0x6a18b4
// (unique_ptr sole member), instance()
// _ZN5ffsdk9SingletonI10FanRunInfoE8instanceEv @0xcc92d sz94 WEAK.
// Canonical defs: main_window.cpp / ff_batch10_o0_sdk_o2.cpp.
namespace ffsdk {
template <typename T>
class Singleton {
public:
    static Mutex m_mutex;
    static std::unique_ptr<T> m_instance;
    static T *instance();
};

template <>
inline FanRunInfo *Singleton<FanRunInfo>::instance()
{
    if (!Singleton<FanRunInfo>::m_instance) {
        MutexLocker locker(&Singleton<FanRunInfo>::m_mutex);
        if (!Singleton<FanRunInfo>::m_instance) {
            Singleton<FanRunInfo>::m_instance.reset(new FanRunInfo());
        }
    }
    return Singleton<FanRunInfo>::m_instance.get();
}
} // namespace ffsdk

// Canonical head per ff_batch7_net.cpp get/setTimeout (@0x1d37d4/
// @0x1d37ec: lock m_mtx +0x04 around m_timeout +0x00) and stock ctor
// @0x1d3b28 (str timeout [r6,#0], pthread_mutex_init(this+4)
// @0x1d3c20; dtor @0x1d39a8 destroys this+4 @0x1d3aa6). sizeof is
// 0x20, not 0x1c: GlobalDomainManager ctor @0x1dec6a does
// `movs r0,#32` before _Znwj for `new AppNetworkManager(10)` --
// so a 4B trailing pad follows the mutex. Static callbacks per
// .symtab (ff_batch7_app.cpp write_func_common/download); no
// write_file_func symbol exists.
class AppNetworkManager {
public:
    long m_timeout;        // +0x00
    pthread_mutex_t m_mtx; // +0x04 (24B -> +0x1c)
    uint8_t m_padTail[4];  // +0x1c..0x1f (sizeof 0x20, see above; canonical m_pad44 naming)
    explicit AppNetworkManager(long timeout);
    ~AppNetworkManager();
    static size_t write_func_common(void *ptr, size_t size, size_t nmemb, void *userdata);
    static size_t write_func_download(void *ptr, size_t size, size_t nmemb, void *userdata);
    int download(const std::string &url, const std::string &savePath, int (*progressCb)(void *, double, double, double, double), void *progressData);
};

class HttpCmdManager : public QObject {
public:
    struct AckItem {
        std::string a;
        std::string b;
        std::string c;
        std::string d;
        std::string e;
    };

    bool m_stop;                  // +0x08
    volatile bool m_mqttOnline;   // +0x09 (volatile per ff_batch11_serial_app.cpp:
                                  // isMqttOnline emits ldrb+uxtb; codegen-neutral here)
    pthread_t m_thread;           // +0x0c
    bool m_threadStarted;         // +0x10
    QMutex m_mutex;               // +0x14
    std::vector<AckItem> m_acks;  // +0x18 (size 0x0c -> 0x24)
    // Request strings per ff_batch11_serial_app.cpp: start() @0x1dada4
    // stores arg1/2/3 -> +0x24/+0x28/+0x2c, labels "baseUrl="/"authToken="/
    // "clientId=" built from them; updateAuthToken stores into +0x28.
    std::string m_baseUrl;        // +0x24
    std::string m_authToken;      // +0x28
    std::string m_clientId;       // +0x2c
    uint64_t m_cmdLastMsgId;      // +0x30 (start 4th arg; Config::getCmdLastMsgId)
    uint32_t m_u38;               // +0x38
    uint64_t m_u40;               // +0x40
    uint64_t m_u48;               // +0x48
    AppNetworkManager *m_net;     // +0x50

    // 16B .rodata OBJECT @0x003e4cb0 (_ZN14HttpCmdManager16staticMetaObjectE);
    // qt_meta_data @0x003e4cec: 1 signal sigCmdMsg(0).
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2]; // _ZN14HttpCmdManager25staticMetaObjectExtraDataE @0x3e4d98 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
    // Stock slots 0-2: _ZNK14HttpCmdManager10metaObjectEv
    // @0x26fecc, qt_metacast @0x26ffd4, qt_metacall @0x270000
    // (moc TUs). Same key-function fix as GlobalDomainManager.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~HttpCmdManager();
    void stop();
    void sigCmdMsg(std::string _t1);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// Field JSON keys per Config::setRegionDomains @0xf47e0 (movw/movt
// string loads in offset order): appUrl@0x3adde0, sliceWeb@0x3ade04,
// web@0x3ade10, version@0x39792c, report@0x3ade14 for +0x00..+0x10.
// ff_batch10_small.cpp's cloud_domain/mqtt_domain/... keys are
// not in firmwareExe .rodata and do not match these loads; do not
// trust that TU's key strings.
struct region_domains {
    std::string appUrl;    // +0x00
    std::string sliceWeb;  // +0x04
    std::string web;       // +0x08
    std::string version;   // +0x0c
    std::string report;    // +0x10
};

static inline uint64_t nowMs() {
    struct timeval tv;
    gettimeofday(&tv, 0);
    return static_cast<uint64_t>(tv.tv_sec) * 1000 + static_cast<uint64_t>(tv.tv_usec / 1000);
}

class GlobalDomainManager : public QObject {
public:
    // 16B .rodata OBJECT @0x003e4da0 (_ZN19GlobalDomainManager16staticMetaObjectE);
    // qt_meta_data @0x003e4e04: 2 signals sigDomainChanged(0)/sigAccountCleared(1).
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2]; // _ZN19GlobalDomainManager25staticMetaObjectExtraDataE @0x3e4ec8 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
    volatile bool m_stop;         // +0x08
    volatile pthread_t m_thread;  // +0x0c
    bool m_threadStarted;         // +0x10
    QMutex m_mutex;               // +0x14
    std::string m_baseUrl;        // +0x18 (urlEncode input in doPullOnce @0x1e2952, prepended to "/global/v1/domains/query"; setDeviceInfo stores only +0x1c..+0x27)
    std::string m_deviceId;       // +0x1c ("sn=" arg in doPullOnce @0x1e3116)
    std::string m_model;          // +0x20 ("model=" arg in doPullOnce @0x1e2b7e; was m_deviceType)
    std::string m_fwVersion;      // +0x24 ("fw_version=" arg in doPullOnce @0x1e2bda; was m_checkCode)
    region_domains m_domains;     // +0x28
    bool m_forceRefresh;          // +0x3c
    bool m_accelerate;            // +0x3d (setAccelerate @0x1e0068; was m_b3d)
    bool m_keepAlive;             // +0x3e (setKeepAlive @0x1e0334; calcNextRefreshMs
                                  // branches on it; was m_fastRefresh)
    // Alignment pads spelled per canonical global_domain_manager.cpp /
    // include/classes/GlobalDomainManager.h (m_pad3f aligns
    // m_failCount +0x40; m_pad44[4] aligns m_nextRefreshMs +0x48).
    // Formerly implicit via alignment; explicit spelling is
    // offset-identical and unaccessed here (calcNextRefreshMs touches
    // m_keepAlive/m_nextRefreshMs only).
    uint8_t m_pad3f;              // +0x3f
    uint32_t m_failCount;         // +0x40
    uint8_t m_pad44[4];           // +0x44..+0x47
    uint64_t m_nextRefreshMs;     // +0x48
    uint64_t m_rngState;          // +0x50
    uint32_t m_emptyDataCount;    // +0x58
    AppNetworkManager *m_net;     // +0x5c

    explicit GlobalDomainManager(QObject *parent = 0);
    // Stock vtable slots 0-2 are the derived moc functions
    // (_ZNK19GlobalDomainManager10metaObjectEv @0x27002c,
    // qt_metacast @0x270158, qt_metacall @0x270184 in
    // moc_meta_object.cpp/moc_metacast.cpp/other moc TUs), not
    // QObject's. Declaring the overrides here makes the key
    // function (first non-inline virtual) external, so this TU
    // references _ZTV19GlobalDomainManager/derived slots instead
    // of emitting a local 56B vtable with QObject slots 0-2.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~GlobalDomainManager();
    void stop();
    uint64_t nextRandom();
    uint64_t calcNextRefreshMs();
    void sigDomainChanged(std::string _t1);
    void sigAccountCleared();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// Canonical per ff_batch10_o0_sdk2.cpp MemoryStruct (write_func
// realloc buffer): memory/size/cap @+0x00/+0x04/+0x08. VideoNetwork::
// post zeroes memory/size only; cap stays uninitialized there too.
struct MemoryStruct {
    char *memory;
    size_t size;
    size_t cap;
};

class VideoNetwork {
public:
    long m_timeout;
    // Stock callback is write_func_common (@0x20f875,
    // _ZN12VideoNetwork17write_func_commonEPvjjS0_, defined in
    // ff_batch7_app.cpp): post materializes 0x20f875 (movw 0xf875 /
    // movt 0x20) for CURLOPT_WRITEFUNCTION (20011), so the former
    // write_func spelling mangled to a phantom absent from .symtab.
    static size_t write_func_common(void *ptr, size_t size, size_t nmemb, void *userdata);
    int post(const std::string &url, const std::vector<std::string> &headers, const std::string &body, std::string &out);
};

// _ZTI10NimManager @0x3e7948 base _ZTI7QObject; canonical layout
// (QObject 8B head, m_regInfo_ab_id_c +0x08..+0x1b, m_connectStatus/
// m_kickout +0x28/+0x29, m_delayLogin +0x34) in nim_manager.cpp. Only
// the +0x1c/+0x20 strings and +0x30 toggle are used by this TU.
class NimManager : public QObject {
public:
    // 16B .rodata OBJECT @0x003e7788 (_ZN10NimManager16staticMetaObjectE);
    // qt_meta_data @0x003e7848: signals 0..6 sigNimConnected..sigUpdateMsg.
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2]; // _ZN10NimManager25staticMetaObjectExtraDataE @0x3e7990 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
    uint8_t m_regInfo_ab_id_c[0x14]; // +0x08..+0x1b m_regInfo.a/b/id/c flat head (nim_manager.cpp canonical)
    std::string m_regInfo_d; // +0x1c m_regInfo.d (nim_manager.cpp canonical; sendP2PDataMsg target, was m_s1c)
    std::string m_regInfo_e; // +0x20 m_regInfo.e (nim_manager.cpp canonical; sendP2PDataMsg target, was m_s20)
    uint8_t pad24[0x04];  // +0x24..+0x27
    bool m_connectStatus; // +0x28
    bool m_kickout;       // +0x29
    uint8_t pad2a[0x06];  // +0x2a..+0x2f
    bool m_b30;        // +0x30 (sendP2PDataMsg toggle; nim_manager.cpp m_b30)
    bool m_b31;        // +0x31 (nim_manager.cpp ctor strb 0 @0x255e5c; name not evidenced)
    bool m_b32;        // +0x32 (nim_manager.cpp ctor strb 0 @0x255e62; name not evidenced)
    bool m_b33;        // +0x33 (nim_manager.cpp ctor strb 0 @0x255e68; name not evidenced)
    bool m_delayLogin; // +0x34 (nim_manager.cpp canonical)

    void nimP2PSendMessage(std::string msg, std::string target);
    void sendP2PDataMsg(std::string msg);
};

class MqttManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2]; // _ZN11MqttManager25staticMetaObjectExtraDataE @0x3d7640 8B .rodata sec15 {0,qt_static_metacall@0x2686b9} (SMO word3; lone void* would type it 4B)
    // Signal names/indices per qt_meta_stringdata_MqttManager
    // @0x3d73a8 (mqtt_update_mgr.cpp): 0 sigMqttConnected,
    // 1 sigMqttDisconnected, 2 sigMqttLoginFailed, 3 sigLogouted,
    // 4 sigUpdateMsg, 5 sigPrivateNoticeMsg, 6 sigSystemNoticeMsg,
    // 7 sigNimRecvMsg, 8 sigMqttConnectLost; 9 onReconnectedSuccess.
    // Out-of-line (defined below): in-class inline spellings
    // emitted no _ZN11MqttManager* symbols and suppressed the
    // native _ZTV11MqttManager (56B OBJECT GLOBAL .rodata sec15).
    // cf. mqtt_update_mgr.cpp canonical emitter spellings.
    void sigMqttConnected();
    void sigMqttDisconnected();
    void sigMqttLoginFailed();
    void sigLogouted();
    void sigUpdateMsg();
    void sigPrivateNoticeMsg(std::string a, std::string b, std::string c);
    void sigSystemNoticeMsg(std::string a, std::string b);
    void sigNimRecvMsg(const std::string &_t1);
    void sigMqttConnectLost();
    void onReconnectedSuccess();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ============================================================
// Bodies in VA order (one block per class cluster)
// ============================================================

// --- UpdateManager (packet damage) ---
// ADDRESS: FIRMWAREEXE 0x00156640
// SYMBOL: _ZN13UpdateManager17checkPacketDamageERSsS0_
int UpdateManager::checkPacketDamage(std::string &path, std::string &expectedMd5)
{
    int ret = access(path.c_str(), 0);
    if (ret != 0) {
        return ret;
    }
    std::string md5;
    getFileMD5SUM(path, md5);
    if (md5 != expectedMd5) {
        unlink(path.c_str());
        return -1;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00158ec8
// SYMBOL: _ZN13UpdateManager20checkAllPacketDamageEv
int UpdateManager::checkAllPacketDamage()
{
    for (auto item : m_packets) {
        if (checkPacketDamage(item.path, item.md5) != 0) {
            unlink(item.path.c_str());
            return -1;
        }
    }
    return 0;
}

// --- DownLoadFile ---
// ADDRESS: FIRMWAREEXE 0x0016beb4
// SYMBOL: _ZN12DownLoadFile12postFormDataERKSsS1_S1_S1_S1_S1_S1_S1_SsSsPc
int DownLoadFile::postFormData(
    const std::string &key, const std::string &bucket, const std::string &acl,
    const std::string &alg, const std::string &cred, const std::string &date,
    const std::string &policy, const std::string &sig,
    std::string url, std::string filePath, char *outBuf)
{
    struct curl_httppost *post = 0;
    struct curl_httppost *last = 0;
    int ret = -1;
    CURL *curl = curl_easy_init();
    if (curl) {
        curl_formadd(&post, &last, 1, "key", 5, key.c_str(), 17);
        curl_formadd(&post, &last, 1, "bucket", 5, bucket.c_str(), 17);
        curl_formadd(&post, &last, 1, "acl", 5, acl.c_str(), 17);
        curl_formadd(&post, &last, 1, "X-Amz-Algorithm", 5, alg.c_str(), 17);
        curl_formadd(&post, &last, 1, "X-Amz-Credential", 5, cred.c_str(), 17);
        curl_formadd(&post, &last, 1, "X-Amz-Date", 5, date.c_str(), 17);
        curl_formadd(&post, &last, 1, "Policy", 5, policy.c_str(), 17);
        curl_formadd(&post, &last, 1, "X-Amz-Signature", 5, sig.c_str(), 17);
        curl_formadd(&post, &last, 1, "file", 10, filePath.c_str(), 14, "image/jpeg", 17);
        curl_easy_setopt(curl, 10002, url.c_str());
        curl_easy_setopt(curl, 10024, post);
        curl_easy_setopt(curl, 13, 20L);
        curl_easy_setopt(curl, 78, 5L);
        curl_easy_setopt(curl, 64, 0L);
        curl_easy_setopt(curl, 81, 0L);
        if (outBuf) {
            curl_easy_setopt(curl, 20011, write_func_buf);
            curl_easy_setopt(curl, 10001, outBuf);
        }
        int res = curl_easy_perform(curl);
        if (res == 0) {
            ret = 0;
        } else {
            if (res == 27) {
                curl_global_cleanup();
                curl_global_init(3);
            }
            ret = -1;
        }
        curl_easy_cleanup(curl);
    }
    return ret;
}

// --- AppClient (incl. slots + AppRegInfo copy ctor at 0x001d161c) ---
// ADDRESS: FIRMWAREEXE 0x001b0ccc
// SYMBOL: _ZN9AppClient8initDataEv
void AppClient::initData()
{
    m_s288 = "";
    m_s278 = "";
    m_s27c = "";
    m_u280 = 0;
    m_s28c = "";
    m_s290 = "";
    m_s2a0 = "";
    m_s2a4 = "";
    m_s2a8 = "";
    m_s2ac = "";
    m_s2b0 = "";
    m_s2b4 = "";
    m_s2bc = "";
    m_s2c0 = "";
    m_retryTimes = 0;
    m_s230 = "";
    m_s228 = "";
    m_s234 = "";
    m_s22c = "";

    m_printingInfo.s0 = "";
    m_printingInfo.s1 = "";
    m_printingInfo.thumUrl = "";
    m_printingInfo.s3 = "";
    m_printingInfo.u0 = 0.0f;
    m_printingInfo.u1 = 0;
    m_printingInfo.u2 = 0;
    m_printingInfo.u3 = 0;
    m_printingInfo.u4 = 0;
    m_printingInfo.u5 = 0;
    m_printingInfo.u6 = 0;
    m_printingInfo.u7 = 0.0f;
    m_printingInfo.u8 = 0;
    m_printingInfo.u9 = 0;
    m_printingInfo.u10 = 0;
    m_printingInfo.u14 = 0.0f;
    m_printingInfo.u12 = 0.0f;
    m_printingInfo.u13 = 0.0f;
    m_printingInfo.s4 = "";
    m_printingInfo.s5 = "";

    m_delayVideoInfo.jobID = "";
    m_delayVideoInfo.authToken = "";
    m_delayVideoInfo.deviceId = "";
    m_delayVideoInfo.s_3 = "";
    m_delayVideoInfo.s_4 = "";
    m_s218 = "";
    m_s21c = "";
    m_s220 = "";
    m_s224 = "";
    m_s198 = "";
    m_s1a0 = "";
    m_s19c = "";
    m_s424 = "";

    m_postStatus.s00 = "";
    m_postStatus.s04 = "";
    m_postStatus.s08 = "";
    m_postStatus.s10 = "";
    m_postStatus.s0c = "";
    m_postStatus.s14 = "";
    m_postStatus.s18 = "";
    m_postStatus.s1c = "";
    m_postStatus.s20 = "";
    m_postStatus.s38 = "";
    m_postStatus.s3c = "";
    m_postStatus.s24 = "";
    m_postStatus.s28 = "";
    m_postStatus.s2c = "";
    m_postStatus.s30 = "";
    m_postStatus.s34 = "";
    m_postStatus.i40 = 0;
    m_postStatus.i44 = 0;
    m_postStatus.i48 = 0.0f;
    m_postStatus.i4c = 0;
    m_postStatus.i50 = 0;
    m_postStatus.i54 = 0;
    m_postStatus.i58 = 0;
    m_postStatus.i5c = 0;
    m_postStatus.i60 = 0;
    m_postStatus.i64 = 0;
    m_postStatus.i68 = 0;
    m_postStatus.i6c = 0;
    m_postStatus.i70 = 0;
    m_postStatus.i74 = 0;
    m_postStatus.i78 = 0;
    m_postStatus.i7c = 0;
    m_postStatus.s80 = "";
    m_postStatus.s84 = "";
    m_postStatus.i88 = 0;
    m_postStatus.i8c = 0.0f;
    m_postStatus.s90 = "";
    m_postStatus.s94 = "";
    m_postStatus.s98 = "";
    m_postStatus.s9c = "";
    m_postStatus.sa4 = "";
    m_postStatus.iac = 0;
    m_postStatus.b104 = false;
    m_postStatus.b105 = false;
    m_postStatus.printingInfo = m_printingInfo;
}

// ADDRESS: FIRMWAREEXE 0x001b12e0
// SYMBOL: _ZN9AppClient13getAppRegInfoER10AppRegInfo
int AppClient::getAppRegInfo(AppRegInfo &info)
{
    pthread_mutex_lock(&m_regMutex);
    info = m_regInfo;
    pthread_mutex_unlock(&m_regMutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x001b144c
// SYMBOL: _ZN9AppClient16getAppPostStatusER13AppPostStatus
int AppClient::getAppPostStatus(AppPostStatus &status)
{
    pthread_mutex_lock(&m_postMutex);
    status = m_postStatus;
    pthread_mutex_unlock(&m_postMutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x001b16dc
// SYMBOL: _ZN9AppClient16setAppPostStatusER13AppPostStatus
int AppClient::setAppPostStatus(AppPostStatus &status)
{
    pthread_mutex_lock(&m_postMutex);
    m_postStatus = status;
    pthread_mutex_unlock(&m_postMutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x001b1bf4
// SYMBOL: _ZN9AppClient15setPrintingInfoER15AppPrintingInfo
void AppClient::setPrintingInfo(AppPrintingInfo &info)
{
    m_printingMutex.lock();
    m_printingInfo = info;
    m_printingMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x001b1e4c
// SYMBOL: _ZN9AppClient14getLightStatusEv
std::string AppClient::getLightStatus()
{
    std::string res;
    if (ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->light) {
        res = "open";
    } else {
        res = "close";
    }
    return res;
}

// ADDRESS: FIRMWAREEXE 0x001c88ac
// SYMBOL: _ZN9AppClient11slotMqttMsgESs
void AppClient::slotMqttMsg(std::string msg)
{
    parseResponse(msg, "MQTT");
}

// ADDRESS: FIRMWAREEXE 0x001c89a0
// SYMBOL: _ZN9AppClient14slotHttpCmdMsgESs
void AppClient::slotHttpCmdMsg(std::string msg)
{
    parseResponse(msg, "HTTP");
}

// ADDRESS: FIRMWAREEXE 0x001d161c
// SYMBOL: _ZN10AppRegInfoC2ERKS_
AppRegInfo::AppRegInfo(const AppRegInfo &other)
    : s00(other.s00), s04(other.s04), s08(other.s08), s0c(other.s0c),
      s10(other.s10), s14(other.s14), s18(other.s18), s1c(other.s1c),
      s20(other.s20), s24(other.s24),
      i28(other.i28), i2c(other.i2c),
      s30(other.s30), s34(other.s34), s38(other.s38), s3c(other.s3c), s40(other.s40),
      u48(other.u48),
      s50(other.s50), s54(other.s54), s58(other.s58), s5c(other.s5c),
      s60(other.s60), s64(other.s64), s68(other.s68), s6c(other.s6c),
      s70(other.s70), s74(other.s74), s78(other.s78), s7c(other.s7c)
{
}

// --- HttpCmdManager ---
// ADDRESS: FIRMWAREEXE 0x001d7a48
// SYMBOL: _ZN14HttpCmdManagerD1Ev
HttpCmdManager::~HttpCmdManager()
{
    stop();
    delete m_net;
    m_net = 0;
}

// --- GlobalDomainManager ---
// Ctor @0x001dec3c (verdict-only, no toml file binding) consolidated
// 2026-12-14 into global_domain_manager.cpp, its original
// GlobalDomainManager.cpp class home; bound calcNextRefreshMs /
// ~GlobalDomainManager below stay anchored here (toml-bound in
// this TU) with unanchored staged copies in
// global_domain_manager.cpp (2026-12-14; nextRandom staged too,
// 64B vs 68B stock pool-pad delta, see below).

// Sourceless helper (GlobalDomainManager::nextRandom @0x001df264, 68B stock;
// unanchored, used by calcNextRefreshMs below, lives with its class bodies;
// used by calcNextRefreshMs): toml row exists (size=68, EXACT) but has no
// file=/kind binding to this TU, so per-file rebrew test checks only the 19
// anchored rows above (18 bound FUNCTION + 0x001dec3c verdict-only).
// Body compiles to 64B here — instruction stream identical
// to stock except the stock TU's 4B nop.w pool-alignment pad before the
// literal pool (adr #28 vs #24).
uint64_t GlobalDomainManager::nextRandom()
{
    m_rngState = m_rngState * 0x5851f42d4c957f2dULL + 0x14057b7ef767814fULL;
    return m_rngState >> 33;
}

// ADDRESS: FIRMWAREEXE 0x001df2a8
// SYMBOL: _ZN19GlobalDomainManager17calcNextRefreshMsEv
uint64_t GlobalDomainManager::calcNextRefreshMs()
{
    uint64_t now = nowMs();
    if (m_keepAlive) {
        return now + 30000ULL + nextRandom() % 7500ULL;
    }
    return now + 21600000ULL + nextRandom() % 1800000ULL;
}

// ADDRESS: FIRMWAREEXE 0x001dfb24
// SYMBOL: _ZN19GlobalDomainManagerD2Ev
GlobalDomainManager::~GlobalDomainManager()
{
    stop();
    delete m_net;
    m_net = 0;
}

// --- VideoNetwork ---
// Ctor/dtor (0x20f8f0/0x20f904) bound in ff_batch7_extra.cpp;
// stock cluster contiguous (write_func_* 0x20f875/0x20f8bd..post
// 0x20fa81..download 0x20fc55, all STT_FILE videoNetwork.cpp)
// but `rebrew source rehome` refuses C++ method names and
// `binding rebind` refuses .cpp (re-probed 2026-12-14, rebrew
// 6.154.0; see header), so no move until .cpp discovery is fixed
// in project config. Post touches m_timeout only.
// ADDRESS: FIRMWAREEXE 0x0020fa80
// SYMBOL: _ZN12VideoNetwork4postERKSsRKSt6vectorISsSaISsEES1_RSs
int VideoNetwork::post(const std::string &url, const std::vector<std::string> &headers, const std::string &body, std::string &out)
{
    MemoryStruct mem;
    mem.memory = 0;
    mem.size = 0;
    int ret = 0;
    CURL *curl = curl_easy_init();
    if (curl) {
        struct curl_slist *chunk = 0;
        for (std::vector<std::string>::const_iterator it = headers.begin(); it != headers.end(); ++it) {
            chunk = curl_slist_append(chunk, it->c_str());
        }
        curl_easy_setopt(curl, 64, 0L);
        curl_easy_setopt(curl, 81, 0L);
        curl_easy_setopt(curl, 10002, url.c_str());
        if (chunk) {
            curl_easy_setopt(curl, 10023, chunk);
        }
        if (m_timeout > 0) {
            curl_easy_setopt(curl, 13, m_timeout);
        }
        curl_easy_setopt(curl, 20011, write_func_common);
        curl_easy_setopt(curl, 10015, body.c_str());
        curl_easy_setopt(curl, 60, static_cast<int64_t>(body.size()));
        curl_easy_setopt(curl, 10001, &mem);
        int res = curl_easy_perform(curl);
        if (res == 0) {
            if (mem.size == 0) {
                out = "";
            } else {
                mem.memory[mem.size] = '\0';
                out = mem.memory;
            }
        } else if (res == 27) {
            curl_global_cleanup();
            curl_global_init(3);
            out = "";
            ret = -1;
        } else {
            out = "";
            ret = -1;
        }
        if (mem.memory) {
            free(mem.memory);
        }
        if (chunk) {
            curl_slist_free_all(chunk);
        }
        curl_easy_cleanup(curl);
    } else {
        std::cout << "curl_easy_init failed" << std::endl;
    }
    return ret;
}

// --- NimManager ---
// ADDRESS: FIRMWAREEXE 0x00259fcc
// SYMBOL: _ZN10NimManager14sendP2PDataMsgESs
void NimManager::sendP2PDataMsg(std::string msg)
{
    m_b30 = false;
    nimP2PSendMessage(msg, m_regInfo_d);
    m_b30 = true;
    nimP2PSendMessage(msg, m_regInfo_e);
}

// --- MqttManager (moc) ---
// ADDRESS: FIRMWAREEXE 0x002686b8
// SYMBOL: _ZN11MqttManager18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void MqttManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        MqttManager *_t = static_cast<MqttManager *>(_o);
        switch (_id) {
        case 0: _t->sigMqttConnected(); break;
        case 1: _t->sigMqttDisconnected(); break;
        case 2: _t->sigMqttLoginFailed(); break;
        case 3: _t->sigLogouted(); break;
        case 4: _t->sigUpdateMsg(); break;
        case 5: _t->sigPrivateNoticeMsg((*reinterpret_cast<std::string(*)>(_a[1])), (*reinterpret_cast<std::string(*)>(_a[2])), (*reinterpret_cast<std::string(*)>(_a[3]))); break;
        case 6: _t->sigSystemNoticeMsg((*reinterpret_cast<std::string(*)>(_a[1])), (*reinterpret_cast<std::string(*)>(_a[2]))); break;
        case 7: _t->sigNimRecvMsg((*reinterpret_cast<const std::string(*)>(_a[1]))); break;
        case 8: _t->sigMqttConnectLost(); break;
        case 9: _t->onReconnectedSuccess(); break;
        default: ;
        }
    }
}

// --- MqttManager signal emitters (qt_meta_data_MqttManager @0x3d74e8:
// 9 signals, 1 slot; indices per qt4-metaobjects.txt catalog and
// qt_meta_stringdata_MqttManager @0x3d73a8) ---
// SYMBOL: _ZN11MqttManager16sigMqttConnectedEv
// SIZE 16 (symtab @0x268625): 16B emitter, activate idx 0; ADDRESS anchor omitted (canonical binding mqtt_update_mgr.cpp)
void MqttManager::sigMqttConnected()
{
    QMetaObject *const _a[] = { 0 };
    (void)_a;
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// SYMBOL: _ZN11MqttManager19sigMqttDisconnectedEv
// SIZE 16 (symtab @0x268635): 16B emitter, activate idx 1
void MqttManager::sigMqttDisconnected()
{
    QMetaObject *const _a[] = { 0 };
    (void)_a;
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// SYMBOL: _ZN11MqttManager18sigMqttLoginFailedEv
// SIZE 16 (symtab @0x268645): 16B emitter, activate idx 2
void MqttManager::sigMqttLoginFailed()
{
    QMetaObject *const _a[] = { 0 };
    (void)_a;
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// SYMBOL: _ZN11MqttManager11sigLogoutedEv
// SIZE 16 (symtab @0x268655): 16B emitter, activate idx 3
void MqttManager::sigLogouted()
{
    QMetaObject *const _a[] = { 0 };
    (void)_a;
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// SYMBOL: _ZN11MqttManager12sigUpdateMsgEv
// SIZE 16 (symtab @0x268665): 16B emitter, activate idx 4
void MqttManager::sigUpdateMsg()
{
    QMetaObject *const _a[] = { 0 };
    (void)_a;
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

// SYMBOL: _ZN11MqttManager19sigPrivateNoticeMsgESsSsSs
// SIZE 34 (symtab @0x268675): activate idx 5, argv=_t1.._t3 by-value
// (qt_meta_data_MqttManager @0x3d74e8 signalCount=9; canonical
// binding mqtt_update_mgr.cpp -- emit-only here, no ADDRESS anchor).
void MqttManager::sigPrivateNoticeMsg(std::string _t1, std::string _t2, std::string _t3)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SYMBOL: _ZN11MqttManager18sigSystemNoticeMsgESsSs
// SIZE 32 (symtab @0x268699): activate idx 6, argv=_t1,_t2 by-value
// (canonical binding mqtt_update_mgr.cpp; emit-only, no anchor).
void MqttManager::sigSystemNoticeMsg(std::string _t1, std::string _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// SYMBOL: _ZN11MqttManager13sigNimRecvMsgERKSs
// SIZE 30 (symtab @0x268984): const std::string& emitter, activate idx 7
void MqttManager::sigNimRecvMsg(const std::string &_t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// SYMBOL: _ZN11MqttManager18sigMqttConnectLostEv
// SIZE 16 (symtab @0x2689a5): 16B emitter, activate idx 8
void MqttManager::sigMqttConnectLost()
{
    QMetaObject *const _a[] = { 0 };
    (void)_a;
    QMetaObject::activate(this, &staticMetaObject, 8, 0);
}
