// TU layout (consolidated): -O0 -std=gnu++11 SDK cluster; all decls
// hoisted above bodies, bodies in firmwareExe VA order grouped by
// original TU: ffsdk asyncEntryListThread
// 0x002752c8, NetworkServer ctor/start/stop 0x00278f58..0x0027917c,
// Utils::combine 0x0027b3a4, ZipImpl::fileTime 0x0027d5cc, then
// CloudClient.cpp generateSnapshot 0x002c8464, then NetworkManager.cpp
// get 0x002cab78. Interleaved companions live in ff_batch8_ffsdk.cpp /
// ff_batch8_ffsdk2.cpp / ff_batch8_o0_extra.cpp / ff_batch9_o0_sdk.cpp /
// ff_batch10_o0_sdk.cpp / ff_batch11_o0_socket.cpp (bound there; not
// moved). All 8 rows share identical -O0 -std=gnu++11 cflags (toml).
// Split per original TU (ffsdk.cpp/NetworkServer.cpp/Utils.cpp/
// ZipImpl.cpp/CloudClient.cpp/NetworkManager.cpp) would need
// `rebrew source rehome` per VA (writes rebrew-functions.toml) to
// six new destination files for eight one-symbol clusters, and
// Utils.cpp / FileManager.cpp companions elsewhere mix -O2 with
// -O0 there (planner conflicts), so the flag group stays unified
// here; companions sharing these exact cflags (NetworkServer
// dtor/startup in
// ff_batch8_ffsdk2.cpp/ff_batch10_o0_sdk.cpp) stay bound there.
// Verified: rebrew test --no-promote here 8/8 RELOC. Not split.
// Do not merge with -O2 Qt TUs. Class declarations for all eight bodies
// are hoisted above the bodies (ZipImpl/FileInfo/AsyncEntryListParam/
// FileManager after IOBase); only bodies follow, in VA order.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only, re-verified): zero LIBRARY rows bound here (8 FUNCTION/RELOC first-party ffsdk/CloudClient/NetworkManager rows; curl callees are DT_NEEDED libcurl glue, not these bodies);
// toolchain-archive probes (libstdc++.a 5/170B already library-classified:
// _M_dispose .part.2 @0x33054/.part.3 @0x33184,
// _Sp_counted_base _M_destroy @0x42fec, ctype do_widen
// @0x5dbd0/do_narrow @0x1f3370 -- the ctype pair is mis-noted
// "Qt 4.8.6" in toml, toml owner to retag libstdc++;
// libgcc.a 0; upstream source-dir dry-runs zlib 29/-O3,
// libqrencode 32/-O2, librtmp 56/-O2, paho-mqtt-c 156/-O3 -fPIC
// -- all already LIBRARY) touch none of this TU's VAs.
// libc_nonshared.a (eglibc 2.19, arm-linux-gnueabi/libc/usr/lib)
// dry-run: 5/96B (__libc_csu_init @0x3975d0, __libc_csu_fini
// @0x397610, __stat @0x397614, __fstat @0x397620, stat64
// @0x39762c) with NO toml row at any of those VAs -- untomled
// sourceless CRT helpers until the toml lane runs
// `match-lib --apply`; do not cite them as LIBRARY rows and do
// not hand-edit toml here.

// Consolidation re-probe 2026-12-15 (rebrew 6.154.0, --dry-run +
// tools/cpp_elf_import.py consolidate): bare rehome to a new
// lowercase target refuses (is not a file) and to an existing
// file refuses qualified names (does not define
// CloudClient::generateSnapshot even for the owning file);
// planner confirms 1 movable VA here for each of CloudClient.cpp
// (33 movable / 5 already-home, all -O0, no conflicts) and
// NetworkManager.cpp (13 movable / 1 already-home, all -O0, no
// conflicts) -- both flag-compatible, still blocked only by the
// binding store, so this unified -O0 TU stays intact. Do not
// hand-move VAs without a rehome preserving qualified C++ names.

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <pthread.h>
#include <sys/stat.h>
#include <string>
#include <vector>
#include <functional>

struct tm_zip_s {
    unsigned int tm_sec;
    unsigned int tm_min;
    unsigned int tm_hour;
    unsigned int tm_mday;
    unsigned int tm_mon;
    unsigned int tm_year;
};

