#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <ctype.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <fstream>
#include <string>
#include <vector>
#include <functional>

// TU layout: single -O0 -std=gnu++11 batch TU (ffsdk -O0 cluster, NOT the
// -O2 project-default Qt TUs -- do not merge across that flag boundary).
// 12 bodies: 9 anchored + 3 anchorless (0x275590 AsyncCopyParam copy
// ctor, 0x275644 AsyncEntryListParam copy ctor, 0x2cb9b0
// UpdateServerImpl::checkUpdate async overload). The anchorless three
// carry no ADDRESS/SYMBOL anchor because their stored names in
// rebrew-functions.toml keep "(copy)"/"(async)" suffixes the anchor
// parser never produces, so an anchor makes rebrew skip the row
// (name check); without anchors the stored rows bind by file and
// test RELOC (same pattern as jsoncpp.cpp CZString trio). Re-adding
// anchors needs a metadata rename to the bare names first; never
// hand-edit the toml. Definitions below are unchanged.
// Blocks below in VA order grouped by owning class: ffsdk cluster
// (CommServer, FileManager/asyncCopy, Utils) in ffsdk namespace
// blocks (asyncCopyThread qualified outside, see its note below):
// CommServer 0x2724f0, FileManager/asyncCopy 0x2746b8..0x275644,
// Utils trim 0x27aebc..0x27af74. Then the ffupserver/CloudClient -O0
// cluster (0x2c7498..0x2d2fb8) whose companions live in ffupserver.cpp
// (doNotify/doConnectionStatusNotify 0x2c7fdc/0x2c80bc, stopDownload/
// threadExist/isResponseCodeSuccess 0x2ce630..0x2cef2c, NetworkManager
// 0x2d2604) -- same class but different recorded flags (-O0 vs
// -O0 -std=gnu++11 here; see consolidation note below), so keep in
// sync when touching UpdateServerImpl/CloudClient layouts, do not merge.
// Consolidation re-verified 2026-12-14: .symtab VA audit confirms
// ffupserver.cpp companions are not same-flag mergeable with this TU:
// ffupserver.cpp rows record plain -O0 (no -std=gnu++11; its header
// notes std::function unavailable there) while every row here records
// -O0 -std=gnu++11, so merging across would cross the flag boundary
// this header warns against. checkUpdate likewise splits: this TU
// holds 0x2cb9b0, ff_batch8_ffsdk2.cpp holds 0x2cb94c (both
// UpdateServerImpl::checkUpdate overloads, contiguous VAs in stock
// UpdateServerImpl.cpp). Bodies stay put; no VA moved. Real rehome
// (short-name form dry-runs; qualified/mangled forms refuse) writes
// rebrew-functions.toml, outside this lane's writable scope.
// Section banners below map each block to its original TU
// (metadata/tu-coverage.txt): CommServer.cpp / FileManager.cpp /
// Utils.cpp (ffsdk cluster), CloudClient.cpp / UpdateServerImpl.cpp
// (ffupserver cluster).
// Lane-15 re-verified 2026-12-14 (rebrew 6.154.0): 12 bound rows
// (9 anchored + 3 anchorless), 0 duplicate VAs vs any sibling TU;
// split retained -- physical file split/rename needs a toml-scoped
// rehome (writes rebrew-functions.toml, outside this lane).
// Lane-15 consolidation planner (tools/cpp_elf_import.py
// consolidate, this run): FileManager.cpp -> filemanager.cpp
// movable=29 across 7 sibling TUs (4 here: rename 0x2746b8,
// asyncCopyThread 0x27524c + 2 anchorless copy ctors), all -O0
// -std=gnu++11 -- flag-homogeneous with this TU, but moving
// them needs creating filemanager.cpp + rehome writes to
// rebrew-functions.toml, both outside this lane's writable
// scope. Utils.cpp plan is conflicted ({-O2:87,-O0:38}): the
// ffsdk::Utils trims here (0x27aebc..0x27af74, -O0) must never
// merge with ::Utils -O2 bodies in ff_batch10_utils.cpp.
// Bodies stay grouped by original TU below (CommServer.cpp /
// FileManager.cpp / Utils.cpp, then CloudClient.cpp /
// UpdateServerImpl.cpp); whole-file test passes 12/12.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): all
// 12 bound rows here are first-party FUNCTION (RELOC,
// ffsdk/ffupserver bodies), zero LIBRARY; the std::function/
// vector helpers they call are libstdc++ instantiations emitted
// in the FileManager.cpp TU (skeletons/FileManager.cpp audit),
// LIBRARY 'libstdc++ (GCC 4.9.4)' when recorded, never FUNCTION
// here. Toolchain-archive probes (libstdc++.a 5/170B already
// LIBRARY, libc_nonshared.a 5/96B untomled, libgcc.a 0; upstream
// source-dir dry-runs zlib 29/-O3, librtmp 56/-O2, paho-mqtt-c
// 156/-O3 -fPIC, libqrencode 79/-O2 with version defines -- all
// already LIBRARY) touch none of this TU's VAs. Do not hand-edit toml.

