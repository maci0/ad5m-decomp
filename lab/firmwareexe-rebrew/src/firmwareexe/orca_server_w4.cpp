#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
#include <assert.h>
#include <sys/socket.h>
#include <sys/vfs.h>
#include <atomic>
#include <map>
#include <string>

#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QDebug>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_orca_server_w4_rodata_anchor() { return __func__; }

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
} // namespace ffsdk

enum APIType { APIType_0 = 0 };

class Config {
public:
    void setPowerStatus(bool on);
    void setPowerDelayTime(int time);
    std::string getLanModeCode();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class SerialObject : public QObject {
public:
    static SerialObject *getInstance();
    QString sendGcodeCmd(QString cmd, bool wait, APIType type, bool a, bool b);
    void setPlatformHeat(int temp);
    void setNozzleHeat(int temp);
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setOpenLed(bool open);
    int getMainMachineStatus();
    void doMainFlashMachineInfo();
};

class ErrorDialog {
public:
    static ErrorDialog *instErrorDialog;
};

class Print {
public:
    static Print *instPrint;
    void mainDoPrintSetControl(float zoffset, int speed, int chamber, int coolling);
};

namespace Json {
enum ValueType {
    nullValue = 0,
    intValue,
    uintValue,
    realValue,
    stringValue,
    booleanValue,
    arrayValue,
    objectValue
};

class Value {
public:
    struct ObjectValues;
    struct CommentInfo {
        char *comment_;
        CommentInfo();
        ~CommentInfo();
    };
    union {
        int64_t int_;
        uint64_t uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_;
    } value_;
    struct {
        unsigned int value_type_ : 8;
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_;
    ptrdiff_t start_;
    ptrdiff_t limit_;

    Value(ValueType type = nullValue);
    Value(int value);
    Value(unsigned int value);
    Value(double value);
    Value(bool value);
    Value(const char *value);
    Value(const std::string &value);
    Value(const Value &other);
    ~Value();

    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    Value &operator[](int index);
    bool isMember(const char *key) const;
    bool isObject() const;
    bool isArray() const;
    bool isString() const;
    bool isInt() const;
    bool isBool() const;
    bool isDouble() const;
    unsigned int size() const;
    int asInt() const;
    unsigned int asUInt() const;
    bool asBool() const;
    double asDouble() const;
    std::string asString() const;
};

class Writer {
public:
    virtual ~Writer() = 0;
    virtual std::string write(const Value &value) = 0;
};

class FastWriter : public Writer {
public:
    std::string document_;
    bool yamlCompatibilityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
    FastWriter();
    virtual ~FastWriter() {}
    std::string write(const Value &root);
};

class Reader {
public:
    Reader();
    ~Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);
    bool good() const;
private:
    uint8_t pad_[0x74];
};
} // namespace Json

namespace httplib {
namespace detail {
struct ci {
    bool operator()(const std::string &s1, const std::string &s2) const;
};
} // namespace detail

typedef std::multimap<std::string, std::string, detail::ci> Headers;

struct Request {
    std::string method;   // +0x00
    std::string path;     // +0x04
    Headers headers;      // +0x08 (24B on ARM32 -> +0x20)
    std::string body;     // +0x20

    inline std::string get_header_value(const std::string &key) const {
        auto rng = headers.equal_range(key);
        const char *val = (rng.first != rng.second) ? rng.first->second.c_str() : "";
        return std::string(val);
    }
};

struct Response {
    void set_content(const char *s, size_t n, const std::string &content_type);
    inline void set_content(const std::string &s, const std::string &content_type) {
        set_content(s.data(), s.size(), content_type);
    }
};

class Server {
public:
    uint8_t pad_00[0x14];
    std::atomic<int> svr_sock_;      // +0x14 (OrcaServer +0x1c)
    uint8_t pad_18[0x24];
    std::atomic<bool> is_running_;   // +0x3c (OrcaServer +0x44)
    uint8_t pad_3d[0x153];           // total 0x190

    Server();
    ~Server();

