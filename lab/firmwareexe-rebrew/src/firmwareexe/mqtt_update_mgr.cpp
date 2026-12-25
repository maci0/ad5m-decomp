#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <string>
#include <vector>
#include <time.h>

// MqttManager + UpdateManager (34 first-party FUNCTION rows, -O2;
// toml file= count verified 2026-12-14).
// Attribution: mqtt::async_client::is_connected() @0x0004303c is
// paho-mqtt-cpp 1.2 LIBRARY (bound in lib_batch8_mqttpp.cpp, inlined
// here as a one-line forwarder to MQTTAsync_isConnected) — not a
// first-party row in this TU; keep its LIBRARY tags out of this file.
// match-lib probe re-verified 2026-12-15 (dry-run, --json): upstream
// paho.mqtt.c src (--source-dir third_party/paho.mqtt.c/src, -O2
// project cflags) matches 73 symbols (41 EXACT + 32 RELOC, 3408B):
// 38 LIBRARY+file, 27 sourceless LIBRARY, 8 still FUNCTION in toml
// (MQTTAsync_freeCommand1 @0x3822b0, unpersistCommandsAndMessages
// @0x382de0, writeContinue @0x38363c, emptyMessageQueue @0x38396c,
// NULLPublishResponses @0x3857f8, NULLPublishCommands @0x385850,
// setRetryLoopInterval @0x385ab4, disconnect1 @0x385af0; all RELOC,
// 1282B; bound in paho_mqtt_c.c). The 9th stale entry (isra @0x382744,
// 172B) is no longer matched by this probe (--O2 upstream source).
// Retag needs toml-owner CLI (match-lib --apply refuses existing
// rows); do not hand-edit toml or anchor them here.
class QObject;
// QString/QChar/QList stubs for versionDetail are below
               // (after MQTTAsync_isConnected decl).

struct QMetaObject {
    enum Call {
        InvokeMetaMethod,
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
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;

    static void activate(QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};

// Canonical QObjectData per moc_meta_object.cpp (Qt 4.8.6
// qobject.h): vptr +0x00, q_ptr +0x04, parent +0x08, children +0x0c
// (QList 4B), flags word +0x10, postedEvents +0x14, metaObject
// +0x18. Only metaObject is touched here (metaObject() bodies
// below); naming the prefix preserves offsets exactly.
struct QObjectData {
    void *vptr;              // +0x00 (virtual ~QObjectData)
    QObject *q_ptr;          // +0x04
    QObject *parent;         // +0x08
    void *children;          // +0x0c (QObjectList, 4B Qt4 QList)
    uint32_t flags;          // +0x10 (isWidget...unused bitfield word)
    int postedEvents;        // +0x14
    QMetaObject *metaObject; // +0x18
};

class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~QObject();

