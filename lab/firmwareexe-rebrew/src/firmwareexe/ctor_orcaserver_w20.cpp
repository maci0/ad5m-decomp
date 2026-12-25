#include <stdint.h>
#include <stddef.h>
#include <signal.h>
#include <pthread.h>
#include <atomic>
#include <functional>
#include <limits>
#include <map>
#include <regex>
#include <string>
#include <vector>
#include <iostream>

#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>

static const QString ICON_PATH = ":/res/icon/";

namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

namespace httplib {

class TaskQueue {
public:
    virtual ~TaskQueue() {}
};

class Stream {
public:
    virtual ~Stream() {}
};

struct Request;
struct Response;
struct ContentReader;

namespace detail {
struct ci {
    bool operator()(const std::string &s1, const std::string &s2) const;
};
int write_headers_impl(Stream &strm,
                       const std::multimap<std::string, std::string, ci> &headers);
inline int write_headers(Stream &strm,
                         const std::multimap<std::string, std::string, ci> &headers) {
    return write_headers_impl(strm, headers);
}
} // namespace detail

using Headers = std::multimap<std::string, std::string, detail::ci>;
using Handler = std::function<void(const Request &, Response &)>;
using HandlerWithContentReader = std::function<void(const Request &, Response &, const ContentReader &)>;
using SocketOptions = std::function<void(int)>;
using Logger = std::function<void(const Request &, const Response &)>;
using ErrorHandler = std::function<void(const Request &, Response &)>;
using PreRoutingHandler = std::function<int(const Request &, Response &)>;
using ExceptionHandler = std::function<void(const Request &, Response &, std::exception_ptr)>;
using Expect100ContinueHandler = std::function<int(const Request &, Response &)>;
using HeaderWriter = std::function<int(Stream &, Headers &)>;

inline void default_socket_options(int sock) { (void)sock; }

struct MountPointEntry {
    std::string mount_point;
    std::string base_dir;
    Headers headers;
};

struct HandlerEntry {
    std::vector<uint8_t> pad;
};

class Server {
public:
    using Handlers = std::vector<std::pair<std::string, Handler>>;
    using HandlersForContentReader = std::vector<std::pair<std::string, HandlerWithContentReader>>;

    Server()
        : new_task_queue([] { return (TaskQueue *)0; })
    {
        signal(SIGPIPE, SIG_IGN);
    }
    virtual ~Server();

    std::function<TaskQueue *()> new_task_queue;           // +0x04
    std::atomic<int> svr_sock_{-1};                        // +0x14
    size_t keep_alive_max_count_ = 5;                      // +0x18
    time_t keep_alive_timeout_ = 5;                        // +0x1c
    time_t read_timeout_sec_ = 5;                          // +0x20
    time_t read_timeout_usec_ = 0;                         // +0x24
    time_t write_timeout_sec_ = 5;                         // +0x28
    time_t write_timeout_usec_ = 0;                        // +0x2c
    time_t idle_interval_sec_ = 0;                         // +0x30
    time_t idle_interval_usec_ = 0;                        // +0x34
    size_t payload_max_length_ = std::numeric_limits<size_t>::max(); // +0x38
    std::atomic<bool> is_running_{false};                  // +0x3c
    std::atomic<bool> is_decommissioned_{false};           // +0x3d
    std::vector<MountPointEntry> base_dirs_;               // +0x40
    std::map<std::string, std::string> file_extension_and_mimetype_map_; // +0x4c
    std::string default_file_mimetype_ = "application/octet-stream"; // +0x64
    std::function<void()> fn_68_;                          // +0x68 (r4+0x70, _M_manager at +0x78)
    std::vector<int> v78_;                                 // +0x78 (r4+0x80)
    std::vector<int> v84_;                                 // +0x84
    std::vector<int> v90_;                                 // +0x90
    std::vector<int> v9c_;                                 // +0x9c
    std::vector<int> va8_;                                 // +0xa8
    std::vector<int> vb4_;                                 // +0xb4
    std::vector<int> vc0_;                                 // +0xc0
    std::vector<int> vcc_;                                 // +0xcc
    std::vector<int> vd8_;                                 // +0xd8
    std::vector<int> ve4_;                                 // +0xe4
    std::function<void()> fn_f0_;
    std::function<void()> fn_100_;
    std::function<void()> fn_110_;
    std::function<void()> fn_120_;
    std::function<void()> fn_130_;
    std::function<void()> fn_140_;
    int socket_flags_ = 0;
    bool tcp_nodelay_ = false;
    SocketOptions socket_options_ = default_socket_options;
    Headers default_headers_;
    HeaderWriter header_writer_ = detail::write_headers;
};

} // namespace httplib

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
};
} // namespace ffsdk