namespace ffsdk {

class Utils {
public:
    static bool isThreadExists(pthread_t tid);
    static int createThread(pthread_t *tid, void *(*func)(void *), void *arg, unsigned int stackSize);
    static std::string combine(const std::string &dir, const std::string &name);
};

// _ZN5ffsdk12socketThreadEPv (GLOBAL FUNC @0x279b48, 976B; defined in
// ff_batch11_o0_socket.cpp). NetworkServer::start loads 0x279b49
// (MOVW/MOVT) as createThread arg. No symbol "serverThreadFunc" exists.
// Declared inside namespace ffsdk so it mangles to that symbol; a
// free-global declaration here would emit the phantom _Z12socketThreadPv.
void *socketThread(void *arg);
// _ZN5ffsdk13NetworkServer8crcTableE: GLOBAL OBJECT @0x6a2808, .bss
// idx26, size 1024 (uint32_t[256]; canonical spelling per
// ffsdk.cpp/ff_batch8_ffsdk2.cpp -- uint32_t == unsigned int on
// ARM32, mangling identical). Ctor loads 0x6a2808 via MOVW/MOVT
// and fills it. No symbol "g_crc32_table" exists; declaring it as
// a free global emits a reference to a non-existent symbol.

class Mutex;

// Canonical CommServer head per ff_batch10_o0_sdk.cpp (CommServer
// ctor 0x2724f0 stores 0/+4, new Mutex/+8, 0/+0xc): vptr at +0x00,
// m_mode +0x04, m_mutex +0x08, m_listener +0x0c; sizeof == 0x10, so
// NetworkServer fields below keep their offsets. Types canonicalized
// to Mutex*/CommListener* per ff_batch8_ffsdk2.cpp/ff_batch10_o0_sdk.cpp
// (were void*; pointer size identical, offsets unchanged).
// Vtable evidence: _ZTVN5ffsdk10CommServerE @0x60aac0 (24B .rodata)
// = [offset0, _ZTI@0x60aaf8, D1@0x272539, D0@0x272575,
// __cxa_pure_virtual@0x314dc, __cxa_pure_virtual@0x314dc]
// (slots 2/3 = D1/D0 _ZN5ffsdk10CommServerD1Ev/D0Ev in .symtab,
// slots 4/5 = pure start/stop); declaring only
// ~CommServer would emit an 16B vtable (D1/D0 only) and shift every
// derived virtual call by one slot. Same layout as
// ff_batch8_ffsdk2.cpp/ff_batch10_o0_sdk.cpp CommServer.
class CommServer {
public:
    enum CommMode {
        MODE_CMD = 0,
        MODE_DATA = 1
    };
    class CommListener;
    CommMode m_mode;        // +0x04
    Mutex *m_mutex;         // +0x08
    CommListener *m_listener; // +0x0c
    CommServer();
    virtual ~CommServer();
    virtual int start() = 0;
    virtual int stop() = 0;
};

class NetworkServer : public CommServer {
public:
    bool m_flag;                    // +0x10
    // +0x14 is m_bufSize (canonical): ctor arg stored here at
    // 0x278f7c-0x278f7e is used as receive buffer size at
    // 0x279660-0x279668 (ldr [server,#0x14] -> bufSize ->
    // CRC_DATA_SIZE/readSize in ff_batch10_o0_sdk.cpp receiveThread),
    // never as a timeout (recv timeout is literal 10 there).
    // Renamed from m_timeout (this TU's former ctor-arg name);
    // ctor param renamed to match. Offset/size unchanged.
    int m_bufSize;                  // +0x14
    std::string m_ip;               // +0x18
    unsigned int m_port;            // +0x1c
    int m_backlog;                  // +0x20
    int m_fd;                       // +0x24
    pthread_t m_thread;             // +0x28
    std::vector<pthread_t> m_conns; // +0x2c

