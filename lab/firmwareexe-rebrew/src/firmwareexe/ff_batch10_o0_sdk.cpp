// TU layout (consolidated, -O0 -std=gnu++11 per toml; do not merge
// with -O2 Qt TUs): ffsdk class bodies in firmwareExe VA order --
// 0x002725f4 CommServer::parseCommand, 0x00273d44..0x00274748
// FileManager asyncCopy/_removeDir/copy, 0x00279278..0x002795dc
// NetworkServer::startup/crcData/receiveThread, 0x0027ab50..
// 0x0027ad2c NetworkSocket send/recv, 0x0027b0ac..0x0027b8e4 Utils
// split/killall/system, 0x0027c2c4..0x0027d4c4 ZipImpl
// compress/uncompress/getFileCrc. Class declarations for all six classes are
// hoisted above the bodies; only bodies follow, in VA order.
// Companions in ff_batch8_ffsdk*.cpp / ff_batch9_o0_sdk*.cpp /
// ff_batch11_o0_socket.cpp stay bound there (toml), not moved here.
// Attribution: 13 bound rows here (file= in toml) are first-party
// ffsdk FUNCTION. Three further bodies pass RELOC via file test +
// SYMBOL anchors but their toml rows are file-less verdicts
// (size/status/verification only, no file=/kind=/symbol=):
// boost-regex Utils::split @0x0027b1a0 (516B), ZipImpl::compress
// (3-string) @0x0027c2c4, ZipImpl::uncompress @0x0027cdac (186B).
// Bind only via `orphans drop <va>` then
// `source register` on this file, then a single-VA
// `rebrew test --va/--symbol/--size --cflags -O0` to restore the
// verdict; naked `source register` replaces size/status with
// unbound rows and breaks the file test (needs SIZE). Third-party
// callees (boost regex_search, minizip unz*) stay LIBRARY in own TUs.
// Full anchor inventory (18 anchors, VA-ordered): 13 bound above
// plus 5 file-less toml verdicts -- Utils::split @0x0027b1a0
// (RELOC 516B), ZipImpl::compress @0x0027c2c4 (RELOC 396B),
// ZipImpl::compress (4-string) @0x0027c554 (SIZE_MISMATCH:
// toml verdict 1074B, stock symtab 1078B @0x27c555, live
// candidate 838B; near-miss lane owns gap, see its note), ZipImpl::
// compressFile @0x0027c98c (RELOC 1056B), ZipImpl::uncompress
// @0x0027cdac (RELOC 186B). All 18 share this TU's -O0 flags.

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <dirent.h>
#include <pthread.h>
#include <assert.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string>
#include <vector>
#include <functional>
#if defined(__cplusplus) && __cplusplus < 201103L
// Bare file-level compiles fall back to project default -O2 (gnu++98),
// where <functional> has no std::function and nullptr is an identifier.
// Toml pins this TU to -O0 -std=gnu++11 per function (authoritative);
// this parse-only shim (inactive under C++11) lets the TU compile
// standalone without changing -O0 codegen or mangled names.
namespace std {
template <typename S> class function;
template <typename R, typename A1>
class function<R(A1)> {
public:
    function();
    function(int);
    operator bool() const;
    R operator()(A1) const;
private:
    void *storage_[2];
};
template <typename R, typename A1, typename A2>
class function<R(A1, A2)> {
public:
    function();
    function(int);
    operator bool() const;
    R operator()(A1, A2) const;
private:
    void *storage_[2];
};
} // namespace std
#define nullptr 0
#endif

extern "C" {
unsigned long crc32(unsigned long crc, const unsigned char *buf, unsigned int len);
}

namespace boost {

namespace regex_constants {
enum _match_flags {
    match_default = 0
};
}

template <class charT>
struct cpp_regex_traits {};

template <class charT, class implementationT = cpp_regex_traits<charT> >
struct regex_traits {};

template <class charT, class traits = regex_traits<charT> >
class basic_regex {
public:
    // Boost 1.58 basic_regex head is `boost::shared_ptr<...> m_pimpl`
    // (8B on ARM32: ptr + control-block ptr); only size is touched
    // by parseCommand here (ctor/dtor out-of-line), so keep the
    // 8B storage as the named impl pointer pair.
    void *m_impl[2]; // +0x00 shared_ptr<basic_regex_impl> (8B)
    basic_regex(const charT *p, unsigned int f = 0);
    ~basic_regex();
};

typedef basic_regex<char> regex;

template <class BidiIterator>
struct sub_match {
    BidiIterator first;
    BidiIterator second;
    bool matched;
    std::string str() const;
    template <class ST, class SA>
    operator std::basic_string<char, ST, SA>() const;
};

template <class BidiIterator, class Allocator = std::allocator<sub_match<BidiIterator> > >
class match_results {
public:
    // 44B (11 words) preserved: what[]/prefix()/suffix() are
    // out-of-line here, so internal vector storage is never
    // accessed in this TU; no per-field evidence in
    // parseCommand, so no per-field names are guessed.
    // Boost 1.58 match_results<BidiIterator> layout (boost/regex/v4/
    // match_results.hpp): vector<sub_match> m_children (12B);
    // sub_match m_prefix, m_suffix; int m_flags[3] -- total 44B
    // on ARM32; only size touched here (ctor/dtor/accessors
    // out-of-line), so words stay unnamed rather than inventing
    // per-field offsets without binary evidence.
    uint32_t m_storage[11]; // 44B: m_children/m_prefix/m_suffix/m_flags internal, never accessed in this TU
    explicit match_results(const Allocator &a = Allocator());
    ~match_results();
    const sub_match<BidiIterator> &operator[](int sub) const;
    const sub_match<BidiIterator> &prefix() const;
    const sub_match<BidiIterator> &suffix() const;
};

typedef match_results<std::string::const_iterator> smatch;
typedef char match_results_storage_must_be_44[sizeof(smatch) == 44 ? 1 : -1];

template <class ST, class SA, class Allocator, class charT, class traits>
bool regex_search(const std::basic_string<charT, ST, SA> &s,
                  match_results<typename std::basic_string<charT, ST, SA>::const_iterator, Allocator> &m,
                  const basic_regex<charT, traits> &e,
                  regex_constants::_match_flags flags = regex_constants::match_default);

} // namespace boost

