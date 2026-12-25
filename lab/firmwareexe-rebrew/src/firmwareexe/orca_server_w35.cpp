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
#include <vector>
#include <functional>

#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_orca_server_w35_rodata_anchor() { return __func__; }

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

struct MultipartFormData {
    std::string name;
    std::string content;
    std::string filename;
    std::string content_type;
};

typedef std::vector<MultipartFormData> MultipartFormDataItems;
typedef std::function<bool(const MultipartFormData &)> ContentReceiverWithMultipart;

struct ContentReader {
    void operator()(const std::function<bool(const MultipartFormData &)> &header,
                    const std::function<bool(const char *data, size_t data_length)> &content) const;
};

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
#line 230 "src/firmwareexe/orca_server_w35.cpp"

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

    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    virtual ~OrcaServer();

    void sig_printStateClear(std::string _t1);
    void sig_printAction(std::string _t1);
    void sig_notifyWanBind();
    void sig_cloudDownloadProgressShow(QString fileName, QString msg, bool show);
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
    void request_upload_gcode(const httplib::Request &req, httplib::Response &res, const httplib::ContentReader &content_reader);
    std::string getStatusString();
};

// UNPROMOTED: FIRMWAREEXE 0x001e82d8
// UNPROMOTED_SYMBOL: _ZN10OrcaServer15getStatusStringEv
std::string OrcaServer::getStatusString() {
    if (ErrorDialog::instErrorDialog != NULL) {
        return "error";
    }
    std::string status;
    switch (MainWindow::instMainWindow->getMainMachineStatus()) {
    case 5:
    case 7:
        status = "printing";
        break;
    case 0:
    case 11:
    case 12:
        status = "ready";
        break;
    default:
        status = "ready";
        break;
    case 6:
        status = "heating";
        break;
    case 16:
        status = "sending";
        break;
    case 8:
        status = "error";
        break;
    case 9:
        status = "cancel";
        break;
    case 10:
        status = "calibrate_doing";
        break;
    case 13:
        status = "completed";
        break;
    case 3:
        status = "pausing";
        break;
    case 4:
        status = "canceling";
        break;
    case 2:
        status = "pause";
        break;
    case 14:
        status = "downloading";
        break;
    case 15:
        status = "cloud_slicing";
        break;
    case 17:
        status = "unzipping";
        break;
    case 1:
        status = "busy";
        break;
    }
    return status;
}

// UNPROMOTED: FIRMWAREEXE 0x001ea1cc
// UNPROMOTED_SYMBOL: _ZN10OrcaServer18request_check_codeERKN7httplib7RequestERNS0_8ResponseE
void OrcaServer::request_check_code(const httplib::Request &req, httplib::Response &res) {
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

// UNPROMOTED: FIRMWAREEXE 0x001ee96c
// UNPROMOTED_SYMBOL: _ZN10OrcaServer21request_notifyWanBindERKN7httplib7RequestERNS0_8ResponseE
void OrcaServer::request_notifyWanBind(const httplib::Request &req, httplib::Response &res) {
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

// ADDRESS: FIRMWAREEXE 0x001ec940
// SYMBOL: _ZNSt17_Function_handlerIFbRKN7httplib17MultipartFormDataEEZN10OrcaServer20request_upload_gcodeERKNS0_7RequestERNS0_8ResponseERKNS0_13ContentReaderEEUlS3_E_E9_M_invokeERKSt9_Any_dataS3_
void OrcaServer::request_upload_gcode(const httplib::Request &req, httplib::Response &res, const httplib::ContentReader &content_reader) {
    bool isSkip = false;
    httplib::MultipartFormDataItems files;
    QString fileName;
    QString name;
    QString filePath;
    QFile fileObj;
    (void)req;
    (void)res;
    content_reader(
        [&](const httplib::MultipartFormData &file) {
            if (isSkip) {
                return true;
            }
            files.push_back(file);
            fileName = QString().fromStdString(file.filename);
            name = QString().fromStdString(file.name);
            qDebug() << __FUNCTION__ << "upload filename: " << fileName << " name:" << name;
            qDebug() << __FUNCTION__ << "upload actual filename: " << QFileInfo(fileName).fileName();
            if (name == "gcodeFile") {
                sig_cloudDownloadProgressShow(QFileInfo(fileName).fileName(), tr("Cloud tasks downloading..."), true);
                filePath = QString("/data/") + QFileInfo(fileName).fileName();
                fileObj.setFileName(filePath);
                if (fileObj.exists()) {
                    fileObj.remove();
                    sync();
                }
                fileObj.open(QIODevice::WriteOnly | QIODevice::Truncate);
            }
            return true;
        },
        [&](const char *data, size_t data_length) {
            (void)data;
            (void)data_length;
            return true;
        });
}
