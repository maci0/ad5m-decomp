// TU layout (consolidated): ffsdk -O0 -std=gnu++11 original TUs in VA order.
// Original .o boundaries (firmwareExe .symtab VA-contiguous clusters):
// CommServer.cpp (0x002723f0-0x00272920: CommListener cmdReceived through
// notifyListener; weak boost instantiations follow), FileManager.cpp
// (0x00274078), NetworkServer.cpp (0x00279028), Utils.cpp (ffsdk::Utils
// 0x0027b00c). CloudClient/NetworkManager
// and ffupserver blocks originally in CloudClient.cpp/NetworkManager.cpp/
// UpdateServerImpl.cpp -O0 -std=gnu++11 live canonically in ffupserver.cpp and
// ff_batch8_cloud_upserver.cpp; they are kept here VA-sorted after the ffsdk
// blocks because rebrew-functions.toml binds these VAs to this file and must
// not be hand-edited. Bodies unchanged. Do not merge with -O2 Qt TUs.
// Residual blocks below are grouped by original .o in VA order
// (CloudClient.cpp run @0x002c7e74; NetworkManager.cpp
// ::NetworkManager write_func_common @0x002caa80 between
// setTimeout @0x2caa50 and write_func_download @0x2cab1c;
// UpdateServerImpl.cpp checkUpdate @0x002cb94c + checkThreadFunc
// @0x002cde2c; second NetworkManager.cpp
// ffupserver::NetworkManager write_func_common @0x002d2648 between
// C1 @0x2d2604 and write_func_download @0x2d26e4), all -O0
// -std=gnu++11. Absorbing them into the canonical
// ffupserver.cpp / ff_batch8_cloud_upserver.cpp needs rebinding
// file= entries in rebrew-functions.toml (rebrew source rehome);
// the ffupserver namespace must NOT be merged across
// checkThreadFunc here because rebrew's anchor binding matches
// the qualified definition form (verified: in-namespace form
// drops 0x002cde2c/0x002d2648 with anchor-names-another-function
// warnings). Consolidation 2026-12-15 (this lane): the residual
// ffupserver/CloudClient/NetworkManager declarations below are
// now hoisted into one block above the first residual body
// (same pattern as the ffsdk block above), so residuals read as
// one VA-ordered segment; bodies, VA anchors and flags unchanged.
// Verified: `rebrew source rehome` refuses these C++ methods and
// the new canonical TU paths are outside this lane's writable
// scope, so no VA moves across files.
// Consolidation note (verified 2026-12-15): 15 file=-bound toml
// rows flag-homogeneous -O0 -std=gnu++11 FUNCTION (13 anchored
// here + 2 generated D0); cmd_default @0x00272440 (174B) has a
// verification-only toml row (no file=/kind=/symbol=) anchored
// solely in ffsdk.cpp -- first-party, not LIBRARY; binding it
// needs a toml-owner rehome (toml outside writable scope). The
// duplicate anchored body formerly here is removed (see inline
// note at the CommServer bodies), clearing the planner's
// duplicate-VA conflict for CommServer.cpp.
// Intra-file consolidation done: ffsdk::
// declarations (CommServer/FileManager/NetworkServer/Utils)
// hoisted to one decl block above first body; bodies stay
// VA-ordered by original .o, no VA moved. Cross-file absorption
// into ffupserver.cpp/ff_batch8_cloud_upserver.cpp still needs
// rebrew rehome writing rebrew-functions.toml -- outside this
// lane's writable scope, so residual bodies stay here.

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <functional>
#include <time.h> // time_t (4B on ARM32) for ffupserver buildTime slots

namespace ffsdk {

// ----- CommServer.cpp (0x002723f0-0x00272bc8) -----
class Mutex {
public:
    // Stock ffsdk::Mutex wraps pthread_mutex_t (24B ARM32; ctor calls
    // pthread_mutex_init, cf. ff_batch11_dialogs.cpp ffsdk::Mutex).
    pthread_mutex_t m_mutex; // +0x00 (24B)
    Mutex();
    ~Mutex();
};

class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *mutex);
    ~MutexLocker();
};

class CommServer {
public:
    // Canonical enumerators per ffsdk.cpp/ff_batch8_ffsdk.cpp/
    // ff_batch10_o0_sdk.cpp: MODE_CMD=0 (mode()==MODE_CMD there,
    // ctor @0x2724f0 stores 0 at +0x04) / MODE_DATA=1
    // (setMode(MODE_DATA) there). Former MODE_NONE named same 0 slot.
    enum CommMode {
        MODE_CMD = 0,
        MODE_DATA = 1
    };

    struct DeviceEvent;