    QObjectData *d_ptr;
};

extern "C" int MQTTAsync_isConnected(void *handle);

// --- Minimal QtCore stubs for UpdateManager::versionDetail (-O2) ---
// Stock update_manager.cpp spells this body with real Qt 4.8.6
// QString/QStringList (qstring.h:303 split(QChar), :375 toInt;
// qlist.h:139 detach, :472-478 operator[]). This TU otherwise
// forward-declares QString only (no Qt headers, default -O2
// cflags), so the stubs below model exactly the fragments
// versionDetail touches, with stock inline shapes:
//   QListData::Data {ref,alloc,begin,end,sharable,array[1]}
//   (qlist.h:72-78; DataHeaderSize 20 == 0x14 node offset in
//   disasm @0x15487e), QList::size = end-begin (qlist.h:95),
//   QList::detach = if (d->ref != 1) detach_helper()
//   (qlist.h:139,723-725), operator[] via p.at(i)
//   (qlist.h:472-478; disasm shows the non-const detach_helper
//   branch, so parts[] is non-const),
//   QString::Data {ref,alloc,size,data,bits,array[1]}
//   (qstring.h:603-615) with inline copy-ctor/dtor ref-count
//   (ff_batch7_moc.cpp/ff_batch10_small.cpp stub precedent).
// split/toInt/QChar(char)/detach_helper/~QList stay decl-only
// (out-of-line Qt 4.8.6 bodies; reloc targets in disasm:
// split @PLT 0x31ae8 = _ZNK7QString5splitERK5QCharNS_
// 13SplitBehaviorEN2Qt15CaseSensitivityE, toInt @PLT 0x31cb0
// = _ZNK7QString5toIntEPbi, QList<QString> dtor @0x3cf48,
// detach_helper @0x3d0c0).
namespace Qt { enum CaseSensitivity { CaseInsensitive, CaseSensitive }; }

struct QBasicAtomicInt {
    volatile int _q_value;
    // __atomic builtin (print_ui.cpp precedent): same ldrex/strex
    // loop Linaro emits for __atomic_add/sub_fetch on ARMv7; zero
    // inline asm per TU rule. Returns (new != 0) as stock.
    bool ref() __attribute__((always_inline)) {
        return __atomic_add_fetch(&_q_value, 1, __ATOMIC_RELAXED) != 0;
    }
    bool deref() __attribute__((always_inline)) {
        return __atomic_sub_fetch(&_q_value, 1, __ATOMIC_RELAXED) != 0;
    }
    bool operator!=(int value) const { return _q_value != value; }
};

class QChar {
public:
    unsigned short uc;
    QChar(char c);
};

template<typename T> class QList;

class QString {
public:
    struct Data {
        QBasicAtomicInt ref;
        int alloc, size;
        unsigned short *data;
        unsigned short clean : 1;
        unsigned short simpletext : 1;
        unsigned short righttoleft : 1;
        unsigned short asciiCache : 1;
        unsigned short capacity : 1;
        unsigned short reserved : 11;
        unsigned short array[1];
    };
    Data *d;
    QString(const QString &other) : d(other.d) { d->ref.ref(); }
    ~QString() { if (!d->ref.deref()) free(d); }
    static void free(Data *dd);
    enum SplitBehavior { KeepEmptyParts, SkipEmptyParts };
    QList<QString> split(const QChar &sep, SplitBehavior behavior = KeepEmptyParts,
                         Qt::CaseSensitivity cs = Qt::CaseSensitive) const;
    int toInt(bool *ok = 0, int base = 10) const;
};

struct QListData {
    struct Data {
        QBasicAtomicInt ref;
        int alloc, begin, end;
        unsigned int sharable : 1;
        void *array[1];
    };
    Data *d;
    inline int size() const { return d->end - d->begin; }
    inline void **at(int i) const { return d->array + d->begin + i; }
};

template<typename T>
class QList {
    struct Node { void *v; T &t() { return *reinterpret_cast<T *>(this); } };
    QListData p;
public:
    ~QList();
    void detach_helper(int alloc);
    inline void detach_helper() { detach_helper(p.d->alloc); }
    inline void detach() { if (p.d->ref != 1) detach_helper(); }
    inline int size() const { return p.size(); }
    inline T &operator[](int i) { detach(); return reinterpret_cast<Node *>(p.at(i))->t(); }
    inline const T &operator[](int i) const { return reinterpret_cast<Node *>(p.at(i))->t(); }
};
typedef QList<QString> QStringList;

// Canonical QMutex stub (Qt 4.8.6 qmutex.h: single QMutexData* d,
// 4B ARM32; ctor/dtor out-of-line in Qt), as app_client.cpp /
// ff_batch7_moc.cpp. Decl-only here: MqttManager::m_mutex_3c/40
// are never accessed in this TU, so typing the slots (void* ->
// QMutex, same 4B) preserves codegen; d is never dereferenced.
class QMutexData;
class QMutex {
public:
    enum RecursionMode { NonRecursive, Recursive };
    explicit QMutex(RecursionMode mode = NonRecursive);
    ~QMutex();
    QMutexData *d;
};

namespace mqtt {
// Canonical layout per lib_batch8_mqttpp.cpp:371 mqtt::async_client:
// vptr +0x00, lock_ (std::mutex 24B) +0x04..+0x1b, cli_ (MQTTAsync handle) at +0x1c, serverURI_
// +0x20, clientId_ +0x24 (lib_batch8_mqttpp.cpp:398-400, disasm
// @0x375afa/@0x375b2a); is_connected() @0x0004303c loads cli_ at
// +0x1c. Slots 0..16 below use canonical paho-mqtt-cpp 1.2 names
// in stock primary-table order (signatures = firmwareExe .symtab
// manglings of slot targets in _ZTVN4mqtt12async_clientE 332B
// .data.rel.ro @0x69e7a8, primary vptr 0x69e84c @+0xa4):
// 0 remove_token(token*)@0x3737b0,1 D1@0x3753b4,2 D0@0x3754ac,
// 3 connect()@0x3725e8,4 connect(connect_options)@0x372a5c,
// 5 connect(connect_options,void*,iaction_listener&)@0x372d70,
// 6 connect(void*,iaction_listener&)@0x376a30,7
// reconnect()@0x37287c,8 disconnect()@0x43388,9
// disconnect(disconnect_options)@0x372c30,10
// disconnect(int)@0x376870,11
// disconnect(int,void*,iaction_listener&)@0x372f70,12
// disconnect(void*,iaction_listener&)@0x375a98,13
// get_pending_delivery_token(int)@0x372630,14
// get_pending_delivery_tokens()@0x3746d0,15
// get_client_id()@0x375b28,16 get_server_uri()@0x375af8,17
// is_connected()@0x4303c. Stock slots 1/2 are D1/D0 and
// start_consuming/stop_consuming are slots 35/36 (after the
// publish/subscribe/unsubscribe spine, not declared here), so
// the dtor is declared at 1/2 and start/stop_consuming sit
// after is_connected (17) below; the former projection omitted
// the dtor and placed start/stop at 15/16, shifting slots
// 1..16 by -2 and 15/16 to the wrong targets. Secondary
// iasync_client subtable holds _ZTv0_n* thunks (_ZTv0_n36
// reconnect,_ZTv0_n60/_ZTv0_n64 pending,_ZTv0_n68 get_client_id,
// _ZTv0_n72 get_server_uri,_ZTv0_n76 is_connected). Only cli_
// is touched here; no virtual call through async_client.
class async_client {
public:
    // Canonical member name/type per lib_batch8_mqttpp.cpp: mutable
    // std::mutex lock_ (24B at +0x04, cli_ at +0x1c per disasm
    // @0x4303e/@0x375afa). Spelled pthread_mutex_t here (24B, same
    // span/offsets) under this TU's -O2 cflags without <mutex>
    // (gnu++98-era TU); do not rename the type without re-verifying
    // cli_ offset. Member name lock_ is canonical, not pad.
    pthread_mutex_t lock_; // +0x04 (24B)
    void *cli_; // +0x1c (MQTTAsync handle; lib_batch8_mqttpp.cpp:398)
    std::string serverURI_; // +0x20
    std::string clientId_;  // +0x24

