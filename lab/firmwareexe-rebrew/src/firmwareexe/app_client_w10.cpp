#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/vfs.h>
#include <atomic>
#include <iostream>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QFile>
#include <QtCore/QCryptographicHash>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QTimer>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QWidget>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_app_client_w7_rodata_anchor() { return __func__; }

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2
};

enum APIType {
    APIType_0 = 0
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
    uint8_t data[0x18];
    Value(ValueType type = nullValue);
    Value(int value);
    Value(const char *value);
    Value(const std::string &value);
    Value(const Value &other);
    Value(Value &&other);
    ~Value();
    Value &append(Value &&value);
    bool isNull() const;
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
};

class Writer {
public:
    virtual ~Writer();
    virtual std::string write(const Value &root) = 0;
};

class FastWriter : public Writer {
public:
    FastWriter();
    virtual ~FastWriter() {}
    void omitEndingLineFeed();
    virtual std::string write(const Value &root);

private:
    std::string document_;
    bool yamlCompatiblityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
};
} // namespace Json

class AppNetworkManager {
public:
    int get(const std::string &url, const std::vector<std::string> &headers, std::string &response);
    int post(const std::string &url, const std::vector<std::string> &headers, const std::string &body, std::string &response);
};

struct MqttMgrRegInfo {
    std::string server;
    std::string sn;
    std::string mqttPassword;
    std::string mqttName;
    std::string gTopic;
    std::string pTopic;
    std::string deviceId;
    std::string s7;
    std::string s8;
    std::string s9;
};

struct AppRegInfo {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c, s20, s24;
    int i28, i2c;
    std::string s30, s34, s38, s3c, s40;
    uint64_t u48;
    std::string s50, s54, s58, s5c, s60, s64, s68, s6c, s70, s74, s78, s7c;

    AppRegInfo() {}
    AppRegInfo(const AppRegInfo &other);
    ~AppRegInfo();
};

struct AppPrintingInfo {
    std::string s0;        // +0x00
    std::string s1;        // +0x04
    std::string thumUrl;   // +0x08
    std::string s3;        // +0x0c
    float u0;              // +0x10
    int u1, u2, u3, u4, u5, u6; // +0x14..0x28
    float u7;              // +0x2c
    int u8, u9, u10, u11;  // +0x30..0x3c
    float u12, u13, u14;   // +0x40..0x48
    std::string s4;        // +0x4c
    std::string s5;        // +0x50
};

struct AppPostStatus {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c;
    std::string s20, s24, s28, s2c, s30, s34, s38, s3c;
    int i40, i44;
    float i48;
    int i4c, i50, i54, i58, i5c;
    int i60, i64, i68, i6c, i70, i74, i78, i7c;
    std::string s80, s84;
    int i88;
    float i8c;
    std::string s90, s94, s98, s9c, sa0, sa4, sa8;
    int iac;
    AppPrintingInfo printingInfo; // +0xb0..0x100
    bool b104;
    bool b105;

    ~AppPostStatus();
};

struct GcodeFileInfo;

extern void *appPostStatuThread(void *arg);
extern void *getUserInfoThread(void *arg);
extern void *uploadFileListThread(void *arg);
extern void *existOutThread(void *arg);
extern void *appLocalFileListThread(void *arg);
extern void *delayVideoUploadThread(void *arg);
static void *pthreadCopyLogfiles(void *arg) { (void)arg; return NULL; }

