#include <stdint.h>
#include <stddef.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <assert.h>
#include <stdio.h>
#include <string>
#include <vector>
#include <functional>

// TU layout: consolidated -O0 ffsdk core (MutexLocker, IOBase, Utils,
// CommServer, FileManager, FileInfo, AsyncCopyParam, AsyncEntryListParam,
// NetworkSocket, Zip, FileHandle). Do not merge with -O2 Qt TUs.
// Consolidation (this lane): every anchored body sits with its class
// declaration (Utils, CommServer/CommListener, FileManager,
// AsyncCopyParam, AsyncEntryListParam, FileInfo, IOBase, MutexLocker,
// NetworkSocket, Zip, FileHandle are each decl+bodies contiguous);
// the Async*/FileInfo cluster is additionally VA-monotonic
// (decls grouped, bodies in VA order). Codegen-neutral: per-function
// -O0 measurement extracts by symbol, no member access crosses the
// reordered classes, and MutexLocker ctor's `#line 19` assert pin is
// unaffected (its block is not moved).
// Binding drift resolved: 0x00273c20/0x00275540/0x002776d0/0x00278880
// stored names dropped their "(string)"/"(move)"/"(copy)" suffixes via
// record_function_identity(overwrite_name=True) to match anchor names
// (ffsdk::FileManager::FileManager / ffsdk::FileInfo::FileInfo /
// ffsdk::FileInfo::operator=); all 27 anchors now test RELOC at -O0.
// STT_FILE audit 2026-12-14: 27 anchors span 8 stock TUs
// (FileManager 12, IOBase 4, MutexLocker 4, NetworkSocket 2, Zip 2,
// CommServer 1, Utils 1, FileHandle 1) all -O0; split per class
// would need source rehome (short-name truncates qualified names,
// see ff_batch9_app_o2c.cpp) — kept as single -O0 ffsdk TU, VA-ordered.
// FileHandle ctor/handle/autoClose/setAutoClose (0x002a2cec/0x002a2d38/
// 0x002a2d50/0x002a2d68) are anchored only in ffsdk_file_handle.cpp
// (same -O0 flags); this TU anchors only ~FileHandle 0x002a2d14.
// match-lib recheck 2026-12-14 (rebrew 6.154.0, --dry-run
// --source-dir this TU at stored -O0 -std=gnu++11; default -O2
// project flags fail to compile this -O0 TU): 59 matched (9 EXACT
// + 50 RELOC, 2504B) incl. unanchored weak/template instantiations
// this TU emits (e.g. 0x272440) whose toml rows are sourceless
// verdicts (no kind/file) -- all first-party ffsdk FUNCTION or
// sourceless, no LIBRARY mis-tag. Probe only; never --apply here.
// LIBRARY re-audit 2026-12-15: libstdc++.a 5/170B + libgcc.a 0 + libc_nonshared.a 5/96B dry-runs hit only bound/sourceless rows; 0 mis-tags in this TU.

namespace ffsdk {

struct DeviceEvent;

// Forward declarations for VA-ordered blocks below:
// AsyncEntryListParam's callback mentions FileInfo.
// Utils: decl-only here (FileManager::~FileManager below calls
// it); sole body placed in VA order between NetworkSocket
// (0x0027aaf0) and Zip (0x0027c12c) below, so every anchored body
// in this TU is VA-monotonic. Per-function -O0 measurement
// extracts by symbol, so moving the body from its decl is
// codegen-neutral.
class Utils {
public:
    static bool isThreadExists(unsigned long tid);
};

struct FileInfo;

class Mutex {
public:
    pthread_mutex_t m_mutex; // 24 bytes
    Mutex();
    ~Mutex();
    void lock();
    bool tryLock();
    void unlock();
    void *threadMutex();
};

class CommServer {
public:
    // Canonical CommMode (ffsdk.cpp/ff_batch10_o0_sdk.cpp/
    // ff_batch11_o0_socket.cpp): MODE_CMD=0/MODE_DATA=1 attested by
    // mode()==MODE_CMD and setMode(MODE_DATA) there; ctor @0x2724f0
    // stores 0 at +4. MODE_NONE in older TUs named the same 0 slot.
    // m_mode stays int-sized at +0x04.
    enum CommMode {
        MODE_CMD = 0,
        MODE_DATA = 1
    };

