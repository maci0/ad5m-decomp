#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <errno.h>
#include <pwd.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string>
#include <vector>
#include <functional>

// Consolidated (class-owned, stock VA order; all -O0 -std=gnu++11, no flag mixing):
// CommListener ctor 0x2723c4, ffsdk::FileManager 0x273eb0..0x2751bc
// (VA-contiguous; exists/_removeDir declared here, defined in
// ffsdk.cpp / ff_batch8_ffsdk2.cpp; Utils decl hoisted above
// asyncEntryList so the whole ffsdk namespace block is VA-ordered),
// ffsdk::Utils 0x27b484..0x27b554, ffsdk::ZipImpl 0x27c450,
// StatusDetail 0x2ca0f0..0x2ca7b4, ffupserver::UpdateServerImpl
// 0x2ce4b4. Cross-file siblings stay in their TUs; moving the ffsdk
// bodies into ffsdk.cpp needs `rebrew source rehome` (out of scope).
// Body sections are grouped by owner class in strict VA order
// (CommServer::CommListener, FileManager, Utils, ZipImpl, then the
// StatusDetail and ffupserver::UpdateServerImpl tails). No function
// crosses files: moving a group to its own TU would need rebinds
// of every VA in the group plus re-test.
// TU-boundary note: StatusDetail (0x2ca0f0/0x2ca4cc/0x2ca7b4) and
// ffupserver::UpdateServerImpl (0x2ce4b4) are not ffsdk classes and
// not VA-adjacent to the ffsdk blocks above; they are co-located
// only because every sibling TU is -O0 -std=gnu++11 with identical
// bindings in this file. The ffsdk blocks merge cleanly with
// ff_batch10_o0_sdk.cpp into ffsdk TUs (CommServer/FileManager/
// Utils); StatusDetail belongs to its own struct TU and
// UpdateServerImpl to ffupserver.cpp. Do not move them without a
// `rebrew source rehome` of all three/four VAs plus re-test.
// TU boundary (consolidation review): -O0 -std=gnu++11 only (14 toml
// file= rows: 13 ADDRESS: + StatusDetail name-bound trio; 0x00273eb0/
// 0x0027c450 sourceless, verified via ADDRESS). All ffsdk class
// declarations (CommServer/CommListener, FileType/FileInfo/
// FileManager, ZipImpl, Utils) are grouped at the top of the
// namespace; bodies follow in strict VA order: CommListener
// 0x2723c4, ffsdk::FileManager 0x273eb0..0x2751bc, Utils
// 0x27b484..0x27b554, ZipImpl 0x27c450, StatusDetail 0x2ca0f0..0x2ca7b4,
// ffupserver::UpdateServerImpl 0x2ce4b4. Keep -O0/-O2 separate.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero
// LIBRARY rows bound here (14 file= FUNCTION/RELOC rows, 2960B;
// first-party ffsdk/StatusDetail/ffupserver bodies, never LIBRARY
// -- minizip unz* callees below stay LIBRARY in their own TUs).
// Toolchain-archive probes (libstdc++.a 5/170B already LIBRARY,
// libc_nonshared.a 5/96B still untomled, libgcc.a/libsupc++.a 0;
// upstream source-dir dry-runs zlib 29/-O3, libqrencode 32/-O2,
// librtmp 56/-O2, paho-mqtt-c 156/-O3 -fPIC -- all already
// LIBRARY) touch none of this TU's VAs. Do not hand-edit toml.