// Stock tm_zip_s is ::tm_zip_s (minizip zip.c, global scope), not
// ffsdk::tm_zip_s: binary symbol
// _ZN5ffsdk7ZipImpl8fileTimeERKSsR8tm_zip_s @0x27d5cc (definition in
// ff_batch9_o0_sdk2.cpp, same global spelling) demangles with
// ::tm_zip_s&. Declaring it inside namespace ffsdk below mangled
// ZipImpl::fileTime calls to the phantom
// _ZN5ffsdk7ZipImpl8fileTimeERKSsRNS_8tm_zip_sE (absent from
// .symtab). Declared here at global scope (36B layout); unqualified
// uses inside namespace ffsdk resolve to ::tm_zip_s.
struct tm_zip_s {
    unsigned int tm_sec;
    unsigned int tm_min;
    unsigned int tm_hour;
    unsigned int tm_mday;
    unsigned int tm_mon;
    unsigned int tm_year;
    unsigned int tm_unused1;
    unsigned int tm_unused2;
    unsigned int tm_unused3;
};

namespace ffsdk {

struct DeviceEvent; // ffsdk::DeviceEvent (ffsdk.cpp); param type of
                    // CommServer::notifyDeviceRemoved @0x27284c below.

// ffsdk (-O0) classes consolidated in VA order: CommServer.cpp, FileManager.cpp,
// NetworkServer.cpp, NetworkSocket.cpp, Utils.cpp, ZipImpl.cpp. All class
// declarations hoisted above implementations; impl order follows .symtab VA.

class IOBase {
public:
    static int open(const char *path, int flags);
    static void close(int fd);
    static int read(int fd, void *buf, unsigned int len);
    static int write(int fd, const void *buf, unsigned int len);
};


class Utils {
public:
    // Canonical spelling per ff_batch8_ffsdk.cpp:415 definition
    // (_ZN5ffsdk5Utils14isThreadExistsEm, `m` = unsigned long;
    // pthread_t is unsigned long on ARM32 eglibc, so mangling and
    // call sites here are unchanged).
    static std::string combine(const std::string &dir, const std::string &name);
    static bool isThreadExists(unsigned long tid);
    static int createThread(pthread_t *tid, void *(*func)(void *), void *arg, unsigned int stackSize);
    static std::string trim(const std::string &str);
    static std::vector<std::string> split(const std::string &str);
    static std::vector<std::string> split(const std::string &str, const boost::regex &reg, bool keepEmpty);
    static int killall(const std::string &name);
    static int system(const std::string &cmd);
};


struct unz_global_info_s {
    unsigned long number_entry;
    unsigned long size_comment;
};
typedef struct unz_global_info_s unz_global_info;

struct unz_file_info_s {
    unsigned int version_made_by;      /* +0x00 */
    unsigned int version_needed;       /* +0x04 */
    unsigned int flag_bits;            /* +0x08 */
    unsigned int compression_method;   /* +0x0c */
    unsigned int dos_date;             /* +0x10 */
    unsigned long crc;                 /* +0x14 */
    unsigned long compressed_size;     /* +0x18 */
    unsigned long uncompressed_size;   /* +0x1c */
    unsigned long size_filename;       /* +0x20 */
    unsigned long size_extrafield;     /* +0x24 */
    unsigned long size_comment;        /* +0x28 */
    unsigned int disk_number_start;    /* +0x2c */
    unsigned int internal_fa;          /* +0x30 */
    unsigned long external_fa;         /* +0x34 */
    struct {
        unsigned int tm_sec;
        unsigned int tm_min;
        unsigned int tm_hour;
        unsigned int tm_mday;
        unsigned int tm_mon;
        unsigned int tm_year;
    } modified_date;                   /* +0x38 (0x18) */
};

extern "C" {
int unzGetGlobalInfo(void *file, unz_global_info *pInfo);
int unzGoToNextFile(void *file);
int unzGetCurrentFileInfo(void *file, unz_file_info_s *file_info, char *filename, unsigned long size_filename, void *extrafield, unsigned long sizeExtrafield, char *comment, unsigned long sizeComment);
int unzOpenCurrentFilePassword(void *file, const char *password);
unsigned long unzReadCurrentFile(void *file, void *buf, unsigned long len);
int unzCloseCurrentFile(void *file);
int zipOpenNewFileInZip3(void *file, const char *filename, const void *pTime, const void *extrafield, const void *comment, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, const char *password, unsigned long crc);
int zipWriteInFileInZip(void *file, const void *buf, unsigned int len);
int zipCloseFileInZip(void *file);
}

// Canonical minizip spellings (lib_batch7_zlib_minizip.c definition
// `zipFile zipOpen(...)` with `typedef void *zipFile`, zip.c
// `int zipClose(zipFile, const char*)` @0x2acd40): `void *` here was
// only a re-spelling of zipFile, and `const char *comment` carries
// the global-comment pointer zipClose dereferences when non-NULL.
typedef void *zipFile;
extern "C" zipFile zipOpen(const char *pathname, int append);
extern "C" int zipClose(zipFile file, const char *comment);

class ZipImpl {
public:
    int compress(void *handle, const std::string &src, const std::string &filename, const std::string &zipFileName);
    int compress(const std::string &src, const std::string &dst, const std::string &pwd);
    int compressFile(void *handle, const std::string &filepath, const std::string &filename, const std::string &password, bool zip64);
    int uncompress(void *uf, const std::string &filename, const std::string &unzipDir);
    int uncompressFile(void *uf, const std::string &filename, const std::string &unzipDir);
    int getFileCrc(const std::string &filename, unsigned char *buf, unsigned long size_buf, unsigned long &result_crc);
    int fileTime(const std::string &filename, tm_zip_s &tmzip);
};

enum FileType {
    TYPE_NONE = 0,
    TYPE_FILE = 1,
    TYPE_DIR = 2
};

struct AsyncCopyParam {
    std::string src;
    std::string dst;
    std::function<void(int, int)> progressCb;
    std::function<void(int)> finishCb;
};

// Stock thread entry is ffsdk::asyncCopyThread @0x27524c (_ZN5ffsdk15asyncCopyThreadEPv);
// asyncCopy loads 0x27524d as the createThread func arg.
void *asyncCopyThread(void *arg);

class NetworkSocket;
bool crcData(const char *data, uint32_t seq, uint32_t len, uint32_t crc, NetworkSocket *socket);
void *receiveThread(void *param);

class FileManager {
public:
    // Canonical instance layout per ff_batch8_ffsdk.cpp ctor
    // (@0x273c20: m_fileName(fileName), m_thread(0); mirrored in
    // ff_batch9_o0_sdk.cpp): asyncCopy @0x273d44 assigns the string
    // at this+0x00, reads thread id at this+0x04, passes &m_thread
    // to createThread. Renamed m_src -> m_fileName (was this TU's
    // divergent spelling of the same +0x00 slot; member names do
    // not mangle, layout/codegen unchanged).
    std::string m_fileName; // +0x00
    pthread_t m_thread;     // +0x04