    class CommListener {
    public:
        // Stock _ZTVN5ffsdk10CommServer12CommListenerE @0x60aad8, .rodata,
        // 32B OBJECT: [0, _ZTI@0x60ab18 (8B), D1=0, D0=0,
        // cmdReceived@0x2723f0, __cxa_pure_virtual@0x314dc,
        // deviceEvent@0x27242c, cmd_default@0x272440].
        // No _D0/_D1/_D2 symbols for CommListener in .symtab.
        // deviceEvent is at vptr+0x10, as notifyDeviceRemoved emits
        // (ldr [vptr+16]); canonical layout in ffsdk.cpp/ff_batch9_o0_sdk.cpp.
        virtual ~CommListener();
        virtual void cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled);
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        virtual void deviceEvent(const DeviceEvent &event);
        virtual int cmd_default(const std::string &ip, int port,
                                const std::string &cmd, std::string &rsp);
    };

    // Stock _ZTVN5ffsdk10CommServerE @0x60aac0, .rodata sec15, 24B
    // OBJECT: [0, _ZTI@0x60aaf8 (8B), D1=0, D0=0, __cxa_pure_virtual
    // @0x314dc, __cxa_pure_virtual]; slots 4/5 are pure start/stop,
    // overridden in NetworkServer (_ZTVN5ffsdk13NetworkServerE
    // @0x60b830). Declare the canonical virtuals (ffsdk.cpp/
    // ff_batch10_o0_sdk.cpp/ff_batch11_o0_socket.cpp) instead of an
    // explicit void* vptr slot: vptr stays at +0x00, m_mode at +0x04,
    // and this TU emits no CommServer vtable (no ctor/dtor here).
    virtual ~CommServer();
    virtual int start() = 0;
    virtual int stop() = 0;
    CommMode m_mode;          // +0x04
    Mutex *m_mutex;           // +0x08 (canonical in ff_batch8_ffsdk2.cpp)
    CommListener *m_listener; // +0x0c

    void setMode(CommMode mode);
    void notifyDeviceRemoved(const DeviceEvent &event);
};

// CommListener::cmd_default @0x00272440 has its sole anchored
// definition in ffsdk.cpp (same -O0 ffsdk family); decl-only here
// (no duplicate body, no ADDRESS anchor in this TU).

// ADDRESS: FIRMWAREEXE 0x0027284c
// SYMBOL: _ZN5ffsdk10CommServer19notifyDeviceRemovedERKNS_11DeviceEventE
void ffsdk::CommServer::notifyDeviceRemoved(const DeviceEvent &event)
{
    setMode(MODE_CMD);
    if (m_listener != 0) {
        m_listener->deviceEvent(event);
    }
}

class FileManager {
public:
    std::string m_fileName; // +0x00
    pthread_t m_thread;     // +0x04 (ctor str 0 @0x273c14; dtor ldr [this+4] @0x273c4e)

    FileManager();
    FileManager(const std::string &fileName);
    ~FileManager();
};

// ADDRESS: FIRMWAREEXE 0x00273c00
// SYMBOL: _ZN5ffsdk11FileManagerC1Ev
ffsdk::FileManager::FileManager()
    : m_fileName(), m_thread(0)
{
}

// ADDRESS: FIRMWAREEXE 0x00273c20
// SYMBOL: _ZN5ffsdk11FileManagerC1ERKSs
ffsdk::FileManager::FileManager(const std::string &fileName)
    : m_fileName(fileName), m_thread(0)
{
}