    class token;
    class connect_options;
    class disconnect_options;
    class iaction_listener;
    virtual void remove_token(token *tok);                   // 0 (@0x3737b0)
    virtual ~async_client();                                 // 1/2 D1@0x3753b4 D0@0x3754ac
    virtual void connect();                                  // 3 (@0x3725e8)
    virtual void connect(const connect_options &opts);       // 4 (@0x372a5c)
    virtual void connect(const connect_options &opts, void *ctx,
                         iaction_listener &cb);              // 5 (@0x372d70)
    virtual void connect(void *ctx, iaction_listener &cb);   // 6 (@0x376a30)
    virtual void reconnect();                                // 7 (@0x37287c)
    virtual void disconnect();                               // 8 (@0x43388)
    virtual void disconnect(const disconnect_options &opts); // 9 (@0x372c30)
    virtual void disconnect(int timeout);                    // 10 (@0x376870)
    virtual void disconnect(int timeout, void *ctx,
                            iaction_listener &cb);           // 11 (@0x372f70)
    virtual void disconnect(void *ctx, iaction_listener &cb);// 12 (@0x375a98)
    virtual int get_pending_delivery_token(int index);       // 13 (@0x372630)
    virtual void get_pending_delivery_tokens();              // 14 (@0x3746d0)
    virtual std::string get_client_id() const;               // 15 (@0x375b28)
    virtual std::string get_server_uri() const;              // 16 (@0x375af8)
    virtual bool is_connected() const {                      // 17 (@0x4303c)
        return MQTTAsync_isConnected(cli_) != 0;
    }
    // Stock slots 35/36 (after publish/set_callback spine, not
    // declared here); placed after is_connected so slots 0..17
    // above stay exact. No call through this projection here.
    virtual void start_consuming();                          // @0x3758c8
    virtual void stop_consuming();                           // @0x37534c
};
}

// =========================================================================
// Shared declarations (hoisted, types only, no bodies emit here):
// QObject/QMetaObject stubs + mqtt::async_client above, then
// ffupserver/enum stubs below; MqttManager/UpdateManager class
// decls + bodies follow. Decl position does not affect codegen
// (verified RELOC-identical); keeps both class clusters in one
// header region instead of splitting UpdateManager's supporting
// types between its bodies and MqttManager's.

enum update_firmware_process {
    UPDATE_IDLE = 0
};

namespace ffupserver {

// Canonical enumerators per ff_batch10_o0_sdk2.cpp ffupserver::PackageType.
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
    time_t buildTime; // +0x18
};
struct CheckParam {
    std::string sn;                       // +0x00
    std::string vid;                      // +0x04
    std::string pid;                      // +0x08
    std::string name;                     // +0x0c
    std::string oemName;                  // +0x10
    PkgVersionInfo hardwareVersion;       // +0x14 (0x1c -> +0x30)
    std::vector<PkgVersionInfo> versions; // +0x30 (0x3c total)
    CheckParam();
    CheckParam &operator=(const CheckParam &other);
};

// Canonical layout per ff_batch10_o0_sdk2.cpp/ff_batch8_structs.cpp
// PackageInfo (0x20B): type +0x00, forceUpdate +0x04, buildTime
// (time_t) +0x08, ver/md5/url/changelistZhCN/changelistEn strings
// at +0x0c..0x1c (parserPackageInfo str [r3,#8] @0x2cdc5e).
// Real layout below (0x20B) verified: vector<PackageInfo> copy in
// getPackageUpdateInfo stays RELOC-identical (66/66B); earlier
// 0x18B trivial-pad spelling also matched codegen but hid the
// canonical fields evidenced in ff_batch8_structs.cpp.
struct PackageInfo {
    PackageType type;              // +0x00
    int forceUpdate;               // +0x04 ("force_update" JSON)
    time_t buildTime;              // +0x08 (parserPackageInfo str [r3,#8] @0x2cdc5e)
    std::string ver;               // +0x0c
    std::string md5;               // +0x10
    std::string url;               // +0x14
    std::string changelistZhCN;    // +0x18
    std::string changelistEn;      // +0x1c
    PackageInfo();
    PackageInfo(const PackageInfo &other);
    PackageInfo &operator=(const PackageInfo &other);
};

// Canonical names per ff_batch8_structs.cpp PackageUpdateInfo.
struct PackageUpdateInfo {
    int code;                      // +0x00
    std::string msg;               // +0x04
    std::string sessionId;         // +0x08
    std::vector<PackageInfo> pkgs; // +0x0c
};

class UpdateServer {
public:
    // Canonical member m_impl (update_server.cpp 8B shared_ptr<UpdateServerImpl> at +0x00);
    // std::shared_ptr unavailable under this TU gnu++98 cflags, spelled as ptr+control pair (8B).
    struct ImplPtr { void *_ptr; void *_control; } m_impl; // +0x00 (8B)
    int stopDownload();
};

} // namespace ffupserver