    inline void stop() {
        if (is_running_) {
#line 5762 "../source/httplib/httplib.h"
            assert(svr_sock_ != (-1));
            std::atomic<int> sock(svr_sock_.exchange(-1));
            shutdown(sock, SHUT_RDWR);
            close(sock);
        }
    }
};
} // namespace httplib
#line 194 "src/firmwareexe/orca_server_w4.cpp"

class OrcaServer : public QObject {
public:
    httplib::Server m_httpServer;       // +0x08..0x198
    QString m_ipAddress;                // +0x198
    QString m_qs_19c;                   // +0x19c
    bool m_bool_1a0;                    // +0x1a0
    bool m_isLanMode;                   // +0x1a1
    uint8_t pad_1a2[2];                 // +0x1a2..0x1a4
    pthread_t m_threadId;               // +0x1a4
    SerialObject *m_serial;             // +0x1a8
    std::string m_printerSerialNumber;  // +0x1ac
    std::string m_str_1b0;              // +0x1b0
    std::string m_etcMacAddress;        // +0x1b4
    ffsdk::Mutex m_mutex_1b8;           // +0x1b8
    ffsdk::Mutex m_mutex_1d0;           // +0x1d0
    ffsdk::Mutex m_mutex_1e8;           // +0x1e8
    ffsdk::Mutex m_mutex_200;           // +0x200
    int m_downloadProgress;             // +0x218
    ffsdk::Mutex m_progressMutex;       // +0x21c

    virtual ~OrcaServer();