// ADDRESS: FIRMWAREEXE 0x00273c44
// SYMBOL: _ZN5ffsdk11FileManagerD1Ev
ffsdk::FileManager::~FileManager()
{
    if (Utils::isThreadExists(m_thread)) {
        pthread_join(m_thread, 0);
    }
}

// Consolidated class cluster (consolidation lane): AsyncCopyParam /
// AsyncEntryListParam / FileInfo declarations grouped together,
// bodies in strict VA order (75458 < 754bc < 75508 < 75540 < 7560c
// < 756e0 < 776d0 < 787cc < 78880). Same -O0 TU/flags; per-function
// measurement extracts by symbol, so VA-ordering is codegen-neutral
// (class-blocked decl+body grouping preserved for FileInfo, whose
// later bodies were split only to restore VA order across the
// interleaved Async* dtors).
// Canonical layout (ff_batch9_o0_sdk.cpp/ff_batch11_print_wifi.cpp):
// f0/f4/f8/s1/s2 are type/size/mtime/name/user (all 4B words on ARM32).

struct AsyncCopyParam {
    std::string src;
    std::string dst;
    std::function<void(int, int)> progressCb;
    std::function<void(int)> finishCb;

    AsyncCopyParam();
    ~AsyncCopyParam();
};


// Canonical layout (ff_batch8_o0_extra.cpp/ff_batch9_o0_sdk2.cpp):
// AsyncEntryListParam flags/dir are b0/b1/b2/dir (bools at +0x00..0x02,
// dir at +0x04; entryList passes param.dir/b0/b1/b2).

struct AsyncEntryListParam {
    bool b0;       // +0x00 (canonical b0/b1/b2/dir, ff_batch8_o0_extra.cpp)
    bool b1;       // +0x01
    bool b2;       // +0x02
    std::string dir; // +0x04
    std::string filter;
    std::vector<std::string> exts;
    std::function<void(int, const std::vector<FileInfo> &)> cb;

    AsyncEntryListParam();
    ~AsyncEntryListParam();
};


enum FileType {
    TYPE_NONE = 0,
    TYPE_FILE = 1,
    TYPE_DIR = 2
};

struct FileInfo {
    FileType type;      // +0x00
    unsigned int size;  // +0x04
    long mtime;         // +0x08
    std::string name;   // +0x0c
    std::string user;   // +0x10

    FileInfo();
    FileInfo(const FileInfo &other);
    FileInfo(FileInfo &&other);
    FileInfo &operator=(const FileInfo &other);
    FileInfo &operator=(FileInfo &&other);
};

// ADDRESS: FIRMWAREEXE 0x00275458
// SYMBOL: _ZN5ffsdk14AsyncCopyParamC1Ev
ffsdk::AsyncCopyParam::AsyncCopyParam() {}

// ADDRESS: FIRMWAREEXE 0x002754bc
// SYMBOL: _ZN5ffsdk19AsyncEntryListParamC1Ev
ffsdk::AsyncEntryListParam::AsyncEntryListParam() {}

// ADDRESS: FIRMWAREEXE 0x00275508
// SYMBOL: _ZN5ffsdk8FileInfoC1Ev
ffsdk::FileInfo::FileInfo() {}

// ADDRESS: FIRMWAREEXE 0x00275540
// SYMBOL: _ZN5ffsdk8FileInfoC1EOS0_
// review-loop: keep
// static_cast<string&&> (not std::move) is load-bearing: stock calls
// move-assign directly (80B); std::move< string> materializes a
// temporary via move-ctor (96B, SIZE_MISMATCH) under Linaro 4.9.4.
ffsdk::FileInfo::FileInfo(FileInfo &&other)
    : type(other.type), size(other.size), mtime(other.mtime),
      name(static_cast<std::string &&>(other.name)),
      user(static_cast<std::string &&>(other.user))
{
}

