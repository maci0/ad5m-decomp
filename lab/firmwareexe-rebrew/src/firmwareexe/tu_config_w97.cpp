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

class Config : public Json::Value {
public:
    uint8_t m_pad18[0x268 - 0x18];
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

    void savePlatformConfig();
    void initUpdateConfig();
    void saveUpdateConfig();
};

#ifdef _W97_STR_PAD
#define _W97_DEFINE_STR_PAD(N)                                                                \
    void _w97_pad_str_##N(std::string &a, std::string &b, std::string &c, const char *p) {    \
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
_W97_DEFINE_STR_PAD(0)
_W97_DEFINE_STR_PAD(1)
_W97_DEFINE_STR_PAD(2)
_W97_DEFINE_STR_PAD(3)
_W97_DEFINE_STR_PAD(4)
_W97_DEFINE_STR_PAD(5)
_W97_DEFINE_STR_PAD(6)
_W97_DEFINE_STR_PAD(7)
_W97_DEFINE_STR_PAD(8)
_W97_DEFINE_STR_PAD(9)
_W97_DEFINE_STR_PAD(10)
_W97_DEFINE_STR_PAD(11)
_W97_DEFINE_STR_PAD(12)
_W97_DEFINE_STR_PAD(13)
_W97_DEFINE_STR_PAD(14)
_W97_DEFINE_STR_PAD(15)
#endif

// ADDRESS: FIRMWAREEXE 0x000f3f5c
// SYMBOL: _ZN6Config18savePlatformConfigEv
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
        std::fstream ifs;
        ifs.open(serverJsonPath.c_str(), std::ios::in);
        if (ifs.is_open()) {
            if (!reader.parse(ifs, root, true)) {
                root = Json::Value();
            }
            ifs.close();
        }
    }

    root["platform"] = m_platformJson;

    std::fstream ofs;
    ofs.open(serverJsonPath.c_str(), std::ios::out | std::ios::trunc);
    if (ofs.is_open()) {
        ofs << root.toStyledString();
        sync();
        ofs.close();
    } else {
        qDebug() << "savePlatformConfig: open server.json for writing failed:" << serverJsonPath.c_str();
    }
}

// ADDRESS: FIRMWAREEXE 0x000f52bc
// SYMBOL: _ZN6Config16initUpdateConfigEv
void Config::initUpdateConfig() {
    m_updateJson.clear();
    std::string baseDir = QCoreApplication::applicationDirPath().toStdString();
    if (baseDir.empty()) {
        baseDir = ".";
    }
    std::string serverJsonPath = baseDir + "/config/server.json";
    if (access(serverJsonPath.c_str(), F_OK) == 0) {
        Json::Reader reader;
        std::fstream ifs;
        ifs.open(serverJsonPath.c_str(), std::ios::in);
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

// ADDRESS: FIRMWAREEXE 0x000f5940
// SYMBOL: _ZN6Config16saveUpdateConfigEv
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
        std::fstream ifs;
        ifs.open(serverJsonPath.c_str(), std::ios::in);
        if (ifs.is_open()) {
            if (!reader.parse(ifs, root, true)) {
                root = Json::Value();
            }
            ifs.close();
        }
    }

    root["update"] = m_updateJson;

    std::fstream ofs;
    ofs.open(serverJsonPath.c_str(), std::ios::out | std::ios::trunc);
    if (ofs.is_open()) {
        ofs << root.toStyledString();
        sync();
        ofs.close();
    } else {
        qDebug() << "saveUpdateConfig: open server.json for writing failed:" << serverJsonPath.c_str();
    }
}
