// -O0 TU (do not merge with -O2 Qt TUs): CloudClient + ffupserver
// UpdateServerImpl tail functions; VAs verified contiguous per class
// (0x2c72c0-0x2c73c8, 0x2cb870/0x2ce560) via rebrew-functions.toml.
// Class-owned bodies only: sibling CloudClient methods
// (0x2c7070 C1/C2, 0x2c73a8..0x2c8704) and UpdateServerImpl methods
// (0x2cb548 C1/C2, 0x2cb930..0x2cef2c) stay in their bound batch TUs
// pending rehome; do not duplicate here. Cross-file consolidation
// into cloudclient.cpp/updateserverimpl.cpp needs new files + toml
// rebind outside allowed paths; blocks stay grouped by class here
// (CloudClient 0x2c72c0..0x2c73c8, then ffupserver::UpdateServerImpl
// 0x2cb870 + 0x2ce560 download). All 4 rows RELOC, same -O0 flags.
// Consolidation recheck 2026-12-15 (rebrew 6.154.0, lane 13):
// planner (cpp_elf_import.py consolidate) maps
// UpdateServerImpl.cpp->updateserverimpl.cpp (43 matched, 2
// bound here, all -O0) and CloudClient.cpp->cloudclient.cpp
// (41 matched, 2 bound here, all -O0); live rehome 0x2cb870 to
// this file still errors "does not define UpdateServerImpl
// destructor" and destinations stay outside this lane's
// writable scope, so blocks stay grouped by class (-O0 only,
// never merged with -O2 Qt TUs), VA-ordered. Per-file test:
// 4 RELOC, unchanged.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only):
// `match-lib --source-dir <this TU> --cflags -O0 -std=gnu++11`
// matches 41 (12 EXACT + 29 RELOC, 2172B): the 4 FUNCTION rows
// above, 19 already-sourceless LIBRARY std::* weak helpers
// (e.g. _ZNSt14_Function_baseC1Ev @0x002753bc EXACT 26B, note
// 'libstdc++ (GCC 4.9.4)'), and 18 no-toml-row libstdc++ weak
// helpers from the std::function members (all _ZNSt8function... /
// _ZSt4move/_ZSt4swap specializations, 778B total: 4 EXACT
// @0x002cf3cc/0x002cf50c/0x002d0cb0/0x002d14a0 + 14 RELOC
// @0x002cefec..0x002d14b4; all 18 verified absent from
// rebrew-functions.toml 2026-12-15). Recording the 18 needs the
// toml owner's `match-lib --apply` at -O0 -std=gnu++11 (note
// 'libstdc++ (GCC 4.9.4)'); never --apply from this TU (would
// mis-tag the 4 FUNCTION rows LIBRARY). Plain default cflags
// (-O2, no -std=gnu++11) fail to compile this TU (std::function
// not declared) -- pin the per-row -O0 -std=gnu++11 flags.
// Re-verified 2026-12-15: per-file `rebrew test` 4 RELOC unchanged;
// libstdc++.a archive probe hits only the 5 already-recorded rows.
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <pthread.h>
#include <fstream>
#include <string>
#include <time.h>
#include <vector>
#include <functional>

// Offset pins for the canonical layouts below (CloudClient sizeof
// 0x190 per ctor new(400) in ff_batch8_cloud_upserver.cpp; PrinterInfo
// 0x30 / StatusDetail 0x70 / PrinterStatus 0x90 per ff_batch8_structs.cpp
// DWARF/ctor evidence). Guards emit no code under the TU's -O0 rows.
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
#endif

class NetworkManager {
public:
    ~NetworkManager();
};

// Canonical typed layouts (ff_batch8_structs.cpp): PrinterInfo 0x30,
// StatusDetail 0x70, PrinterStatus 0x90. Same sizes as the former
// uint8_t pads, so CloudClient offsets below are unchanged; explicit
// ~PrinterInfo/~PrinterStatus declarations retained (defined in
// ff_batch8_structs/ff_batch9_struct_dtors TUs) so ~CloudClient
// codegen is unchanged.
struct PrinterInfo {
    std::string registrationCode;  // +0x00
    std::string printerName;  // +0x04
    std::string vid;  // +0x08
    std::string pid;  // +0x0c
    std::string sn;  // +0x10
    std::string mac;  // +0x14
    std::string printerType;  // +0x18
    std::string measure;  // +0x1c
    int extruderCount;          // +0x20
    int extruderSepCount;          // +0x24
    std::string version; // +0x28
    std::string authToken; // +0x2c (sizeof = 0x30)
    ~PrinterInfo();
};