    static std::string filePath(const std::string &filename);
    static std::string fileName(const std::string &filename);
    static FileType type(const std::string &path);
    static int _removeDir(const std::string &path, bool keepRoot);
    static int copy(const std::string &src, const std::string &dst,
                    const std::function<void(int, int)> &progressCb);
    int asyncCopy(const std::string &dst,
                  const std::function<void(int, int)> &progressCb,
                  const std::function<void(int)> &finishCb);
};

class FileHandle {
public:
    // Canonical per ffsdk_file_handle.cpp / ff_batch11_o0_socket.cpp:
    // m_fd +0x00 (handle() @0x2a2d38), m_autoClose +0x04
    // (autoClose() @0x2a2d50, setAutoClose @0x2a2d68).
    int m_fd;         // +0x00
    bool m_autoClose; // +0x04
    FileHandle(int fd, bool autoClose);
    ~FileHandle();
    int handle() const;
    bool autoClose() const;
    void setAutoClose(bool autoClose);
};


class Mutex;

class NetworkSocket {
public:
    // send @0x27ab50 / recv @0x27ad2c: fd selected at this+0x04,
    // valid flag cleared at this+0x00 on disconnect; ctor
    // @0x27aab0 stores 1@+0x00, fd@+0x04, new Mutex(0x18B,
    // _ZN5ffsdk5MutexC2Ev @0x278e00)@+0x08. Canonical member names
    // per ffsdk.cpp NetworkSocket (`socketFd()` _ZNK5ffsdk13NetworkSocket8socketFdEv
    // @0x27ab20 returns the +0x04 slot; isValid() @0x27ab38 the +0x00
    // slot) / ff_batch8_ffsdk.cpp (m_socketFd +0x04; Mutex* at +0x08
    // was void* here). Renamed m_fd -> m_socketFd (member names do
    // not mangle; offsets/codegen unchanged).
    bool m_valid;      // +0x00
    int m_socketFd;    // +0x04
    Mutex *m_mutex;    // +0x08

    NetworkSocket(int fd);
    ~NetworkSocket();
    bool isValid() const;
    int send(const char *buf, int len);
    int recv(char *buf, int len, int timeout);
};

class CommServer {
public:
    enum CommMode {
        MODE_CMD = 0,
        MODE_DATA = 1
    };

    // Canonical CommListener layout per ff_batch8_ffsdk2.cpp /
    // ff_batch9_o0_sdk.cpp (_ZTVN5ffsdk10CommServer12CommListenerE
    // @0x60aad8, 32B .rodata: [0,TI@0x60ab18,0,0,cmdReceived
    // @0x2723f1(thumb),__cxa_pure_virtual,deviceEvent@0x27242d,
    // cmd_default@0x272441]; D1/D0 slots are null -- no
    // _ZN5ffsdk10CommServer12CommListenerD[01]Ev in .symtab).
    // Only the pointer type is named here (no TU-local definition
    // needed); notifyListener bodies live in ff_batch8_ffsdk2.cpp.
    class CommListener;

    // +0x00 vptr, +0x04 m_mode, +0x08 m_mutex, +0x0c m_listener
    // (CommServer ctor 0x2724f0 stores 0/+4, new Mutex/+8, 0/+0xc;
    //  same layout in ff_batch8_ffsdk2.cpp / ff_batch8_o0_extra.cpp).
    // Mutex*/CommListener* canonical per ff_batch8_ffsdk2.cpp
    // (were void*; offset-identical).
    CommMode m_mode;
    Mutex *m_mutex;
    CommListener *m_listener;
    CommServer();
    // _ZTVN5ffsdk10CommServerE @0x60aac0 (24B .rodata):
    // [offset0, _ZTI@0x60aaf8, 0, 0, __cxa_pure_virtual, __cxa_pure_virtual]
    // -- D1/D0 slots are null in the abstract base (primary
    // _ZN5ffsdk10CommServerD[01]Ev @0x272538/0x272574 exist but are
    // not installed here); NetworkServer installs its own D1/D0
    // @0x279028/0x279074 plus start/stop overrides
    // (_ZTVN5ffsdk13NetworkServerE @0x60b830).
    virtual ~CommServer();
    virtual int start() = 0;
    virtual int stop() = 0;
    CommMode mode() const;
    void setMode(CommMode m);
    // setListener @0x2725dc (_ZN5ffsdk10CommServer11setListenerEPNS0_12CommListenerE,
    // ffsdk.cpp) stores m_listener (+0x0c); notifyDeviceRemoved @0x27284c
    // (ff_batch8_ffsdk.cpp) calls CommListener::deviceEvent. Decl-only
    // here: no body anchored in this TU, member names do not mangle.
    void setListener(CommListener *listener);
    void notifyDeviceRemoved(const DeviceEvent &event);
    void notifyListener(const char *data, int len);
    void notifyListener(const std::string &type, int code, const std::string &param, std::string &resp);
    static bool parseCommand(const std::string &cmd, std::string &type, int &code, std::string &param);
};

class NetworkServer : public CommServer {
public:
    bool m_flag;                    // +0x10
    // +0x14 canonical m_bufSize (ff_batch9_o0_sdk2.cpp now aligned;
    // ctor store 0x278f7e, receiveThread use 0x279666).
    int m_bufSize;                  // +0x14
    std::string m_ip;               // +0x18
    unsigned int m_port;            // +0x1c
    int m_backlog;                  // +0x20
    int m_fd;                       // +0x24
    pthread_t m_thread;             // +0x28
    std::vector<pthread_t> m_conns; // +0x2c

