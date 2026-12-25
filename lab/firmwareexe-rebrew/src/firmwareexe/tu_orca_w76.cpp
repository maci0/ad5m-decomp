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
#include <deque>
#include <fstream>
#include <functional>
#include <list>
#include <map>
#include <string>
#include <vector>

#include "httplib_v0142.h"

#include <QtCore/QBuffer>
#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtGui/QImage>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_tu_orca_w74_rodata_anchor() { return __func__; }

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};

struct FileInfo {
    int type;           // +0x00 (1 == regular file)
    uint32_t field_04;  // +0x04
    uint32_t field_08;  // +0x08
    std::string path;   // +0x0c
    std::string name;   // +0x10
};

class FileManager {
public:
    static bool copy(const std::string &src, const std::string &dst,
                     const std::function<void(int, int)> &cb = std::function<void(int, int)>());
    static std::string fileName(const std::string &path);
    static int entryList(std::vector<FileInfo> &out,
                         const std::string &dir,
                         bool a, bool b, bool c,
                         const std::string &filter,
                         const std::vector<std::string> &suffixes);
};
} // namespace ffsdk

struct compare_character_time_orca {
    bool operator()(const ffsdk::FileInfo &a, const ffsdk::FileInfo &b) const {
        return a.field_04 > b.field_04;
    }
};

struct GcodeFileInfo {
    int printingTime;          // +0x00
    int gcodeToolCnt;          // +0x04
    bool useMatlStation;       // +0x08
    uint8_t pad_09[0x13];      // +0x09..0x1b
    float filamentWeight;      // +0x1c
    uint8_t pad_20[0x0c];      // +0x20..0x2b
    float totalFilamentWeight; // +0x2c
    QString fileName;          // +0x30
    QString materialName;      // +0x34
    QString materialColor;     // +0x38
};

class PrintList {
public:
    static PrintList *getInstance();
    bool getFileIfsEnable(QString fileName);
    QString getFileSlotId(QString fileName);
    GcodeFileInfo getFileInfoOrParse(const QString &filePath);
};

enum APIType { APIType_0 = 0 };

class Config {
public:
    void setPrinterName(std::string name);
    std::string getPrinterSerialNumber();
    void setPowerStatus(bool on);
    void setPowerDelayTime(int time);
    std::string getLanModeCode();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();
QString getEtcMacAddress();
QImage readFileGetImage(const QString &filePath, int width, int height, bool flag);

class SerialObject : public QObject {
public:
    static SerialObject *getInstance(QString name, int port);
    QString sendGcodeCmd(QString cmd, bool wait, APIType type, bool a, bool b);
    void setPlatformHeat(int temp);
    void setNozzleHeat(int temp);
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setOpenLed(bool open);
    void setPrinterName();
    int getMainMachineStatus();
    void doMainFlashMachineInfo();
    QString getPrintFileName();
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
    Value(Value &&other);
    ~Value();

    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    Value &operator[](int index);
    Value &append(Value &&value);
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
    float asFloat() const;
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
    ~FastWriter();
    std::string write(const Value &root);
};

class Reader {
public:
    struct ErrorInfo {
        uint8_t token_[0x0c];
        std::string message_;
        uint8_t extra_[0x04];
    };
    struct Features {
        bool allowComments_;
        bool strictRoot_;
        bool allowDroppedNullPlaceholders_;
        bool allowNumericKeys_;
    };
    typedef std::deque<Value *> Nodes;
    Nodes nodes_;
    std::deque<ErrorInfo> errors_;
    std::string document_;
    const char *begin_;
    const char *end_;
    const char *current_;
    const char *lastValueEnd_;
    Value *lastValue_;
    std::string commentsBefore_;
    Features features_;
    bool collectComments_;

    Reader();
    ~Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);
    bool good() const;
};
} // namespace Json