    class CommListener {
    public:
        // Class-statics (.symtab OBJECT GLOBAL sec25 .data, 32B =
        // 8 x const char* each): MachineStatusMsg
        // _ZN5ffsdk10CommServer12CommListener16MachineStatusMsgE
        // @0x6a07c0 / MotionModeMsg
        // _ZN5ffsdk10CommServer12CommListener13MotionModeMsgE
        // @0x6a07e0 (declared-only here; sole definition canonical
        // TU; canonical header ffsdk_CommServer_CommListener.h).
        // Instance words m_a +0x04 / m_b +0x08 per ctor @0x2723c4
        // zero-stores (sizeof 0x0c); names unattested, kept opaque.
        // Declared-only members: no access in this TU, no codegen
        // change (CommServer holds only CommListener*).
        static const char *MachineStatusMsg[8];
        static const char *MotionModeMsg[8];
        void *m_a; // +0x04 (ctor @0x2723c4 zero-store; name unattested)
        void *m_b; // +0x08 (ctor @0x2723c4 zero-store; name unattested)
        // Stock _ZTVN5ffsdk10CommServer12CommListenerE @0x60aad8, .rodata
        // sec15, 32B (.rodata-verified): [0, _ZTI@0x60ab18, D1=0, D0=0,
        // cmdReceived@0x2723f1, __cxa_pure_virtual@0x314dc,
        // deviceEvent@0x27242d, cmd_default@0x272441] (thumb-tagged
        // words; .symtab VAs even).
        // Data-received callback is pure slot at vptr+0x0c, as
        // CommServer::notifyListener emits (adds vptr,#12; ldr [r3]).
        // Canonical layout in ff_batch8_ffsdk.cpp / ffsdk.cpp.
        virtual ~CommListener();
        virtual void cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled);
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        virtual void deviceEvent(const DeviceEvent &event);
        virtual int cmd_default(const std::string &ip, int port,
                                const std::string &cmd, std::string &rsp);
    };

    // +0x00 vptr. Stock _ZTVN5ffsdk10CommServerE @0x60aac0, .rodata
    // sec15, 24B (.rodata-verified):
    // [0, _ZTI@0x60aaf8, D1=0, D0=0, __cxa_pure_virtual@0x314dc x2].
    // Slots 4/5 are pure start/stop, overridden by NetworkServer
    // (_ZTVN5ffsdk13NetworkServerE @0x60b830 sec15 24B, .rodata-verified:
    // D1@0x279029/start@0x2790c5/stop@0x27917d thumb-tagged).
    // CommServer ctor/D1 store vptr 0x60aac8 (2724fa/272542).
    CommMode m_mode;          // +0x04
    Mutex *m_mutex;           // +0x08
    CommListener *m_listener; // +0x0c

    virtual ~CommServer();
    virtual int start() = 0;
    virtual int stop() = 0;
    // Canonical accessors per ffsdk.cpp/ff_batch8_ffsdk.cpp
    // (mode() const _ZNK5ffsdk10CommServer4modeEv @0x272594 returns
    // m_mode; setListener _ZN5ffsdk10CommServer11setListenerE...E
    // @0x2725dc stores m_listener). Declared-only here: no body in
    // this TU, codegen-neutral, keeps layout contract canonical.
    int mode() const;
    void setListener(CommListener *listener);
    void setMode(CommMode mode);
    void notifyListener(const char *data, int len);
};
// CommServer layout pins (ctor @0x2724f0: mode 0/+0x04, Mutex*/+0x08,
// listener 0/+0x0c; sizeof 0x10, NetworkServer base head).
typedef char ffsdk2_assert_commserver_mode[(offsetof(CommServer, m_mode) == 0x04) ? 1 : -1];
typedef char ffsdk2_assert_commserver_mutex[(offsetof(CommServer, m_mutex) == 0x08) ? 1 : -1];
typedef char ffsdk2_assert_commserver_listener[(offsetof(CommServer, m_listener) == 0x0c) ? 1 : -1];
typedef char ffsdk2_assert_commserver_size[(sizeof(CommServer) == 0x10) ? 1 : -1];
// CommListener .data statics (stock symtab): 32B each (8 x 4B ptr),
// instance sizeof 0x0c (vptr + m_a/m_b, ctor @0x2723c4).
typedef char ffsdk2_assert_commListener_machinestatus_size[(sizeof(CommServer::CommListener::MachineStatusMsg) == 32) ? 1 : -1];
typedef char ffsdk2_assert_commListener_motionmode_size[(sizeof(CommServer::CommListener::MotionModeMsg) == 32) ? 1 : -1];
typedef char ffsdk2_assert_commListener_size[(sizeof(CommServer::CommListener) == 0x0c && offsetof(CommServer::CommListener, m_a) == 0x04 && offsetof(CommServer::CommListener, m_b) == 0x08) ? 1 : -1];

// Consolidated declaration block: every ffsdk:: class in this TU
// is declared here, before the first body, so bodies below read
// top-to-bottom in strict VA order grouped by original .o
// (CommServer.cpp, FileManager.cpp, NetworkServer.cpp, Utils.cpp)
// with no interleaved declarations. Declarations emit no code;
// bodies, VA anchors and their -O0 -std=gnu++11 cflags are
// unchanged (no VA moved between files). Same pattern as
// ff_batch10_ssio.cpp decl block. Residual ffupserver/cloud
// blocks below keep their own declarations (distinct original
// .o runs, see residual banner) -- not hoisted here.