struct StatusRsp;

struct StatusDetail {
    std::string printerName;      // +0x00
    std::string registrationCode;      // +0x04
    std::string firmwareVersion;      // +0x08
    std::string printerType;      // +0x0c
    std::string measure;      // +0x10
    std::string ipAddress;      // +0x14
    int door;              // +0x18
    int filament;              // +0x1c
    int cumulativeFilament;              // +0x20
    std::string jobId;      // +0x24
    std::string jobStatus;     // +0x28
    int jobErrorCode;             // +0x2c
    std::string gcodePath;     // +0x30
    std::string gcodeName;     // +0x34
    std::string tmpModel;     // +0x38
    std::string support;     // +0x3c
    int printProgress;             // +0x40
    int duration;             // +0x44
    struct Pair { int curTemp; int targetTemp; };
    Pair curTemps;            // +0x48
    Pair targetTemps;            // +0x50
    int platformCurTemp;             // +0x58
    int platformTargetTemp;             // +0x5c
    int downloadProgress;             // +0x60
    int estimateTime;             // +0x64
    int estimateLengthRight;             // +0x68
    int estimateLengthLeft;             // +0x6c (sizeof = 0x70)
};

struct PrinterStatus {
    std::string registrationCode;       // +0x00
    std::string sn;       // +0x04
    std::string mac;       // +0x08
    std::string authToken;       // +0x0c
    std::string status;       // +0x10
    int errorCode;               // +0x14
    std::string message;       // +0x18
    StatusDetail detail;  // +0x1c (0x70)
    std::string snapshot;       // +0x8c (sizeof = 0x90)
    ~PrinterStatus();
};

class CloudClient {
public:
    NetworkManager *m_netMgr;    // +0x00
    std::string m_baseUrl;       // +0x04
    PrinterInfo m_printerInfo;   // +0x08
    pthread_mutex_t m_infoMutex; // +0x38
    PrinterStatus m_status;      // +0x50
    pthread_mutex_t m_statusMutex; // +0xe0
    int m_interval;              // +0xf8
    pthread_mutex_t m_intervalMutex; // +0xfc
    // Canonical CloudClient callback/status layout, identical in
    // ff_batch8_cloud_upserver.cpp and ffupserver.cpp (setNotify /
    // setConnectionStatus / setConnectionChangeNotify /
    // setSnapshotGenerateCB bodies pin func+ctx pairs at these offsets).
    void (*m_notifyCb)(void *, StatusRsp *); // +0x114
    void *m_notifyCtx;                       // +0x118
    pthread_mutex_t m_notifyMutex;           // +0x11c
    bool m_connStatus;                       // +0x134
    uint8_t pad_connStatus135[3]; // +0x135..0x137 align m_connCb (canonical ffupserver.cpp spelling)
    void (*m_connCb)(void *); // +0x138
    void *m_connCtx;          // +0x13c
    pthread_mutex_t m_connMutex; // +0x140
    void (*m_snapCb)(void *, std::string &); // +0x158
    void *m_snapCtx;                         // +0x15c
    std::string m_snapshot;      // +0x160
    pthread_mutex_t m_snapMutex; // +0x164
    pthread_t m_thread;          // +0x17c
    pthread_attr_t m_threadAttr; // +0x180

    ~CloudClient();
    int readRegistrationCodeFromLocal(const std::string &path, std::string &code);
};

#if __SIZEOF_POINTER__ == 4
typedef char PrinterInfo_size_30[(sizeof(PrinterInfo) == 0x30) ? 1 : -1];
typedef char StatusDetail_size_70[(sizeof(StatusDetail) == 0x70) ? 1 : -1];
typedef char PrinterStatus_size_90[(sizeof(PrinterStatus) == 0x90) ? 1 : -1];
typedef char CloudClient_thread_at_17c[__builtin_offsetof(CloudClient, m_thread) == 0x17c ? 1 : -1];
typedef char CloudClient_threadAttr_at_180[__builtin_offsetof(CloudClient, m_threadAttr) == 0x180 ? 1 : -1];
#endif

