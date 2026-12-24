#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <unistd.h>
#include <fstream>
#include <string>
#include <map>
#include <deque>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QString>

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex; // +0x00
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
} // namespace ffsdk

namespace Json {
enum ValueType {
    nullValue = 0
};

class Value {
public:
    class CZString {
    public:
        struct StringStorage {
            unsigned policy_ : 2;
            unsigned length_ : 30;
        };
        const char *cstr_;
        union {
            unsigned int index_;
            StringStorage storage_;
        };
        bool operator<(const CZString &other) const;
    };
    typedef std::map<CZString, Value> ObjectValues;
    struct CommentInfo {
        char *comment_;
        ~CommentInfo();
    };
    union ValueHolder {
        int64_t int_;
        uint64_t uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_;
    } value_; // +0x00
    struct {
        unsigned int value_type_ : 8; // +0x08
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_; // +0x0c
    ptrdiff_t start_;       // +0x10
    ptrdiff_t limit_;       // +0x14

    Value(ValueType type = nullValue);
    Value(bool value);
    Value(int value);
    Value(long long value);
    Value(double value);
    Value(const std::string &value);
    Value(const Value &other);
    ~Value();
    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    bool isMember(const char *key) const;
    bool isObject() const;
    bool isString() const;
    bool asBool() const;
    int asInt() const;
    long long asInt64() const;
    std::string asString() const;
    void clear();
    std::string toStyledString() const;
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
    bool parse(std::istream &is, Value &root, bool collectComments = true);
};
} // namespace Json

struct region_domains {
    std::string appUrl;
    std::string sliceWeb;
    std::string web;
    std::string version;
    std::string report;
};

class Config : public Json::Value {
public:
    uint8_t m_pad18[0x20 - 0x18];
    Json::Value m_log;                // +0x20
    uint8_t m_pad38[0x8c - 0x38];
    int m_offsetBuild;                // +0x8c
    uint8_t m_pad90[0xb0 - 0x90];
    Json::Value m_general;            // +0xb0
    uint8_t m_padc8[0x268 - 0xc8];
    std::string m_platformAppUrl;     // +0x268
    std::string m_platformHealthxUrl; // +0x26c
    std::string m_bootstrapUrl;       // +0x270
    std::string m_appUrl;             // +0x274
    std::string m_sliceWeb;           // +0x278
    std::string m_web;                // +0x27c
    std::string m_version;            // +0x280
    std::string m_report;             // +0x284
    long long m_lastDomainSyncMs;     // +0x288
    Json::Value m_platformJson;       // +0x290
    bool m_updateTestEnv;             // +0x2a8
    bool m_manualEnvLock;             // +0x2a9
    uint8_t m_pad2aa[0x2ac - 0x2aa];
    int m_softwareId;                 // +0x2ac
    int m_libraryId;                  // +0x2b0
    int m_controlId;                  // +0x2b4
    int m_kernelId;                   // +0x2b8
    int m_platformId;                 // +0x2bc
    Json::Value m_updateJson;         // +0x2c0
    uint8_t m_pad2d8[0x2f0 - 0x2d8];
    ffsdk::Mutex m_mutex;             // +0x2f0

    static std::string DEFAULT_PLATFORM_APP_URL;
    static std::string DEFAULT_PLATFORM_HEALTHX_URL;
    static std::string DEFAULT_BOOTSTRAP_URL;
    static std::string TEST_PLATFORM_APP_URL;

    int writeToConfig();
    void initLogConfig();
    int getLogLevel();
    std::string getLogSaveDir();
    void setLogLevel(int level);
    void setLogSaveDir(const std::string &dir);

