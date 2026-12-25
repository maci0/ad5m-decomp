// Wave 38 cloud-net-w38
// Targets (all UNPROMOTED, compiled with linaro-arm-4.9.4-g++):
//   Base cflags: -march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16
//                -mthumb -mtls-dialect=gnu -O2 -std=gnu++11 -ffunction-sections
//                -I../../build/upstream-libs/qt-4.8.6/include -DQT_NO_EXCEPTIONS
//                -fno-inline-functions-called-once
//   0x001df4a0 (1216 B) _ZN19GlobalDomainManager19parseDomainResponseERKSsR14region_domainsRb
//     -> RELOC-NORMALIZED MATCH: 1216/1216 bytes (138 relocations)
//        with --param large-unit-insns=100 --param inline-unit-growth=55 (also 60, 70)
//   0x001d7fa0 (1260 B) _ZN14HttpCmdManager15updateAuthTokenERKSs
//     -> SIZE_MISMATCH: 736/1260 bytes (1240 B; 20 B short; base cflags)
//   0x00104b74 (1262 B) _ZN11FlashClient8cloudRunEv
//     -> SIZE_MISMATCH: 255/1290 bytes (1262 B exact size; growth=62)
//   0x0010a090 (1318 B) _Z15snapShotPicturePvRSs
//     -> SIZE_MISMATCH: 189/1318 bytes (1236 B; growth=68)
//   0x001b7d34 (1208 B) _Z22downloadUserInfoThreadPv
//     -> SIZE_MISMATCH: 246/1304 bytes (1208 B exact size; growth=32)

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string>
#include <vector>
#include <stack>
#include <deque>
#include <functional>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>

// ============================================================================
// Minimal forward declarations / layouts matching firmwareExe
// ============================================================================

struct region_domains {
    std::string appUrl;    // +0x00
    std::string sliceWeb;  // +0x04
    std::string web;       // +0x08
    std::string version;   // +0x0c
    std::string report;    // +0x10

    ~region_domains();
    region_domains &operator=(const region_domains &other);
};

namespace Json {
enum ValueType { nullValue = 0 };

class Value {
public:
    Value(ValueType type = nullValue);
    ~Value();
    Value &operator[](const char *key);
    const Value &operator[](const char *key) const;
    bool isMember(const char *key) const;
    bool isNull() const;
    bool isInt() const;
    bool isObject() const;
    bool isArray() const;
    bool isString() const;
    unsigned int size() const;
    int asInt() const;
    std::string asString() const;

private:
    int64_t pad_[3];
};

class Reader {
public:
    struct Token {
        int type_;
        const char *start_;
        const char *end_;
    };
    struct ErrorInfo {
        Token token_;
        std::string message_;
        const char *extra_;
    };

    Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);

private:
    std::stack<Value *> nodes_;
    std::deque<ErrorInfo> errors_;
    std::string document_;
    const char *begin_;
    const char *end_;
    const char *current_;
    const char *lastValueEnd_;
    Value *lastValue_;
    std::string commentsBefore_;
    bool features_[4];
    bool collectComments_;
};
} // namespace Json

class AppNetworkManager {
public:
    int download(const std::string &url, const std::string &dest,
                 int (*cb)(void *, double, double, double, double), void *user);
};

class GlobalDomainManager : public QObject {
public:
    bool parseDomainResponse(const std::string &resp, region_domains &out, bool &emptyData);
};

class HttpCmdManager : public QObject {
public:
    struct AckItem {
        std::string a;
        std::string b;
        std::string c;
        std::string d;
        std::string e;
    };
    bool m_stop;                 // +0x08
    volatile bool m_mqttOnline;  // +0x09
    pthread_t m_thread;          // +0x0c
    bool m_threadStarted;        // +0x10
    QMutex m_mutex;              // +0x14
    std::vector<AckItem> m_acks; // +0x18
    std::string m_baseUrl;       // +0x24
    std::string m_authToken;     // +0x28
    std::string m_clientId;      // +0x2c
    uint64_t m_cmdLastMsgId;     // +0x30
    uint32_t m_pollIntervalSec;  // +0x38
    uint64_t m_lastPullMs;       // +0x40
    uint64_t m_lastHeartbeatMs;  // +0x48
    AppNetworkManager *m_net;    // +0x50

    void updateAuthToken(const std::string &token);
};