    static uint32_t crcTable[256]; // @0x6a2808 .bss 1024B (canonical uint32_t; was unsigned int, same mangling)
    NetworkServer(const std::string &ip, unsigned int port, bool flag, int bufSize);
    // _ZTVN5ffsdk13NetworkServerE @0x60b830 (24B .rodata):
    // [offset0, _ZTI@0x60b848, D1@0x279029, D0@0x279075,
    //  start@0x2790c5, stop@0x27917d] -- start/stop must stay virtual
    // (slots 4/5, matching CommServer pure slots) so derived vtable
    // emission/codegen matches; cf. ff_batch8_ffsdk2.cpp.
    virtual ~NetworkServer();
    int startup();
    virtual int start();
    virtual int stop();
};

class IOBase {
public:
    static void close(int fd);
};

class ZipImpl {
public:
    int fileTime(const std::string &filename, tm_zip_s &tmzip);
};

// Canonical layout per ff_batch9_o0_sdk.cpp makeFileInfo @0x2751bc
// (type store +0x00, size +0x04, mtime +0x08, name string +0x0c,
// user string +0x10); sizeof stays 0x14 (5 words), offsets unchanged.
// FileType spelled as the canonical enum (ff_batch9_o0_sdk.cpp /
// ff_batch8_ffsdk.cpp); asyncEntryListThread here touches only
// vector<FileInfo>/cb, so the enum tag changes no codegen.
enum FileType {
    TYPE_NONE = 0,
    TYPE_FILE = 1,
    TYPE_DIR = 2
};

struct FileInfo {
    FileType type;       // +0x00
    unsigned int size;   // +0x04
    long mtime;          // +0x08
    std::string name;    // +0x0c
    std::string user;    // +0x10
    ~FileInfo();
};

// Canonical names per ff_batch8_o0_extra.cpp/ff_batch8_ffsdk.cpp/
// ff_batch9_o0_sdk.cpp AsyncEntryListParam (offsets unchanged).
// b0/b1/b2 retained verbatim: asyncEntryList @0x273eb0 stores its
// three bool args to param+0x00/+0x01/+0x02 and entryList @0x274c8c
// reads its bbb args from stack slots [r7,#6]/[r7,#7] (0x274e1c/
// 0x274e28/0x274ea2), with no meta/symbol semantic name in
// firmwareExe; renaming to guessed flags would violate the
// no-guess rule. copy-ctor @0x275644 copies them in order.
struct AsyncEntryListParam {
    bool b0;                                                        // +0x00
    bool b1;                                                        // +0x01
    bool b2;                                                        // +0x02
    std::string dir;                                                // +0x04
    std::string filter;                                             // +0x08
    std::vector<std::string> exts;                                  // +0x0c
    std::function<void(int, const std::vector<FileInfo> &)> cb;     // +0x18

    AsyncEntryListParam(const AsyncEntryListParam &other);
    ~AsyncEntryListParam();
};

class FileManager {
public:
    static int entryList(std::vector<FileInfo> &list, const std::string &path,
                         bool a, bool b, bool c,
                         const std::string &filter, const std::vector<std::string> &exts);
};

void *asyncEntryListThread(void *arg);

} // namespace ffsdk
// ============================================================
// Remaining declarations (hoisted; bodies below in VA order
// grouped by original TU -- decl text unchanged.)
// ============================================================

extern "C" {
void *curl_easy_init();
int curl_easy_setopt(void *curl, int opt, ...);
int curl_easy_perform(void *curl);
void curl_easy_cleanup(void *curl);
void free(void *ptr);
}

class NetworkManager;

// Canonical ::NetworkManager (ff_batch8_cloud_upserver.cpp ctor/
// getTimeout/setTimeout/download/get): m_timeout +0x00, m_mutex
// +0x04 (pthread_mutex_t 24B). Full layout spelled at the get()
// definition below (single TU-local definition, no duplicate).

// Canonical CloudClient head types per ff_batch8_structs.cpp
// (PrinterInfo/StatusDetail/PrinterStatus ctors + status2json
// JSON keys; sizes 0x30/0x70/0x90). Member names there are
// binary-evidenced (registrationCode @+0x00 ... authToken @+0x2c;
// StatusDetail printerName @+0x00 ... estimateLengthLeft @+0x6c;
// PrinterStatus registrationCode @+0x00 ... snapshot @+0x8c).
// generateSnapshot here touches only the snapshot slots, so
// spelling the head with these types (was uint8_t blobs) is
// layout-identical and codegen-neutral.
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
    std::string authToken;        // +0x2c (sizeof = 0x30)
};