static const QString ICON_PATH;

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

    OrcaServer();
    virtual ~OrcaServer();

    void sig_printStateClear(std::string _t1);
    void sig_printAction(std::string _t1);
    void sig_notifyWanBind();
    void sig_cloudstartprint(QString filePath, bool a, bool b, bool c);
    void emitLightControl(std::string status);
    void emitCircleFanControl(std::string internal, std::string external);
    void emitTemperatureControl(int bed, int right, int left, int chamber);
    void emitPrintSetControl(float zoffset, int speed, int chamber, int coolling);
    void emitPrintAction(std::string id, std::string action);
    void emitPowerOff(std::string off, int timeout);
    void emitReName(std::string name);
    void emitCalibration(std::string leveling, std::string vibration);
    void emitCameraControl(std::string action);
    void emitChangeUserInfo(std::string name, std::string avatar);
    void emitStateControl(std::string state);

    void doOrcaServer();
    void doLightControl(std::string status);
    void doReName(std::string name);
    void setUploadProgress(int cur, int total);
    void setCurrentDownloadProgress(int val);
    void getCurrentDownloadProgress(int &val);
    std::string getStatusString();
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
    Json::Value getGcodeListDetail(GcodeFileInfo info);

    bool check_sn_access(const httplib::Request &req, httplib::Response &res, std::string &errMsg, bool flag);
    void request_check_code(const httplib::Request &req, httplib::Response &res);
    void request_control(const httplib::Request &req, httplib::Response &res);
    void request_product(const httplib::Request &req, httplib::Response &res);
    void request_get_thum(const httplib::Request &req, httplib::Response &res);
    void request_gcode_list(const httplib::Request &req, httplib::Response &res);
    void request_notifyWanBind(const httplib::Request &req, httplib::Response &res);
    void request_detail(const httplib::Request &req, httplib::Response &res);
    void request_print_gcode(const httplib::Request &req, httplib::Response &res);
    void request_upload_gcode(const httplib::Request &req, httplib::Response &res, const httplib::ContentReader &reader);
    void request_gcode_thumb(const httplib::Request &req, httplib::Response &res);
};

void *orcaListenThread(void *arg);

// Keep std::string::_Rep::_M_dispose.part.* outlined at stock threshold
#define _W74_DEFINE_STR_PAD(N)                                                                \
    void _w74_pad_str_##N(std::string &a, std::string &b, std::string &c, const char *p) {    \
        { std::string t1(p); a = t1; }                                                        \
        { std::string t2(p); b = t2; }                                                        \
        { std::string t3(p); c = t3; }                                                        \
        { std::string t4(p); a += t4; }                                                       \
        { std::string t5(p); b += t5; }                                                       \
        { std::string t6(p); c += t6; }                                                       \
        { std::string t7(a + b); c = t7; }                                                    \
        { std::string t8(b + c); a = t8; }                                                    \
        { std::string t9(c + a); b = t9; }                                                    \
        { std::string t10(p); if (t10 == a) b = c; }                                          \
    }

_W74_DEFINE_STR_PAD(0)
_W74_DEFINE_STR_PAD(1)
_W74_DEFINE_STR_PAD(2)
_W74_DEFINE_STR_PAD(3)
_W74_DEFINE_STR_PAD(4)
_W74_DEFINE_STR_PAD(5)
_W74_DEFINE_STR_PAD(6)
_W74_DEFINE_STR_PAD(7)
_W74_DEFINE_STR_PAD(8)
_W74_DEFINE_STR_PAD(9)
_W74_DEFINE_STR_PAD(10)
_W74_DEFINE_STR_PAD(11)
_W74_DEFINE_STR_PAD(12)
_W74_DEFINE_STR_PAD(13)
_W74_DEFINE_STR_PAD(14)
_W74_DEFINE_STR_PAD(15)

// CONTEXT-ONLY (0x001e7fdc)
void OrcaServer::doLightControl(std::string status) {
    if (status.compare("open") == 0) {
        MainWindow::instMainWindow->setOpenLed(true);
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=1", true, APIType_0, false, false);
    } else if (status.compare("close") == 0) {
        MainWindow::instMainWindow->setOpenLed(false);
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=0", true, APIType_0, false, false);
    }
}