// _ZL30qt_meta_stringdata_MqttManager @0x3d73a8 (.rodata, 320B) =
// "MqttManager\0\0sigMqttConnected()\0sigMqttDisconnected()\0
//  sigMqttLoginFailed()\0sigLogouted()\0sigUpdateMsg()\0
//  id,notifyChannel,content\0sigPrivateNoticeMsg(std::string,std::string,std::string)\0
//  title,content\0sigSystemNoticeMsg(std::string,std::string)\0msg\0
//  sigNimRecvMsg(std::string)\0sigMqttConnectLost()\0onReconnectedSuccess()\0\0"
// _ZL24qt_meta_data_MqttManager @0x3d74e8 (.rodata, 260B): revision 6,
// 10 methods (9 signals, 1 slot: onReconnectedSuccess), signalCount 9.
// Signal local indices 0-8 below (activate calls) match qt_meta_data_*
// method-entry name offsets 13,32,54,75,89,129,200,248,275 (slot 9:
// onReconnectedSuccess at 296). staticMetaObject
// (_ZN11MqttManager16staticMetaObjectE @0x3d7398, 16B) =
// {&QObject::staticMetaObject 0x6a14b8, stringdata, data,
//  _ZN11MqttManager25staticMetaObjectExtraDataE @0x3d7640 (8B)}.
// Full 320B literal per .rodata above (incl. trailing empty string).
// Explicit [320] (binary _ZL30qt_meta_stringdata_MqttManager is
// 320B per readelf -sW): trailing "\0\0" is spelled "\0" here so
// the compiler-added terminator supplies the final empty-string
// NUL; emitted bytes are identical to .rodata, no 321st byte.
// MqttMgrRegInfo (app_client.cpp canonical struct): regType +0x00,
// groups vector +0x04, teamId +0x08, teamRegTime +0x0c,
// teamLoginName std::string +0x10. Param type in .symtab mangling
// _ZN11MqttManager10setRegInfoERK14MqttMgrRegInfo @0x3e489.
struct MqttMgrRegInfo {
    int regType;                        // +0x00
    std::vector<std::string> groups;    // +0x04
    std::string teamId;                 // +0x08
    long teamRegTime;                   // +0x0c
    std::string teamLoginName;          // +0x10
};

static const char qt_meta_stringdata_MqttManager[320] =
    "MqttManager\0\0sigMqttConnected()\0sigMqttDisconnected()\0"
    "sigMqttLoginFailed()\0sigLogouted()\0sigUpdateMsg()\0"
    "id,notifyChannel,content\0"
    "sigPrivateNoticeMsg(std::string,std::string,std::string)\0"
    "title,content\0sigSystemNoticeMsg(std::string,std::string)\0msg\0"
    "sigNimRecvMsg(std::string)\0sigMqttConnectLost()\0"
    "onReconnectedSuccess()\0";

class MqttManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    // _ZN11MqttManager25staticMetaObjectExtraDataE @0x3d7640, 8B
    // OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0,
    // qt_static_metacall @0x2686b9}; SMO word4 points here.
    // Declared-only.
    static const void *const staticMetaObjectExtraData[2];

    mqtt::async_client *m_client; // +0x08
    // Canonical trailing layout per include/classes/MqttManager.h
    // (ctor @0x3dcc4, setRegInfo @0x3e488: m_mqttCnt zeroed +0x0c,
    // strings +0x14..+0x3c, mutexes +0x3c/+0x40, sizeof 0x44).
    // None accessed in this TU beyond m_client (getMqttCntStatus
    // here reads only m_client via is_connected forwarder), so
    // spelling them is codegen-neutral; mutex slots typed QMutex
    // (4B d-word, canonical stub above) as in
    // include/classes/MqttManager.h -- offsets unchanged.
    int m_mqttCnt;             // +0x0c (ctor zero @0x3dcc4)
    bool m_bool_10;            // +0x10 (setRegInfo strbeq 0)
    bool m_bool_11;            // +0x11
    bool m_bool_12;            // +0x12
    unsigned char m_pad_13;    // +0x13
    std::string m_server;      // +0x14 "Server: "
    std::string m_sn;          // +0x18 "SN: "
    std::string m_mqttPassword; // +0x1c "MqttPassword: "
    std::string m_mqttName;    // +0x20 "MqttName: "
    std::string m_gTopic;      // +0x24 "gTopic: "
    std::string m_pTopic;      // +0x28 "pTopic: "
    std::string m_deviceId;    // +0x2c "DeviceID: "
    std::string m_str_30;      // +0x30 (copied, never logged)
    std::string m_str_34;      // +0x34 (copied, never logged)
    std::string m_str_38;      // +0x38 (copied, never logged)
    QMutex m_mutex_3c;           // +0x3c (QMutex 4B d-word)
    QMutex m_mutex_40;           // +0x40 (QMutex 4B d-word)

    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);

    void subscribeTopics();
    void doConnectMqttInThread();
    // Remaining ordinary methods per .symtab (bodies in mqtt_manager.cpp;
    // app_client.cpp canonical decls). Decl-only here so this TU's
    // MqttManager spelling matches the full class surface: names/types
    // from mangled signatures, no body anchored in this TU.
    void getRegInfo();
    void setRegInfo(const MqttMgrRegInfo &info);
    void buildConnectOptions();
    void startConnectMqttAsync();
    void mqttInit(const std::string &a, const std::string &b);
    void mqttLogin();
    void mqttLogout();
    void sendTeamDataMsg(const std::string &msg);
    void handleRecvMsg(const std::string &a, const std::string &b);
    void getMqttConnectInfo();
    void stopConnectMqtt();

    bool getMqttCntStatus();
    void onReconnectedSuccess();
    static void *connectMqttThreadFunc(void *arg);

    __attribute__((noinline)) void sigMqttConnected();
    void sigMqttDisconnected();
    void sigMqttLoginFailed();
    void sigLogouted();
    void sigUpdateMsg();
    void sigPrivateNoticeMsg(std::string _t1, std::string _t2, std::string _t3);
    void sigSystemNoticeMsg(std::string _t1, std::string _t2);
    void sigNimRecvMsg(const std::string &_t1);
    void sigMqttConnectLost();
};

// Class-owned TU clusters (consolidated): MqttManager
// (15 fns) then UpdateManager (18 fns); bodies VA-ascending within
// each class: ordinary methods first, then the 0x0026xxxx moc_*
// cluster (MqttManager 0x00268610..0x002689e0, UpdateManager
// 0x0026c270..0x0026c314), matching moc_meta_object/moc_metacall
// layout at -O2. The VA hole at MqttManager::qt_static_metacall
// @0x002686b8 (moc_mqttManager.cpp original TU) stays bound in
// ff_batch10_net_cloud.cpp; not duplicated here. Both classes
// share identical -O2 cflags (toml, no per-row overrides) and the
// shared QObject/QMetaObject stubs above, so they stay co-located in
// this TU; do not merge with -O0 ffupserver TUs (ff_batch10_o0_sdk2.cpp).
// ADDRESS: FIRMWAREEXE 0x0003d660
// SYMBOL: _ZN11MqttManager16getMqttCntStatusEv
bool MqttManager::getMqttCntStatus()
{
    if (m_client) {
        return m_client->is_connected();
    }
    return false;
}

// ADDRESS: FIRMWAREEXE 0x00040220
// SYMBOL: _ZN11MqttManager20onReconnectedSuccessEv
void MqttManager::onReconnectedSuccess()
{
    subscribeTopics();
    sigMqttConnected();
}

// ADDRESS: FIRMWAREEXE 0x000412d4
// SYMBOL: _ZN11MqttManager21connectMqttThreadFuncEPv
void *MqttManager::connectMqttThreadFunc(void *arg)
{
    ((MqttManager *)arg)->doConnectMqttInThread();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00268610
// SYMBOL: _ZNK11MqttManager10metaObjectEv
const QMetaObject *MqttManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

// ADDRESS: FIRMWAREEXE 0x00268624
// SYMBOL: _ZN11MqttManager16sigMqttConnectedEv
void MqttManager::sigMqttConnected()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268634
// SYMBOL: _ZN11MqttManager19sigMqttDisconnectedEv
void MqttManager::sigMqttDisconnected()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268644
// SYMBOL: _ZN11MqttManager18sigMqttLoginFailedEv
void MqttManager::sigMqttLoginFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268654
// SYMBOL: _ZN11MqttManager11sigLogoutedEv
void MqttManager::sigLogouted()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268664
// SYMBOL: _ZN11MqttManager12sigUpdateMsgEv
void MqttManager::sigUpdateMsg()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268674
// SYMBOL: _ZN11MqttManager19sigPrivateNoticeMsgESsSsSs
void MqttManager::sigPrivateNoticeMsg(std::string _t1, std::string _t2, std::string _t3)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268698
// SYMBOL: _ZN11MqttManager18sigSystemNoticeMsgESsSs
void MqttManager::sigSystemNoticeMsg(std::string _t1, std::string _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268984
// SYMBOL: _ZN11MqttManager13sigNimRecvMsgERKSs
void MqttManager::sigNimRecvMsg(const std::string &_t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// ADDRESS: FIRMWAREEXE 0x002689a4
// SYMBOL: _ZN11MqttManager18sigMqttConnectLostEv
void MqttManager::sigMqttConnectLost()
{
    QMetaObject::activate(this, &staticMetaObject, 8, 0);
}

// ADDRESS: FIRMWAREEXE 0x002689b4
// SYMBOL: _ZN11MqttManager11qt_metacastEPKc
void *MqttManager::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_MqttManager))
        return static_cast<void*>(const_cast<MqttManager*>(this));
    return QObject::qt_metacast(_clname);
}