// ============================================================
// ffsdk cluster (0x002724f0-0x0027af74, 6 anchored + 2 anchorless
// copy ctors bound functions: CommServer 0x2724f0,
// FileManager/asyncCopy 0x2746b8..0x275644 (incl. anchorless
// AsyncCopyParam/AsyncEntryListParam copy ctors @0x275590/0x275644),
// Utils 0x27aebc..0x27af74; all 12 rows share this TU's single
// -O0 -std=gnu++11 flag set -- do not merge the -O2 Qt TUs in).
// ============================================================

// Consolidated declaration block, part 2 (lane-15): CloudClient
// + ffupserver types, hoisted before namespace ffsdk (hence
// before the first body) so no declaration interleaves bodies
// in either cluster. Declarations emit no code; bodies,
// anchors and -O0 -std=gnu++11 cflags are unchanged.

// --- CloudClient (CloudClient.cpp) ---

class CloudClient {
public:
    int saveRegistrationCodeToLocal(const std::string &path, const std::string &code);
};

namespace ffupserver {

enum PackageType {
    PKG_KERNEL = 0
};

struct PkgVersionInfo {
    PackageType type; // +0x00
    int major;        // +0x04
    int minor;        // +0x08
    int patch;        // +0x0c
    int appId;      // +0x10 (sent as ?app_id= in download query)
    int platform;     // +0x14 (sent as &platform= in download query)
    time_t buildTime; // +0x18
};

// Canonical layout per ff_batch10_o0_sdk2.cpp /
// ff_batch8_cloud_upserver.cpp (ctor 0x2cb548 assignment below
// copies 0x3cB; sibling ctors type every slot). Typed fields
// occupy the former pad[0x3c]; sizes/offsets unchanged, no
// member accessed through CheckParam in this TU beyond copy.
struct CheckParam {
    std::string sn;                       // +0x00
    std::string vid;                      // +0x04
    std::string pid;                      // +0x08
    std::string name;                     // +0x0c
    std::string oemName;                  // +0x10
    PkgVersionInfo hardwareVersion;       // +0x14 (size 0x1c -> ends at 0x30)
    std::vector<PkgVersionInfo> versions; // +0x30 (size 0x0c -> ends at 0x3c)
    CheckParam &operator=(const CheckParam &other);
};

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
    std::vector<PkgDownloadInfo> pkgs; // +0x0c (size 0x0c -> ends at 0x18)
};

struct PackageInfo {
    PackageType type;              // +0x00
    int forceUpdate;               // +0x04
    time_t buildTime;              // +0x08 (ARM32 time_t, 4B)
    std::string ver;               // +0x0c
    std::string md5;               // +0x10
    std::string url;               // +0x14
    std::string changelistZhCN;    // +0x18
    std::string changelistEn;      // +0x1c
};

struct PackageUpdateInfo {
    int code;                      // +0x00
    std::string msg;               // +0x04
    std::string sessionId;         // +0x08
    std::vector<PackageInfo> pkgs; // +0x0c (size 0x0c -> ends at 0x18)
};

// FirmwareExe .symtab: checkThreadFunc is
// _ZN10ffupserver15checkThreadFuncEPv @0x2cde2c (136B FUNC GLOBAL
// .text), defined in ff_batch8_ffsdk2.cpp inside namespace ffupserver.
// Declaring it at global scope here emitted _Z15checkThreadFuncPv
// (no such symbol in firmwareExe) and the pthread_create in
// checkUpdate below passed that wrong address; stock checkUpdate
// @0x2cb9b0 loads r2=0x2cde2d (checkThreadFunc|1). Declare inside
// ffupserver so the reloc is _ZN10ffupserver15checkThreadFuncEPv.
void *checkThreadFunc(void *arg);