    // _ZTVN5ffsdk13NetworkServerE @0x60b830 (24B .rodata):
    // [offset0, _ZTI@0x60b848, D1@0x279029, D0@0x279075,
    //  start@0x2790c5, stop@0x27917d]; virtual overrides required or
    // derived vtable slots shift (cf. ff_batch9_o0_sdk2.cpp).
    virtual ~NetworkServer();
    virtual int start();
    virtual int stop();
    int startup();
    // Canonical per ffsdk.cpp/ff_batch8_ffsdk2.cpp: setMaxConnection
    // @0x279094 (_ZN5ffsdk13NetworkServer16setMaxConnectionEi) stores
    // m_backlog (+0x20), maxConnection @0x2790ac returns it as int.
    // Return type is not mangled; decl-only here (bodies in ffsdk.cpp).
    void setMaxConnection(int n);
    int maxConnection();
    // Return type canonical uint32_t per ffsdk.cpp/ff_batch9_o0_sdk2.cpp
    // (definition _ZN5ffsdk13NetworkServer5crc32EPKci @0x2793e4 returns
    // uint32_t); return type is not mangled, so this is a conflicting
    // spelling of the same symbol only -- layout/codegen unchanged.
    static uint32_t crc32(const char *data, int len);
    // _ZN5ffsdk13NetworkServer8crcTableE @0x6a2808, GLOBAL OBJECT
    // 1024B .bss sec26 (symtab): decl only here (definition in
    // ff_batch9_o0_sdk2.cpp/ffsdk.cpp; crc32 body there indexes
    // it). Declared so every TU's NetworkServer layout agrees on
    // the shared singleton table; unused in this TU. Element type
    // uint32_t canonical per ffsdk.cpp/ff_batch9_o0_sdk2.cpp/
    // ff_batch8_ffsdk2.cpp (was unsigned int here, same 4B mangling
    // but a conflicting spelling of the same 1024B .bss symbol).
    static uint32_t crcTable[256];
};

struct ReceiveThreadParam {
    int fd;
    NetworkServer *server;
};

// --- CommServer (CommServer.cpp) ---
// Consolidated class cluster (consolidation review): shared
// ffsdk namespace decls above, bodies below in VA order; no
// TU split inside namespace ffsdk (single -O0 flag set).

// ADDRESS: FIRMWAREEXE 0x002725f4
// SYMBOL: _ZN5ffsdk10CommServer12parseCommandERKSsRSsRiS3_
bool ffsdk::CommServer::parseCommand(const std::string &cmd, std::string &type, int &code, std::string &param)
{
    boost::regex reg("^\\s*~(G|M)(\\d+)(.*)");
    boost::smatch what;
    if (!boost::regex_search(cmd, what, reg) || !what[1].matched || !what[2].matched) {
        std::string tmp;
        if (cmd.size() > 20) {
            tmp = cmd.substr(0, 20);
        } else {
            tmp = cmd;
        }
        fprintf(stderr, "src/CommServer.cpp[%d]: CommServer: not cmd searched, %s\n", 114, tmp.c_str());
        return false;
    }
    type = what[1].str();
    code = atoi(what[2].str().c_str());
    param.clear();
    if (what[3].matched) {
        param = what[3].str();
    }
    return true;
}

// --- FileManager (FileManager.cpp) ---

// ADDRESS: FIRMWAREEXE 0x00273d44
// SYMBOL: _ZN5ffsdk11FileManager9asyncCopyERKSsRKSt8functionIFviiEERKS3_IFviEE
int ffsdk::FileManager::asyncCopy(const std::string &dst,
                           const std::function<void(int, int)> &progressCb,
                           const std::function<void(int)> &finishCb)
{
    if (Utils::isThreadExists(m_thread)) {
        fprintf(stderr, "src/FileManager.cpp[%d]: FileManager: async thread is already running\n", 107);
        return -EBUSY;
    }
    AsyncCopyParam *param = new AsyncCopyParam();
    param->src = m_fileName;
    param->dst = dst;
    param->progressCb = progressCb;
    param->finishCb = finishCb;
    if (Utils::createThread(&m_thread, asyncCopyThread, param, 0x100000) != 0) {
        fprintf(stderr, "src/FileManager.cpp[%d]: FileManager: create thread error, %s\n", 117, strerror(errno));
        return -errno;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00274494
// SYMBOL: _ZN5ffsdk11FileManager10_removeDirERKSsb
int ffsdk::FileManager::_removeDir(const std::string &path, bool keepRoot)
{
    int ret = 0;
    FileType t = type(path);
    if (t == TYPE_FILE) {
        if (unlink(path.c_str()) != 0) {
            fprintf(stderr, "src/FileManager.cpp[%d]: _removeDir: unlink file (%s) error, %s\n",
                    264, path.c_str(), strerror(errno));
            ret = -1;
        }
    } else if (t == TYPE_DIR) {
        DIR *dir = opendir(path.c_str());
        if (dir == NULL) {
            fprintf(stderr, "src/FileManager.cpp[%d]: _removeDir: opendir (%s) error, %s\n",
                    270, path.c_str(), strerror(errno));
            ret = -1;
        } else {
            struct dirent *ent;
            while ((ent = readdir(dir)) != NULL) {
                if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) {
                    continue;
                }
                std::string sub = path + "/" + ent->d_name;
                ret = _removeDir(sub, false);
                if (ret != 0) {
                    break;
                }
            }
        }
        closedir(dir);
        if (!keepRoot && rmdir(path.c_str()) != 0) {
            ret = -1;
            fprintf(stderr, "src/FileManager.cpp[%d]: _removeDir: rmdir(%s) fail, %s\n",
                    288, path.c_str(), strerror(errno));
        }
    }
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x00274748
// SYMBOL: _ZN5ffsdk11FileManager4copyERKSsS2_RKSt8functionIFviiEE
int ffsdk::FileManager::copy(const std::string &src, const std::string &dst,
                      const std::function<void(int, int)> &progressCb)
{
    int ret = 0;
    FileType t = type(src);
    if (t == TYPE_FILE) {
        int inFd = IOBase::open(src.c_str(), O_RDONLY);
        if (inFd <= 0) {
            fprintf(stderr, "src/FileManager.cpp[%d]: open file (%s) fail: %s\n",
                    312, src.c_str(), strerror(errno));
            ret = -errno;
        }
        int outFd = IOBase::open(dst.c_str(), O_WRONLY | O_CREAT);
        if (outFd <= 0) {
            fprintf(stderr, "src/FileManager.cpp[%d]: open file (%s) fail: %s\n",
                    317, dst.c_str(), strerror(errno));
            ret = -errno;
        }
        if (inFd > 0 && outFd > 0) {
            struct stat st;
            if (fstat(inFd, &st) != 0) {
                fprintf(stderr, "src/FileManager.cpp[%d]: stat file fail: %s\n", 323, strerror(errno));
                ret = -errno;
            } else {
                int64_t total = st.st_size != 0 ? st.st_size : 1;
                int64_t copied = 0;
                char buf[16384];
                while (true) {
                    ret = IOBase::read(inFd, buf, sizeof(buf));
                    if (ret <= 0) {
                        break;
                    }
                    if (IOBase::write(outFd, buf, ret) != ret) {
                        fprintf(stderr, "src/FileManager.cpp[%d]: write fail: %s\n", 334, strerror(errno));
                        ret = -errno;
                        break;
                    }
                    copied += ret;
                    if (progressCb) {
                        progressCb(copied, total);
                    }
                }
            }
        }
        IOBase::close(inFd);
        IOBase::close(outFd);
    } else if (t == TYPE_DIR) {
        if (copy(src.c_str(), dst.c_str(), nullptr) != 0) {
            fprintf(stderr, "src/FileManager.cpp[%d]: copy dir old (%s) to new (%s) fail: %s\n",
                    350, src.c_str(), dst.c_str(), strerror(errno));
            ret = -errno;
        }
    }
    sync();
    return ret;
}

// --- NetworkServer (NetworkServer.cpp) ---

// ADDRESS: FIRMWAREEXE 0x00279278
// SYMBOL: _ZN5ffsdk13NetworkServer7startupEv
int ffsdk::NetworkServer::startup()
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd <= 0) {
        fprintf(stderr, "src/NetworkServer.cpp[%d]: NetworkServer: socket open fail, %s\n", 110, strerror(errno));
        return -errno;
    }
    FileHandle fh(fd, true);
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(m_port);
    if (m_ip.empty()) {
        addr.sin_addr.s_addr = htonl(INADDR_ANY);
    } else {
        addr.sin_addr.s_addr = inet_addr(m_ip.c_str());
    }
    if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        fprintf(stderr, "src/NetworkServer.cpp[%d]: NetworkServer: bind error, %s\n", 126, strerror(errno));
        return -errno;
    }
    if (listen(fd, 10) < 0) {
        fprintf(stderr, "src/NetworkServer.cpp[%d]: NetworkServer: listen error, %s\n", 130, strerror(errno));
        return -errno;
    }
    fh.setAutoClose(false);
    return fd;
}