// ----- FileManager.cpp (0x00274078) -----
class FileManager {
public:
    static bool exists(const std::string &path);
};

// ----- NetworkServer.cpp (0x00279028) -----
class NetworkServer : public CommServer {
public:
    bool m_flag;                       // +0x10
    // +0x11..+0x13 implicit pad (align m_bufSize; canonical ff_batch9_o0_sdk2.cpp spells no explicit pad)
    // +0x14 canonical m_bufSize (ff_batch9_o0_sdk2.cpp: ctor arg
    // stored @0x278f7c used as receive bufSize @0x279666, never a
    // timeout). Renamed from m_timeout; offset/size unchanged.
    int m_bufSize;                     // +0x14
    std::string m_ip;                  // +0x18
    unsigned int m_port;               // +0x1c
    int m_backlog;                     // +0x20
    int m_fd;                          // +0x24
    pthread_t m_thread;                // +0x28
    std::vector<pthread_t> m_conns;    // +0x2c

    virtual ~NetworkServer();
    virtual int start(); // _ZTVN5ffsdk13NetworkServerE slot 4 (after D1/D0)
    virtual int stop();  // _ZTVN5ffsdk13NetworkServerE slot 5
    // int (not unsigned int): stock _ZN5ffsdk13NetworkServer13maxConnectionEv
    // @0x2790ac returns m_backlog (+0x20); canonical def in ffsdk.cpp is
    // int. Return type is not mangled, so this decl-only TU codegen is
    // unchanged, but the unsigned spelling conflicted across TUs.
    int maxConnection();
    void setMaxConnection(int n);
    // Canonical spelling per ffsdk.cpp (uint32_t crc32 return +
    // crcTable); definition lives there, decl only here. Return
    // type is not mangled, so this TU's codegen is unchanged.
    static uint32_t crcTable[256]; // _ZN5ffsdk13NetworkServer8crcTableE @0x6a2808, .bss, 1024B
    static uint32_t crc32(const char *data, int len);
};

// .bss size (stock symtab): crcTable 1024B sec26 @0x6a2808 = 256 x 4B.
typedef char ns_assert_crctable[(sizeof(NetworkServer::crcTable) == 1024) ? 1 : -1];
typedef char ns_assert_crctable_elem[(sizeof(NetworkServer::crcTable[0]) == 4) ? 1 : -1];

// ----- Utils.cpp (ffsdk::Utils, 0x0027b00c) -----
class Utils {
public:
    static std::string toUpper(const std::string &str);
    static std::string toLower(const std::string &str);
    static int createThread(unsigned long *tid, void *(*fn)(void *), void *arg, unsigned int stackSize);
};

// CommListener::cmd_default @0x00272440: canonical body + sole
// ADDRESS anchor in ffsdk.cpp (identical bytes). A second anchored
// copy here made the planner report a duplicate-VA conflict for the
// CommServer.cpp TU; declaration above stays (vtable slot), body
// removed, no VA moved in rebrew-functions.toml (its row there is
// verification-only -- see header).

// ADDRESS: FIRMWAREEXE 0x00272538
// SYMBOL: _ZN5ffsdk10CommServerD1Ev
// D0 @0x00272574 (30B, _ZN5ffsdk10CommServerD0Ev) is generated from
// this definition; stacking a second anchor here names the same
// declaration twice and rebrew skips the D0 record (cf. NetworkServerD0
// below, same generated-from pattern).
ffsdk::CommServer::~CommServer()
{
    delete m_mutex;
}

// ADDRESS: FIRMWAREEXE 0x002725ac
// SYMBOL: _ZN5ffsdk10CommServer7setModeENS0_8CommModeE
void ffsdk::CommServer::setMode(CommMode mode)
{
    MutexLocker locker(m_mutex);
    m_mode = mode;
}

// ADDRESS: FIRMWAREEXE 0x00272880
// SYMBOL: _ZN5ffsdk10CommServer14notifyListenerEPKci
void ffsdk::CommServer::notifyListener(const char *data, int len)
{
    if (m_listener != 0) {
        bool closed = false;
        m_listener->dataReceived(data, len, closed);
        if (closed) {
            fprintf(stderr, "src/CommServer.cpp[%d]: CommServer::notifyListener, endFlag: true\n", 142);
            setMode(MODE_CMD);
        }
    }
}

// ----- FileManager.cpp (body; declaration hoisted above) -----
// ADDRESS: FIRMWAREEXE 0x00274078
// SYMBOL: _ZN5ffsdk11FileManager6existsERKSs
bool ffsdk::FileManager::exists(const std::string &path)
{
    if (access(path.c_str(), F_OK) != 0) {
        fprintf(stderr, "src/FileManager.cpp[%d]: access file(%s) fail: %s\n", 168, path.c_str(), strerror(errno));
        return false;
    }
    return true;
}