// ADDRESS: FIRMWAREEXE 0x0027560c
// SYMBOL: _ZN5ffsdk14AsyncCopyParamD1Ev
ffsdk::AsyncCopyParam::~AsyncCopyParam() {}

// ADDRESS: FIRMWAREEXE 0x002756e0
// SYMBOL: _ZN5ffsdk19AsyncEntryListParamD1Ev
ffsdk::AsyncEntryListParam::~AsyncEntryListParam() {}

// ADDRESS: FIRMWAREEXE 0x002776d0
// SYMBOL: _ZN5ffsdk8FileInfoaSEOS0_
FileInfo &ffsdk::FileInfo::operator=(FileInfo &&other) {
    type = other.type;
    size = other.size;
    mtime = other.mtime;
    name = static_cast<std::string &&>(other.name);
    user = static_cast<std::string &&>(other.user);
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x002787cc
// SYMBOL: _ZN5ffsdk8FileInfoaSERKS0_
FileInfo &ffsdk::FileInfo::operator=(const FileInfo &other) {
    type = other.type;
    size = other.size;
    mtime = other.mtime;
    name = other.name;
    user = other.user;
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x00278880
// SYMBOL: _ZN5ffsdk8FileInfoC1ERKS0_
ffsdk::FileInfo::FileInfo(const FileInfo &other)
    : type(other.type), size(other.size), mtime(other.mtime),
      name(other.name), user(other.user)
{
}


class IOBase {
public:
    static int open(const char *path, int flags);
    static int close(int fd);
    static int read(int fd, void *buf, unsigned int len);
    static int write(int fd, const void *buf, unsigned int len);
};

// ADDRESS: FIRMWAREEXE 0x00278d10
// SYMBOL: _ZN5ffsdk6IOBase4openEPKci
int ffsdk::IOBase::open(const char *path, int flags)
{
    int ret = 0;
    while (1) {
        ret = ::open(path, flags | O_CLOEXEC, 0x777);
        if (ret >= 0 || errno != EINTR) {
            break;
        }
    }
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x00278d54
// SYMBOL: _ZN5ffsdk6IOBase5closeEi
int ffsdk::IOBase::close(int fd)
{
    int ret = 0;
    while (1) {
        ret = ::close(fd);
        if (ret >= 0 || errno != EINTR) {
            break;
        }
    }
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x00278d88
// SYMBOL: _ZN5ffsdk6IOBase4readEiPvj
int ffsdk::IOBase::read(int fd, void *buf, unsigned int len)
{
    int ret = 0;
    while (1) {
        ret = ::read(fd, buf, len);
        if (ret >= 0 || errno != EINTR) {
            break;
        }
    }
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x00278dc4
// SYMBOL: _ZN5ffsdk6IOBase5writeEiPKvj
int ffsdk::IOBase::write(int fd, const void *buf, unsigned int len)
{
    int ret = 0;
    while (1) {
        ret = ::write(fd, buf, len);
        if (ret >= 0 || errno != EINTR) {
            break;
        }
    }
    return ret;
}

class MutexLocker {
public:
    Mutex *m_mutex;

    MutexLocker(Mutex *mutex);
    ~MutexLocker();
    void relock();
    void unlock();
};

// ADDRESS: FIRMWAREEXE 0x00278ea0
// SYMBOL: _ZN5ffsdk11MutexLockerC1EPNS_5MutexE
ffsdk::MutexLocker::MutexLocker(Mutex *mutex)
    : m_mutex(mutex)
{
#line 19 "src/MutexLocker.cpp"
    assert(m_mutex);
    relock();
}

// ADDRESS: FIRMWAREEXE 0x00278ee8
// SYMBOL: _ZN5ffsdk11MutexLockerD1Ev
ffsdk::MutexLocker::~MutexLocker()
{
    unlock();
}

// ADDRESS: FIRMWAREEXE 0x00278f18
// SYMBOL: _ZN5ffsdk11MutexLocker6relockEv
void ffsdk::MutexLocker::relock()
{
    if (m_mutex != 0) {
        m_mutex->lock();
    }
}

// ADDRESS: FIRMWAREEXE 0x00278f38
// SYMBOL: _ZN5ffsdk11MutexLocker6unlockEv
void ffsdk::MutexLocker::unlock()
{
    if (m_mutex != 0) {
        m_mutex->unlock();
    }
}

class NetworkSocket {
public:
    // Canonical (ffsdk.cpp:402/ff_batch10_o0_sdk.cpp): m_valid +0x00
    // (isValid @0x27ab38), m_socketFd +0x04 (socketFd @0x27ab20);
    // m_mutex +0x08 Mutex* (ctor new Mutex 0x18B @0x27aab0).
    // +0x01..+0x03 is m_valid's implicit alignment gap before
    // m_socketFd (no explicit pad0, canonical spelling).
    bool m_valid;      // +0x00
    int m_socketFd;    // +0x04
    Mutex *m_mutex;    // +0x08

    NetworkSocket(int fd);
    ~NetworkSocket();
};

// ADDRESS: FIRMWAREEXE 0x0027aab0
// SYMBOL: _ZN5ffsdk13NetworkSocketC1Ei
ffsdk::NetworkSocket::NetworkSocket(int fd)
    : m_valid(true), m_socketFd(fd), m_mutex(new Mutex())
{
}

// ADDRESS: FIRMWAREEXE 0x0027aaf0
// SYMBOL: _ZN5ffsdk13NetworkSocketD1Ev
ffsdk::NetworkSocket::~NetworkSocket()
{
    delete m_mutex;
    IOBase::close(m_socketFd);
}

// Utils sole body (consolidated, VA-ordered): class declared at
// TU head above; body here between NetworkSocket 0x0027aaf0 and
// Zip 0x0027c12c restores VA monotonicity. Same -O0 TU/flags;
// per-function measurement extracts by symbol, so placement is
// codegen-neutral.

// ADDRESS: FIRMWAREEXE 0x0027b62c
// SYMBOL: _ZN5ffsdk5Utils14isThreadExistsEm
bool ffsdk::Utils::isThreadExists(unsigned long tid)
{
    if (tid == 0) {
        return false;
    }
    int ret = pthread_kill(tid, 0);
    if (ret == ESRCH) {
        return false;
    }
    return true;
}

// Consolidated Zip cluster: ZipImpl (decl-only here) + Zip bodies
// together (comment below), same -O0 TU.
class ZipImpl {
public:
    // No data member attested in any TU (ffsdk.cpp ZipImpl ctor is
    // empty; ff_batch10_o0_sdk.cpp / ff_batch9_o0_sdk2.cpp declare
    // only methods). Keep empty-class spelling, not a guessed field.
    // compress/uncompress return int, not bool (was bool here):
    // defining TUs return -1/ret (ff_batch10_o0_sdk.cpp
    // ZipImpl::compress @0x27c2c4, ff_batch9_o0_sdk.cpp
    // ZipImpl::uncompress @0x27c450); stock Zip::compress
    // @0x27c12c returns ZipImpl::compress's r0 verbatim (no
    // bool conversion). Return type is not mangled, so the bool
    // spelling passed RELOC while changing caller-visible values.
    ZipImpl();
    int compress(const std::string &src, const std::string &dst, const std::string &pwd);
    int uncompress(const std::string &src, const std::string &dst, const std::string &pwd);
};

class Zip {
public:
    static int compress(const std::string &src, const std::string &dst, const std::string &pwd);
    static int uncompress(const std::string &src, const std::string &dst, const std::string &pwd);
};

// ADDRESS: FIRMWAREEXE 0x0027c12c
// SYMBOL: _ZN5ffsdk3Zip8compressERKSsS2_S2_
int ffsdk::Zip::compress(const std::string &src, const std::string &dst, const std::string &pwd)
{
    ZipImpl impl;
    return impl.compress(src, dst, pwd);
}

// ADDRESS: FIRMWAREEXE 0x0027c15c
// SYMBOL: _ZN5ffsdk3Zip10uncompressERKSsS2_S2_
int ffsdk::Zip::uncompress(const std::string &src, const std::string &dst, const std::string &pwd)
{
    ZipImpl impl;
    return impl.uncompress(src, dst, pwd);
}

// Canonical layout (ff_batch10_o0_sdk.cpp/ff_batch11_o0_socket.cpp):
// second member is m_autoClose (ctor param), not m_valid.
// VA order: ~FileHandle 0x002a2d14 only in this TU. Ctor/handle/
// autoClose/setAutoClose (0x002a2cec..0x002a2d68) remain anchored in
// ffsdk_file_handle.cpp (same -O0 ffsdk flags, VA-contiguous block);
// unanchored duplicate bodies formerly here were removed so each VA
// has exactly one anchored definition (toml bindings unchanged).

class FileHandle {
public:
    int m_fd;        // +0x00
    bool m_autoClose; // +0x04

    FileHandle(int fd, bool autoClose);
    ~FileHandle();
    int handle() const;
    bool autoClose() const;
    void setAutoClose(bool autoClose);
};

// ADDRESS: FIRMWAREEXE 0x002a2d14
// SYMBOL: _ZN5ffsdk10FileHandleD1Ev
ffsdk::FileHandle::~FileHandle()
{
    if (m_autoClose) {
        IOBase::close(m_fd);
    }
}

// Offset pins for canonical layouts above (typedef-char form).
// Evidence: FileInfo copy/move @0x275540/0x2776d0 (size+4/name+0xc/
// user+0x10); CommServer ctor @0x2724f0 (mode+4/new Mutex+8/
// listener0+0xc); NetworkSocket ctor @0x27aab0 (socketFd+4/Mutex+8);
// FileHandle ctor @0x2a2cec (autoClose+4); FileManager dtor @0x273c4e
// (thread+4); AsyncEntryListParam entryList @0x274c8c (dir+4/filter+8,
// b0/b1/b2 keep offset names -- no semantic names in .symtab).
typedef char FileInfo_size_at_0x04[__builtin_offsetof(FileInfo, size) == 0x04 ? 1 : -1];
typedef char FileInfo_name_at_0x0c[__builtin_offsetof(FileInfo, name) == 0x0c ? 1 : -1];
typedef char FileInfo_user_at_0x10[__builtin_offsetof(FileInfo, user) == 0x10 ? 1 : -1];
typedef char CommServer_m_mode_at_0x04[__builtin_offsetof(CommServer, m_mode) == 0x04 ? 1 : -1];
typedef char CommServer_m_mutex_at_0x08[__builtin_offsetof(CommServer, m_mutex) == 0x08 ? 1 : -1];
typedef char CommServer_m_listener_at_0x0c[__builtin_offsetof(CommServer, m_listener) == 0x0c ? 1 : -1];
typedef char NetworkSocket_m_socketFd_at_0x04[__builtin_offsetof(NetworkSocket, m_socketFd) == 0x04 ? 1 : -1];
typedef char NetworkSocket_m_mutex_at_0x08[__builtin_offsetof(NetworkSocket, m_mutex) == 0x08 ? 1 : -1];
typedef char FileHandle_m_autoClose_at_0x04[__builtin_offsetof(FileHandle, m_autoClose) == 0x04 ? 1 : -1];
typedef char FileManager_m_thread_at_0x04[__builtin_offsetof(FileManager, m_thread) == 0x04 ? 1 : -1];
typedef char AsyncEntryListParam_dir_at_0x04[__builtin_offsetof(AsyncEntryListParam, dir) == 0x04 ? 1 : -1];
typedef char AsyncEntryListParam_filter_at_0x08[__builtin_offsetof(AsyncEntryListParam, filter) == 0x08 ? 1 : -1];

} // namespace ffsdk