#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

// ================================================================
// CloudClient (0x002c72c0-0x002c73c8, 2 functions)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x002c72c0
// SYMBOL: _ZN11CloudClientD1Ev
CloudClient::~CloudClient()
{
    if (m_thread != 0) {
        pthread_cancel(m_thread);
        pthread_join(m_thread, 0);
    }
    if (m_netMgr != 0) {
        delete m_netMgr;
    }
    pthread_mutex_destroy(&m_connMutex);
    pthread_mutex_destroy(&m_notifyMutex);
    pthread_mutex_destroy(&m_intervalMutex);
    pthread_mutex_destroy(&m_statusMutex);
    pthread_mutex_destroy(&m_infoMutex);
    pthread_mutex_destroy(&m_snapMutex);
    pthread_attr_destroy(&m_threadAttr);
}

// ADDRESS: FIRMWAREEXE 0x002c73c8
// SYMBOL: _ZN11CloudClient29readRegistrationCodeFromLocalERKSsRSs
int CloudClient::readRegistrationCodeFromLocal(const std::string &path, std::string &code)
{
    char buf[32];
    std::ifstream ifs;
    ifs.open(path.c_str(), std::ios::in);
    if (!ifs) {
        return -1;
    }
    ifs.read(buf, sizeof(buf) - 1);
    int n = ifs.gcount();
    if (n != 6) {
        return -1;
    }
    buf[n] = '\0';
    code = buf;
    ifs.close();
    return 0;
}

namespace ffupserver {

// Canonical PackageType + param layouts (ff_batch10_o0_sdk2.cpp):
// CheckParam 0x3c, DownloadParam/PkgDownloadInfo-chain 0x18,
// PackageUpdateInfo 0x18. Same sizes as the former uint8_t pads, so
// UpdateServerImpl offsets below are unchanged; explicit dtor/copy
// declarations retained so ~UpdateServerImpl/download codegen is
// unchanged (definitions live in ff_batch10_o0_sdk2.cpp).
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
    int appId;        // +0x10 (?app_id= in download query)
    int platform;     // +0x14 (&platform= in download query)
    time_t buildTime; // +0x18 (4B on ARM32/glibc-2.19; sizeof = 0x1c)
};

struct CheckParam {
    std::string sn;                       // +0x00
    std::string vid;                      // +0x04
    std::string pid;                      // +0x08
    std::string name;                     // +0x0c
    std::string oemName;                  // +0x10
    PkgVersionInfo hardwareVersion;       // +0x14 (0x1c -> ends 0x30)
    std::vector<PkgVersionInfo> versions; // +0x30 (sizeof = 0x3c)
    ~CheckParam();
};

struct PkgDownloadInfo {
    PackageType type;       // +0x00
    std::string ver;        // +0x04
    std::string url;        // +0x08
    std::string savePath;   // +0x0c (sizeof = 0x10)
};

struct DownloadParam {
    std::string vid;       // +0x00
    std::string pid;       // +0x04
    std::string sessionId; // +0x08
    std::vector<PkgDownloadInfo> pkgs; // +0x0c (sizeof = 0x18)
    ~DownloadParam();
    DownloadParam &operator=(const DownloadParam &other);
};

struct PackageInfo {
    PackageType type;              // +0x00
    int forceUpdate;               // +0x04
    // Canonical buildTime per ff_batch8_structs.cpp/ff_batch10_o0_sdk2.cpp:
    // parserPackageInfo @0x2cdb94 reads JSON "BuildTime", strptime then
    // str [r3,#8] @0x2cdc5e; zeroed with md5 at construction. Same
    // 4B slot as the former field8 (ARM32 time_t/glibc-2.19).
    time_t buildTime;              // +0x08
    std::string ver;               // +0x0c
    std::string md5;               // +0x10
    std::string url;               // +0x14
    std::string changelistZhCN;    // +0x18
    std::string changelistEn;      // +0x1c (sizeof = 0x20)
};