// ----- NetworkServer.cpp (body; declaration hoisted above) -----
// ADDRESS: FIRMWAREEXE 0x00279028
// SYMBOL: _ZN5ffsdk13NetworkServerD1Ev
// D0 @0x00279074 (30B, _ZN5ffsdk13NetworkServerD0Ev) is generated from
// this definition; stacking a second anchor here names the same
// declaration twice and rebrew skips the D0 record (cf. CommServerD0,
// generated with no anchor in this TU).
ffsdk::NetworkServer::~NetworkServer()
{
    stop();
}

// ----- Utils.cpp (ffsdk::Utils; declaration hoisted above) -----
// ADDRESS: FIRMWAREEXE 0x0027b00c
// SYMBOL: _ZN5ffsdk5Utils7toUpperERKSs
std::string ffsdk::Utils::toUpper(const std::string &str)
{
    std::string ret(str);
    std::transform(str.begin(), str.end(), ret.begin(), ::toupper);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x0027b05c
// SYMBOL: _ZN5ffsdk5Utils7toLowerERKSs
std::string ffsdk::Utils::toLower(const std::string &str)
{
    std::string ret(str);
    std::transform(str.begin(), str.end(), ret.begin(), ::tolower);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x0027ba64
// SYMBOL: _ZN5ffsdk5Utils12createThreadEPmPFPvS2_ES2_j
int ffsdk::Utils::createThread(unsigned long *tid, void *(*fn)(void *), void *arg, unsigned int stackSize)
{
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    int ret = pthread_attr_setstacksize(&attr, stackSize);
    if (ret != 0) {
        fprintf(stderr, "src/Utils.cpp[%d]: pthread_attr_setstacksize error %d\n", 210, ret);
    }
    return pthread_create(tid, &attr, fn, arg);
}

} // namespace ffsdk

// ============================================================
// Residual ffupserver/cloud blocks, grouped by original .o in VA
// order (all -O0 -std=gnu++11; do not merge with the ffsdk -O0
// blocks above into -O2 Qt TUs, and do not merge across the two
// NetworkManager.cpp runs -- they are distinct original TUs):
//   CloudClient.cpp       run @0x002c7e74
//   NetworkManager.cpp    ::NetworkManager write_func_common
//                         @0x002caa80 (between setTimeout @0x2caa50
//                         and write_func_download @0x2cab1c)
//   UpdateServerImpl.cpp  checkUpdate @0x002cb94c +
//                         checkThreadFunc @0x002cde2c
//   NetworkManager.cpp    ffupserver::NetworkManager
//                         write_func_common @0x002d2648 (between
//                         C1 @0x2d2604 and write_func_download
//                         @0x2d26e4)
// Canonical fuller homes are ffupserver.cpp /
// ff_batch8_cloud_upserver.cpp; absorbing these residual bodies
// there needs rebinding file= entries in rebrew-functions.toml
// (never hand-edited). Kept VA-sorted here (see header).
// ============================================================

// Stock pthread entry is threadStatus (@0x2c9cb5 thumb-tagged,
// _Z12threadStatusPv 740B FUNC GLOBAL sec13 .symtab-verified):
// CloudClient::run passes 0x2c9cb5 as start routine (0x2c7e8a
// movw/movt, .rodata/instruction-verified; symtab VA is 0x2c9cb5).
// cloudClientThreadFunc has no .symtab symbol; declare the real one.
// Typed pthread entry (not untyped void*): _Z12threadStatusPv.
extern void *threadStatus(void *);

// Canonical head in ff_batch8_cloud_upserver.cpp (NetworkManager* +0x00,
// mutexes +0x38/+0xe0/+0xfc, callbacks from +0x114, m_thread +0x17c,
// m_threadAttr +0x180). The full evidenced member spelling below replaces the
// former pad[0x17c] (same offsets/sizeof; this TU accesses only the tail,
// so codegen is unchanged). PrinterInfo/StatusDetail/PrinterStatus are
// spelled with their canonical ff_batch8_structs.cpp member names/types
// (JSON-key evidence there; sizes 0x30/0x70/0x90 unchanged): no member of
// either is accessed in this TU, and declaring the structs here adds no
// ctor/dtor call (none is defined or default-constructed here).
// StatusRsp is fwd-declared only for the +0x114 callback signature
// (as in ffupserver.cpp).
struct StatusRsp;

// Canonical per ff_batch10_o0_sdk2.cpp MemoryStruct (curl write
// callback userdata: memory/size/cap at +0x00/+0x04/+0x08). Shared
// by both NetworkManager runs below (declared once, before
// CloudClient which needs only the NetworkManager fwd below;
// bodies unchanged -- struct declaration emits no code).
struct WriteBuffer {
    char *memory;
    size_t size;
    size_t cap;
};

// Canonical per ff_batch8_structs.cpp PrinterInfo (registerPrinter
// @0x2c7534 JSON keys at +0x00..+0x2c; sizeof 0x30).
struct PrinterInfo {
    std::string registrationCode; // +0x00
    std::string printerName;      // +0x04
    std::string vid;              // +0x08
    std::string pid;              // +0x0c
    std::string sn;               // +0x10
    std::string mac;              // +0x14
    std::string printerType;      // +0x18
    std::string measure;          // +0x1c
    int extruderCount;            // +0x20
    int extruderSepCount;         // +0x24
    std::string version;          // +0x28
    std::string authToken;        // +0x2c
    PrinterInfo &operator=(const PrinterInfo &other);
};

// Canonical per ff_batch8_structs.cpp StatusDetail (status2json
// @0x2c875c JSON keys; sizeof 0x70).
struct StatusDetail {
    std::string printerName;       // +0x00
    std::string registrationCode;  // +0x04
    std::string firmwareVersion;   // +0x08
    std::string printerType;       // +0x0c
    std::string measure;           // +0x10
    std::string ipAddress;         // +0x14
    int door;                      // +0x18
    int filament;                  // +0x1c
    int cumulativeFilament;        // +0x20
    std::string jobId;             // +0x24
    std::string jobStatus;         // +0x28
    int jobErrorCode;              // +0x2c
    std::string gcodePath;         // +0x30
    std::string gcodeName;         // +0x34
    std::string tmpModel;          // +0x38
    std::string support;           // +0x3c
    int printProgress;             // +0x40
    int duration;                  // +0x44
    // Canonical Pair per ff_batch8_structs.cpp (status2json
    // @0x2c875c CurTemps/TargetTemps int arrays): both words of
    // curTemps are appended to the CurTemps JSON array, likewise
    // targetTemps, so components are positional first/second only
    // (former curTemp/targetTemp falsely implied a target temp in
    // each array; ff_batch8_structs.cpp rename note). No member
    // accessed in this TU; rename is codegen-neutral.
    struct Pair { int first; int second; };
    Pair curTemps;                 // +0x48
    Pair targetTemps;            // +0x50
    int platformCurTemp;         // +0x58
    int platformTargetTemp;      // +0x5c
    int downloadProgress;        // +0x60
    int estimateTime;            // +0x64
    int estimateLengthRight;     // +0x68
    int estimateLengthLeft;      // +0x6c (sizeof = 0x70)
};

// Canonical per ff_batch8_structs.cpp PrinterStatus (status2json
// outer object; sizeof 0x90).
struct PrinterStatus {
    std::string registrationCode;  // +0x00
    std::string sn;                // +0x04
    std::string mac;               // +0x08
    std::string authToken;         // +0x0c
    std::string status;            // +0x10
    int errorCode;                 // +0x14
    std::string message;           // +0x18
    StatusDetail detail;           // +0x1c (0x70 -> +0x8c)
    std::string snapshot;          // +0x8c
    PrinterStatus &operator=(const PrinterStatus &other);
};

// Layout pins (ff_batch8_structs.cpp/ff_batch8_cloud_upserver.cpp
// canonical sizes; this TU accesses only the CloudClient tail +
// UpdateServerImpl below, pins fail compile on drift, emit no code).
typedef char ffsdk2_assert_printerinfo_size[(sizeof(PrinterInfo) == 0x30) ? 1 : -1];
typedef char ffsdk2_assert_statusdetail_size[(sizeof(StatusDetail) == 0x70) ? 1 : -1];
typedef char ffsdk2_assert_printerstatus_size[(sizeof(PrinterStatus) == 0x90) ? 1 : -1];
typedef char ffsdk2_assert_statusdetail_cur[(offsetof(StatusDetail, curTemps) == 0x48) ? 1 : -1];
typedef char ffsdk2_assert_statusdetail_target[(offsetof(StatusDetail, targetTemps) == 0x50) ? 1 : -1];
typedef char ffsdk2_assert_writebuffer_size[(sizeof(WriteBuffer) == 0x0c) ? 1 : -1];

// ----- NetworkManager.cpp (::NetworkManager run, VA 0x002caa80) -----
// Distinct original TU from the ffupserver::NetworkManager run
// @0x002d2648 below; shared WriteBuffer spelling (see header
// residual banner) is declared once here for both runs. Full
// declaration hoisted above CloudClient (formerly an fwd-only
// `class NetworkManager;` here with the definition at the body
// below); declaration emits no code, body/VA unchanged.
class NetworkManager {
public:
    static size_t write_func_common(void *ptr, size_t size, size_t nmemb, void *userdata);
};

class CloudClient {
public:
    NetworkManager *m_netMgr;                     // +0x00
    std::string m_baseUrl;                        // +0x04
    PrinterInfo m_printerInfo;                    // +0x08 (0x30 -> +0x38)
    pthread_mutex_t m_infoMutex;                  // +0x38 (0x18 -> +0x50)
    PrinterStatus m_status;                       // +0x50 (0x90 -> +0xe0)
    pthread_mutex_t m_statusMutex;                // +0xe0 (0x18 -> +0xf8)
    int m_interval;                               // +0xf8
    pthread_mutex_t m_intervalMutex;              // +0xfc (0x18 -> +0x114)
    void (*m_notifyCb)(void *, StatusRsp *);      // +0x114
    void *m_notifyCtx;                            // +0x118
    pthread_mutex_t m_notifyMutex;                // +0x11c (0x18 -> +0x134)
    bool m_connStatus;                            // +0x134
    uint8_t pad_connStatus135[3]; // +0x135..+0x137: explicit pad to m_connCb align 4 (canonical ff_batch8_cloud_upserver.cpp spelling)
    void (*m_connCb)(void *);                     // +0x138
    void *m_connCtx;                              // +0x13c
    pthread_mutex_t m_connMutex;                  // +0x140 (0x18 -> +0x158)
    void (*m_snapCb)(void *, std::string &);      // +0x158
    void *m_snapCtx;                              // +0x15c
    std::string m_snapshot;                       // +0x160
    pthread_mutex_t m_snapMutex;                  // +0x164 (0x18 -> +0x17c)
    pthread_t m_thread;                           // +0x17c
    pthread_attr_t m_threadAttr;                  // +0x180 (canonical ff_batch8_cloud_upserver.cpp)

    int run();
};
// CloudClient pins per ff_batch8_cloud_upserver.cpp canonical.
typedef char ffsdk2_assert_cloud_printerinfo[(offsetof(CloudClient, m_printerInfo) == 0x08) ? 1 : -1];
typedef char ffsdk2_assert_cloud_status[(offsetof(CloudClient, m_status) == 0x50) ? 1 : -1];
typedef char ffsdk2_assert_cloud_conncb[(offsetof(CloudClient, m_connCb) == 0x138) ? 1 : -1];
typedef char ffsdk2_assert_cloud_thread[(offsetof(CloudClient, m_thread) == 0x17c) ? 1 : -1];
typedef char ffsdk2_assert_cloud_threadattr[(offsetof(CloudClient, m_threadAttr) == 0x180) ? 1 : -1];
typedef char ffsdk2_assert_cloud_size[(sizeof(CloudClient) == 0x1a4) ? 1 : -1];

// ----- CloudClient.cpp (run @0x002c7e74) -----
// ADDRESS: FIRMWAREEXE 0x002c7e74
// SYMBOL: _ZN11CloudClient3runEv
int CloudClient::run()
{
    if (pthread_create(&m_thread, &m_threadAttr, threadStatus, this) != 0) {
        std::cout << "create thread failed: " << strerror(errno) << std::endl;
        return -1;
    }
    return 0;
}

// ----- NetworkManager.cpp body (::NetworkManager declaration hoisted above) -----
// ADDRESS: FIRMWAREEXE 0x002caa80
// SYMBOL: _ZN14NetworkManager17write_func_commonEPvjjS0_
size_t NetworkManager::write_func_common(void *ptr, size_t size, size_t nmemb, void *userdata)
{
    size_t total = size * nmemb;
    WriteBuffer *buf = (WriteBuffer *)userdata;
    if (buf->memory == 0) {
        buf->memory = (char *)malloc(total + 1);
        if (buf->memory == 0) {
            return 0;
        }
    } else {
        char *p = (char *)realloc(buf->memory, buf->size + total + 1);
        if (p == 0) {
            return 0;
        }
        buf->memory = p;
    }
    memcpy(buf->memory + buf->size, ptr, total);
    buf->size += total;
    buf->cap = buf->size + 1;
    return total;
}

namespace ffupserver {

// Canonical PackageType per ff_batch10_o0_sdk2.cpp /
// ff_batch8_cloud_upserver.cpp. Mangling evidence: stock
// _ZN10ffupserver16UpdateServerImpl8downloadERKNS_13DownloadParamERKSt8functionIFvNS_11PackageTypeEddEE
// and ctor @0x2cb548 constructs std::function<void(PackageType,double,double)>
// at +0xb4 (bl _ZNSt8functionIFvN10ffupserver11PackageTypeEddEEC1Ev @0x2cf520
// at 0x2cb5ae, symtab 0x2cf521/32B Thumb);
// the former void(int,double,double) spelling here mismatched that type.
enum PackageType {
    PKG_KERNEL = 0,
    PKG_CONTROL = 1,
    PKG_LIBRARY = 2,
    PKG_SOFTWARE = 3
};

// Canonical CheckParam/DownloadParam per ff_batch8_cloud_upserver.cpp /
// ff_batch8_structs.cpp (PkgVersionInfo hardwareVersion 0x1c at +0x14,
// versions vector 12B at +0x30; sizeof 0x3c unchanged). PkgVersionInfo
// members spelled canonically (type/major/minor/patch/appId/platform/
// buildTime); none is accessed here, so no codegen change. The
// operator= decl is kept: checkUpdate assigns m_checkParam = param.
struct PkgVersionInfo {
    PackageType type; // +0x00
    int major;        // +0x04
    int minor;        // +0x08
    int patch;        // +0x0c
    int appId;        // +0x10
    int platform;     // +0x14
    time_t buildTime; // +0x18 (time_t, 4B ARM32/glibc-2.19; canonical ff_batch8_structs.cpp)
};

struct CheckParam {
    std::string sn;                       // +0x00
    std::string vid;                      // +0x04
    std::string pid;                      // +0x08
    std::string name;                     // +0x0c
    std::string oemName;                  // +0x10
    PkgVersionInfo hardwareVersion;       // +0x14 (0x1c -> +0x30)
    std::vector<PkgVersionInfo> versions; // +0x30 (12B -> +0x3c)
    CheckParam &operator=(const CheckParam &other);
};

// Canonical per ff_batch8_structs.cpp DownloadParam (vid/pid/
// sessionId JSON keys, pkgs vector<PkgDownloadInfo> 12B at +0x0c).
struct PkgDownloadInfo {
    PackageType type;   // +0x00
    std::string ver;    // +0x04
    std::string url;    // +0x08
    std::string savePath; // +0x0c
};

struct DownloadParam {
    std::string vid;       // +0x00 (member at UpdateServerImpl +0x8c)
    std::string pid;
    std::string sessionId;
    std::vector<PkgDownloadInfo> pkgs; // +0x0c (12B -> 0x18)
}; // 0x18

// Canonical PackageUpdateInfo/PackageInfo per
// ff_batch8_cloud_upserver.cpp / ff_batch8_structs.cpp (PackageInfo
// 0x20: type/forceUpdate/buildTime/ver/md5/url/changelistZhCN/
// changelistEn; PackageUpdateInfo 0x18). PackageInfo members are
// not accessed here (pkgs vector only); spelling them keeps the
// vector instantiation canonical with no codegen change in this TU.
struct PackageInfo {
    PackageType type;              // +0x00
    int forceUpdate;               // +0x04
    time_t buildTime;              // +0x08 (time_t, 4B ARM32/glibc-2.19; canonical ff_batch8_structs.cpp)
    std::string ver;               // +0x0c
    std::string md5;               // +0x10
    std::string url;               // +0x14
    std::string changelistZhCN;    // +0x18
    std::string changelistEn;      // +0x1c
};

struct PackageUpdateInfo {
    int code;                            // +0x00
    std::string msg;                     // +0x04
    std::string sessionId;               // +0x08
    std::vector<PackageInfo> pkgs;       // +0x0c (12B -> +0x18)
    PackageUpdateInfo();
    ~PackageUpdateInfo();
};

// Canonical layout in ff_batch10_o0_sdk2.cpp / ff_batch8_cloud_upserver.cpp:
// +0x60 checkMutex, +0x78 checkThread, +0x8c downloadParam, +0xa4
// downloadCb, +0xb4 progressCb, +0xc4 downloadMutex, +0xdc downloadThread,
// +0xe0 stopDownload. pad2/pad3 here hid those; spelled out below with
// identical offsets for every member this TU touches.
class UpdateServerImpl {
public:
    int m_timeout;                                                       // +0x00
    std::string m_serverUrl;                                             // +0x04
    std::vector<std::string> m_serverUrls;                               // +0x08
    std::function<void(int, const std::string &)> m_errorCb;             // +0x14
    CheckParam m_checkParam;                                             // +0x24 (0x3c -> +0x60)
    pthread_mutex_t m_checkMutex;                                        // +0x60 (0x18 -> +0x78)
    pthread_t m_checkThread;                                             // +0x78
    std::function<void(const PackageUpdateInfo &)> m_checkCb;          // +0x7c (16B -> +0x8c)
    DownloadParam m_downloadParam;                                       // +0x8c (0x18 -> +0xa4)
    std::function<void(int, const std::string &)> m_downloadCb;          // +0xa4
    std::function<void(PackageType, double, double)> m_downloadProgressCb; // +0xb4
    pthread_mutex_t m_downloadMutex;                                     // +0xc4 (0x18 -> +0xdc)
    pthread_t m_downloadThread;                                          // +0xdc
    bool m_stopDownload;                                                 // +0xe0
    bool m_checking;                                                   // +0xe1
    bool m_isTestServer;                                               // +0xe2
    // +0xe3 implicit pad (align m_threadAttr; canonical ff_batch8_cloud_upserver.cpp spells no explicit pad)
    pthread_attr_t m_threadAttr; // +0xe4 (36B; ctor @0x2cb752 adds #228,
                                 // checkUpdate pthread_create attr @0x2cba06)

    // .bss 0x6a2cc8, 12B _ZN10ffupserver16UpdateServerImpl11httpHeadersE
    // (vector<string>; definition lives in ff_batch10_o0_sdk2.cpp).
    static std::vector<std::string> httpHeaders;

    int checkUpdateForNewServer(PackageUpdateInfo &info);
    int checkUpdate(PackageUpdateInfo &info, const CheckParam &param);
};

// ffupserver size/offset pins per ff_batch8_structs.cpp /
// ff_batch10_o0_sdk2.cpp canonical (ctor @0x2cb548 evidences
// m_timeout +0x00, checkThread/downloadThread zeroing, m_stopDownload
// +0xe0, m_checking +0xe1, m_isTestServer +0xe2, m_threadAttr +0xe4).
typedef char ffsdk2_assert_pkgversion_size[(sizeof(PkgVersionInfo) == 0x1c) ? 1 : -1];
typedef char ffsdk2_assert_checkparam_size[(sizeof(CheckParam) == 0x3c) ? 1 : -1];
typedef char ffsdk2_assert_checkparam_hw[(offsetof(CheckParam, hardwareVersion) == 0x14) ? 1 : -1];
typedef char ffsdk2_assert_pkgdownload_size[(sizeof(PkgDownloadInfo) == 0x10) ? 1 : -1];
typedef char ffsdk2_assert_downloadparam_size[(sizeof(DownloadParam) == 0x18) ? 1 : -1];
typedef char ffsdk2_assert_packageinfo_size[(sizeof(PackageInfo) == 0x20) ? 1 : -1];
typedef char ffsdk2_assert_packageupdate_size[(sizeof(PackageUpdateInfo) == 0x18) ? 1 : -1];
typedef char ffsdk2_assert_impl_checkparam[(offsetof(UpdateServerImpl, m_checkParam) == 0x24) ? 1 : -1];
typedef char ffsdk2_assert_impl_checkmutex[(offsetof(UpdateServerImpl, m_checkMutex) == 0x60) ? 1 : -1];
typedef char ffsdk2_assert_impl_downloadparam[(offsetof(UpdateServerImpl, m_downloadParam) == 0x8c) ? 1 : -1];
typedef char ffsdk2_assert_impl_stopdownload[(offsetof(UpdateServerImpl, m_stopDownload) == 0xe0) ? 1 : -1];
typedef char ffsdk2_assert_impl_threadattr[(offsetof(UpdateServerImpl, m_threadAttr) == 0xe4) ? 1 : -1];
typedef char ffsdk2_assert_impl_httpheaders[(sizeof(UpdateServerImpl::httpHeaders) == 12) ? 1 : -1];

// NetworkManager.cpp (second run; distinct original TU from the
// ::NetworkManager write_func_common @0x002caa80 above -- do not
// merge the two NetworkManager spellings). Declaration hoisted
// here into the single ffupserver decl block (formerly in its own
// namespace block reopened at its body below); no code emitted,
// body/VA unchanged.
class NetworkManager {
public:
    static size_t write_func_common(void *ptr, size_t size, size_t nmemb, void *userdata);
};

// ----- UpdateServerImpl.cpp (checkUpdate @0x002cb94c) -----
// ADDRESS: FIRMWAREEXE 0x002cb94c
// SYMBOL: _ZN10ffupserver16UpdateServerImpl11checkUpdateERNS_17PackageUpdateInfoERKNS_10CheckParamE
int ffupserver::UpdateServerImpl::checkUpdate(PackageUpdateInfo &info, const CheckParam &param)
{
    m_checkParam = param;
    m_checking = true;
    if (m_isTestServer) {
        m_serverUrl = "https://update.flash3dcloud.com:32445/api/updates/check";
    } else {
        m_serverUrl = "https://update.voxelshare.com/api/updates/check";
    }
    return checkUpdateForNewServer(info);
}

void *checkThreadFunc(void *arg);

} // namespace ffupserver

// ============================================================
// UpdateServerImpl.cpp (continued; checkThreadFunc @0x002cde2c is a
// free ffupserver function, hence defined out-of-namespace -- the
// in-namespace spelling drops its anchor, verified; see header).
// ============================================================
// ADDRESS: FIRMWAREEXE 0x002cde2c
// SYMBOL: _ZN10ffupserver15checkThreadFuncEPv
void *ffupserver::checkThreadFunc(void *arg)
{
    ffupserver::UpdateServerImpl *impl = (ffupserver::UpdateServerImpl *)arg;
    if (impl == 0) {
        fprintf(stderr, "%s: invalid param\n", __func__);
        pthread_exit(0);
    }
    ffupserver::PackageUpdateInfo info;
    impl->checkUpdate(info, impl->m_checkParam);
    if (impl->m_checkCb) {
        impl->m_checkCb(info);
    }
    pthread_exit(0);
}

// ffupserver::NetworkManager body (second NetworkManager.cpp run;
// declaration hoisted to the ffupserver decl block above). Defined
// out-of-namespace in qualified form, same pattern as
// checkThreadFunc above, so no reopened namespace block is needed.
// ADDRESS: FIRMWAREEXE 0x002d2648
// SYMBOL: _ZN10ffupserver14NetworkManager17write_func_commonEPvjjS1_
size_t ffupserver::NetworkManager::write_func_common(void *ptr, size_t size, size_t nmemb, void *userdata)
{
    size_t total = size * nmemb;
    WriteBuffer *buf = (WriteBuffer *)userdata;
    if (buf->memory == 0) {
        buf->memory = (char *)malloc(total + 1);
        if (buf->memory == 0) {
            return 0;
        }
    } else {
        char *p = (char *)realloc(buf->memory, buf->size + total + 1);
        if (p == 0) {
            return 0;
        }
        buf->memory = p;
    }
    memcpy(buf->memory + buf->size, ptr, total);
    buf->size += total;
    buf->cap = buf->size + 1;
    return total;
}