class UpdateServerImpl {
public:
    // Canonical head per ff_batch10_o0_sdk2.cpp / ff_batch8_cloud_upserver.cpp
    // (ctor 0x2cb548): m_timeout +0x00, m_serverUrl +0x04, m_serverUrls
    // +0x08, m_errorCb +0x14, m_checkParam +0x24 (0x3c), m_checkMutex
    // +0x60 (0x18), m_checkThread +0x78, m_checkCb +0x7c, m_downloadParam
    // +0x8c (0x18), m_downloadCb +0xa4, m_downloadProgressCb +0xb4,
    // m_downloadMutex +0xc4 (0x18), m_downloadThread +0xdc, m_stopDownload
    // +0xe0, m_checking +0xe1, m_isTestServer +0xe2, m_threadAttr +0xe4.
    // Head typed per canonical siblings (no member access in this TU;
    // offsets unchanged). m_stopDownload +0xe0 corroborated by
    // ffupserver.cpp stopDownload 0x2ce630 (strb [r0,#0xe0]);
    // m_threadAttr init in ff_batch10_o0_sdk2 ctor
    // (pthread_attr_init/setstacksize).
    int m_timeout;                                                           // +0x00
    std::string m_serverUrl;                                                 // +0x04
    std::vector<std::string> m_serverUrls;                                   // +0x08
    std::function<void(int, const std::string &)> m_errorCb;                 // +0x14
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
    uint8_t reserved_e3[0x01];                                             // +0xe3 (alignment pad before m_threadAttr; ff_batch10_o0_sdk2.cpp canonical omits the named pad, this TU keeps it for +0xe4 alignment)
    pthread_attr_t m_threadAttr;                                           // +0xe4

    bool threadExist(unsigned long tid);
    int checkUpdate(const CheckParam &param,
                    const std::function<void(const PackageUpdateInfo &)> &cb);
    int download(const DownloadParam &param,
                 const std::function<void(PackageType, double, double)> &progressCb);
    void downloadCB(int code, const std::string &msg);
};

// Canonical alias of ffupserver::NetworkManager (ffupserver.cpp /
// ff_batch10_o0_sdk2.cpp: this ctx is the NetworkManager passed as
// curl userdata; ctor @0x2d2604 zeroes +0x00/+0x08, sets +0x10=1,
// zeroes +0x14/+0x18; progressCB reads +0x08/+0x14/+0x18 only).
// Field names/types are the canonical NetworkManager layout
// (ffupserver.cpp:541 / ff_batch10_o0_sdk2.cpp:311, identical
// offsets/types); +0x10 stays m_field10 (ctor init 1, no evidenced
// name -- do not rename). ProgressCtx spelling kept: progressCB
// body below casts clientp to it; renaming to NetworkManager here
// would collide with ffupserver::NetworkManager decl in siblings
// if this TU ever merges (see TU header flag-boundary note).
struct ProgressCtx {
    double m_resumeFrom;                    // +0x00
    double m_lastNow;                       // +0x08
    int m_field10;                          // +0x10 (ctor str #1; was pad10)
    int (*m_progressCb)(void *, double, double); // +0x14
    void *m_progressCtx;                    // +0x18
};

void *downloadThreadFunc(void *arg);
int progressCB(void *clientp, double dltotal, double dlnow, double ultotal, double ulnow);

} // namespace ffupserver (decl block)

namespace ffsdk {

class Mutex {
public:
    // Canonical per ff_batch8_ffsdk.cpp / ffsdk.cpp
    // (pthread_mutex_t sole member, 0x18). Unaccessed as a member
    // in this TU (CommServer ctor news it only); size unchanged.
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
};

class CommServer {
public:
    // Canonical enumerators per ffsdk.cpp / ff_batch8_ffsdk.cpp /
    // ff_batch8_ffsdk2.cpp / ff_batch10_o0_sdk.cpp: MODE_CMD=0
    // (ctor 0x2724f0 stores 0 at +0x04; mode()==MODE_CMD there) /
    // MODE_DATA=1 (setMode(MODE_DATA) there). Former MODE_NONE
    // named the same 0 slot.
    enum CommMode {
        MODE_CMD = 0,
        MODE_DATA = 1
    };
    class CommListener;

    CommMode m_mode;          // +0x04
    Mutex *m_mutex;           // +0x08
    CommListener *m_listener; // +0x0c