struct StatusRsp;

struct PrinterInfo {
    std::string s00; // +0x00 (FlashClient+0x20)
    std::string s04; // +0x04 (+0x24)
    std::string s08; // +0x08 (+0x28)
    std::string s0c; // +0x0c (+0x2c)
    std::string s10; // +0x10 (+0x30)
    std::string s14; // +0x14 (+0x34)
    std::string s18; // +0x18 (+0x38)
    std::string s1c; // +0x1c (+0x3c)
    std::string s20; // +0x20 (+0x40)
    std::string s24; // +0x24 (+0x44)
    std::string s28; // +0x28 (+0x48)
    std::string s2c; // +0x2c (+0x4c)
};

struct PrinterStatus {
    std::string s00; // +0x00 (FlashClient+0x50)
    std::string s04; // +0x04 (+0x54)
    std::string s08; // +0x08 (+0x58)
    std::string s0c; // +0x0c (+0x5c)
    std::string s10; // +0x10 (+0x60)
    int i14;         // +0x14 (+0x64)
    std::string s18; // +0x18 (+0x68)
    std::string s1c; // +0x1c (+0x6c)
    std::string s20; // +0x20 (+0x70)
    std::string s24; // +0x24 (+0x74)
    std::string s28; // +0x28 (+0x78)
    std::string s2c; // +0x2c (+0x7c)
    std::string s30; // +0x30 (+0x80)
    int i34;         // +0x34 (+0x84)
    int i38;         // +0x38 (+0x88)
    int i3c;         // +0x3c (+0x8c)
    std::string s40; // +0x40 (+0x90)
    std::string s44; // +0x44 (+0x94)
    int i48;         // +0x48 (+0x98)
    std::string s4c; // +0x4c (+0x9c)
    std::string s50; // +0x50 (+0xa0)
    std::string s54; // +0x54 (+0xa4)
    std::string s58; // +0x58 (+0xa8)
    int i5c;         // +0x5c (+0xac)
    int i60;         // +0x60 (+0xb0)
    int i64;         // +0x64 (+0xb4)
    int i68;         // +0x68 (+0xb8)
    int i6c;         // +0x6c (+0xbc)
    int i70;         // +0x70 (+0xc0)
    int i74;         // +0x74 (+0xc4)
    int i78;         // +0x78 (+0xc8)
    int i7c;         // +0x7c (+0xcc)
    int i80;         // +0x80 (+0xd0)
    int i84;         // +0x84 (+0xd4)
    int i88;         // +0x88 (+0xd8)
};

class CloudClient {
public:
    void setNotify(void (*cb)(void *, StatusRsp *), void *user);
    void getConnectionStatus(bool &status);
    void setStatus(const PrinterStatus &status);
    void setSnapshotGenerateCB(void (*cb)(void *, std::string &), void *user);
};

class FlashClient : public QObject {
public:
    bool m_started;             // +0x08
    uint8_t m_pad09[7];         // +0x09..+0x0f
    CloudClient *m_cloudClient; // +0x10
    uint8_t m_pad14[12];        // +0x14..+0x1f
    PrinterInfo m_info;         // +0x20..+0x4f
    PrinterStatus m_status;     // +0x50..+0xdb

    void cloudRun();
    void machineStatusMonitor();
    static void notifyCallback(void *user, StatusRsp *rsp);
};

class MainWindow {
public:
    int getMainMachineStatus();
    QString getMainNetworkIp();
};
extern MainWindow *g_mainWindow;

QString getEtcMacAddress();

class Config {
public:
    bool getCameraStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};
GetConfigFile *getConfigFile();

namespace ffsdk {
class FileManager {
public:
    static int copy(const std::string &src, const std::string &dst,
                    const std::function<void(int, int)> &cb);
};
} // namespace ffsdk