struct StatusDetail {
    std::string printerName;      // +0x00
    std::string registrationCode; // +0x04
    std::string firmwareVersion;  // +0x08
    std::string printerType;      // +0x0c
    std::string measure;          // +0x10
    std::string ipAddress;        // +0x14
    int door;                     // +0x18
    int filament;                 // +0x1c
    int cumulativeFilament;       // +0x20
    std::string jobId;            // +0x24
    std::string jobStatus;        // +0x28
    int jobErrorCode;             // +0x2c
    std::string gcodePath;        // +0x30
    std::string gcodeName;        // +0x34
    std::string tmpModel;         // +0x38
    std::string support;          // +0x3c
    int printProgress;            // +0x40
    int duration;                 // +0x44
    // Component names per canonical ff_batch8_structs.cpp Pair
    // (curTemp/targetTemp; status2json CurTemps/TargetTemps int[2]
    // at detail +0x48/+0x50, see that TU). Renamed from a/b; this
    // TU touches only snapshot slots, so codegen unchanged.
    struct Pair { int curTemp; int targetTemp; };
    Pair curTemps;                // +0x48
    Pair targetTemps;             // +0x50
    int platformCurTemp;          // +0x58
    int platformTargetTemp;       // +0x5c
    int downloadProgress;         // +0x60
    int estimateTime;             // +0x64
    int estimateLengthRight;      // +0x68
    int estimateLengthLeft;     // +0x6c (sizeof = 0x70)
};

struct PrinterStatus {
    std::string registrationCode; // +0x00
    std::string sn;               // +0x04
    std::string mac;              // +0x08
    std::string authToken;        // +0x0c
    std::string status;           // +0x10
    int errorCode;                // +0x14
    std::string message;          // +0x18
    StatusDetail detail;          // +0x1c (0x70)
    std::string snapshot;         // +0x8c (sizeof = 0x90)
};

struct StatusRsp;

// Canonical CloudClient layout per ff_batch8_cloud_upserver.cpp
// (verified there vs ctor/setter/getter disassembly; offsets
// unchanged here): head +0x00..+0x157 typed below (m_netMgr/
// m_baseUrl/m_printerInfo +0x00/+0x04/+0x08, mutexes/callbacks to
// +0x140 m_connMutex), snapshot slots +0x158.. as before.
class CloudClient {
public:
    NetworkManager *m_netMgr;                // +0x00
    std::string m_baseUrl;                   // +0x04
    PrinterInfo m_printerInfo;               // +0x08 (0x30)
    pthread_mutex_t m_infoMutex;             // +0x38
    PrinterStatus m_status;                  // +0x50 (0x90)
    pthread_mutex_t m_statusMutex;         // +0xe0
    int m_interval;                        // +0xf8
    pthread_mutex_t m_intervalMutex;       // +0xfc
    void (*m_notifyCb)(void *, StatusRsp *); // +0x114
    void *m_notifyCtx;                     // +0x118
    pthread_mutex_t m_notifyMutex;         // +0x11c
    bool m_connStatus;                     // +0x134
    uint8_t pad_connStatus135[3]; // +0x135..0x137 (align m_connCb; canonical ff_batch8_final_o0.cpp/ffupserver.cpp spelling, was align_135)
    void (*m_connCb)(void *);              // +0x138
    void *m_connCtx;                       // +0x13c
    pthread_mutex_t m_connMutex;           // +0x140
    void (*m_snapCb)(void *, std::string &); // +0x158
    void *m_snapCtx;                         // +0x15c
    std::string m_snapshot;                  // +0x160
    pthread_mutex_t m_snapMutex;             // +0x164
    pthread_t m_thread;                      // +0x17c (ff_batch8_cloud_upserver.cpp)

    void updateSnapshot(const std::string &path);
    int generateSnapshot();
};