    CommServer();
    // Stock _ZTVN5ffsdk10CommServerE @0x60aac0 24B in .rodata:
    // [0, _ZTI@0x60aaf8, D1=0, D0=0, __cxa_pure_virtual, __cxa_pure_virtual];
    // slots 4/5 are pure start/stop (NetworkServer overrides
    // @0x2790c4/0x27917c), canonical per ff_batch8_ffsdk2.cpp (same
    // slot layout there). Destructor is non-pure in stock
    // (_ZN5ffsdk10CommServerD1Ev @0x272538/D0 @0x272574, defined in
    // ff_batch8_ffsdk2.cpp: delete m_mutex + vptr restore 0x60aac8);
    // was virtual non-pure here too -- consistent, no change to the
    // decl itself, slots 2/3 are D1/D0 (defined), not pure.
    virtual ~CommServer();
    virtual int start() = 0;
    virtual int stop() = 0;
};

// Consolidated declaration block (2026-12-14): every ffsdk/ffupserver
// class/struct/enum used below is declared here, before the first
// body, so bodies read top-to-bottom in VA order with no interleaved
// declarations. Declarations emit no code; bodies and their
// -O0 -std=gnu++11 cflags are unchanged (no VA moved between files).

// --- FileManager / asyncCopy (FileManager.cpp) ---
// Full member set per canonical ff_batch8_ffsdk.cpp (same layout,
// same TU family; this TU's subset omitted the instance members and
// entryList overloads evidenced in .symtab: rename 2-arg
// _ZN5ffsdk11FileManager6renameERKSsS2_ @0x2746b8, copy
// _ZN5ffsdk11FileManager4copyERKSsS2_RKSt8functionIFviiEE @0x274748,
// entryList static @0x274c8c + instance @0x273e74). Decl-only here
// (ctors/dtor/entryList bodies live in ff_batch8_ffsdk.cpp); adding
// declarations emits no code at -O0.
struct FileInfo;
class FileManager {
public:
    std::string m_fileName; // +0x00 (ctor @0x273c00 string-init)
    pthread_t m_thread;     // +0x04 (ctor str 0 @0x273c14)

    FileManager();
    FileManager(const std::string &fileName);
    ~FileManager();
    static int rename(const std::string &oldPath, const std::string &newPath);
    static int rename(const std::string &oldPath);
    static int copy(const std::string &src, const std::string &dst,
                    const std::function<void(int, int)> &progressCb);
    static int copy(const std::string &src,
                    const std::function<void(int, int)> &progressCb);
    static int entryList(std::vector<FileInfo> &list, const std::string &path,
                         bool a, bool b, bool c,
                         const std::string &filter, const std::vector<std::string> &exts);
};

enum FileType {
    TYPE_NONE = 0,
    TYPE_FILE = 1,
    TYPE_DIR = 2
};

// Canonical layout per ff_batch8_ffsdk.cpp / ff_batch11_print_wifi.cpp
// (same enum values; FileInfo ctor 0x275508, copy/move ctors there).
struct FileInfo {
    FileType type;      // +0x00
    unsigned int size;  // +0x04
    long mtime;         // +0x08
    std::string name;   // +0x0c
    std::string user;   // +0x10
};

struct AsyncCopyParam {
    std::string src;
    std::string dst;
    std::function<void(int, int)> progressCb;
    std::function<void(int)> finishCb;

    AsyncCopyParam(const AsyncCopyParam &other);
    ~AsyncCopyParam();
};

void *asyncCopyThread(void *arg);

// Canonical per ff_batch8_ffsdk.cpp / ff_batch9_o0_sdk2.cpp
// (b0/b1/b2 at +0x00..0x02, dir +0x04; no evidenced semantic names).
struct AsyncEntryListParam {
    bool b0;                                                        // +0x00
    bool b1;                                                        // +0x01
    bool b2;                                                        // +0x02
    std::string dir;                                                // +0x04
    std::string filter;                                             // +0x08
    std::vector<std::string> exts;                                  // +0x0c
    std::function<void(int, const std::vector<FileInfo> &)> cb;     // +0x18