struct AppRegInfo {
    std::string s00; // +0x00
    std::string s04; // +0x04
    std::string s08; // +0x08
    std::string s0c; // +0x0c
    std::string s10; // +0x10
    std::string s14; // +0x14
    std::string s18; // +0x18
    std::string s1c; // +0x1c
    std::string s20; // +0x20
    std::string s24; // +0x24
    uint32_t w28;    // +0x28
    uint32_t w2c;    // +0x2c
    std::string s30; // +0x30
    std::string s34; // +0x34
    std::string s38; // +0x38
    std::string s3c; // +0x3c
    std::string s40; // +0x40
    uint32_t w44;    // +0x44
    uint32_t w48;    // +0x48
    uint32_t w4c;    // +0x4c
    std::string s50; // +0x50
    std::string s54; // +0x54
    std::string s58; // +0x58
    std::string s5c; // +0x5c
    std::string s60; // +0x60
    std::string s64; // +0x64
    std::string s68; // +0x68
    std::string s6c; // +0x6c
    std::string s70; // +0x70
    std::string s74; // +0x74
    std::string s78; // +0x78
    std::string s7c; // +0x7c

    ~AppRegInfo();
};

class AppClient : public QObject {
public:
    uint8_t m_pad08[0x3f4 - 0x08];
    AppNetworkManager *m_net; // +0x3f4

    void getAppRegInfo(AppRegInfo &info);
    void sig_DownloadUserFail();
    void sig_DownloadUserSuccess();
};

void snapShotPicture(void *arg, std::string &picPath);

// ============================================================================
// 1. GlobalDomainManager::parseDomainResponse @ 0x001df4a0 (1216 B)
// ============================================================================

// ADDRESS: FIRMWAREEXE 0x001df4a0
// SYMBOL: _ZN19GlobalDomainManager19parseDomainResponseERKSsR14region_domainsRb
bool GlobalDomainManager::parseDomainResponse(const std::string &resp,
                                              region_domains &out,
                                              bool &emptyData) {
    emptyData = false;
    if (resp.empty()) {
        return false;
    }
    Json::Value root;
    Json::Reader reader;
    if (!reader.parse(resp, root, true)) {
        return false;
    }
    if (!root.isMember("code") || !root["code"].isInt() || root["code"].asInt() != 0) {
        return false;
    }
    if (!root.isMember("data")) {
        emptyData = true;
        return false;
    }
    const Json::Value &data = root["data"];
    if (data.isNull()
        || ((data.isObject() || data.isArray()) && data.size() == 0)
        || (data.isString() && data.asString().empty())) {
        emptyData = true;
        return false;
    }
    if (!data.isObject()) {
        return false;
    }
    region_domains d;
    if (data.isMember("api") && data["api"].isString()) {
        d.appUrl = data["api"].asString();
    }
    if (data.isMember("sliceWeb") && data["sliceWeb"].isString()) {
        d.sliceWeb = data["sliceWeb"].asString();
    }
    if (data.isMember("web") && data["web"].isString()) {
        d.web = data["web"].asString();
    }
    if (data.isMember("version") && data["version"].isString()) {
        d.version = data["version"].asString();
    }
    if (data.isMember("report") && data["report"].isString()) {
        d.report = data["report"].asString();
    }
    if (d.appUrl.empty()) {
        qDebug() << __func__ << 549 << "api domain empty in response";
        return false;
    }
    out = d;
    return true;
}

// ============================================================================
// 2. HttpCmdManager::updateAuthToken @ 0x001d7fa0 (1260 B)
// ============================================================================

// UNPROMOTED: FIRMWAREEXE 0x001d7fa0
// UNPROMOTED_SYMBOL: _ZN14HttpCmdManager15updateAuthTokenERKSs
void HttpCmdManager::updateAuthToken(const std::string &token) {
    if (token.empty()) {
        qDebug() << __func__ << 183 << "invalid token, ignore";
        return;
    }
    QMutexLocker locker(&m_mutex);
    if (m_authToken != token) {
        m_authToken = token;
        qDebug() << __func__ << 191 << "authToken updated: " << QString::fromStdString(m_authToken);
    }
}

// ============================================================================
// 3. FlashClient::cloudRun @ 0x00104b74 (1262 B)
// ============================================================================