class Config {
public:
    void setPowerStatus(bool status);
    void setPowerDelayTime(int sec);
    unsigned long long getCmdLastMsgId();
    std::string getPrinterName();
    std::string getFilament();
    void setUserInfo(const std::string &thum, const std::string &name);
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class GlobalDomainManager {
public:
    void stop();
    void setAccelerate(bool enable);
    void setKeepAlive(bool enable);
    void requestRefreshNow();
};

class HttpCmdManager {
public:
    void stop();
    void setMqttOnline(bool online);
    void start(const std::string &baseUrl, const std::string &token, const std::string &clientId, unsigned long long lastMsgId);
};

class MqttManager {
public:
    MqttMgrRegInfo getRegInfo();
    void setRegInfo(const MqttMgrRegInfo &info);
    void startConnectMqttAsync();
    void sendTeamDataMsg(const std::string &msg);
    void stopConnectMqtt();
};

class NimManager {
public:
    void setConnectStatus(bool status);
    bool getNimCntStatus();
    void stopConnectNim();
};

class SerialObject {
public:
    QString sendGcodeCmd(QString cmd, bool wait, APIType type, bool b1, bool b2);
    void setPlatformHeat(int temp);
    void setNozzleHeat(int temp);
};

struct EXCLUDE_OBJECT {
    std::string name; // +0x00
    uint8_t pad_04[0x0c]; // +0x04..+0x0f
    bool excluded; // +0x10
};

class Print : public QWidget {
public:
    static Print *instPrint;
    uint8_t pad_print_14[0x424 - sizeof(QWidget)];
    QList<EXCLUDE_OBJECT> m_excludeObjects; // +0x424
    void mainDoPrintSetControl(float offset, int speed, int chamber, int cooling);
};

class ErrorDialog : public QWidget {
public:
    static ErrorDialog *instErrorDialog;
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    int getMainMachineStatus();
    void actionVideoStream(std::string action);
    void setOpenLed(bool open);
    void mainDoCircleFanControl(std::string a, std::string b);
    void mainDoCalibration(std::string a, std::string b);
};

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex; // +0x00 (24B ARM32)
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
} // namespace ffsdk

struct AppDelayVideoInfo {
    std::string jobID;     // +0x00
    std::string authToken; // +0x04
    std::string deviceId;  // +0x08
    std::string s_3;       // +0x0c
    std::string s_4;       // +0x10
};

class AppClient : public QObject {
public:
    static const QMetaObject staticMetaObject;