    AsyncEntryListParam(const AsyncEntryListParam &other);
    // Canonical destructor decl per ff_batch8_ffsdk.cpp/_sdk2.cpp
    // (stock _ZN5ffsdk19AsyncEntryListParamD1Ev defined there; decl
    // only here so `delete` in asyncEntryListThread-style copy
    // paths in sibling TUs matches -- no body defined in this TU,
    // copy ctor above is the only anchored body; decl emits no code).
    ~AsyncEntryListParam();
};

// --- Utils (Utils.cpp) ---
// isThreadExists per canonical ff_batch8_ffsdk.cpp Utils (used by
// FileManager dtor @0x273c44); decl-only here, body there.
class Utils {
public:
    static bool isThreadExists(unsigned long tid);
    static std::string leftTrim(const std::string &str);
    static std::string rightTrim(const std::string &str);
    static std::string trim(const std::string &str);
};

// --- CommServer (CommServer.cpp) ---

// ADDRESS: FIRMWAREEXE 0x002724f0
// SYMBOL: _ZN5ffsdk10CommServerC1Ev
ffsdk::CommServer::CommServer()
    : m_mode(MODE_CMD), m_mutex(new Mutex()), m_listener(0)
{
}

// --- FileManager / asyncCopy (FileManager.cpp) ---
// (class FileManager declaration hoisted to TU-top decl block)
// ADDRESS: FIRMWAREEXE 0x002746b8
// SYMBOL: _ZN5ffsdk11FileManager6renameERKSsS2_
int ffsdk::FileManager::rename(const std::string &oldPath, const std::string &newPath)
{
    if (::rename(oldPath.c_str(), newPath.c_str()) != 0) {
        fprintf(stderr, "src/FileManager.cpp[%d]: rename old (%s) to new (%s) fail: %s\n",
                297, oldPath.c_str(), newPath.c_str(), strerror(errno));
        return -errno;
    }
    sync();
    return 0;
}

// (FileType/FileInfo/AsyncCopyParam declarations hoisted to TU-top decl block)
} // namespace ffsdk

// asyncCopyThread is defined outside namespace ffsdk (qualified below):
// inside the namespace the anchor parser would name it
// ffsdk::asyncCopyThread and skip the 0x27524c row. Class declarations
// above and AsyncCopyParam/AsyncEntryListParam/Utils below share the
// surrounding ffsdk blocks.
// ADDRESS: FIRMWAREEXE 0x0027524c
// SYMBOL: _ZN5ffsdk15asyncCopyThreadEPv
void *ffsdk::asyncCopyThread(void *arg)
{
    ffsdk::AsyncCopyParam param(*(static_cast<ffsdk::AsyncCopyParam *>(arg)));
    delete static_cast<ffsdk::AsyncCopyParam *>(arg);
    int ret = ffsdk::FileManager::copy(param.src, param.dst, param.progressCb);
    if (param.finishCb) {
        param.finishCb(ret);
    }
    pthread_exit(&ret);
}

namespace ffsdk {

// Anchorless (see TU header): stored name carries a "(copy)" suffix.
// SYMBOL in rebrew-functions.toml: _ZN5ffsdk14AsyncCopyParamC1ERKS0_
ffsdk::AsyncCopyParam::AsyncCopyParam(const ffsdk::AsyncCopyParam &other)
    : src(other.src), dst(other.dst), progressCb(other.progressCb), finishCb(other.finishCb)
{
}

// (AsyncEntryListParam declaration hoisted to TU-top decl block)
// Anchorless (see TU header): stored name carries a "(copy)" suffix.
// SYMBOL in rebrew-functions.toml: _ZN5ffsdk19AsyncEntryListParamC1ERKS0_
ffsdk::AsyncEntryListParam::AsyncEntryListParam(const ffsdk::AsyncEntryListParam &other)
    : b0(other.b0), b1(other.b1), b2(other.b2), dir(other.dir), filter(other.filter), exts(other.exts), cb(other.cb)
{
}

// --- Utils (Utils.cpp) ---
// (class Utils declaration hoisted to TU-top decl block)
// ADDRESS: FIRMWAREEXE 0x0027aebc
// SYMBOL: _ZN5ffsdk5Utils8leftTrimERKSs
std::string ffsdk::Utils::leftTrim(const std::string &str)
{
    size_t start = 0;
    while (start < str.size() && isspace(str[start])) {
        start++;
    }
    return str.substr(start);
}

// ADDRESS: FIRMWAREEXE 0x0027af18
// SYMBOL: _ZN5ffsdk5Utils9rightTrimERKSs
std::string ffsdk::Utils::rightTrim(const std::string &str)
{
    size_t end = str.size();
    while (end > 0 && isspace(str[end - 1])) {
        end--;
    }
    return str.substr(0, end);
}

// ADDRESS: FIRMWAREEXE 0x0027af74
// SYMBOL: _ZN5ffsdk5Utils4trimERKSs
std::string ffsdk::Utils::trim(const std::string &str)
{
    size_t start = 0;
    size_t end = str.size();
    while (start < str.size() && isspace(str[start])) {
        start++;
    }
    while (end > 0 && isspace(str[end - 1])) {
        end--;
    }
    return str.substr(start, end);
}

} // namespace ffsdk