// UNPROMOTED: FIRMWAREEXE 0x00104b74
// UNPROMOTED_SYMBOL: _ZN11FlashClient8cloudRunEv
void FlashClient::cloudRun() {
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__;
    if (m_started) {
        return;
    }
    m_started = true;
    m_cloudClient->setNotify(&FlashClient::notifyCallback, this);
    m_status.s00 = m_info.s00;
    m_status.s04 = m_info.s10;
    m_status.s08 = getEtcMacAddress().toStdString();
    m_status.s0c = m_info.s2c;
    qDebug() << __func__ << "token: " << QString::fromStdString(m_info.s2c);
    int st = g_mainWindow->getMainMachineStatus();
    if (st == 2 || st == 7) {
        m_status.s10 = "busy";
    } else if (st == 0) {
        m_status.s10 = "ready";
    }
    m_status.i14 = 0;
    m_status.s18 = "";
    QString ip = g_mainWindow->getMainNetworkIp();
    if (!ip.isEmpty()) {
        m_status.s30 = g_mainWindow->getMainNetworkIp().toStdString();
    }
    m_status.s1c = m_info.s04;
    m_status.s20 = m_info.s00;
    m_status.s24 = m_info.s28;
    m_status.s28 = m_info.s18;
    m_status.s2c = m_info.s1c;
    m_status.i34 = 0;
    m_status.i38 = 0;
    m_status.i3c = 0;
    m_status.s40 = "";
    m_status.s44 = "";
    m_status.i48 = 0;
    m_status.s4c = "";
    m_status.i5c = 0;
    m_status.i60 = 0;
    m_status.i64 = 0;
    m_status.i68 = 0;
    m_status.i6c = 0;
    m_status.i70 = 0;
    m_status.i74 = 0;
    m_status.i78 = 0;
    m_status.i7c = 0;
    m_status.i80 = 0;
    m_status.i84 = 0;
    m_status.i88 = 0;
    m_cloudClient->setStatus(m_status);
    m_cloudClient->setSnapshotGenerateCB(&snapShotPicture, this);
    machineStatusMonitor();
}

// ============================================================================
// 4. snapShotPicture @ 0x0010a090 (1318 B)
// ============================================================================

// UNPROMOTED: FIRMWAREEXE 0x0010a090
// UNPROMOTED_SYMBOL: _Z15snapShotPicturePvRSs
void snapShotPicture(void *arg, std::string &picPath) {
    qDebug() << "../source/cloud/FlashClient.cpp" << __func__;
    FlashClient *client = static_cast<FlashClient *>(arg);
    bool camOn = getConfigFile()->configFile()->getCameraStatus();
    bool connected = false;
    client->m_cloudClient->getConnectionStatus(connected);
    if (!camOn || !connected) {
        return;
    }
    std::string src = QString("/data/camera").toStdString() + "/camera.jpg";
    QString dst("/data/camera/cloud/cloud.jpg");
    QFile file(dst);
    if (file.exists()) {
        file.remove();
        file.close();
    }
    int retry = 5;
    int ret;
    do {
        ret = ffsdk::FileManager::copy(src, dst.toStdString(), std::function<void(int, int)>());
        if (ret == 0) {
            break;
        }
        --retry;
    } while (retry != 0);
    picPath = dst.toStdString();
    qDebug() << __func__ << "ffsdk::FileManager::copy: " << ret;
    qDebug() << "flashprint shot picture: " << QString::fromStdString(picPath);
}

// ============================================================================
// 5. downloadUserInfoThread @ 0x001b7d34 (1208 B)
// ============================================================================

// UNPROMOTED: FIRMWAREEXE 0x001b7d34
// UNPROMOTED_SYMBOL: _Z22downloadUserInfoThreadPv
void *downloadUserInfoThread(void *arg) {
    qDebug() << "../source/app/appClient.cpp" << __func__ << "start";
    AppClient *client = static_cast<AppClient *>(arg);
    AppRegInfo info;
    client->getAppRegInfo(info);
    QString url = QString::fromStdString(info.s24);
    QString fileName = url.split("/").last();
    if (fileName.isEmpty()) {
        client->sig_DownloadUserFail();
        qDebug() << "../source/app/appClient.cpp" << __func__ << " fail";
        return 0;
    }
    std::string savePath = QString("/root/").toStdString() + fileName.toStdString();
    std::string tmpPath = savePath + ".tmp";
    int ret = client->m_net->download(info.s24, tmpPath, 0, client);
    if (ret < 0 || rename(tmpPath.c_str(), savePath.c_str()) != 0) {
        std::string cmd = "rm -f " + tmpPath;
        system(cmd.c_str());
        client->sig_DownloadUserFail();
        qDebug() << __func__ << 1232 << " fail, ret: " << ret;
    } else {
        client->sig_DownloadUserSuccess();
        qDebug() << "../source/app/appClient.cpp" << __func__ << " success";
    }
    return 0;
}