struct PackageUpdateInfo {
    int code;                      // +0x00
    std::string msg;               // +0x04
    std::string sessionId;         // +0x08
    std::vector<PackageInfo> pkgs; // +0x0c (sizeof = 0x18)
};

// _ZN10ffupserver18downloadThreadFuncEPv (FUNC GLOBAL sec13 @0x2ce64d,
// 192B; defined ff_batch8_o0_extra.cpp as ffupserver::downloadThreadFunc).
// Declared inside ffupserver: a global-scope extern would mangle to
// _Z18downloadThreadFuncPv, absent from firmwareExe .symtab.
void *downloadThreadFunc(void *arg);

class UpdateServerImpl {
public:
    int m_timeout;                                                         // +0x00
    std::string m_serverUrl;                                               // +0x04
    std::vector<std::string> m_serverUrls;                                 // +0x08
    std::function<void(int, const std::string &)> m_errorCb;               // +0x14
    CheckParam m_checkParam;                                               // +0x24
    pthread_mutex_t m_checkMutex;                                          // +0x60
    pthread_t m_checkThread;                                               // +0x78
    std::function<void(const PackageUpdateInfo &)> m_checkCb;              // +0x7c
    DownloadParam m_downloadParam;                                         // +0x8c
    std::function<void(int, const std::string &)> m_downloadCb;            // +0xa4
    std::function<void(PackageType, double, double)> m_downloadProgressCb; // +0xb4
    pthread_mutex_t m_downloadMutex;                                       // +0xc4
    pthread_t m_downloadThread;                                            // +0xdc
    bool m_stopDownload;                                                   // +0xe0
    bool m_checking;                                                       // +0xe1
    bool m_isTestServer;                                                   // +0xe2
    uint8_t pad_threadAttr[0xe4 - 0xe3];                                    // +0xe3: 1B pad to m_threadAttr alignment (explicit, canonical update_server.cpp spelling)
    pthread_attr_t m_threadAttr;                                           // +0xe4

    ~UpdateServerImpl();
    bool threadExist(unsigned long tid);
    int download(const DownloadParam &param,
                 const std::function<void(int, const std::string &)> &cb,
                 const std::function<void(PackageType, double, double)> &progressCb);
};

// ================================================================
// ffupserver::UpdateServerImpl (0x002cb870-0x002ce560, 2 functions; download bound by VA+file in toml, see note on download)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x002cb870
// SYMBOL: _ZN10ffupserver16UpdateServerImplD1Ev
ffupserver::UpdateServerImpl::~UpdateServerImpl()
{
    if (threadExist(m_checkThread)) {
        pthread_cancel(m_checkThread);
        pthread_join(m_checkThread, 0);
    } else if (m_checkThread != 0) {
        pthread_join(m_checkThread, 0);
    }
    pthread_mutex_destroy(&m_checkMutex);
    pthread_mutex_destroy(&m_downloadMutex);
    pthread_attr_destroy(&m_threadAttr);
}

// 0x002ce560 (no ADDRESS anchor: toml name is download(async), anchor name download mismatches and the record is skipped; bare VA retained -- toml now binds this VA+file to the mangled download symbol, RELOC). Verified by rebrew test: adding the mangled SYMBOL anchor makes metadata.bindings skip this row (3/4 tested), so keep bare VA here.)
int ffupserver::UpdateServerImpl::download(const DownloadParam &param,
                               const std::function<void(int, const std::string &)> &cb,
                               const std::function<void(PackageType, double, double)> &progressCb)
{
    pthread_mutex_lock(&m_downloadMutex);
    m_downloadParam = param;
    m_downloadCb = cb;
    m_downloadProgressCb = progressCb;
    pthread_mutex_unlock(&m_downloadMutex);

    if (threadExist(m_downloadThread)) {
        return 0;
    }
    if (m_downloadThread != 0) {
        pthread_join(m_downloadThread, 0);
    }
    m_stopDownload = false;
    int ret = pthread_create(&m_downloadThread, &m_threadAttr, downloadThreadFunc, this);
    if (ret < 0) {
        fprintf(stderr, "%s: download thread create fail, %d\n", "download", ret);
        return ret;
    }
    return 0;
}

} // namespace ffupserver