// ADDRESS: FIRMWAREEXE 0x002689e0
// SYMBOL: _ZN11MqttManager11qt_metacallEN11QMetaObject4CallEiPPv
int MqttManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    }
    return _id;
}

// _ZL32qt_meta_stringdata_UpdateManager @0x3ddf38 (.rodata, 85B) =
// "UpdateManager\0\0sig_findNewVersion()\0sig_isTheLatestVersion()\0sig_upgradeCompleted()\0\0"
// _ZL26qt_meta_data_UpdateManager @0x3ddf90 (.rodata, 120B): revision 6,
// 3 methods (3 signals), signalCount 3. Signal local indices 0-2 below
// match qt_meta_data_* string offsets 15,36,61. staticMetaObject
// (_ZN13UpdateManager16staticMetaObjectE @0x3ddf28, 16B) =
// {&QObject::staticMetaObject 0x6a14b8, stringdata, data,
//  _ZN13UpdateManager25staticMetaObjectExtraDataE @0x3de060 (8B)}.
// Full 85B literal per .rodata above (incl. trailing empty string).
// Explicit [85]: see MqttManager note (binary
// _ZL32qt_meta_stringdata_UpdateManager is 85B).
// current_version (ff_batch9_struct_dtors.cpp canonical 5-string struct,
// dtor _ZN15current_versionD1Ev @0x60588): checkUpdate(current_version&)
// @0x15496c param type. Decl-only here (complete type for the decl below).
struct current_version {
    std::string s_0; // +0x00
    std::string s_1; // +0x04
    std::string s_2; // +0x08
    std::string s_3; // +0x0c
    std::string s_4; // +0x10
};

static const char qt_meta_stringdata_UpdateManager[85] =
    "UpdateManager\0\0sig_findNewVersion()\0sig_isTheLatestVersion()\0"
    "sig_upgradeCompleted()\0";

class UpdateManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    // _ZN13UpdateManager25staticMetaObjectExtraDataE @0x3de060,
    // 8B OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0,
    // qt_static_metacall @0x26c285}; SMO word4 points here.
    // Declared-only.
    static const void *const staticMetaObjectExtraData[2];

    // Nested packet type per firmwareExe .symtab
    // _ZN13UpdateManager20download_packet_infoD1Ev @0x15ada0 +
    // vector<download_packet_info> instantiations (ff_batch9_struct_dtors.cpp
    // download_packet_infoD1Ev body traces string members at +0x04/+0x08/+0x0c).
    // Head @+0x08..+0x13 (QObject base +0x00..+0x07): ctor @0x155a88 zeroes
    // [+0x08],[+0x0c]; +0x08 is m_packets vector<download_packet_info> (12B
    // storage; ff_batch10_net_cloud.cpp:427 spells the element the same,
    // 16B type/path/url/md5 layout), +0x0c unaccessed here. Renamed from
    // m_packetsHead / vector<PackageInfo> (32B element, absent as UpdateManager
    // member in .symtab); member names do not mangle, layout unchanged.
    struct download_packet_info {
        int type;         // +0x00
        std::string path; // +0x04
        std::string url;  // +0x08
        std::string md5;  // +0x0c
    };
    std::vector<download_packet_info> m_packets; // +0x08 (12B)
    ffupserver::PackageUpdateInfo m_pkgUpdateInfo; // +0x14 (size 0x18 -> 0x2c)
    ffupserver::PackageType m_pkgType;             // +0x2c
    // +0x30 ffupserver::CheckParam m_checkParam (0x3c): checkUpdateFromUpdateSever @0x152de0
    // passes this+0x30 (r7) as checkUpdate arg1 @0x152e32.
    ffupserver::CheckParam m_checkParam; // +0x30..+0x6b
    update_firmware_process m_process;             // +0x6c
    pthread_mutex_t m_processMutex;                // +0x70 (size 0x18 -> 0x88)
    pthread_mutex_t m_progressMutex;               // +0x88 (size 0x18 -> 0xa0)
    pthread_mutex_t m_checkMutex;                  // +0xa0 (size 0x18 -> 0xb8)
    pthread_mutex_t m_infoMutex;                   // +0xb8 (size 0x18 -> 0xd0)
    pthread_t m_checkTid;                          // +0xd0
    bool m_checkStatus;                            // +0xd4
    bool m_stopFlag;                               // +0xd5
    int m_progress; // +0xd8 (compiler pad +0xd6..+0xd7)
    ffupserver::UpdateServer m_updateServer;       // +0xdc

    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);

    void decompressPacketToTempDir();
    void checkDecompressedPacketDamage();
    void renameTempDirToVersionDir();
    void upgradeFirewareToPrinter();

    void errorOccured(int code, const std::string &msg);
    void setCurrentFirmwareUpdateProcess(update_firmware_process val);
    void getCurrentFirmwareUpdateProcess(update_firmware_process &val);
    void setCheckUpdateStatus(bool val);
    bool getCheckUpdateStatus();
    void stopCheckUpdatePthread();
    void stopDownloadVersion();
    void setCurrentPacketDownloadProgress(ffupserver::PackageType type, int progress);
    void getCurrentPacketDownloadProgress(ffupserver::PackageType &type, int &progress);
    void getPackageUpdateInfo(ffupserver::PackageUpdateInfo &info);
    int startInstallUpdatePackets();
    // Remaining ordinary methods per .symtab (bodies in
    // ff_batch9_final_o2.cpp/ff_batch10_net_cloud.cpp/update_manager.cpp).
    // Decl-only here: signatures from mangled names so this TU's
    // UpdateManager spelling matches the full class surface.
    void checkUpdate(current_version &ver);
    void buildUpdateDescription(const ffupserver::PackageUpdateInfo &info, bool flag);
    // Canonical per .symtab _ZN13UpdateManager13versionDetailERK7QStringRiS3_S3_
    // @0x154824 (RiS3_S3_ = int&,int&,int&; include/classes/UpdateManager.h,
    // ff_batch11_dialogs.cpp/main_window.cpp): was std::string& x2 here,
    // a conflicting spelling mangling to ERK7QStringRiRSsS0_.
    void versionDetail(const QString &version, int &major, int &minor, int &patch);
    void downloadProgressCB(ffupserver::PackageType type, double dlTotal, double dlNow);
    void checkCB(ffupserver::PackageUpdateInfo info);
    void downloadLatestVersion();
    void startCheckUpdatePthread();
    int checkUpdateFromUpdateSever();
    int getFileMD5SUM(std::string &path, std::string &md5);
    int checkPacketDamage(std::string &path, std::string &expectedMd5);
    void checkAllPacketDamage();
    void downloadFinishedCB(int code, const std::string &msg);

    void sig_findNewVersion();
    void sig_isTheLatestVersion();
    void sig_upgradeCompleted();
};

// ADDRESS: FIRMWAREEXE 0x00152d04
// SYMBOL: _ZN13UpdateManager12errorOccuredEiRKSs
void UpdateManager::errorOccured(int code, const std::string &msg)
{
    if (__atomic_load_n(&m_stopFlag, __ATOMIC_ACQUIRE)) {
        return;
    }
    printf("error occured: code (%d), message (%s)\n", code, msg.c_str());
}

// ADDRESS: FIRMWAREEXE 0x00152d68
// SYMBOL: _ZN13UpdateManager31setCurrentFirmwareUpdateProcessE23update_firmware_process
void UpdateManager::setCurrentFirmwareUpdateProcess(update_firmware_process val)
{
    pthread_mutex_lock(&m_processMutex);
    m_process = val;
    pthread_mutex_unlock(&m_processMutex);
}

// ADDRESS: FIRMWAREEXE 0x00152d84
// SYMBOL: _ZN13UpdateManager31getCurrentFirmwareUpdateProcessER23update_firmware_process
void UpdateManager::getCurrentFirmwareUpdateProcess(update_firmware_process &val)
{
    pthread_mutex_lock(&m_processMutex);
    val = m_process;
    pthread_mutex_unlock(&m_processMutex);
}

// ADDRESS: FIRMWAREEXE 0x00152da4
// SYMBOL: _ZN13UpdateManager20setCheckUpdateStatusEb
void UpdateManager::setCheckUpdateStatus(bool val)
{
    pthread_mutex_lock(&m_checkMutex);
    m_checkStatus = val;
    pthread_mutex_unlock(&m_checkMutex);
}

