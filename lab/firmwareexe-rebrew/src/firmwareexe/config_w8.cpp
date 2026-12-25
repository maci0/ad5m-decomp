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
static const char *__attribute__((used)) s_config_w8_rodata_anchor() { return __func__; }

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
    Value(int value);
    Value(const Value &other);
    ~Value();
    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    bool isMember(const char *key) const;
    int asInt() const;
};
}

class Config : public Json::Value {
public:
    uint8_t m_pad18[0x20 - 0x18];
    Json::Value m_log;           // +0x20
    uint8_t m_pad38[0x8c - 0x38];
    int m_offsetBuild;           // +0x8c
    uint8_t m_pad90[0xb0 - 0x90];
    Json::Value m_general;       // +0xb0
    uint8_t m_padc8[0x2f0 - 0xc8];
    ffsdk::Mutex m_mutex;        // +0x2f0

    void writeToConfig();
    int getLogLevel();
    void setLogLevel(int level);
    std::string getLogSaveDir();
    void setLogSaveDir(const std::string &dir);
    std::string getSelectExtruder();

    void initLogConfig();
    int getSelectExtruderTemp();
    void setOffsetBuild(int offset);
    int getOffsetBuild();
};

// UNPROMOTED: FIRMWAREEXE 0x000ed67c _ZN6Config13initLogConfigEv (near-miss, 222 B)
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

// ADDRESS: FIRMWAREEXE 0x000ee260
// SYMBOL: _ZN6Config21getSelectExtruderTempEv
int Config::getSelectExtruderTemp() {
    m_mutex.lock();
    std::string s = getSelectExtruder();
    QString str = QString::fromStdString(s);
    if (str.length() == 7) {
        int temp = str.mid(str.indexOf('-') + 1, str.length() - str.indexOf('-') - 1).toInt(0, 10);
        m_mutex.unlock();
        return temp;
    }
    return 265;
}

// ADDRESS: FIRMWAREEXE 0x000f353c
// SYMBOL: _ZN6Config14setOffsetBuildEi
void Config::setOffsetBuild(int offset) {
    m_mutex.lock();
    qDebug() << "../source/config/Config.cpp" << __FUNCTION__;
    m_offsetBuild = offset;
    m_general["buildOffset"] = Json::Value(offset);
    (*this)["general"] = Json::Value(m_general);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f36bc
// SYMBOL: _ZN6Config14getOffsetBuildEv
int Config::getOffsetBuild() {
    m_mutex.lock();
    qDebug() << "../source/config/Config.cpp" << __FUNCTION__;
    if (m_general.isMember("buildOffset")) {
        m_offsetBuild = m_general["buildOffset"].asInt();
    } else {
        m_mutex.unlock();
        setOffsetBuild(0);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return m_offsetBuild;
}