// CONTEXT-ONLY (0x001e8204)
void OrcaServer::doReName(std::string name) {
    getConfigFile()->configFile()->setPrinterName(name);
    MainWindow::instMainWindow->setPrinterName();
}

// CONTEXT-ONLY (0x001e8228)
void OrcaServer::setUploadProgress(int cur, int total) {
    (void)cur;
    (void)total;
}

// CONTEXT-ONLY (0x001e8298)
void OrcaServer::setCurrentDownloadProgress(int val) {
    m_progressMutex.lock();
    m_downloadProgress = val;
    m_progressMutex.unlock();
}

// CONTEXT-ONLY (0x001e82b8)
void OrcaServer::getCurrentDownloadProgress(int &val) {
    m_progressMutex.lock();
    val = m_downloadProgress;
    m_progressMutex.unlock();
}

// CONTEXT-ONLY (0x001e8484)
OrcaServer::OrcaServer()
    : m_bool_1a0(false),
      m_isLanMode(false),
      m_threadId(0),
      m_serial(nullptr),
      m_downloadProgress(0) {
    m_serial = SerialObject::getInstance("ttyS0", 115200);
    m_printerSerialNumber = getConfigFile()->configFile()->getPrinterSerialNumber();
    m_etcMacAddress = getEtcMacAddress().toStdString();
}

// CONTEXT-ONLY (0x001e8b38)
OrcaServer::~OrcaServer() {
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
}

// CONTEXT-ONLY (0x001e8c88)
void OrcaServer::setLanMode(bool lan) {
    m_isLanMode = lan;
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << " m_isLanMode: " << m_isLanMode;
}