// --- NetworkServer free helpers (NetworkServer.cpp, same TU) ---
// crcData/receiveThread defined outside ffsdk (qualified names
// required); closing/reopening is the coclass fragment boundary.
} // namespace ffsdk

// ADDRESS: FIRMWAREEXE 0x0027943c
// SYMBOL: _ZN5ffsdk7crcDataEPKcjjjPNS_13NetworkSocketE
bool ffsdk::crcData(const char *data, uint32_t seq, uint32_t len, uint32_t crc, ffsdk::NetworkSocket *socket)
{
    if (!socket) {
        __assert_fail("socket", "src/NetworkServer.cpp", 164, __PRETTY_FUNCTION__);
    }
    char seqBuf[64];
    char resp[1024];
    snprintf(seqBuf, sizeof(seqBuf), "%u", seq);
    if (ffsdk::NetworkServer::crc32(data, len) != crc) {
        fprintf(stderr, "src/NetworkServer.cpp[%d]: crcData: crc data fail\n", 169);
        strcpy(resp, "N");
        strcat(resp, "000");
        strcat(resp, seqBuf);
        strcat(resp, " error.\r\n");
        socket->send(resp, strlen(resp));
        return false;
    }
    strcpy(resp, "N");
    strcat(resp, "000");
    strcat(resp, seqBuf);
    strcat(resp, " ok.\r\n");
    socket->send(resp, strlen(resp));
    return true;
}