// ffsdk declarations (grouped; bodies below in strict VA order):
// CommServer::CommListener, FileType/FileInfo/FileManager,
// AsyncEntryListParam + asyncEntryListThread, minizip unzFile
// externs, ZipImpl, Utils. Method declarations inside each class
// follow the VA order of the bodies defined in this TU.
namespace ffsdk {

struct DeviceEvent;

class CommServer {
public:
    class CommListener {
    public:
        // firmwareExe _ZTVN5ffsdk10CommServer12CommListenerE @0x60aad8,
        // size 32, .rodata: [offset0, _ZTI, D1=0, D0=0, cmdReceived
        // @0x2723f0, dataReceived=0(pure), deviceEvent @0x27242c,
        // cmd_default @0x272440]. Matches ff_batch9_qwidget_thunks.cpp
        // ServerListener secondary vtable. Previous stub (only
        // ~CommListener, m_a/m_b at +0/+4) emitted 8B vtable: D1/D0
        // only, wrong slots for cmdReceived (+0x14 in binary 0x272402:
        // ldr [vptr+20]) and shifted data members (binary ctor stores
        // vptr+0, m_a+4, m_b+8 -- vptr occupies +0).
        virtual ~CommListener();
        virtual void cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled);
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        virtual void deviceEvent(const DeviceEvent &event);
        virtual int cmd_default(const std::string &ip, int port,
                                const std::string &cmd, std::string &rsp);
        CommListener();
        // Ctor @0x2723c4 (rebrew asm: str vptr,[r3]; movs r2,#0;
        // str r2,[r3,#4]; str r2,[r3,#8]) stores vptr@+0, 0@+4, 0@+8;
        // vtable slots
        // @0x60aae0 (symbol+8) = {D1=0,D0=0,cmdReceived@0x2723f0,
        // dataReceived=__cxa_pure_virtual@0x314dc,deviceEvent@0x27242c,
        // cmd_default@0x272440} (6 slots, 32B incl. 8B header)
        // confirms virtual order above. Member names unattested in
        // any TU (no .symtab/meta string names these slots; sibling
        // CommListener decls in ff_batch8_ffsdk.cpp/ff_batch8_ffsdk2.cpp/
        // ff_batch10_small.cpp carry no data members at all), so the
        // opaque m_a/m_b spellings stay per the no-guess rule; offsets
        // are now pinned below instead of trusted from comments alone.
        void *m_a; // +0x04 (0-initialised in ctor)
        void *m_b; // +0x08 (0-initialised in ctor)
    };
};

// Offset pins (ctor asm above): fail compile if the vptr ever stops
// occupying +0x00 or the zeroed slots drift from +0x04/+0x08.
typedef char commlistener_assert_m_a[(offsetof(ffsdk::CommServer::CommListener, m_a) == 0x04) ? 1 : -1];
typedef char commlistener_assert_m_b[(offsetof(ffsdk::CommServer::CommListener, m_b) == 0x08) ? 1 : -1];
typedef char commlistener_assert_size[(sizeof(ffsdk::CommServer::CommListener) == 0x0c) ? 1 : -1];

enum FileType {
    TYPE_NONE = 0,
    TYPE_FILE = 1,
    TYPE_DIR = 2
};

struct FileInfo {
    // Offsets per makeFileInfo @0x2751bc (type store +0x00, size
    // +0x04, mtime +0x08, name string +0x0c, user string +0x10) and
    // default ctor @0x275508 (string ctors at +12/+16 only; first
    // three fields are plain scalars).
    FileType type;     // +0x00
    unsigned int size; // +0x04
    long mtime;        // +0x08
    std::string name;  // +0x0c
    std::string user;  // +0x10

    FileInfo();
    ~FileInfo();
};

class FileManager {
public:
    // Instance layout shared with ff_batch10_o0_sdk.cpp FileManager
    // (asyncCopy @0x273d44: src string object at this+0x00 passed as
    // assignment target, thread id at this+0x04 loaded for
    // isThreadExists and addressed for createThread). All members
    // in this TU are static; declaring the instance pair here keeps
    // one canonical FileManager layout across TUs without changing
    // any static function codegen. Name reconciled with
    // ff_batch8_ffsdk.cpp ctor (m_fileName(fileName), @0x273c20);
    // ff_batch10_o0_sdk.cpp calls the same slot m_src. Utils
    // signatures keep the stock unsigned long spelling
    // (_ZN5ffsdk5Utils14isThreadExistsEm; pthread_t is unsigned
    // long on ARM32, so the call sites are unchanged).
    std::string m_fileName; // +0x00
    unsigned long m_thread; // +0x04 (pthread_t, 4B on ARM32)