// NetworkManager::get (@0x2cab78) loads 0x2caa81 (MOVW/MOVT at
// 0x2cabea) as CURLOPT_WRITEFUNCTION (20011): that is
// _ZN14NetworkManager17write_func_commonEPvjjS0_ (GLOBAL FUNC
// @0x2caa80, 156B; defined in ff_batch8_ffsdk2.cpp), verified in
// .symtab and by disassembly. The former free `onWriteData` extern
// mangled to _Z11onWriteDataPvjjPSs, a symbol absent from firmwareExe
// (the like-named _ZL11onWriteDataPvjjPSs @0x25d530, 32B, is a
// different LOCAL function in ff_batch10_serial_free.cpp and is not
// loaded here). No symbol "write_data_cb" exists.

// Layout-compatible view of the std::string handed to
// NetworkManager::write_func_common (20011):
// data=_M_dataplus._M_p, size=_M_string_length, cap=_M_allocated_capacity.
// Stock get() zeroes only data/size ([r7,#16]/[#20] @0x2cab8a-0x2cab8e);
// the capacity slot stays uninitialized. Preserved verbatim for byte-match.
struct MemoryBuf {
    char *data;
    size_t size;
    size_t cap;
};

// Canonical ::NetworkManager per ff_batch8_cloud_upserver.cpp
// (ctor/getTimeout/setTimeout/download): m_timeout +0x00,
// m_mutex +0x04 (24B). get() here reads m_timeout only; spelling
// the mutex documents sizeof with no codegen change.
class NetworkManager {
public:
    long m_timeout;          // +0x00
    pthread_mutex_t m_mutex; // +0x04
    static size_t write_func_common(void *ptr, size_t size, size_t nmemb, void *userdata);
    int get(const std::string &url, std::string &resp);
};

// ============================================================
// Bodies in VA order (one block per original TU)
// ============================================================

// --- ffsdk bodies (ffsdk.cpp / NetworkServer.cpp / Utils.cpp / ZipImpl.cpp) ---
// ADDRESS: FIRMWAREEXE 0x002752c8
// SYMBOL: _ZN5ffsdk20asyncEntryListThreadEPv
void *ffsdk::asyncEntryListThread(void *arg)
{
    std::vector<ffsdk::FileInfo> list;
    ffsdk::AsyncEntryListParam param(*static_cast<ffsdk::AsyncEntryListParam *>(arg));
    delete static_cast<ffsdk::AsyncEntryListParam *>(arg);
    int ret = ffsdk::FileManager::entryList(list, param.dir, param.b0, param.b1, param.b2, param.filter, param.exts);
    if (param.cb) {
        param.cb(ret, list);
    }
    pthread_exit(&ret);
}

// --- NetworkServer bodies (NetworkServer.cpp, 0x00278f58..0x0027917c) ---
// ADDRESS: FIRMWAREEXE 0x00278f58
// SYMBOL: _ZN5ffsdk13NetworkServerC1ERKSsjbi
ffsdk::NetworkServer::NetworkServer(const std::string &ip, unsigned int port, bool flag, int bufSize)
    : CommServer(), m_flag(flag), m_bufSize(bufSize), m_ip(ip), m_port(port),
      m_backlog(10), m_fd(-1), m_thread(0), m_conns()
{
    unsigned int c;
    int i, j;
    for (i = 0; i < 256; ++i) {
        c = static_cast<unsigned int>(i);
        for (j = 0; j < 8; ++j) {
            if (c & 1)
                c = 0xedb88320U ^ (c >> 1);
            else
                c = c >> 1;
        }
        crcTable[i] = c;
    }
}