// ADDRESS: FIRMWAREEXE 0x002795dc
// SYMBOL: _ZN5ffsdk13receiveThreadEPv
void *ffsdk::receiveThread(void *param)
{
    if (!param) {
        __assert_fail("param", "src/NetworkServer.cpp", 192, __PRETTY_FUNCTION__);
    }
    ffsdk::ReceiveThreadParam p = *static_cast<ffsdk::ReceiveThreadParam *>(param);
    delete static_cast<ffsdk::ReceiveThreadParam *>(param);
    if (p.fd <= 0 || p.server == NULL) {
        fprintf(stderr, "src/NetworkServer.cpp[%d]: receiveThread: invalid params, %lld\n",
                197, (long long)pthread_self());
        pthread_exit((void *)-EINVAL);
    }
    int ret = 0;
    bool isCrc = p.server->m_flag;
    int bufSize = p.server->m_bufSize;
    struct CrcHeader {
        uint32_t magic;
        uint32_t seq;
        uint32_t len;
        uint32_t crc;
    };
    static const int CRC_DATA_SIZE = bufSize + sizeof(CrcHeader);
    int cmdCode = 0;
    int recvLen = 0;
    std::string cmdType;
    std::string cmdParam;
    std::string resp;
    std::string dataBuf;
    char *buf = new char[CRC_DATA_SIZE];
    dataBuf.reserve(CRC_DATA_SIZE * 2);
    bool needHeader = true;
    int timeoutCount = 0;
    int readSize = isCrc ? CRC_DATA_SIZE : bufSize;
    int totalSize = 0;
    int receivedSize = 0;
    CrcHeader hdr;
    ffsdk::NetworkSocket sock(p.fd);
    while (true) {
        cmdType.clear();
        cmdParam.clear();
        resp.clear();
        memset(buf, 0, sizeof(buf));
        pthread_testcancel();
        if (!sock.isValid()) {
            ret = -1;
            break;
        }
        if (isCrc) {
            recvLen = sock.recv(buf, readSize, 10);
        } else {
            recvLen = sock.recv(buf, readSize, 10);
        }
        if (recvLen == 0) {
            timeoutCount++;
            if (timeoutCount > 2) {
                break;
            }
            continue;
        }
        if (recvLen < 0) {
            ret = -1;
            break;
        }
        timeoutCount = 0;
        if (p.server->mode() == ffsdk::CommServer::MODE_CMD) {
            dataBuf.append(buf, recvLen);
            if (ffsdk::CommServer::parseCommand(dataBuf, cmdType, cmdCode, cmdParam)) {
                p.server->notifyListener(cmdType, cmdCode, cmdParam, resp);
                if (!resp.empty()) {
                    if (cmdType == "M" && cmdCode == 28) {
                        totalSize = atoi(cmdParam.c_str());
                        p.server->setMode(CommServer::MODE_DATA);
                    }
                    sock.send(resp.c_str(), resp.size());
                }
                dataBuf.clear();
            }
        } else if (isCrc) {
            dataBuf.append(buf, recvLen);
            if (needHeader && !(dataBuf.size() < sizeof(CrcHeader))) {
                const CrcHeader *pHdr = reinterpret_cast<const CrcHeader *>(dataBuf.c_str());
                hdr.magic = ntohl(pHdr->magic);
                hdr.seq = ntohl(pHdr->seq);
                hdr.len = ntohl(pHdr->len);
                hdr.crc = ntohl(pHdr->crc);
                needHeader = false;
            }
            if (dataBuf.size() >= hdr.len + sizeof(CrcHeader)) {
                if (ffsdk::crcData(dataBuf.c_str() + sizeof(CrcHeader), hdr.seq, hdr.len, hdr.crc, &sock)) {
                    p.server->notifyListener(dataBuf.c_str() + sizeof(CrcHeader), hdr.len);
                }
                dataBuf.erase(0, hdr.len + sizeof(CrcHeader));
                needHeader = true;
            }
        } else {
            if (receivedSize + recvLen < totalSize) {
                p.server->notifyListener(buf, recvLen);
                receivedSize += recvLen;
            } else {
                int remain = totalSize - receivedSize;
                if (remain > 0) {
                    p.server->notifyListener(buf, remain);
                }
                p.server->setMode(CommServer::MODE_CMD);
                if (remain < recvLen) {
                    dataBuf.append(buf + remain, recvLen - remain);
                    if (ffsdk::CommServer::parseCommand(dataBuf, cmdType, cmdCode, cmdParam)) {
                        p.server->notifyListener(cmdType, cmdCode, cmdParam, resp);
                        if (!resp.empty()) {
                            sock.send(resp.c_str(), resp.size());
                        }
                        dataBuf.clear();
                    }
                }
                receivedSize = 0;
                totalSize = 0;
            }
        }
    }
    delete[] buf;
    ffsdk::IOBase::close(p.fd);
    fprintf(stderr, "src/NetworkServer.cpp[%d]: Thread[%lld]: exist\n", 314, (long long)pthread_self());
    pthread_exit(&ret);
}