    // Method declarations in the VA order of the bodies defined in
    // this TU below (asyncEntryList 0x00273eb0 first), then
    // sibling-TU declarations (exists/_removeDir defined in
    // ffsdk.cpp / ff_batch8_ffsdk2.cpp).
    int asyncEntryList(const std::function<void(int, const std::vector<FileInfo> &)> &cb, bool b0, bool b1, bool b2, const std::string &filter, const std::vector<std::string> &exts);
    static FileType type(const std::string &path);
    static std::string fileName(const std::string &fullPath);
    static std::string filePath(const std::string &fullPath);
    static int mkdir(const std::string &path);
    static int remove(const std::string &path);
    static int removeDir(const std::string &path, bool keepRoot);
    static FileInfo makeFileInfo(const std::string &name, const struct stat &st);
    static bool exists(const std::string &path);
    static int _removeDir(const std::string &path, bool keepRoot);
};

// Canonical per ff_batch8_o0_extra.cpp/ff_batch8_ffsdk.cpp/
// ff_batch9_o0_sdk2.cpp AsyncEntryListParam (offsets unchanged).
// b0/b1/b2 retained verbatim: no meta/symbol semantic name exists
// in firmwareExe for the three flag bytes (asyncEntryList
// @0x273eb0 stores args to +0x00..+0x02; entryList @0x274c8c reads
// stack bbb slots) -- renaming to guessed flags would violate the
// no-guess rule, per ff_batch9_o0_sdk2.cpp note.
struct AsyncEntryListParam {
    bool b0;                                                        // +0x00
    bool b1;                                                        // +0x01
    bool b2;                                                        // +0x02
    std::string dir;                                                // +0x04
    std::string filter;                                             // +0x08
    std::vector<std::string> exts;                                  // +0x0c
    std::function<void(int, const std::vector<FileInfo> &)> cb;     // +0x18
};

void *asyncEntryListThread(void *arg);

// Canonical minizip handle type (unzip.c/zip.c: typedef void *unzFile;
// unzOpen @0x2a7f91 / unzClose @0x2a7fc9 in firmwareExe .symtab). The
// former void* spellings were the untyped-extern defect: same 4B
// pointer, C symbols unzOpen/unzClose unchanged.
typedef void *unzFile;
extern "C" unzFile unzOpen(const char *path);
extern "C" int unzClose(unzFile file);

class ZipImpl {
public:
    // unzFile (void* typedef above) canonical handle spelling (cf.
    // ff_batch10_o0_sdk.cpp defining TU unzGetGlobalInfo(uf,...));
    // mangling _ZN5ffsdk7ZipImpl10uncompressEPv... unchanged (Pv).
    int uncompress(unzFile uf, const std::string &filename, const std::string &unzipDir);
    int uncompress(const std::string &src, const std::string &targetDir, const std::string &third);
};

class Utils {
public:
    static bool startWith(const std::string &str, const std::string &prefix, bool caseSensitive);
    static bool endWith(const std::string &str, const std::string &suffix, bool caseSensitive);
    static bool isThreadExists(unsigned long tid);
    static int createThread(unsigned long *tid, void *(*func)(void *), void *arg, unsigned int stackSize);
};

// --- ffsdk::CommServer::CommListener (0x002723c4) ---
// NOTE: m_a/m_b init-list order below must stay m_a,m_b (declaration
// order = ctor store order at +4 then +8); do not sort/reorder.
// ADDRESS: FIRMWAREEXE 0x002723c4
// SYMBOL: _ZN5ffsdk10CommServer12CommListenerC1Ev
ffsdk::CommServer::CommListener::CommListener()
    : m_a(0), m_b(0)
{
}