    bool m_isCnt;                       // +0x08
    uint8_t reserved_09[7];             // +0x09..+0x0f
    AppRegInfo m_appRegInfo;            // +0x10 (0x80 -> +0x90)
    AppPostStatus m_appPostStatus;      // +0x90 (0x108 -> +0x198)
    std::string m_s198, m_s19c, m_s1a0, m_s1a4, m_s1a8; // +0x198..+0x1ab
    uint32_t m_u1ac;                    // +0x1ac
    AppPrintingInfo m_printingInfo;     // +0x1b0 (0x54 -> +0x204)
    AppDelayVideoInfo m_delayVideoInfo; // +0x204 (0x14 -> +0x218)
    std::string m_s218, m_s21c, m_s220, m_s224, m_s228, m_s22c, m_s230, m_s234; // +0x218..+0x237
    ffsdk::Mutex m_mutex238;            // +0x238 (0x18 -> +0x250)
    ffsdk::Mutex m_mutex250;            // +0x250 (0x18 -> +0x268)
    bool m_nimBind;                     // +0x268
    bool m_nimOnline;                   // +0x269
    uint8_t reserved_26a;               // +0x26a
    bool m_downloadingUser;             // +0x26b
    std::atomic<bool> m_stopReg;        // +0x26c
    std::atomic<bool> m_accountCleared; // +0x26d
    uint8_t reserved_26e[2];            // +0x26e..+0x26f
    NimManager *m_nimManager;           // +0x270
    uint32_t m_u274;                    // +0x274
    std::string m_s278, m_s27c;         // +0x278..+0x27f
    uint8_t reserved_280[8];            // +0x280..+0x287
    std::string m_s288, m_s28c, m_s290; // +0x288..+0x293
    uint32_t m_u294;                    // +0x294
    MqttManager *m_mqttManager;         // +0x298
    HttpCmdManager *m_httpCmdManager;   // +0x29c
    MqttMgrRegInfo m_mqttRegInfo;       // +0x2a0..+0x2c7
    std::string m_strUploadStatus;      // +0x2c8
    std::string m_str2cc;               // +0x2cc
    pthread_t m_tidPostStatus;          // +0x2d0
    int m_downloadProgress;             // +0x2d4
    uint8_t reserved_2d8[0x04];         // +0x2d8..+0x2db
    bool m_quickPost;                   // +0x2dc
    uint8_t reserved_2dd[0x03];         // +0x2dd..+0x2df
    std::string m_baseUrl;              // +0x2e0
    pthread_mutex_t m_baseUrlMutex;     // +0x2e4 (0x18 -> +0x2fc)
    GlobalDomainManager *m_domainMgr;   // +0x2fc
    pthread_t m_tidReg;                 // +0x300
    pthread_mutex_t m_regMutex;         // +0x304 (0x18 -> +0x31c)
    pthread_mutex_t m_mutex31c;         // +0x31c (0x18 -> +0x334)
    pthread_mutex_t m_quickPostMutex;   // +0x334 (0x18 -> +0x34c)
    ffsdk::Mutex m_mutex34c;            // +0x34c (0x18 -> +0x364)
    ffsdk::Mutex m_mutex364;            // +0x364 (0x18 -> +0x37c)
    SerialObject *m_serial;             // +0x37c
    pthread_mutex_t m_downloadMutex;    // +0x380 (0x18 -> +0x398)
    ffsdk::Mutex m_printingMutex;       // +0x398 (0x18 -> +0x3b0)
    ffsdk::Mutex m_jobMutex;            // +0x3b0 (0x18 -> +0x3c8)
    std::string m_jobId;                // +0x3c8
    std::string m_s3cc;                 // +0x3cc
    std::string m_sliceTaskId;          // +0x3d0
    uint8_t reserved_3d4[12];           // +0x3d4..+0x3df
    QString m_qstr3e0;                  // +0x3e0
    std::string m_s3e4, m_s3e8;         // +0x3e4..+0x3eb
    bool m_b3ec;                        // +0x3ec
    uint8_t reserved_3ed[7];            // +0x3ed..+0x3f3
    AppNetworkManager *m_netMgr;        // +0x3f4
    QTimer *m_timer3f8;                 // +0x3f8
    int m_i3fc;                         // +0x3fc
    int m_retryTimes;                   // +0x400
    bool m_postStatusThreadExit;        // +0x404
    uint8_t reserved_405[0x03];         // +0x405..+0x407
    ffsdk::Mutex m_postStatusMutex;     // +0x408 (0x18 -> +0x420)
    std::string m_s420, m_s424;         // +0x420..+0x427
    Json::Value m_json428;              // +0x428 (0x18 -> +0x440)
    bool m_connected;                   // +0x440
    bool m_getUserInfoRunning;          // +0x441

    // External signals & methods
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~AppClient();

    std::string getBaseUrl();
    void setBaseUrl(const std::string &url);
    void getAppRegInfo(AppRegInfo &info);
    void getPrintingInfo(AppPrintingInfo &info);
    void setPrintingInfo(AppPrintingInfo &info);
    void sig_printAction(std::string action);
    void sig_printStateClear(std::string action);
    void sig_regSuccess();
    void sigGetUserInfoResult(int res);
    void sig_cloudstartprint(QString file, bool b1, bool b2, bool b3);
    void sigConnectLost();
    void privateNoticeMsg(QString a, QString b, QString c);
    void emitCloudSliceStartDeviceRet(std::string sliceTaskId, std::string result);
    void tellMainFlashUserThum();
    void tellMainExistOut();
    void tellMainFlashMachineInfo();
    void tellMainDisconnect();
    void tellMainDisconnectFailed();
    void tellExistOutFinished();
    void appNimStop();
    void closeNim();
    int appExistOut();
    void appStartRegister();
    void appStartPostStatus();
    void appFastUpdateStatus();
    void downloadUserInfo();