namespace ffsdk {

// --- NetworkSocket (NetworkSocket.cpp) ---
// ADDRESS: FIRMWAREEXE 0x0027ab50
// SYMBOL: _ZN5ffsdk13NetworkSocket4sendEPKci
int ffsdk::NetworkSocket::send(const char *buf, int len)
{
    const char *ptr = buf;
    int left = len;
    int bytes = 0;
    while (left > 0) {
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(m_socketFd, &fds);
        struct timeval tv;
        tv.tv_sec = 5;
        tv.tv_usec = 0;
        int ret = select(m_socketFd + 1, NULL, &fds, NULL, &tv);
        if (ret < 0) {
            fprintf(stderr, "src/NetworkSocket.cpp[%d]: NetworkSocket: select fail, %s\n", 59, strerror(errno));
            return -errno;
        }
        if (ret == 0) {
            return len - bytes;
        }
        bytes = ::send(m_socketFd, ptr, left, 0);
        if (bytes < 0) {
            if (errno == EINTR) {
                bytes = 0;
            } else {
                fprintf(stderr, "src/NetworkSocket.cpp[%d]: NetworkSocket: send error, %s\n", 70, strerror(errno));
                return -errno;
            }
        } else if (bytes == 0) {
            fprintf(stderr, "src/NetworkSocket.cpp[%d]: NetworkSocket: disconnected\n", 74);
            m_valid = false;
        }
        left -= bytes;
        ptr += bytes;
    }
    return len - left;
}

// ADDRESS: FIRMWAREEXE 0x0027ad2c
// SYMBOL: _ZN5ffsdk13NetworkSocket4recvEPcii
int ffsdk::NetworkSocket::recv(char *buf, int len, int timeout)
{
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(m_socketFd, &fds);
    struct timeval tv;
    tv.tv_sec = timeout;
    tv.tv_usec = 0;
    int ret = select(m_socketFd + 1, &fds, NULL, NULL, &tv);
    if (ret < 0) {
        fprintf(stderr, "src/NetworkSocket.cpp[%d]: NetworkSocket: select fail, %s\n", 93, strerror(errno));
        return -errno;
    }
    if (ret == 0) {
        return 0;
    }
    int bytes = ::recv(m_socketFd, buf, len, 0);
    if (bytes < 0) {
        if (errno == EINTR) {
            bytes = 0;
        } else {
            fprintf(stderr, "src/NetworkSocket.cpp[%d]: NetworkSocket: recv error, %s\n", 105, strerror(errno));
            return -1;
        }
    } else if (bytes == 0) {
        fprintf(stderr, "src/NetworkSocket.cpp[%d]: NetworkSocket: disconnected\n", 109);
        m_valid = false;
    }
    return bytes;
}

// --- Utils (Utils.cpp) ---

// ADDRESS: FIRMWAREEXE 0x0027b0ac
// SYMBOL: _ZN5ffsdk5Utils5splitERKSs
std::vector<std::string> ffsdk::Utils::split(const std::string &str)
{
    std::vector<std::string> res;
    size_t start = 0;
    size_t end = 0;
    while (end < str.size()) {
        while (start < str.size() && isspace(str[start])) {
            start++;
        }
        end = start + 1;
        while (end < str.size() && !isspace(str[end])) {
            end++;
        }
        res.push_back(str.substr(start, end - start));
        start = end;
    }
    return res;
}

// ADDRESS: FIRMWAREEXE 0x0027b1a0
// SYMBOL: _ZN5ffsdk5Utils5splitERKSsRKN5boost11basic_regexIcNS3_12regex_traitsIcNS3_16cpp_regex_traitsIcEEEEEEb
std::vector<std::string> ffsdk::Utils::split(const std::string &str, const boost::regex &reg, bool keepEmpty)
{
    std::vector<std::string> res;
    std::string cur = str;
    std::string item;
    boost::smatch what;
    while (boost::regex_search(cur, what, reg)) {
        item = trim(std::string(what.prefix()));
        if (!item.empty() || keepEmpty) {
            res.push_back(item);
        }
        cur = std::string(what.suffix());
    }
    item = trim(cur);
    if (!item.empty() || keepEmpty) {
        res.push_back(item);
    }
    return res;
}

// ADDRESS: FIRMWAREEXE 0x0027b65c
// SYMBOL: _ZN5ffsdk5Utils7killallERKSs
int ffsdk::Utils::killall(const std::string &name)
{
    DIR *dir = opendir("/proc");
    if (dir == NULL) {
        fprintf(stderr, "src/Utils.cpp[%d]: Utils: opendir '/proc' error, %s\n", 145, strerror(errno));
        return -errno;
    }
    int ret = 0;
    FILE *fp = NULL;
    struct dirent *ent = NULL;
    char path[256];
    char procName[256];
    char buf[4096];
    while ((ent = readdir(dir)) != NULL) {
        if (ent->d_type != DT_DIR || strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) {
            continue;
        }
        snprintf(path, sizeof(path), "/proc/%s/status", ent->d_name);
        fp = fopen(path, "r");
        if (fp != NULL) {
            if (fgets(buf, sizeof(buf) - 1, fp) != NULL) {
                sscanf(buf, "%*s%s", procName);
                if (strcmp(name.c_str(), procName) == 0) {
                    if (kill(atoi(ent->d_name), SIGKILL) != 0) {
                        fprintf(stderr, "src/Utils.cpp[%d]: Utils: kill SIGKILL %s error, %s\n",
                                166, name.c_str(), strerror(errno));
                        ret = -errno;
                    }
                }
            }
            fclose(fp);
        }
    }
    closedir(dir);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x0027b8e4
// SYMBOL: _ZN5ffsdk5Utils6systemERKSs
int ffsdk::Utils::system(const std::string &cmd)
{
    if (cmd.empty()) {
        return 0;
    }
    FILE *fp = popen(cmd.c_str(), "r");
    if (fp == NULL) {
        fprintf(stderr, "src/Utils.cpp[%d]: system: popen error, %s\n", 185, strerror(errno));
        return -1;
    }
    char buf[4096];
    while (fgets(buf, sizeof(buf), fp) != NULL) {
    }
    int status = pclose(fp);
    if (status == -1) {
        fprintf(stderr, "src/Utils.cpp[%d]: system: pclose error, %s\n", 194, strerror(errno));
        return -1;
    }
    if (status != 0) {
        fprintf(stderr, "src/Utils.cpp[%d]: system: cmd (%s) return status (%d), return value(%d)\n",
                198, cmd.c_str(), status, WEXITSTATUS(status));
        return -1;
    }
    return 0;
}

// --- ZipImpl (ZipImpl.cpp) ---

// ADDRESS: FIRMWAREEXE 0x0027c2c4
// SYMBOL: _ZN5ffsdk7ZipImpl8compressERKSsS2_S2_
int ffsdk::ZipImpl::compress(const std::string &src, const std::string &dst, const std::string &pwd)
{
    if (src.empty()) {
        fprintf(stderr, "src/ZipImpl.cpp[%d]: param src is empty\n", 36);
        return -1;
    }
    if (dst.empty()) {
        return -1;
    }
    std::string filename = src;
    if (filename.back() == '/') {
        filename = filename.substr(0, filename.size() - 1);
    }
    zipFile handle = zipOpen(dst.c_str(), 0);
    if (handle == 0) {
        fprintf(stderr, "src/ZipImpl.cpp[%d]: zipOpen (%s) error\n", 50, dst.c_str());
        return -1;
    }
    int ret = compress(handle, filename, "", pwd);
    zipClose(handle, 0);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x0027c554
// SYMBOL: _ZN5ffsdk7ZipImpl8compressEPvRKSsS3_S3_
// FILE-branch compressFile args are (handle, file, name) per
// stock call regs (r2=file@+0x1c, r3=name@+0x18); loop/empty
// temps are inlined so -O0 slots land on stock (path@+0x20,
// file@+0x1c, name@+0x18, dirFile@+0x14, dirName@+0x10). Stock
// empty-dir compressFile is (handle, dirFile, dirName+"/", "",
// true) and has no closedir (dir leaked). The opendir-fail
// branch must `return -1` directly with no following inner
// `return ret`: that shape alone makes GCC emit the stock
// r5 EH state chain (movs r5,#0 on the fail return, r5=#1
// before dirFile cleanup, cmp/beq/nop tail) and the r5 d_name
// pointer; an inner `return ret` collapses it to 1060B.
int ffsdk::ZipImpl::compress(void *handle, const std::string &src, const std::string &filename, const std::string &zipFileName)
{
    if (handle == 0) {
        fprintf(stderr, "src/ZipImpl.cpp[%d]: invalid zFile in compressFolder\n", 89);
        return -1;
    }
    std::string path = Utils::combine(src, filename);
    FileType type = FileManager::type(path);
    if (type == TYPE_NONE) {
        fprintf(stderr, "src/ZipImpl.cpp[%d]: not vaild file type, %d\n", 95, type);
        return -1;
    }
    int ret = 0;
    if (type == TYPE_FILE) {
        std::string file(src);
        std::string name(filename);
        if (name.empty()) {
            file = FileManager::filePath(src);
            name = FileManager::fileName(src);
        }
        ret = compressFile(handle, file, name, zipFileName, false);
    } else if (type == TYPE_DIR) {
        std::string dirFile(src);
        std::string dirName(filename);
        if (dirName.empty()) {
            dirFile = FileManager::filePath(src);
            dirName = FileManager::fileName(src);
        }
        DIR *dir = opendir(path.c_str());
        if (dir == 0) {
            fprintf(stderr, "src/ZipImpl.cpp[%d]: opendir (%s) error, %s\n", 118, path.c_str(), strerror(*__errno_location()));
            return -1;
        }
        bool isEmptyDir = true;
        struct dirent64 *entry;
        while ((entry = readdir64(dir)) != 0) {
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
                continue;
            }
            isEmptyDir = false;
            ret = compress(handle, dirFile, Utils::combine(dirName, entry->d_name), zipFileName);
        }
        if (isEmptyDir) {
            ret = compressFile(handle, dirFile, dirName + "/", "", true);
        }
    }
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x0027c98c
// SYMBOL: _ZN5ffsdk7ZipImpl12compressFileEPvRKSsS3_S3_b
int ffsdk::ZipImpl::compressFile(void *handle, const std::string &filepath, const std::string &filename, const std::string &password, bool zip64)
{
    if (handle == 0) {
        fprintf(stderr, "src/ZipImpl.cpp[%d]: invalid zFile in compressFile\n", 141);
        return -1;
    }
    char buf[16384];
    std::string fullPath = Utils::combine(filepath, filename);
    unsigned long crc = 0;
    int err = 0;
    if (!password.empty()) {
        err = getFileCrc(fullPath, (unsigned char *)buf, 16384, crc);
    }
    tm_zip_s tmzip;
    memset(&tmzip, 0, sizeof(tmzip));
    fileTime(fullPath, tmzip);
    err = zipOpenNewFileInZip3(handle, filename.c_str(), &tmzip, 0, 0, 0, 0, 0, 8, -1, 0, -15, 8, 0, password.empty() ? 0 : password.c_str(), crc);
    if (err != 0) {
        fprintf(stderr, "src/ZipImpl.cpp[%d]: zipOpenNewFileInZip3 ", 164);
        return -1;
    }
    if (!zip64) {
        FILE *fin = fopen(fullPath.c_str(), "rb");
        if (fin == 0) {
            fprintf(stderr, "src/ZipImpl.cpp[%d]: fopen (%s) error\n", 171, fullPath.c_str());
            zipCloseFileInZip(handle);
            return -1;
        }
        unsigned long size_read = 0;
        do {
            err = 0;
            size_read = fread(buf, 1, 16384, fin);
            if (size_read < 16384 && feof(fin) == 0) {
                fprintf(stderr, "src/ZipImpl.cpp[%d]: error in reading %s\n", 181, fullPath.c_str());
                err = -1;
            }
            if (size_read > 0) {
                err = zipWriteInFileInZip(handle, buf, size_read);
                if (err < 0) {
                    fprintf(stderr, "src/ZipImpl.cpp[%d]: error in writing %s in the zipfile\n", 188, fullPath.c_str());
                }
            }
        } while (err == 0 && size_read != 0);
        if (fin != 0) {
            fclose(fin);
        }
    }
    err = zipCloseFileInZip(handle);
    if (err != 0) {
        fprintf(stderr, "src/ZipImpl.cpp[%d]: error in closing (%s) in zif file", 200, filename.c_str());
    }
    return err;
}

// ADDRESS: FIRMWAREEXE 0x0027cdac
// SYMBOL: _ZN5ffsdk7ZipImpl10uncompressEPvRKSsS3_
int ffsdk::ZipImpl::uncompress(void *uf, const std::string &filename, const std::string &unzipDir)
{
    int ret = 0;
    unz_global_info info;
    ret = unzGetGlobalInfo(uf, &info);
    if (ret != 0) {
        fprintf(stderr, "src/ZipImpl.cpp[%d]: unzGetGlobalInfo error, %d\n", 211, ret);
        return -1;
    }
    for (unsigned long i = 0; i < info.number_entry; ++i) {
        if (uncompressFile(uf, filename, unzipDir) != 0) {
            break;
        }
        if (i + 1 < info.number_entry) {
            ret = unzGoToNextFile(uf);
            if (ret != 0) {
                fprintf(stderr, "src/ZipImpl.cpp[%d]: unzGoToNextFile error %d\n", 222, ret);
                break;
            }
        }
    }
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x0027d4c4
// SYMBOL: _ZN5ffsdk7ZipImpl10getFileCrcERKSsPhmRm
int ffsdk::ZipImpl::getFileCrc(const std::string &filename, unsigned char *buf, unsigned long size_buf, unsigned long &result_crc)
{
    unsigned long calculate_crc = 0;
    int err = 0;
    unsigned long size_read = 0;
    unsigned long total_read = 0;
    FILE *fin = fopen(filename.c_str(), "rb");
    if (fin == NULL) {
        fprintf(stderr, "src/ZipImpl.cpp[%d]: fopen (%s) error\n", 318, filename.c_str());
        return -1;
    }
    do {
        err = 0;
        size_read = fread(buf, 1, size_buf, fin);
        if (size_read < size_buf && feof(fin) == 0) {
            fprintf(stderr, "src/ZipImpl.cpp[%d]: error in reading %s\n", 326, filename.c_str());
            err = -1;
        }
        if (size_read > 0) {
            calculate_crc = crc32(calculate_crc, buf, size_read);
        }
        total_read += size_read;
    } while ((err == 0) && (size_read > 0));
    if (fin) {
        fclose(fin);
    }
    result_crc = calculate_crc;
    return err;
}

} // namespace ffsdk
