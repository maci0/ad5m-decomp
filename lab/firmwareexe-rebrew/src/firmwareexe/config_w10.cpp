#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <unistd.h>
#include <fstream>
#include <string>
#include <map>

#include <QtCore/QDebug>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_config_w10_rodata_anchor() { return __func__; }

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex; // +0x00
    void lock();
    void unlock();
};
}

namespace Json {
class Value {
public:
    class CZString {
    public:
        const char *cstr_;
        unsigned int storage_;
        bool operator<(const CZString &other) const;
    };
    typedef std::map<CZString, Value> ObjectValues;
    union ValueHolder {
        int64_t int_;
        uint64_t uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_;
    } value_;
    unsigned int bits_;
    void *comments_;
    long start_;
    long limit_;

    Value();
    Value(bool value);
    Value(int value);
    Value(const std::string &value);
    Value(const Value &other);
    ~Value();
    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    bool isMember(const char *key) const;
    int asInt() const;
    std::string toStyledString() const;
};
}

class Config : public Json::Value {
public:
    uint8_t m_pad18[0x20 - 0x18];
    Json::Value m_log;                // +0x20
    uint8_t m_pad38[0x268 - 0x38];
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
    uint8_t m_pad2aa[0x2c0 - 0x2aa];
    Json::Value m_updateJson;         // +0x2c0
    uint8_t m_pad2d8[0x2f0 - 0x2d8];
    ffsdk::Mutex m_mutex;             // +0x2f0

    static __attribute__((aligned(8))) std::string DEFAULT_PLATFORM_APP_URL;
    static std::string DEFAULT_PLATFORM_HEALTHX_URL;
    static std::string TEST_PLATFORM_APP_URL;

    int writeToConfig();
    void initLogConfig();
    int getLogLevel();
    std::string getLogSaveDir();
    void setLogLevel(int level);
    void setLogSaveDir(const std::string &dir);
    void savePlatformConfig();
    void saveUpdateConfig();
    void setUpdateTestEnv(bool testEnv);
};

// ADDRESS: FIRMWAREEXE 0x000ecd80
// SYMBOL: _ZN6Config13writeToConfigEv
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

// ADDRESS: FIRMWAREEXE 0x000ed67c
// SYMBOL: _ZN6Config13initLogConfigEv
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

// UNPROMOTED: TU-context sibling for inline-unit-growth budget (0x000f6238 _ZN6Config16setUpdateTestEnvEb, near-miss)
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
    qDebug() << __func__ << 2559
             << "testEnv =" << (testEnv ? "true" : "false")
             << ", bootstrapUrl =" << bootstrapUrl.c_str()
             << ", appUrl =" << appUrl.c_str();
}