    // Target methods (defined below)
    std::string getStatusString();
    void clearPrintThum();
    std::string getPrintThumUrl();
    void setRecoveryThum(QString thumUrl);
    void deleteLogFile(QString path);
    void reportJobUnzip(const std::string &jobId, const std::string &status);
    void reportJobDownload(const std::string &jobId, const std::string &status, int percentage, const std::string &errorCode);
    void slotAccountCleared();
    void existThread();
    void asyncGetUserInfo();
    void emitRegisterSuccess();
    void uploadOssFileList();
    std::string getUserName();
    void doDownloadUserSuccess();
    void doDownloadUserFail();
    void startPostStatus();
    void nimStopFromMain(bool notNetwork);
    void existOut();
    void doExistOut();
    void doConnectLost();
    void slotSPrivateNoticeMsg(std::string s1, std::string s2, std::string s3);
    int setAppRegInfo(AppRegInfo &info);
    void doRegionSwitchReconnect();
    void slotDomainChanged(std::string api);
    void slotCheckExistFromServer();
    void slotExistOutFinished();
    void changePrinterName();
    void threadLocalFileUpdate();
    void doChangeUserInfo(std::string name, std::string thum);
    void startPrintFile(QString fileName, bool isLeveling, bool isTimeLapse);
    void doPrintAction(std::string id, std::string action);
    void doStateControl(std::string action);
    void doCircleFanControl(std::string a, std::string b);
    void doPrintSetControl(float offset, int speed, int chamber, int cooling);
    void doTemperatureControl(int bed, int right, int left, int chamber);
    void doPowerOff(std::string cmd, int time);
    void doLightControl(std::string status);
    void doCalibration(std::string a, std::string b);
    void doCameraControl(std::string action);
    float getDiskFree();
    void doNimUpdateMsg();
    void sendCloudSliceStartDeviceRet(std::string sliceTaskId, std::string result);
    void createUploadLogPthread();
    void doCloudSliceTaskSame(std::string sliceTaskId);
    void doCloudSliceStartDeviceRet(std::string sliceTaskId, std::string result);
    void doCloudSliceCancel(std::string sliceTaskId, std::string result);
    void doDeviceSliceCancel();
    Json::Value getExcludeObjects();
    Json::Value getIndepMatlInfo();
    int setLocalPrintId(QString id, QString jobName);
    void setMqttConnectInfo(AppRegInfo info);
    QString getFileMd5(QString path);
    void uploadDelayVideo(QString file);
    int logFileUpload(QString path);
};

class OssLogUploader : public QObject {
public:
    OssLogUploader(QObject *parent = 0);
    virtual ~OssLogUploader();
    int uploadLogFile(const QString &filePath, QString authToken);
};

// Unannotated TU-local definition matching stock appClient.cpp so GCC splits
// the cold mutex body into appFastUpdateStatus() [clone .part.36] (0x001b0968).
void AppClient::appFastUpdateStatus() {
    if (m_connected) {
        pthread_mutex_lock(&m_quickPostMutex);
        m_quickPost = true;
        pthread_mutex_unlock(&m_quickPostMutex);
    }
}

// UNPROMOTED-CTX: ADDRESS: FIRMWAREEXE 0x001b66b8
// UNPROMOTED-CTX: SYMBOL: _ZN9AppClient18slotAccountClearedEv
// UNPROMOTED-CTX: CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=45
void AppClient::slotAccountCleared() {
    qCritical() << __FUNCTION__ << "account info cleared by domain manager (device unbound)";
    m_accountCleared = true;
    if (m_domainMgr != NULL) {
        m_domainMgr->setAccelerate(true);
    }
    emit sigGetUserInfoResult(-2);
}

// UNPROMOTED-CTX: ADDRESS: FIRMWAREEXE 0x001b6e8c
// UNPROMOTED-CTX: SYMBOL: _ZN9AppClient19emitRegisterSuccessEv
// UNPROMOTED-CTX: CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=40
void AppClient::emitRegisterSuccess() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    m_tidReg = 0;
    m_isCnt = true;
    if (m_domainMgr != NULL) {
        m_domainMgr->setAccelerate(false);
    }
    emit sig_regSuccess();
}