// --- ffsdk::FileManager (0x00273eb0..0x002751bc) ---
// ADDRESS: FIRMWAREEXE 0x00273eb0
// SYMBOL: _ZN5ffsdk11FileManager14asyncEntryListERKSt8functionIFviRKSt6vectorINS_8FileInfoESaIS3_EEEEbbbRKSsRKS2_ISsSaISsEE
int ffsdk::FileManager::asyncEntryList(const std::function<void(int, const std::vector<FileInfo> &)> &cb, bool b0, bool b1, bool b2, const std::string &filter, const std::vector<std::string> &exts)
{
    if (Utils::isThreadExists(m_thread)) {
        fprintf(stderr, "src/FileManager.cpp[%d]: FileManager: async thread is already running\n", 133);
        return -16;
    }
    AsyncEntryListParam *param = new AsyncEntryListParam();
    param->b0 = b0;
    param->b1 = b1;
    param->b2 = b2;
    param->dir = m_fileName;
    param->filter = filter;
    param->exts = exts;
    param->cb = cb;
    if (static_cast<bool>(Utils::createThread(&m_thread, asyncEntryListThread, param, 1048576))) {
        fprintf(stderr, "src/FileManager.cpp[%d]: FileManager: create thread error, %s\n", 146, strerror(errno));
        return -errno;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00273ffc
// SYMBOL: _ZN5ffsdk11FileManager4typeERKSs
ffsdk::FileType ffsdk::FileManager::type(const std::string &path)
{
    struct stat st;
    if (stat(path.c_str(), &st) < 0) {
        fprintf(stderr, "src/FileManager.cpp[%d]: stat fileName(%s) error: %s\n", 156, path.c_str(), strerror(errno));
        return TYPE_NONE;
    }
    if (S_ISDIR(st.st_mode))
        return TYPE_DIR;
    return TYPE_FILE;
}
// ADDRESS: FIRMWAREEXE 0x002740e4
// SYMBOL: _ZN5ffsdk11FileManager8fileNameERKSs
std::string ffsdk::FileManager::fileName(const std::string &fullPath)
{
    std::string current("./");
    if (fullPath.empty())
        return current;
    size_t pos = fullPath.find_last_of("/\\");
    if (pos == std::string::npos)
        return current;
    return fullPath.substr(pos + 1);
}
// ADDRESS: FIRMWAREEXE 0x002741a0
// SYMBOL: _ZN5ffsdk11FileManager8filePathERKSs
std::string ffsdk::FileManager::filePath(const std::string &fullPath)
{
    std::string current("./");
    if (fullPath.empty())
        return current;
    size_t pos = fullPath.find_last_of("/\\");
    if (pos == std::string::npos)
        return current;
    return fullPath.substr(0, pos);
}
// ADDRESS: FIRMWAREEXE 0x00274258
// SYMBOL: _ZN5ffsdk11FileManager5mkdirERKSs
int ffsdk::FileManager::mkdir(const std::string &path)
{
    if (access(path.c_str(), F_OK) != 0) {
        int ret = ::mkdir(path.c_str(), 0755);
        if (ret != 0) {
            fprintf(stderr, "src/FileManager.cpp[%d]: mkdir: mkdir (%s) error, %s\n", 207, path.c_str(), strerror(errno));
            return -1;
        }
        return 0;
    }
    FileType t = type(path);
    if (t != TYPE_DIR) {
        fprintf(stderr, "src/FileManager.cpp[%d]: mkdir: dir (%s) is already exist, but not direction type.\n", 214, path.c_str());
        return -1;
    }
    sync();
    return 0;
}
// ADDRESS: FIRMWAREEXE 0x00274320
// SYMBOL: _ZN5ffsdk11FileManager6removeERKSs
int ffsdk::FileManager::remove(const std::string &path)
{
    if (!exists(path)) {
        fprintf(stderr, "src/FileManager.cpp[%d]: fileName(%s) not exist\n", 224, path.c_str());
        return 0;
    }
    int ret = 0;
    FileType t = type(path);
    if (t == TYPE_DIR) {
        return removeDir(path, false);
    }
    if (t == TYPE_FILE) {
        if (unlink(path.c_str()) != 0) {
            fprintf(stderr, "src/FileManager.cpp[%d]: unlink file (%s) error: %s\n", 235, path.c_str(), strerror(errno));
            ret = -errno;
        }
    }
    sync();
    return ret;
}
// ADDRESS: FIRMWAREEXE 0x002743f4
// SYMBOL: _ZN5ffsdk11FileManager9removeDirERKSsb
int ffsdk::FileManager::removeDir(const std::string &path, bool keepRoot)
{
    if (!exists(path)) {
        fprintf(stderr, "src/FileManager.cpp[%d]: removeDir: dir(%s) not exist\n", 246, path.c_str());
        return 0;
    }
    if (type(path) != TYPE_DIR) {
        fprintf(stderr, "src/FileManager.cpp[%d]: removeDir: dir(%s) not dir type\n", 250, path.c_str());
        return -1;
    }
    int ret = _removeDir(path, keepRoot);
    sync();
    return ret;
}
// ADDRESS: FIRMWAREEXE 0x002751bc
// SYMBOL: _ZN5ffsdk11FileManager12makeFileInfoERKSsRK4stat
ffsdk::FileInfo ffsdk::FileManager::makeFileInfo(const std::string &name, const struct stat &st)
{
    FileInfo info;
    info.type = S_ISDIR(st.st_mode) ? TYPE_DIR : TYPE_FILE;
    info.name = name;
    info.size = st.st_size;
    info.mtime = st.st_mtime;
    struct passwd *pw = getpwuid(st.st_uid);
    if (pw) {
        info.user = pw->pw_name;
    } else {
        info.user.clear();
    }
    return info;
}

// --- ffsdk::Utils (0x0027b484..0x0027b554) ---
// ADDRESS: FIRMWAREEXE 0x0027b484
// SYMBOL: _ZN5ffsdk5Utils9startWithERKSsS2_b
bool ffsdk::Utils::startWith(const std::string &str, const std::string &prefix, bool caseSensitive)
{
    if (prefix.empty())
        return true;
    if (str.size() < prefix.size())
        return false;
    for (size_t i = 0; i < prefix.size(); ++i) {
        if (str[i] != prefix[i] && !caseSensitive && tolower(str[i]) != tolower(prefix[i]))
            return false;
    }
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0027b554
// SYMBOL: _ZN5ffsdk5Utils7endWithERKSsS2_b
bool ffsdk::Utils::endWith(const std::string &str, const std::string &suffix, bool caseSensitive)
{
    if (suffix.empty())
        return true;
    size_t diff = str.size() - suffix.size();
    if (diff == 0)
        return false;
    for (size_t i = 0; i < suffix.size(); ++i) {
        if (str[diff + i] != suffix[i] && !caseSensitive && tolower(str[diff + i]) != tolower(suffix[i]))
            return false;
    }
    return true;
}

// --- ffsdk::ZipImpl (0x0027c450) ---
// ADDRESS: FIRMWAREEXE 0x0027c450
// SYMBOL: _ZN5ffsdk7ZipImpl10uncompressERKSsS2_S2_
int ffsdk::ZipImpl::uncompress(const std::string &src, const std::string &targetDir, const std::string &third)
{
    if (src.empty()) {
        fprintf(stderr, "src/ZipImpl.cpp[%d]: param src is empty\n", 62);
        return -1;
    }
    if (targetDir.empty()) {
        fprintf(stderr, "src/ZipImpl.cpp[%d]: param targetDir is empty\n", 66);
        return -1;
    }
    if (FileManager::type(targetDir) != TYPE_DIR) {
        fprintf(stderr, "src/ZipImpl.cpp[%d]: %s not directory or not exist\n", 70, targetDir.c_str());
        return -1;
    }
    unzFile uf = unzOpen(src.c_str());
    if (uf == 0) {
        fprintf(stderr, "src/ZipImpl.cpp[%d]: unzOpen file (%s) error\n", 76, src.c_str());
        return -1;
    }
    int ret = uncompress(uf, targetDir, third);
    unzClose(uf);
    return ret;
}

} // namespace ffsdk

// --- StatusDetail (0x002ca0f0..0x002ca7b4; default ctor, copy ctor,
// copy assignment; name-bound rows, no ADDRESS: anchors -- see below) ---

// Member names canonical per ff_batch8_structs.cpp StatusDetail
// (status2json @0x2c875c JSON keys mapped 1:1 to offsets; types/sizes
// unchanged, confirmation below stays defaulted so RELOC codegen is
// identical -- =default copy/assign emit per-member calls in decl order).
struct StatusDetail {
    std::string printerName;        // +0x00
    std::string registrationCode;   // +0x04
    std::string firmwareVersion;    // +0x08
    std::string printerType;        // +0x0c
    std::string measure;            // +0x10
    std::string ipAddress;          // +0x14
    int door;                       // +0x18
    int filament;                   // +0x1c
    int cumulativeFilament;         // +0x20
    std::string jobId;              // +0x24
    std::string jobStatus;          // +0x28
    int jobErrorCode;               // +0x2c
    std::string gcodePath;          // +0x30
    std::string gcodeName;          // +0x34
    std::string tmpModel;           // +0x38
    std::string support;            // +0x3c
    int printProgress;              // +0x40
    int duration;                   // +0x44
    // Components canonical per ff_batch8_structs.cpp/ff_batch9_o0_sdk2.cpp
    // (status2json @0x2c875c CurTemps/TargetTemps int arrays built
    // from detail +0x48/+0x4c and +0x50/+0x54 resp.). Copy ops here
    // touch Pair as ints only, so codegen is unchanged.
    struct Pair { int curTemp; int targetTemp; };
    Pair curTemps;                  // +0x48 (CurTemps int array)
    Pair targetTemps;               // +0x50 (TargetTemps int array)
    int platformCurTemp;            // +0x58
    int platformTargetTemp;         // +0x5c
    int downloadProgress;           // +0x60
    int estimateTime;               // +0x64
    int estimateLengthRight;        // +0x68
    int estimateLengthLeft;         // +0x6c (sizeof = 0x70)

    StatusDetail();
    StatusDetail(const StatusDetail &other);
    StatusDetail &operator=(const StatusDetail &other);
};

// StatusDetail anchors stay bare-VA comments (0x002ca0f0 C1Ev,
// 0x002ca4cc C1ERKS_, 0x002ca7b4 aSERKS_; toml file= this TU):
// format-3 ADDRESS: above `= default;` definitions is rejected by
// rebrew ("address must precede exactly one declaration" -- its
// C++ header extractor stops at ';' with no '{' body). Verified:
// rebrew test resolves all three RELOC via metadata name binding.
// Do not convert to ADDRESS: without rewriting the bodies.

// 0x002ca0f0
StatusDetail::StatusDetail() = default;

// 0x002ca4cc
StatusDetail::StatusDetail(const StatusDetail &other) = default;

// 0x002ca7b4
StatusDetail &StatusDetail::operator=(const StatusDetail &other) = default;

// --- ffupserver::UpdateServerImpl tail (0x002ce4b4) ---
namespace ffupserver {

// Canonical per ff_batch10_o0_sdk2.cpp / ff_batch8_cloud_upserver.cpp
// (result.body assigned curl chunk / strerror in NetworkManager
// get/post/download, parsed as JSON in callers): string slot at
// +0x04. checkDownloadResult @0x2ce4b4 only touches code (+0x00,
// ldr [resp]) and passes resp+4 (adds r3,#4 @0x2ce4fa), so the
// rename changes no codegen; offset/type unchanged.
struct ResponseResult {
    int code;          // +0x00
    std::string body;  // +0x04 (was msg)
};

class UpdateServerImpl {
public:
    static bool isResponseCodeSuccess(int code);
    void errorOccured(int err, const std::string &msg);
    int checkDownloadResult(int ret, const std::string &url, const ResponseResult &resp);
};

// ADDRESS: FIRMWAREEXE 0x002ce4b4
// SYMBOL: _ZN10ffupserver16UpdateServerImpl19checkDownloadResultEiRKSsRKNS_14ResponseResultE
int ffupserver::UpdateServerImpl::checkDownloadResult(int ret, const std::string &url, const ResponseResult &resp)
{
    int code = ret;
    if (code < 0 || (code == 0 && !isResponseCodeSuccess(resp.code))) {
        code = -1;
        errorOccured(code, resp.body);
        fprintf(stderr, "download url (%s) error, %s\n", url.c_str(), resp.body.c_str());
    } else if (code == 1) {
        fprintf(stderr, "download cancelled");
    }
    return code;
}

} // namespace ffupserver