class Config {
public:
    std::string getPrinterSerialNumber();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();
QString getEtcMacAddress();

class SerialObject {
public:
    static SerialObject *getInstance(const QString &name, int baud);
};

class OrcaServer : public QObject {
    Q_OBJECT
public:
    httplib::Server m_server;         // +0x08..+0x198
    QString m_str1;                   // +0x198
    QString m_str2;                   // +0x19c
    bool m_b1a0;                      // +0x1a0
    bool m_lanMode;                   // +0x1a1
    int m_w1a4;                       // +0x1a4
    SerialObject *m_serial;           // +0x1a8
    std::string m_serialNum;          // +0x1ac
    std::string m_fwVersion;          // +0x1b0
    std::string m_macAddr;            // +0x1b4
    ffsdk::Mutex m_mutex1;            // +0x1b8
    ffsdk::Mutex m_mutex2;            // +0x1d0
    ffsdk::Mutex m_mutex3;            // +0x1e8
    ffsdk::Mutex m_mutex4;            // +0x200
    int m_downloadProgress;           // +0x218
    ffsdk::Mutex m_progressMutex;     // +0x21c

    OrcaServer();
};

static_assert(offsetof(OrcaServer, m_str1) == 0x198, "m_str1");
static_assert(offsetof(OrcaServer, m_serial) == 0x1a8, "m_serial");
static_assert(offsetof(OrcaServer, m_serialNum) == 0x1ac, "m_serialNum");
static_assert(offsetof(OrcaServer, m_mutex1) == 0x1b8, "m_mutex1");
static_assert(offsetof(OrcaServer, m_progressMutex) == 0x21c, "m_progressMutex");

// ADDRESS: FIRMWAREEXE 0x001e8484
// SYMBOL: _ZN10OrcaServerC1Ev
OrcaServer::OrcaServer()
    : QObject(0)
{
    m_serial = SerialObject::getInstance(QString(""), 202);
    m_str2 = "";
    m_b1a0 = false;
    m_w1a4 = 0;
    m_lanMode = false;
    m_serialNum = getConfigFile()->configFile()->getPrinterSerialNumber();
    m_fwVersion = QString("5.2.0 20261110").section(QString(" "), 0, 0).toStdString();
    m_macAddr = getEtcMacAddress().toStdString();
    connect(this, SIGNAL(emitLightControl(std::string)), this, SLOT(doLightControl(std::string)));
    connect(this, SIGNAL(emitCalibration(std::string,std::string)), this, SLOT(doCalibration(std::string,std::string)));
    connect(this, SIGNAL(emitReName(std::string)), this, SLOT(doReName(std::string)));
    connect(this, SIGNAL(emitCircleFanControl(std::string,std::string)), this, SLOT(doCircleFanControl(std::string,std::string)));
    connect(this, SIGNAL(emitTemperatureControl(int,int,int,int)), this, SLOT(doTemperatureControl(int,int,int,int)));
    connect(this, SIGNAL(emitPrintAction(std::string,std::string)), this, SLOT(doPrintAction(std::string,std::string)));
    connect(this, SIGNAL(emitPrintSetControl(float,int,int,int)), this, SLOT(doPrintSetControl(float,int,int,int)));
    connect(this, SIGNAL(emitCameraControl(std::string)), this, SLOT(doCameraControl(std::string)));
    connect(this, SIGNAL(emitPowerOff(std::string,int)), this, SLOT(doPowerOff(std::string,int)));
    connect(this, SIGNAL(emitChangeUserInfo(std::string,std::string)), this, SLOT(doChangeUserInfo(std::string,std::string)));
    connect(this, SIGNAL(emitStateControl(std::string)), this, SLOT(doStateControl(std::string)));
}