// UNPROMOTED-CTX: ADDRESS: FIRMWAREEXE 0x001b81ec
// UNPROMOTED-CTX: SYMBOL: _ZN9AppClient21doDownloadUserSuccessEv
// UNPROMOTED-CTX: CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=35
void AppClient::doDownloadUserSuccess() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    emit tellMainFlashUserThum();
    m_downloadingUser = false;
}

// UNPROMOTED-CTX: ADDRESS: FIRMWAREEXE 0x001c10e4
// UNPROMOTED-CTX: SYMBOL: _ZN9AppClient14doNimUpdateMsgEv
// UNPROMOTED-CTX: CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=45
void AppClient::doNimUpdateMsg() {
    m_str2cc = "";
    appStartPostStatus();
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
}

// UNPROMOTED-CTX: ADDRESS: FIRMWAREEXE 0x001b3bf0
// UNPROMOTED-CTX: SYMBOL: _ZN9AppClient17getExcludeObjectsEv
// UNPROMOTED-CTX: CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=30
Json::Value AppClient::getExcludeObjects() {
    Json::Value arr(Json::arrayValue);
    if (Print::instPrint == NULL) {
        return arr;
    }
    QList<EXCLUDE_OBJECT> list = Print::instPrint->m_excludeObjects;
    for (int i = 0; i < list.size(); ++i) {
        if (list.at(i).excluded) {
            arr.append(Json::Value(list.at(i).name));
        }
    }
    return arr;
}

// UNPROMOTED-CTX: ADDRESS: FIRMWAREEXE 0x001b2b80
// UNPROMOTED-CTX: SYMBOL: _ZN9AppClient16getIndepMatlInfoEv
// UNPROMOTED-CTX: CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=30
Json::Value AppClient::getIndepMatlInfo() {
    Json::Value obj;
    obj["stateAction"] = 0;
    obj["stateStep"] = 0;
    std::string filament = getConfigFile()->configFile()->getFilament();
    obj["materialName"] = filament;
    obj["materialColor"] = "";
    if (obj.isNull()) {
        return Json::Value(Json::nullValue);
    }
    return obj;
}

// UNPROMOTED-CTX: ADDRESS: FIRMWAREEXE 0x001b2150
// UNPROMOTED-CTX: SYMBOL: _ZN9AppClient15setLocalPrintIdE7QStringS0_
// UNPROMOTED-CTX: CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=25
int AppClient::setLocalPrintId(QString id, QString jobName) {
    m_i3fc = 0;
    m_s424 = "";
    AppRegInfo info;
    getAppRegInfo(info);
    m_s218 = id.toStdString();
    m_s220 = info.s10;
    m_s21c = info.s34;
    m_s224 = jobName.toStdString();
    m_timer3f8->stop();
    m_timer3f8->start(1000);
    return 0;
}

// UNPROMOTED-CTX: ADDRESS: FIRMWAREEXE 0x001b70f4
// UNPROMOTED-CTX: SYMBOL: _ZN9AppClient18setMqttConnectInfoE10AppRegInfo
// UNPROMOTED-CTX: CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=30
void AppClient::setMqttConnectInfo(AppRegInfo info) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    if (m_mqttManager == NULL) {
        return;
    }
    m_mqttRegInfo.server = info.s60;
    m_mqttRegInfo.sn = info.s10;
    m_mqttRegInfo.gTopic = info.s6c;
    m_mqttRegInfo.mqttName = info.s68;
    m_mqttRegInfo.mqttPassword = info.s64;
    m_mqttRegInfo.deviceId = info.s38;
    m_mqttRegInfo.pTopic = info.s70;
    m_mqttRegInfo.s8 = info.s78;
    m_mqttRegInfo.s7 = info.s7c;
    m_mqttRegInfo.s9 = info.s34;
    m_mqttManager->setRegInfo(m_mqttRegInfo);
    m_mqttManager->startConnectMqttAsync();
    std::cout << "m_mqttManaget successful" << std::endl;
}