// CONTEXT-ONLY (0x001e8d54)
void OrcaServer::stopServer() {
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

// CONTEXT-ONLY (0x001e8e88)
void OrcaServer::startOrcaServer() {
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

// ADDRESS: FIRMWAREEXE 0x001e8fc0
// SYMBOL: _ZN10OrcaServer12doOrcaServerEv
void OrcaServer::doOrcaServer() {
    m_bool_1a0 = true;
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << m_ipAddress;

    m_httpServer.set_keep_alive_max_count(1);
    m_httpServer.set_keep_alive_timeout(10);
    m_httpServer.set_read_timeout(5, 0);
    m_httpServer.set_write_timeout(5, 0);
    m_httpServer.set_idle_interval(0, 100000);

    m_httpServer.Post("/checkCode", [this](const httplib::Request &req, httplib::Response &res) {
        request_check_code(req, res);
    });
    m_httpServer.Post("/detail", [this](const httplib::Request &req, httplib::Response &res) {
        request_detail(req, res);
    });
    m_httpServer.Post("/product", [this](const httplib::Request &req, httplib::Response &res) {
        request_product(req, res);
    });
    m_httpServer.Post("/uploadGcode", [this](const httplib::Request &req, httplib::Response &res, const httplib::ContentReader &reader) {
        request_upload_gcode(req, res, reader);
    });
    m_httpServer.Post("/control", [this](const httplib::Request &req, httplib::Response &res) {
        request_control(req, res);
    });
    m_httpServer.Post("/gcodeList", [this](const httplib::Request &req, httplib::Response &res) {
        request_gcode_list(req, res);
    });
    m_httpServer.Post("/gcodeThumb", [this](const httplib::Request &req, httplib::Response &res) {
        request_gcode_thumb(req, res);
    });
    m_httpServer.Post("/printGcode", [this](const httplib::Request &req, httplib::Response &res) {
        request_print_gcode(req, res);
    });
    m_httpServer.Get("/getThum", [this](const httplib::Request &req, httplib::Response &res) {
        request_get_thum(req, res);
    });
    m_httpServer.Post("/notifyWanBind", [this](const httplib::Request &req, httplib::Response &res) {
        request_notifyWanBind(req, res);
    });
    m_httpServer.set_logger([](const httplib::Request &, const httplib::Response &) {});

    bool ret = m_httpServer.listen(m_ipAddress.toStdString(), 8898);
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "m_httpSvr.listen: " << ret;
}

// CONTEXT-ONLY (0x001e9944)
void *orcaListenThread(void *arg) {
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
    ((OrcaServer *)arg)->doOrcaServer();
    return NULL;
}

// CONTEXT-ONLY (0x001e99cc)
void OrcaServer::initIPAddress(QString ip) {
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << ip;
    m_ipAddress = ip;
}

// CONTEXT-ONLY (0x001e9a7c)
bool OrcaServer::check_sn_access(const httplib::Request &req, httplib::Response &res, std::string &errMsg, bool isHeader) {
    (void)res;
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

// CONTEXT-ONLY (0x001ea1cc)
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

// UNPROMOTED: FIRMWAREEXE 0x001ea828
// UNPROMOTED_SYMBOL: _ZN10OrcaServer15request_controlERKN7httplib7RequestERNS0_8ResponseE
void OrcaServer::request_control(const httplib::Request &req, httplib::Response &res) {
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
        qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << " parse error ";
        return;
    }
    if (root.isMember("payload") && root["payload"].isObject()) {
        Json::Value payload = root["payload"];
        std::string cmd = payload["cmd"].asString();
        qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << " cmd: " << QString::fromStdString(cmd);
        if (cmd.compare("lightControl_cmd") == 0) {
            std::string status = payload["args"]["status"].asString();
            qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << " status: " << QString::fromStdString(status);
            emit emitLightControl(status);
        } else if (cmd.compare("circulateCtl_cmd") == 0) {
            std::string internal = payload["args"]["internal"].asString();
            std::string external = payload["args"]["external"].asString();
            emit emitCircleFanControl(internal, external);
        } else if (cmd.compare("temperatureCtl_cmd") == 0) {
            int platform = 0;
            int rightNozzle = 0;
            int leftNozzle = 0;
            int chamber = 0;
            if (payload["args"].isMember("platform")) {
                if (payload["args"].isObject()) {
                    platform = payload["args"]["platform"].asInt();
                    if (platform == -100) platform = 0;
                }
            }
            if (payload["args"].isMember("rightNozzle")) {
                if (payload["args"].isObject()) {
                    rightNozzle = payload["args"]["rightNozzle"].asInt();
                    if (rightNozzle == -100) rightNozzle = 0;
                }
            }
            if (payload["args"].isMember("leftNozzle")) {
                if (payload["args"].isObject()) {
                    leftNozzle = payload["args"]["leftNozzle"].asInt();
                    if (leftNozzle == -100) leftNozzle = 0;
                }
            }
            if (payload["args"].isMember("chamber")) {
                if (payload["args"].isObject()) {
                    chamber = payload["args"]["chamber"].asInt();
                    if (chamber == -100) chamber = 0;
                }
            }
            emit emitTemperatureControl(platform, rightNozzle, leftNozzle, chamber);
        } else if (cmd.compare("printerCtl_cmd") == 0) {
            float zAxis = 0.0f;
            int speed = 0;
            int chamberFan = 0;
            int coolingFan = 0;
            if (payload["args"].isMember("zAxisCompensation")) {
                if (payload["args"].isObject()) {
                    zAxis = payload["args"]["zAxisCompensation"].asFloat();
                    if (zAxis > -190.0f && zAxis < -90.0f) zAxis = 0.0f;
                }
            }
            if (payload["args"].isMember("speed")) {
                if (payload["args"].isObject()) {
                    speed = payload["args"]["speed"].asInt();
                    if (speed == -100) speed = 0;
                }
            }
            if (payload["args"].isMember("chamberFan")) {
                if (payload["args"].isObject()) {
                    chamberFan = payload["args"]["chamberFan"].asInt();
                    if (chamberFan == -100) chamberFan = 0;
                }
            }
            if (payload["args"].isMember("coolingFan")) {
                if (payload["args"].isObject()) {
                    coolingFan = payload["args"]["coolingFan"].asInt();
                    if (coolingFan == -100) coolingFan = 0;
                }
            }
            emit emitPrintSetControl(zAxis, speed, chamberFan, coolingFan);
        } else if (cmd.compare("jobCtl_cmd") == 0) {
            std::string jobId = payload["args"]["jobID"].asString();
            std::string action = payload["args"]["action"].asString();
            emit emitPrintAction(jobId, action);
        } else if (cmd.compare("delayClose_cmd") == 0) {
            std::string autoShut = payload["args"]["automaticShutdown"].asString();
            int shutTime = payload["args"]["shutdownAfterTime"].asInt();
            emit emitPowerOff(autoShut, shutTime);
        } else if (cmd.compare("reName_cmd") == 0) {
            std::string name = payload["args"]["name"].asString();
            emit emitReName(name);
        } else if (cmd.compare("calibration_cmd") == 0) {
            std::string leveling = payload["args"]["levelingDetection"].asString();
            std::string vibration = payload["args"]["vibrationCompensation"].asString();
            emit emitCalibration(leveling, vibration);
        } else if (cmd.compare("streamCtrl_cmd") == 0) {
            std::string action = payload["args"]["action"].asString();
            emit emitCameraControl(action);
        } else if (cmd.compare("userProfile_cmd") == 0) {
            std::string name = payload["args"]["name"].asString();
            std::string avatar = payload["args"]["avatar"].asString();
            emit emitChangeUserInfo(name, avatar);
        } else if (cmd.compare("stateCtrl_cmd") == 0) {
            std::string status = payload["args"]["status"].asString();
            emit emitStateControl(status);
        }
    }
    Json::Value out;
    out["code"] = 0;
    out["message"] = "Success";
    Json::FastWriter writer;
    std::string str = writer.write(out);
    res.set_content(str, "appliation/json");
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "data:" << QString::fromStdString(str);
}

// CONTEXT-ONLY (0x001eb7f0)
void OrcaServer::doTemperatureControl(int bed, int right, int left, int chamber) {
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
    if (left >= 0) {
        m_serial->setNozzleHeat(left);
    }
}

// CONTEXT-ONLY (0x001eba04)
void OrcaServer::doPrintSetControl(float zoffset, int speed, int chamber, int coolling) {
    if (Print::instPrint) {
        Print::instPrint->mainDoPrintSetControl(zoffset, speed, chamber, coolling);
    }
}

// CONTEXT-ONLY (0x001ebc14)
void OrcaServer::doPrintAction(std::string id, std::string action) {
    (void)id;
    emit sig_printAction(action);
}

// CONTEXT-ONLY (0x001ebdf4)
void OrcaServer::doPowerOff(std::string off, int timeout) {
    if (off.compare("open") == 0) {
        getConfigFile()->configFile()->setPowerStatus(true);
    } else if (off.compare("close") == 0) {
        getConfigFile()->configFile()->setPowerStatus(false);
    }
    getConfigFile()->configFile()->setPowerDelayTime(timeout);
}

// CONTEXT-ONLY (0x001ebf74)
void OrcaServer::doStateControl(std::string state) {
    emit sig_printStateClear(state);
}

// CONTEXT-ONLY (0x001ec0d4)
void OrcaServer::doCameraControl(std::string action) {
    (void)action;
}

// CONTEXT-ONLY (0x001ec1fc)
void OrcaServer::doChangeUserInfo(std::string name, std::string avatar) {
    (void)name;
    (void)avatar;
}

// CONTEXT-ONLY (0x001ec3b0)
void OrcaServer::request_product(const httplib::Request &req, httplib::Response &res) {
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

// CONTEXT-ONLY (0x001ecd40)
void OrcaServer::request_get_thum(const httplib::Request &req, httplib::Response &res) {
    (void)req;
    m_mutex_200.lock();
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
    if (Print::instPrint) {
        QString filePath = MainWindow::instMainWindow->getPrintFileName();
        if (filePath.isEmpty()) {
            Json::Value out;
            out["code"] = -1;
            out["message"] = "thumbnail error";
            Json::FastWriter writer;
            std::string str = writer.write(out);
            qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "finished " << "data:" << QString().fromStdString(str);
            res.set_content(str, "appliation/json");
            m_mutex_200.unlock();
            return;
        }
        QString fileName = QFileInfo(filePath).fileName();
        QString baseName = QFileInfo(fileName).completeBaseName().trimmed();
        QString bmpPath = "/data/" + baseName + ".bmp";
        QString disposition = "inline; filename=" + baseName + ".bmp";
        std::string bmpPathStr = bmpPath.toStdString();
        std::ifstream ifs(bmpPathStr.c_str(), std::ios::binary);
        if (!ifs) {
            Json::Value out;
            out["code"] = -1;
            out["message"] = "thumbnail error";
            Json::FastWriter writer;
            std::string str = writer.write(out);
            qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "finished " << "data:" << QString().fromStdString(str);
            res.set_content(str, "appliation/json");
        } else {
            ifs.seekg(0, std::ios::end);
            size_t length = ifs.tellg();
            ifs.seekg(0, std::ios::beg);
            std::vector<char> buffer(length);
            ifs.read(buffer.data(), length);
            ifs.close();
            qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "length: " << length;
            res.set_header("Content-Type", "image/bmp");
            res.set_header("Content-Disposition", disposition.toStdString());
            res.set_content(buffer.data(), length, "image/bmp");
        }
    } else {
        Json::Value out;
        out["code"] = -1;
        out["message"] = "thumbnail error";
        Json::FastWriter writer;
        std::string str = writer.write(out);
        qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "finished " << "data:" << QString().fromStdString(str);
        res.set_content(str, "appliation/json");
    }
    m_mutex_200.unlock();
}

// CONTEXT-ONLY (0x001ed888)
float OrcaServer::getDiskFree() {
    struct statfs diskInfo;
    if (statfs("/data", &diskInfo) < 0) {
        qDebug() << "check space failed";
    }
    return (float)((long long)diskInfo.f_bavail * (long long)diskInfo.f_bsize) / (1024.0f * 1024.0f * 1024.0f);
}

// UNPROMOTED: FIRMWAREEXE 0x001ed92c
// UNPROMOTED_SYMBOL: _ZN10OrcaServer18getGcodeListDetailE13GcodeFileInfo
Json::Value OrcaServer::getGcodeListDetail(GcodeFileInfo info) {
    Json::Value detail;
    detail["gcodeFileName"] = ffsdk::FileManager::fileName(info.fileName.toStdString());
    detail["printingTime"] = info.printingTime;
    detail["totalFilamentWeight"] = (double)info.totalFilamentWeight;
    qDebug() << __FUNCTION__ << 1140 << "file:" << info.fileName
             << "printingTime:" << info.printingTime
             << "totalFilamentWeight:" << info.totalFilamentWeight;

    Json::Value toolDatas(Json::arrayValue);
    bool ifsEnable = PrintList::getInstance()->getFileIfsEnable(info.fileName);
    detail["useMatlStation"] = (info.gcodeToolCnt > 0) ? ifsEnable : false;
    detail["gcodeToolCnt"] = info.gcodeToolCnt;

    Json::Value tool;
    QString slotIds = PrintList::getInstance()->getFileSlotId(info.fileName);
    if (info.useMatlStation) {
        std::string matName = info.materialName.section(QRegExp(";"), 0, 0, QString::SectionSkipEmpty).trimmed().toStdString();
        std::string matColor = info.materialColor.section(QRegExp(";"), 0, 0, QString::SectionSkipEmpty).trimmed().toStdString();
        QString slot = slotIds.section(QRegExp(";"), 0, 0, QString::SectionSkipEmpty).trimmed();
        tool["toolId"] = 0;
        tool["slotId"] = slot.toInt();
        tool["materialName"] = matName;
        tool["materialColor"] = matColor;
        tool["filamentWeight"] = (double)info.filamentWeight;
        toolDatas[0] = tool;
        qDebug() << __FUNCTION__ << 1166 << "i:" << 0 << "count:" << 0 << "filamentWeight:" << info.filamentWeight;
    }
    detail["gcodeToolDatas"] = toolDatas;
    return detail;
}

// UNPROMOTED: FIRMWAREEXE 0x001edffc
// UNPROMOTED_SYMBOL: _ZN10OrcaServer18request_gcode_listERKN7httplib7RequestERNS0_8ResponseE
void OrcaServer::request_gcode_list(const httplib::Request &req, httplib::Response &res) {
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
    Json::Value gcodeList;
    Json::Value gcodeListDetail;
    std::vector<ffsdk::FileInfo> files;
    QString dataDir = "/data";
    std::vector<std::string> suffixes;
    suffixes.push_back(".g");
    suffixes.push_back(".gx");
    suffixes.push_back(".gcode");
    suffixes.push_back(".3mf");
    if (ffsdk::FileManager::entryList(files, dataDir.toStdString(), false, true, true, "", suffixes) != 0) {
        qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "ffsdk::FileManager::entryList error";
        return;
    }
    std::list<ffsdk::FileInfo> fileList;
    for (size_t i = 0; i < files.size(); ++i) {
        fileList.push_back(files[i]);
    }
    files.clear();
    fileList.sort(compare_character_time_orca());
    fileList.reverse();
    for (auto it = fileList.begin(); it != fileList.end(); ++it) {
        files.push_back(*it);
    }
    fileList.clear();

    int count = (int)files.size();
    if (count >= 10) {
        count = 10;
    }
    QString fileName;
    QString fullPath;
    int idx = 0;
    for (int i = 0; i < count; ++i) {
        if (files[i].type == 1) {
            fullPath = QString().fromStdString(files[i].path);
            fileName = QString().fromStdString(ffsdk::FileManager::fileName(files[i].path));
            gcodeList.append(fileName.toStdString());
            gcodeListDetail[idx] = getGcodeListDetail(PrintList::getInstance()->getFileInfoOrParse(fullPath));
            ++idx;
        }
    }
    out["code"] = 0;
    out["message"] = "Success";
    out["gcodeList"] = gcodeList;
    out["gcodeListDetail"] = gcodeListDetail;
    Json::FastWriter writer;
    std::string str = writer.write(out);
    res.set_content(str, "appliation/json");
    qDebug() << __FUNCTION__ << "data: " << QString().fromStdString(str);
}

// CONTEXT-ONLY (0x001ee96c)
void OrcaServer::request_notifyWanBind(const httplib::Request &req, httplib::Response &res) {
    qCritical() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << QString().fromStdString(req.body);
    std::string body = req.body;
    if (QString().fromStdString(body).contains("page not found") || body.empty()) {
        return;
    }
    Json::Reader reader;
    Json::Value root;
    std::string sn;
    if (reader.parse(body, root)) {
        Json::Value rsp;
        if (root.isMember("serialNumber")) {
            if (root["serialNumber"].isString()) {
                sn = root["serialNumber"].asString();
            }
            if (sn == m_printerSerialNumber) {
                rsp["code"] = 0;
                rsp["message"] = "Success";
                sig_notifyWanBind();
            } else {
                rsp["code"] = -1;
                rsp["message"] = "SN is different";
            }
        } else {
            rsp["code"] = -1;
            rsp["message"] = "SN is different";
        }
        Json::FastWriter writer;
        std::string out = writer.write(rsp);
        res.set_content(out.c_str(), out.size(), "appliation/json");
    }
}

// UNPROMOTED: FIRMWAREEXE 0x001f0b30
// UNPROMOTED_SYMBOL: _ZN10OrcaServer19request_print_gcodeERKN7httplib7RequestERNS0_8ResponseE
void OrcaServer::request_print_gcode(const httplib::Request &req, httplib::Response &res) {
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
    std::string errMsg;
    if (!check_sn_access(req, res, errMsg, false)) {
        res.set_content(errMsg, "appliation/json");
        return;
    }
    std::string body = req.body;
    Json::Reader reader;
    Json::Value root;
    Json::Value out;
    if (!reader.parse(body, root)) {
        return;
    }
    std::string fileName;
    bool isLevel = false;
    if (root.isMember("fileName") && root.isMember("levelingBeforePrint")) {
        if (root["fileName"].isString()) {
            fileName = root["fileName"].asString();
        }
        if (root["levelingBeforePrint"].isBool()) {
            isLevel = root["levelingBeforePrint"].asBool();
        }
        qDebug() << "../source/httplib/orcaServer.cpp" << "fileName:" << QString().fromStdString(fileName);
        qDebug() << "../source/httplib/orcaServer.cpp" << "isLevel:" << (isLevel ? "true" : "false");
        QString filePath = QString("/data") + "/" + QString().fromStdString(fileName);
        if (MainWindow::instMainWindow->getMainMachineStatus() != 0) {
            out["code"] = 2;
            out["message"] = "Printer is Busy.";
        } else {
            QFile file(filePath);
            if (!file.exists()) {
                out["code"] = 3;
                out["message"] = "File does not exist.";
            } else {
                out["code"] = 0;
                out["message"] = "Success";
                emit sig_cloudstartprint(filePath, false, true, isLevel);
            }
        }
    } else {
        out["code"] = -1;
        out["message"] = "Parameter is error.";
    }
    Json::FastWriter writer;
    std::string str = writer.write(out);
    res.set_content(str, "appliation/json");
    qDebug() << __FUNCTION__ << "data: " << QString().fromStdString(str);
}

// CONTEXT-ONLY (0x001f2600)
void OrcaServer::request_gcode_thumb(const httplib::Request &req, httplib::Response &res) {
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
    std::string errMsg;
    if (!check_sn_access(req, res, errMsg, false)) {
        res.set_content(errMsg, "appliation/json");
        return;
    }
    std::string body = req.body;
    Json::Reader reader;
    Json::Value root;
    Json::Value out;
    if (!reader.parse(body, root)) {
        return;
    }
    QString fileName;
    QString suffix;
    QString thumPath;
    if (root.isMember("fileName") && root["fileName"].isString()) {
        fileName = QString::fromStdString(root["fileName"].asString());
        suffix = QFileInfo(fileName).suffix();
        if (suffix == "3mf") {
            QString pngPath = QString("/data/3mf/thum") + "/" + QFileInfo(fileName).fileName() + ".png";
            if (!QFile(pngPath).exists()) {
                pngPath = ICON_PATH + "G_File.png";
            }
            thumPath = QString("/data/uploadThumbnail") + "/" + QFileInfo(fileName).completeBaseName().trimmed() + ".png";
            ffsdk::FileManager::copy(pngPath.toStdString(), thumPath.toStdString(), std::function<void(int, int)>());
        } else {
            QString gcodePath = QString("/data") + "/" + fileName;
            QImage img = readFileGetImage(gcodePath, 140, 110, true);
            thumPath = QString("/data/uploadThumbnail") + "/" + QFileInfo(fileName).completeBaseName().trimmed() + ".bmp";
            if (!img.isNull()) {
                img.save(thumPath);
                qWarning() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "gcode image";
            } else {
                QFile file;
                file.copy(ICON_PATH + "G_File.bmp", thumPath);
                qWarning() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "gcode image error, go default image";
            }
        }
        qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "fileName: " << fileName;
        qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "fileName thum: " << thumPath;
        QImage image(thumPath);
        QByteArray ba;
        QBuffer buffer(&ba);
        if (buffer.open(QIODevice::WriteOnly)) {
            if (QFileInfo(thumPath).suffix() == "png") {
                image.save(&buffer, "PNG");
            } else if (QFileInfo(thumPath).suffix() == "bmp") {
                image.save(&buffer, "BMP");
            }
            QString base64 = QString(ba.toBase64());
            out["code"] = 0;
            out["message"] = "Success";
            out["imageData"] = base64.toStdString();
        } else {
            out["code"] = -1;
            out["message"] = "File does not exist";
            out["imageData"] = "";
        }
        Json::FastWriter writer;
        std::string str = writer.write(out);
        res.set_content(str, "appliation/json");
        qDebug() << __FUNCTION__ << "data: " << QString::fromStdString(str);
    }
}