    void savePlatformConfig();
    void setPlatformAppUrl(const std::string &url);
    void setPlatformHealthxUrl(const std::string &url);
    void setBootstrapUrl(const std::string &url);
    void setRegionDomains(const region_domains &d);
    void setLastDomainSyncMs(long long ms);
    void initPlatformConfig();
    void initUpdateConfig();
    void saveUpdateConfig();
    void setManualEnvLock(bool lock);
    void setUpdateTestEnv(bool testEnv);
};

std::string Config::DEFAULT_PLATFORM_APP_URL;
std::string Config::DEFAULT_PLATFORM_HEALTHX_URL;
std::string Config::TEST_PLATFORM_APP_URL;
std::string Config::DEFAULT_BOOTSTRAP_URL;

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_tu_config_w65_rodata_anchor() { return __func__; }

// CONTEXT-ONLY (already matched: 0x000ecd80 _ZN6Config13writeToConfigEv in config_w10.cpp)
int Config::writeToConfig() {
    std::fstream ofs;
    ofs.open("/opt/config/Adventurer5M.json", std::ios::out);
    if (!ofs.is_open()) {
        qDebug() << "open config file error.";
        return -1;
    }
    ofs << toStyledString();
    ofs.close();
    sync();
    return 0;
}

// CONTEXT-ONLY (already matched: 0x000ed67c _ZN6Config13initLogConfigEv in config_w10.cpp)
void Config::initLogConfig() {
    if (isMember("log")) {
        m_log = (*this)["log"];
        getLogLevel();
        getLogSaveDir();
        return;
    }
    setLogLevel(1);
    setLogSaveDir("/opt/test.log");
}

// UNPROMOTED: FIRMWAREEXE 0x000f3f5c
// UNPROMOTED_SYMBOL: _ZN6Config18savePlatformConfigEv
void Config::savePlatformConfig() {
    std::string baseDir = QCoreApplication::applicationDirPath().toStdString();
    if (baseDir.empty()) {
        baseDir = ".";
    }
    std::string configDir = baseDir + "/config";
    std::string serverJsonPath = configDir + "/server.json";
    QDir().mkpath(QString::fromStdString(configDir));

    Json::Value root;
    if (access(serverJsonPath.c_str(), F_OK) == 0) {
        Json::Reader reader;
        std::fstream ifs(serverJsonPath.c_str(), std::ios::in);
        if (ifs.is_open()) {
            if (!reader.parse(ifs, root, true)) {
                root = Json::Value();
            }
            ifs.close();
        }
    }

    root["platform"] = m_platformJson;

    std::fstream ofs(serverJsonPath.c_str(), std::ios::out | std::ios::trunc);
    if (ofs.is_open()) {
        ofs << root.toStyledString();
        sync();
        ofs.close();
    } else {
        qDebug() << "savePlatformConfig: open server.json for writing failed:" << serverJsonPath.c_str();
    }
}

// CONTEXT-ONLY (already matched: 0x000f46b8 _ZN6Config17setPlatformAppUrlERKSs in ff_batch8_config_set.cpp)
void Config::setPlatformAppUrl(const std::string &v) {
    m_mutex.lock();
    m_platformAppUrl = v;
    m_appUrl = v;
    m_platformJson["appUrl"] = Json::Value(v);
    savePlatformConfig();
    m_mutex.unlock();
}

// CONTEXT-ONLY (already matched: 0x000f4720 _ZN6Config21setPlatformHealthxUrlERKSs in ff_batch8_config_set.cpp)
void Config::setPlatformHealthxUrl(const std::string &v) {
    m_mutex.lock();
    m_platformHealthxUrl = v;
    m_platformJson["healthxUrl"] = Json::Value(v);
    savePlatformConfig();
    m_mutex.unlock();
}

// CONTEXT-ONLY (already matched: 0x000f4780 _ZN6Config15setBootstrapUrlERKSs in ff_batch8_config_set.cpp)
void Config::setBootstrapUrl(const std::string &v) {
    m_mutex.lock();
    m_bootstrapUrl = v;
    m_platformJson["bootstrapUrl"] = Json::Value(v);
    savePlatformConfig();
    m_mutex.unlock();
}

// CONTEXT-ONLY (already matched: 0x000f47e0 _ZN6Config16setRegionDomainsERK14region_domains in ff_batch10_small.cpp)
void Config::setRegionDomains(const region_domains &d) {
    m_mutex.lock();
    m_appUrl = d.appUrl;
    m_sliceWeb = d.sliceWeb;
    m_web = d.web;
    m_version = d.version;
    m_report = d.report;
    m_platformAppUrl = d.appUrl;
    m_platformJson["appUrl"] = d.appUrl;
    m_platformJson["sliceWeb"] = d.sliceWeb;
    m_platformJson["web"] = d.web;
    m_platformJson["version"] = d.version;
    m_platformJson["report"] = d.report;
    savePlatformConfig();
    m_mutex.unlock();
}

// CONTEXT-ONLY (already matched: 0x000f4928 _ZN6Config19setLastDomainSyncMsEx in ff_batch8_config_set.cpp)
void Config::setLastDomainSyncMs(long long v) {
    m_mutex.lock();
    m_lastDomainSyncMs = v;
    m_platformJson["lastDomainSyncMs"] = Json::Value(v);
    savePlatformConfig();
    m_mutex.unlock();
}

// UNPROMOTED: FIRMWAREEXE 0x000f498c
// UNPROMOTED_SYMBOL: _ZN6Config18initPlatformConfigEv
void Config::initPlatformConfig() {
    m_platformJson.clear();
    std::string baseDir = QCoreApplication::applicationDirPath().toStdString();
    if (baseDir.empty()) {
        baseDir = ".";
    }
    std::string configDir = baseDir + "/config";
    std::string serverJsonPath = configDir + "/server.json";
    QDir().mkpath(QString::fromStdString(configDir));

    bool needSave = false;
    if (access(serverJsonPath.c_str(), F_OK) == 0) {
        Json::Reader reader;
        std::fstream ifs(serverJsonPath.c_str(), std::ios::in);
        if (ifs.is_open()) {
            Json::Value root;
            if (reader.parse(ifs, root, true)) {
                if (root.isMember("platform") && root["platform"].isObject()) {
                    m_platformJson = root["platform"];
                }
            } else {
                qDebug() << "initPlatformConfig: parse server.json failed, will rewrite with defaults";
                needSave = true;
            }
            ifs.close();
        }
    } else {
        needSave = true;
    }

    if (m_platformJson.isMember("bootstrapUrl") && m_platformJson["bootstrapUrl"].isString()
        && !m_platformJson["bootstrapUrl"].asString().empty()) {
        m_bootstrapUrl = m_platformJson["bootstrapUrl"].asString();
    } else {
        m_bootstrapUrl = DEFAULT_BOOTSTRAP_URL;
        m_platformJson["bootstrapUrl"] = Json::Value(m_bootstrapUrl);
        needSave = true;
    }

    if (m_platformJson.isMember("appUrl") && m_platformJson["appUrl"].isString()) {
        m_platformAppUrl = m_platformJson["appUrl"].asString();
    } else {
        m_platformAppUrl.clear();
        m_platformJson["appUrl"] = Json::Value(m_platformAppUrl);
        needSave = true;
    }

    if (m_platformJson.isMember("healthxUrl")) {
        m_platformHealthxUrl = m_platformJson["healthxUrl"].asString();
    } else {
        m_platformHealthxUrl = DEFAULT_PLATFORM_HEALTHX_URL;
        m_platformJson["healthxUrl"] = Json::Value(m_platformHealthxUrl);
        needSave = true;
    }

    m_appUrl = m_platformAppUrl;

    if (m_platformJson.isMember("sliceWeb")) {
        m_sliceWeb = m_platformJson["sliceWeb"].asString();
    }
    if (m_platformJson.isMember("web")) {
        m_web = m_platformJson["web"].asString();
    }
    if (m_platformJson.isMember("version")) {
        m_version = m_platformJson["version"].asString();
    }
    if (m_platformJson.isMember("report")) {
        m_report = m_platformJson["report"].asString();
    }
    if (m_platformJson.isMember("lastDomainSyncMs")) {
        m_lastDomainSyncMs = m_platformJson["lastDomainSyncMs"].asInt64();
    } else {
        m_lastDomainSyncMs = 0;
        m_platformJson["lastDomainSyncMs"] = Json::Value((long long)0);
        needSave = true;
    }

    if (needSave) {
        savePlatformConfig();
    }
}

// UNPROMOTED: FIRMWAREEXE 0x000f52bc
// UNPROMOTED_SYMBOL: _ZN6Config16initUpdateConfigEv
void Config::initUpdateConfig() {
    m_updateJson.clear();
    std::string baseDir = QCoreApplication::applicationDirPath().toStdString();
    if (baseDir.empty()) {
        baseDir = ".";
    }
    std::string serverJsonPath = baseDir + "/config/server.json";
    if (access(serverJsonPath.c_str(), F_OK) == 0) {
        Json::Reader reader;
        std::fstream ifs(serverJsonPath.c_str(), std::ios::in);
        if (ifs.is_open()) {
            Json::Value root;
            if (reader.parse(ifs, root, true)) {
                if (root.isMember("update") && root["update"].isObject()) {
                    m_updateJson = root["update"];
                }
            } else {
                qDebug() << "initUpdateConfig: parse server.json failed, use defaults";
            }
            ifs.close();
        }
    }

    if (m_updateJson.isMember("testEnv")) {
        m_updateTestEnv = m_updateJson["testEnv"].asBool();
    } else {
        m_updateTestEnv = false;
    }

    if (m_updateJson.isMember("manualEnvLock")) {
        m_manualEnvLock = m_updateJson["manualEnvLock"].asBool();
    } else {
        m_manualEnvLock = false;
    }

    if (m_updateTestEnv) {
        m_softwareId = 35;
        m_libraryId = 43;
        m_controlId = 44;
        m_kernelId = 42;
        m_platformId = 22;
    } else {
        m_softwareId = 35;
        m_libraryId = 36;
        m_controlId = 37;
        m_kernelId = 38;
        m_platformId = 29;
    }

    qDebug() << "initUpdateConfig: testEnv =" << m_updateTestEnv
             << ", softwareId =" << m_softwareId
             << ", libraryId =" << m_libraryId
             << ", controlId =" << m_controlId
             << ", kernelId =" << m_kernelId
             << ", platformId =" << m_platformId;
}

// UNPROMOTED: FIRMWAREEXE 0x000f5940
// UNPROMOTED_SYMBOL: _ZN6Config16saveUpdateConfigEv
void Config::saveUpdateConfig() {
    std::string baseDir = QCoreApplication::applicationDirPath().toStdString();
    if (baseDir.empty()) {
        baseDir = ".";
    }
    std::string configDir = baseDir + "/config";
    std::string serverJsonPath = configDir + "/server.json";
    QDir().mkpath(QString::fromStdString(configDir));

    Json::Value root;
    if (access(serverJsonPath.c_str(), F_OK) == 0) {
        Json::Reader reader;
        std::fstream ifs(serverJsonPath.c_str(), std::ios::in);
        if (ifs.is_open()) {
            if (!reader.parse(ifs, root, true)) {
                root = Json::Value();
            }
            ifs.close();
        }
    }

    root["update"] = m_updateJson;

    std::fstream ofs(serverJsonPath.c_str(), std::ios::out | std::ios::trunc);
    if (ofs.is_open()) {
        ofs << root.toStyledString();
        sync();
        ofs.close();
    } else {
        qDebug() << "saveUpdateConfig: open server.json for writing failed:" << serverJsonPath.c_str();
    }
}

// CONTEXT-ONLY (already matched: 0x000f609c _ZN6Config16setManualEnvLockEb in ff_batch10_small.cpp)
void Config::setManualEnvLock(bool v) {
    m_mutex.lock();
    m_manualEnvLock = v;
    m_updateJson["manualEnvLock"] = Json::Value(v);
    saveUpdateConfig();
    m_mutex.unlock();
    qDebug() << __func__ << 2533 << "manualEnvLock =" << v;
}

// ADDRESS: FIRMWAREEXE 0x000f6238
// SYMBOL: _ZN6Config16setUpdateTestEnvEb
void Config::setUpdateTestEnv(bool testEnv) {
    m_mutex.lock();
    m_updateTestEnv = testEnv;
    m_updateJson["testEnv"] = Json::Value(testEnv);
    saveUpdateConfig();

    m_platformAppUrl = testEnv ? TEST_PLATFORM_APP_URL : DEFAULT_PLATFORM_APP_URL;
    m_appUrl = m_platformAppUrl;
    m_platformJson["appUrl"] = Json::Value(m_platformAppUrl);
    savePlatformConfig();

    std::string bootstrapUrl = m_bootstrapUrl;
    std::string appUrl = m_platformAppUrl;
    m_mutex.unlock();

    qDebug() << __FUNCTION__ << 2559
             << "testEnv =" << testEnv
             << ", bootstrapUrl =" << bootstrapUrl.c_str()
             << ", appUrl =" << appUrl.c_str();
}