// UNPROMOTED-CTX: ADDRESS: FIRMWAREEXE 0x001c24f4
// UNPROMOTED-CTX: SYMBOL: _ZN9AppClient16uploadDelayVideoE7QString
// UNPROMOTED-CTX: CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=30
void AppClient::uploadDelayVideo(QString file) {
    m_qstr3e0 = file;
    pthread_t tid;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x400000);
    if (pthread_create(&tid, &attr, delayVideoUploadThread, this) != 0) {
        qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << "create pthread error";
        pthread_attr_destroy(&attr);
        return;
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
}

// ADDRESS: FIRMWAREEXE 0x001b26f0
// SYMBOL: _ZN9AppClient14clearPrintThumEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=20
void AppClient::clearPrintThum() {
    AppPrintingInfo info;
    getPrintingInfo(info);
    info.thumUrl = "";
    setPrintingInfo(info);
}

// ADDRESS: FIRMWAREEXE 0x001b282c
// SYMBOL: _ZN9AppClient15getPrintThumUrlEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=20
std::string AppClient::getPrintThumUrl() {
    std::string url = "";
    AppPrintingInfo info;
    getPrintingInfo(info);
    url = info.thumUrl;
    return url;
}

// UNPROMOTED: doExistOut @0x001b97a4
void AppClient::doExistOut() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "start";
    m_nimBind = false;
    m_nimOnline = false;
    int retry = 3;
    while (appExistOut() < 0) {
        sleep(5);
        if (--retry == 0) {
            emit tellMainDisconnectFailed();
            return;
        }
    }
    int wait = 50;
    while (!m_nimOnline) {
        usleep(100000);
        if (--wait == 0) {
            break;
        }
    }
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "m_isLogoutedNim: " << m_nimOnline;
    if (m_nimOnline) {
        return;
    }
    emit tellMainDisconnect();
    emit tellExistOutFinished();
}

// UNPROMOTED: getFileMd5 @0x001cd5c8
QString AppClient::getFileMd5(QString path) {
    QFile file(path);
    QCryptographicHash md5(QCryptographicHash::Md5);
    file.open(QIODevice::ReadOnly);
    QByteArray ba;
    md5.reset();
    do {
        md5.addData(file.read(4096));
        if (file.error() > 0) {
            qWarning() << "../source/app/appClient.cpp" << __FUNCTION__ << "read dst file error:" << file.error();
            return "";
        }
    } while (!file.atEnd());
    ba = md5.result();
    file.close();
    return QString::fromAscii(ba.toHex().constData());
}

// UNPROMOTED: doDeviceSliceCancel @0x001c9ed4
void AppClient::doDeviceSliceCancel() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "sliceTaskId:" << QString().fromStdString(m_sliceTaskId);
    std::vector<std::string> headers;
    headers.push_back("authToken: " + m_appRegInfo.s34);
    std::string response;
    std::string url = getBaseUrl() + "/api/v3/model/orca_job/device/cancel?sliceTaskId=" + m_sliceTaskId;
    m_netMgr->get(url, headers, response);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "HTTP rsp:" << QString().fromStdString(response);
}

// ADDRESS: FIRMWAREEXE 0x001cffe8
// SYMBOL: _ZN9AppClient13logFileUploadE7QString
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=30
int AppClient::logFileUpload(QString path) {
    AppRegInfo info;
    getAppRegInfo(info);
    OssLogUploader uploader;
    QString authToken;
    authToken.clear();
    if (!info.s34.empty()) {
        authToken = QString::fromStdString(info.s34);
    } else {
        qDebug() << __FUNCTION__ << " AuthToken null!";
    }
    return uploader.uploadLogFile(path, authToken);
}