// ADDRESS: FIRMWAREEXE 0x00152dc4
// SYMBOL: _ZN13UpdateManager20getCheckUpdateStatusEv
bool UpdateManager::getCheckUpdateStatus()
{
    pthread_mutex_lock(&m_checkMutex);
    bool ret = m_checkStatus;
    pthread_mutex_unlock(&m_checkMutex);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x00152e88
// SYMBOL: _ZN13UpdateManager22stopCheckUpdatePthreadEv
void UpdateManager::stopCheckUpdatePthread()
{
    if (m_checkTid != 0) {
        pthread_cancel(m_checkTid);
        pthread_join(m_checkTid, 0);
        m_checkTid = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x00152eac
// SYMBOL: _ZN13UpdateManager19stopDownloadVersionEv
void UpdateManager::stopDownloadVersion()
{
    puts("stop download");
    m_updateServer.stopDownload();
}

// ADDRESS: FIRMWAREEXE 0x00152ec8
// SYMBOL: _ZN13UpdateManager32setCurrentPacketDownloadProgressEN10ffupserver11PackageTypeEi
void UpdateManager::setCurrentPacketDownloadProgress(ffupserver::PackageType type, int progress)
{
    pthread_mutex_lock(&m_progressMutex);
    m_pkgType = type;
    m_progress = progress;
    pthread_mutex_unlock(&m_progressMutex);
}

// ADDRESS: FIRMWAREEXE 0x00152eec
// SYMBOL: _ZN13UpdateManager32getCurrentPacketDownloadProgressERN10ffupserver11PackageTypeERi
void UpdateManager::getCurrentPacketDownloadProgress(ffupserver::PackageType &type, int &progress)
{
    pthread_mutex_lock(&m_progressMutex);
    type = m_pkgType;
    progress = m_progress;
    pthread_mutex_unlock(&m_progressMutex);
}

// ADDRESS: FIRMWAREEXE 0x00154510
// SYMBOL: _ZN13UpdateManager20getPackageUpdateInfoERN10ffupserver17PackageUpdateInfoE
void UpdateManager::getPackageUpdateInfo(ffupserver::PackageUpdateInfo &info)
{
    pthread_mutex_lock(&m_infoMutex);
    info = m_pkgUpdateInfo;
    pthread_mutex_unlock(&m_infoMutex);
}

// ADDRESS: FIRMWAREEXE 0x00154824
// SYMBOL: _ZN13UpdateManager13versionDetailERK7QStringRiS3_S3_
// NOTE (batch --all EXTRACT_ERROR): toml row for 0x00154824 carries
// demangled symbol "_UpdateManager::versionDetail", which no compiled
// .obj emits; per-file test resolves via the SYMBOL anchor above
// (RELOC 328/328B), but `test --all` uses the toml symbol verbatim.
// Repair belongs to the toml-owning lane via rebrew CLI (never
// hand-edit toml; pinned by test_ad5m_tools.py hygiene gate).
void UpdateManager::versionDetail(const QString &version, int &major, int &minor, int &patch)
{
    QStringList parts = version.split('.');
    if (parts.size() > 2) {
        major = parts[0].toInt();
        minor = parts[1].toInt();
        patch = parts[2].toInt();
    } else if (parts.size() == 2) {
        major = parts[0].toInt();
        minor = parts[1].toInt();
        patch = 0;
    } else if (parts.size() == 1) {
        major = parts[0].toInt();
        minor = parts[1].toInt();
        patch = 0;
    } else {
        major = 0;
        minor = 0;
        patch = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x0015a244
// SYMBOL: _ZN13UpdateManager25startInstallUpdatePacketsEv
int UpdateManager::startInstallUpdatePackets()
{
    decompressPacketToTempDir();
    checkDecompressedPacketDamage();
    renameTempDirToVersionDir();
    upgradeFirewareToPrinter();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0026c270
// SYMBOL: _ZNK13UpdateManager10metaObjectEv
const QMetaObject *UpdateManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

// ADDRESS: FIRMWAREEXE 0x0026c284
// SYMBOL: _ZN13UpdateManager18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void UpdateManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        UpdateManager *_t = static_cast<UpdateManager *>(_o);
        switch (_id) {
        case 0: _t->sig_findNewVersion(); break;
        case 1: _t->sig_isTheLatestVersion(); break;
        case 2: _t->sig_upgradeCompleted(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0026c2b8
// SYMBOL: _ZN13UpdateManager18sig_findNewVersionEv
void UpdateManager::sig_findNewVersion()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026c2c8
// SYMBOL: _ZN13UpdateManager22sig_isTheLatestVersionEv
void UpdateManager::sig_isTheLatestVersion()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026c2d8
// SYMBOL: _ZN13UpdateManager20sig_upgradeCompletedEv
void UpdateManager::sig_upgradeCompleted()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026c2e8
// SYMBOL: _ZN13UpdateManager11qt_metacastEPKc
void *UpdateManager::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_UpdateManager))
        return static_cast<void*>(const_cast<UpdateManager*>(this));
    return QObject::qt_metacast(_clname);
}

// ADDRESS: FIRMWAREEXE 0x0026c314
// SYMBOL: _ZN13UpdateManager11qt_metacallEN11QMetaObject4CallEiPPv
int UpdateManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}