// ============================================================
// ffupserver/CloudClient cluster (0x002c7498-0x002d2fb8, 3 bound
// functions + anchorless checkUpdate @0x2cb9b0: CloudClient.cpp
// (saveRegistrationCodeToLocal), UpdateServerImpl.cpp
// (checkUpdate/downloadThreadFunc/progressCB). Companions in
// ffupserver.cpp stay there (plain -O0 rows; see TU header) --
// keep layouts in sync, do not merge across that flag split.
// ============================================================

// (CloudClient declaration hoisted to TU-top decl block)
// ADDRESS: FIRMWAREEXE 0x002c7498
// SYMBOL: _ZN11CloudClient27saveRegistrationCodeToLocalERKSsS1_
int CloudClient::saveRegistrationCodeToLocal(const std::string &path, const std::string &code)
{
    std::ofstream ofs;
    ofs.open(path.c_str(), std::ios::out | std::ios::trunc);
    if (!ofs) {
        return -1;
    }
    ofs << code;
    ofs.close();
    return 0;
}

// ============================================================
// UpdateServerImpl (UpdateServerImpl.cpp) & callbacks
// ============================================================

namespace ffupserver {

// (ffupserver declarations hoisted to TU-top decl block, after
// the ffsdk decl block and before the first body. checkUpdate
// body stays in this namespace so its unqualified
// CheckParam/PackageUpdateInfo names resolve as before.)

// Anchorless (see TU header): stored name carries an "(async)" suffix.
// SYMBOL in rebrew-functions.toml:
// _ZN10ffupserver16UpdateServerImpl11checkUpdateERKNS_10CheckParamERKSt8functionIFvRKNS_17PackageUpdateInfoEEE
int ffupserver::UpdateServerImpl::checkUpdate(const CheckParam &param,
                                  const std::function<void(const PackageUpdateInfo &)> &cb)
{
    m_checkCb = cb;
    m_checkParam = param;
    if (threadExist(m_checkThread)) {
        return 0;
    }
    if (m_checkThread != 0) {
        pthread_join(m_checkThread, 0);
    }
    int ret = pthread_create(&m_checkThread, &m_threadAttr, checkThreadFunc, this);
    if (ret < 0) {
        fprintf(stderr, "%s: create check thread fail\n", "checkUpdate");
        return ret;
    }
    return 0;
}

} // namespace ffupserver

// ADDRESS: FIRMWAREEXE 0x002ce64c
// SYMBOL: _ZN10ffupserver18downloadThreadFuncEPv
void *ffupserver::downloadThreadFunc(void *arg)
{
    UpdateServerImpl *impl = static_cast<UpdateServerImpl *>(arg);
    if (impl == 0) {
        fprintf(stderr, "%s: invalid param\n", "downloadThreadFunc");
        pthread_exit(0);
    }
    int ret = impl->download(impl->m_downloadParam, impl->m_downloadProgressCb);
    std::string msg;
    if (ret == 0) {
        msg = "download success";
    } else if (ret == 1) {
        msg = "download canceled";
    } else {
        msg = "download error";
    }
    impl->downloadCB(ret, msg);
    pthread_exit(0);
}

// (ProgressCtx declaration hoisted above checkUpdate body)
// ADDRESS: FIRMWAREEXE 0x002d2fb8
// SYMBOL: _ZN10ffupserver10progressCBEPvdddd
int ffupserver::progressCB(void *clientp, double dltotal, double dlnow, double ultotal, double ulnow)
{
    ProgressCtx *p = static_cast<ProgressCtx *>(clientp);
    if (p != 0) {
        if ((dltotal <= 0.0 && dlnow <= 0.0) || p->m_lastNow >= dlnow) {
            return 0;
        }
        p->m_lastNow = dlnow;
        if (p->m_progressCb != 0) {
            return p->m_progressCb(p->m_progressCtx, p->m_resumeFrom + dltotal, p->m_resumeFrom + dlnow);
        }
    }
    return 0;
}