    void sig_printStateClear(std::string _t1);
    void sig_printAction(std::string _t1);
    void sig_notifyWanBind();
    void doOrcaServer();
    void doLightControl(std::string status);
    void setLanMode(bool lan);
    void stopServer();
    void startOrcaServer();
    void initIPAddress(QString ip);
    void doTemperatureControl(int bed, int right, int left, int chamber);
    void doPrintSetControl(float zoffset, int speed, int chamber, int coolling);
    void doPrintAction(std::string id, std::string action);
    void doPowerOff(std::string off, int timeout);
    void doStateControl(std::string state);
    void doCameraControl(std::string action);
    void doChangeUserInfo(std::string name, std::string avatar);
    float getDiskFree();
    bool check_sn_access(const httplib::Request &req, httplib::Response &res, std::string &errMsg, bool flag);
    void request_check_code(const httplib::Request &req, httplib::Response &res);
    void request_product(const httplib::Request &req, httplib::Response &res);
    void request_notifyWanBind(const httplib::Request &req, httplib::Response &res);
};

void *orcaListenThread(void *arg);

// ADDRESS: FIRMWAREEXE 0x001e7fdc
// SYMBOL: _ZN10OrcaServer14doLightControlESs
void OrcaServer::doLightControl(std::string status)
{
    if (status.compare("open") == 0) {
        MainWindow::instMainWindow->setOpenLed(true);
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=1", true, APIType_0, false, false);
    } else if (status.compare("close") == 0) {
        MainWindow::instMainWindow->setOpenLed(false);
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=0", true, APIType_0, false, false);
    }
}

// ADDRESS: FIRMWAREEXE 0x001e8b38
// SYMBOL: _ZN10OrcaServerD2Ev
OrcaServer::~OrcaServer()
{
    qCritical() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
}

// ADDRESS: FIRMWAREEXE 0x001e8c88
// SYMBOL: _ZN10OrcaServer10setLanModeEb
void OrcaServer::setLanMode(bool lan)
{
    m_isLanMode = lan;
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << " m_isLanMode: " << m_isLanMode;
}

// ADDRESS: FIRMWAREEXE 0x001e8d54
// SYMBOL: _ZN10OrcaServer10stopServerEv
void OrcaServer::stopServer()
{
    if (m_threadId != 0) {
        pthread_cancel(m_threadId);
        pthread_join(m_threadId, NULL);
        qCritical() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "...stopServer thread....";
        m_threadId = 0;
    }
    m_isLanMode = false;
    usleep(100000);
    m_httpServer.stop();
}

// ADDRESS: FIRMWAREEXE 0x001e8e88
// SYMBOL: _ZN10OrcaServer15startOrcaServerEv
void OrcaServer::startOrcaServer()
{
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    if (pthread_create(&m_threadId, &attr, orcaListenThread, this) != 0) {
        qCritical() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "create pthread error";
        pthread_attr_destroy(&attr);
        return;
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(m_threadId);
}

// ADDRESS: FIRMWAREEXE 0x001e9944
// SYMBOL: _Z16orcaListenThreadPv
void *orcaListenThread(void *arg)
{
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
    ((OrcaServer *)arg)->doOrcaServer();
    return NULL;
}

// ADDRESS: FIRMWAREEXE 0x001e99cc
// SYMBOL: _ZN10OrcaServer13initIPAddressE7QString
void OrcaServer::initIPAddress(QString ip)
{
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << ip;
    m_ipAddress = ip;
}

// Unanchored TU context (0x001e9a7c; near-match, kept for _M_dispose/FastWriter inline-budget parity)
bool OrcaServer::check_sn_access(const httplib::Request &req, httplib::Response &res, std::string &errMsg, bool isHeader)
{
    std::string body = "";
    if (isHeader) {
        body = req.get_header_value("jsonData");
    } else {
        body = req.body;
    }
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "req: " << QString().fromStdString(body);
    Json::Reader reader;
    Json::Value root;
    Json::Value out;
    std::string sn;
    std::string checkCode;
    if (QString().fromStdString(body).indexOf("page not found") != -1 || body.empty()) {
        out["code"] = -1;
        out["message"] = "Parameters is error";
        return false;
    }
    if (reader.parse(body, root)) {
        bool ret = false;
        if (root.isMember("serialNumber") && root.isMember("checkCode")) {
            if (root["serialNumber"].isString()) {
                sn = root["serialNumber"].asString();
            }
            if (root["checkCode"].isString()) {
                checkCode = root["checkCode"].asString();
            }
            std::string lanCode = getConfigFile()->configFile()->getLanModeCode();
            if (sn != m_printerSerialNumber) {
                out["code"] = 1;
                out["message"] = "SN is different";
                ret = false;
            } else if (checkCode != lanCode) {
                out["code"] = 1;
                out["message"] = "Access code is different";
                ret = false;
            } else {
                out["code"] = 0;
                out["message"] = "Success";
                ret = true;
            }
        } else {
            out["code"] = -1;
            out["message"] = "Parameters is error";
            ret = false;
        }
        Json::FastWriter writer;
        errMsg = writer.write(out);
        return ret;
    } else {
        out["code"] = -1;
        out["message"] = "Parameters is error";
        qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "parse json error ";
        return false;
    }
}

// Unanchored TU context (0x001ea1cc; near-match, kept for _M_dispose/FastWriter inline-budget parity)
void OrcaServer::request_check_code(const httplib::Request &req, httplib::Response &res)
{
    qDebug() << __FUNCTION__ << QString().fromStdString(req.body);
    std::string body = req.body;
    if (QString().fromStdString(body).indexOf("page not found") != -1 || body.empty()) {
        return;
    }
    Json::Reader reader;
    Json::Value root;
    std::string sn;
    std::string checkCode;
    if (!reader.parse(body, root)) {
        return;
    }
    Json::Value out;
    if (root.isMember("serialNumber") && root.isMember("checkCode")) {
        if (root["serialNumber"].isString()) {
            sn = root["serialNumber"].asString();
        }
        if (root["checkCode"].isString()) {
            checkCode = root["checkCode"].asString();
        }
        std::string lanCode = getConfigFile()->configFile()->getLanModeCode();
        if (lanCode == checkCode) {
            out["code"] = 0;
            out["message"] = "Success";
        } else if (sn != m_printerSerialNumber) {
            out["code"] = 1;
            out["message"] = "SN is different";
        } else if (checkCode != lanCode) {
            out["code"] = 1;
            out["message"] = "Access code is different";
        }
    } else {
        out["code"] = -1;
        out["message"] = "Parameters is different";
    }
    Json::FastWriter writer;
    std::string str = writer.write(out);
    res.set_content(str, "appliation/json");
}

// ADDRESS: FIRMWAREEXE 0x001eb7f0
// SYMBOL: _ZN10OrcaServer20doTemperatureControlEiiii
void OrcaServer::doTemperatureControl(int bed, int right, int left, int chamber)
{
    qDebug() << __FUNCTION__ << "bed: " << bed;
    qDebug() << __FUNCTION__ << "right: " << right;
    qDebug() << __FUNCTION__ << "left: " << left;
    qDebug() << __FUNCTION__ << "chamber: " << chamber;
    if (bed >= 0) {
        m_serial->setPlatformHeat(bed);
    }
    if (right >= 0) {
        m_serial->setNozzleHeat(right);
    }
}

// ADDRESS: FIRMWAREEXE 0x001eba04
// SYMBOL: _ZN10OrcaServer17doPrintSetControlEfiii
void OrcaServer::doPrintSetControl(float zoffset, int speed, int chamber, int coolling)
{
    qDebug() << __FUNCTION__ << "offset: " << zoffset;
    qDebug() << __FUNCTION__ << "speed: " << speed;
    qDebug() << __FUNCTION__ << "chamber: " << chamber;
    qDebug() << __FUNCTION__ << "cooling: " << coolling;
    if (Print::instPrint != NULL) {
        Print::instPrint->mainDoPrintSetControl(zoffset, speed, chamber, coolling);
    }
}

// ADDRESS: FIRMWAREEXE 0x001ebc14
// SYMBOL: _ZN10OrcaServer13doPrintActionESsSs
void OrcaServer::doPrintAction(std::string id, std::string action)
{
    qDebug() << __FUNCTION__ << " id: " << QString().fromStdString(id);
    qDebug() << __FUNCTION__ << " action: " << QString().fromStdString(action);
    sig_printAction(action);
}

// Unanchored TU context (0x001ebdf4; near-match, kept for _M_dispose/FastWriter inline-budget parity)
void OrcaServer::doPowerOff(std::string off, int timeout)
{
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "cmd: " << QString().fromStdString(off) << "  time: " << timeout;
    if (off.compare("open") == 0) {
        getConfigFile()->configFile()->setPowerStatus(true);
        getConfigFile()->configFile()->setPowerDelayTime(timeout);
    } else if (off.compare("close") == 0) {
        getConfigFile()->configFile()->setPowerStatus(false);
    }
    MainWindow::instMainWindow->doMainFlashMachineInfo();
}

// ADDRESS: FIRMWAREEXE 0x001ebf74
// SYMBOL: _ZN10OrcaServer14doStateControlESs
void OrcaServer::doStateControl(std::string state)
{
    qDebug() << __FUNCTION__ << " action: " << QString().fromStdString(state);
    sig_printStateClear(state);
}

// ADDRESS: FIRMWAREEXE 0x001ec0d4
// SYMBOL: _ZN10OrcaServer15doCameraControlESs
void OrcaServer::doCameraControl(std::string action)
{
    qDebug() << __FUNCTION__ << " action: " << QString().fromStdString(action);
    sync();
    system("echo 3 > /proc/sys/vm/drop_caches");
}

// ADDRESS: FIRMWAREEXE 0x001ec1fc
// SYMBOL: _ZN10OrcaServer16doChangeUserInfoESsSs
void OrcaServer::doChangeUserInfo(std::string name, std::string avatar)
{
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "name: " << QString().fromStdString(name);
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "thum: " << QString().fromStdString(avatar);
}

// ADDRESS: FIRMWAREEXE 0x001ec3b0
// SYMBOL: _ZN10OrcaServer15request_productERKN7httplib7RequestERNS0_8ResponseE
void OrcaServer::request_product(const httplib::Request &req, httplib::Response &res)
{
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
    std::string errMsg;
    if (!check_sn_access(req, res, errMsg, false)) {
        res.set_content(errMsg, "appliation/json");
        return;
    }
    std::string body = req.body;
    Json::Reader reader;
    Json::Value root;
    if (!reader.parse(body, root)) {
        return;
    }
    Json::Value out;
    Json::Value product;
    if (root.isMember("serialNumber") && root["serialNumber"].isString() &&
        root.isMember("checkCode") && root["checkCode"].isString()) {
        product["nozzleTempCtrlState"] = 1;
        product["chamberTempCtrlState"] = 0;
        product["platformTempCtrlState"] = 1;
        product["lightCtrlState"] = 1;
        product["internalFanCtrlState"] = 1;
        product["externalFanCtrlState"] = 1;
        out["code"] = 0;
        out["message"] = "Success";
        out["product"] = product;
    }
    Json::FastWriter writer;
    std::string str = writer.write(out);
    res.set_content(str, "appliation/json");
    qDebug() << __FUNCTION__ << "data: " << QString().fromStdString(str);
}

// ADDRESS: FIRMWAREEXE 0x001ed888
// SYMBOL: _ZN10OrcaServer11getDiskFreeEv
float OrcaServer::getDiskFree()
{
    struct statfs diskInfo;
    if (statfs("/data", &diskInfo) < 0) {
        qDebug() << "check space failed";
    }
    return (float)((long long)diskInfo.f_bavail * (long long)diskInfo.f_bsize) / (1024.0f * 1024.0f * 1024.0f);
}

// Unanchored TU context (0x001ee96c; near-match, kept for _M_dispose/FastWriter inline-budget parity)
void OrcaServer::request_notifyWanBind(const httplib::Request &req, httplib::Response &res)
{
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << QString().fromStdString(req.body);
    std::string body = req.body;
    if (QString().fromStdString(body).indexOf("page not found") != -1 || body.empty()) {
        return;
    }
    Json::Reader reader;
    Json::Value root;
    std::string sn;
    if (!reader.parse(body, root)) {
        return;
    }
    Json::Value out;
    if (root.isMember("serialNumber")) {
        if (root["serialNumber"].isString()) {
            sn = root["serialNumber"].asString();
        }
        if (sn == m_printerSerialNumber) {
            out["code"] = 0;
            out["message"] = "Success";
            sig_notifyWanBind();
        } else {
            out["code"] = -1;
            out["message"] = "SN is different";
        }
    } else {
        out["code"] = -1;
        out["message"] = "SN is different";
    }
    Json::FastWriter writer;
    std::string str = writer.write(out);
    res.set_content(str, "appliation/json");
}