// ADDRESS: FIRMWAREEXE 0x002790c4
// SYMBOL: _ZN5ffsdk13NetworkServer5startEv
int ffsdk::NetworkServer::start()
{
    if (Utils::isThreadExists(m_thread)) {
        return 0;
    }
    m_fd = startup();
    if (m_fd <= 0) {
        fprintf(stderr, "src/NetworkServer.cpp[%d]: NetworkServer: socket startup fail\n", 78);
        return m_fd;
    }
    if (Utils::createThread(&m_thread, socketThread, this, 0x100000) != 0) {
        fprintf(stderr, "src/NetworkServer.cpp[%d]: NetworkServer: create thread fail, %s\n", 83, strerror(errno));
        return -errno;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0027917c
// SYMBOL: _ZN5ffsdk13NetworkServer4stopEv
int ffsdk::NetworkServer::stop()
{
    for (size_t i = 0; i < m_conns.size(); ++i) {
        if (pthread_cancel(m_conns[i]) != 0) {
            fprintf(stderr, "src/NetworkServer.cpp[%d]: NetworkServer: cancel thread fail, %s\n", 93, strerror(errno));
            return -errno;
        }
    }
    if (pthread_cancel(m_thread) != 0) {
        fprintf(stderr, "src/NetworkServer.cpp[%d]: NetworkServer: cancel thread fail, %s\n", 98, strerror(errno));
        return -errno;
    }
    IOBase::close(m_fd);
    m_conns.clear();
    return 0;
}

// --- Utils::combine body (Utils.cpp, 0x0027b3a4) ---
// ADDRESS: FIRMWAREEXE 0x0027b3a4
// SYMBOL: _ZN5ffsdk5Utils7combineERKSsS2_
std::string ffsdk::Utils::combine(const std::string &dir, const std::string &name)
{
    std::string prefix = dir;
    if (prefix.empty()) {
        prefix = "./";
    } else if (dir.at(dir.size() - 1) != '/' && !name.empty()) {
        prefix = dir + "/";
    }
    return prefix + name;
}

// --- ZipImpl::fileTime body (ZipImpl.cpp, 0x0027d5cc) ---
// ADDRESS: FIRMWAREEXE 0x0027d5cc
// SYMBOL: _ZN5ffsdk7ZipImpl8fileTimeERKSsR8tm_zip_s
int ffsdk::ZipImpl::fileTime(const std::string &filename, tm_zip_s &tmzip)
{
    int ret = 0;
    time_t t = 0;
    if (filename != "-") {
        struct stat64 st;
        if (stat64(filename.c_str(), &st) == 0) {
            t = st.st_mtime;
            ret = 1;
        }
    }
    struct tm *filedate = localtime(&t);
    tmzip.tm_sec = filedate->tm_sec;
    tmzip.tm_min = filedate->tm_min;
    tmzip.tm_hour = filedate->tm_hour;
    tmzip.tm_mday = filedate->tm_mday;
    tmzip.tm_mon = filedate->tm_mon;
    tmzip.tm_year = filedate->tm_year;
    return ret;
}

// --- CloudClient body (CloudClient.cpp, 0x002c8464) ---
// ADDRESS: FIRMWAREEXE 0x002c8464
// SYMBOL: _ZN11CloudClient16generateSnapshotEv
int CloudClient::generateSnapshot()
{
    std::string path;
    pthread_mutex_lock(&m_snapMutex);
    if (m_snapCb) {
        m_snapCb(m_snapCtx, path);
        struct stat st;
        if (path.empty() || stat(path.c_str(), &st) != 0) {
            path = "";
        }
    } else {
        puts("not snapshot cb");
    }
    if (path.empty()) {
        m_snapshot = "";
    } else {
        updateSnapshot(path);
    }
    pthread_mutex_unlock(&m_snapMutex);
    return 0;
}

// --- NetworkManager body (NetworkManager.cpp, 0x002cab78) ---
// ADDRESS: FIRMWAREEXE 0x002cab78
// SYMBOL: _ZN14NetworkManager3getERKSsRSs
int NetworkManager::get(const std::string &url, std::string &resp)
{
    int ret = 0;
    void *curl;
    int res;
    MemoryBuf buf;
    buf.data = 0;
    buf.size = 0;
    curl = curl_easy_init();
    if (!curl) {
        return ret;
    }
    do {
        if (m_timeout > 0) {
            curl_easy_setopt(curl, 13, m_timeout);
        }
        curl_easy_setopt(curl, 64, 0);
        curl_easy_setopt(curl, 81, 0);
        curl_easy_setopt(curl, 10002, url.c_str());
        curl_easy_setopt(curl, 80, 1);
        curl_easy_setopt(curl, 20011, NetworkManager::write_func_common);
        curl_easy_setopt(curl, 10001, &buf);
        res = curl_easy_perform(curl);
        if (res == 0) {
            buf.data[buf.size] = '\0';
            resp = buf.data;
        } else {
            resp = "";
            ret = -1;
            break;
        }
    } while (0);
    if (buf.data) {
        free(buf.data);
    }
    if (curl) {
        curl_easy_cleanup(curl);
    }
    return ret;
}

