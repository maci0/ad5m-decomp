#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <string>
#include <iostream>

#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>

class QDebug {
    struct Stream {
        inline __attribute__((always_inline)) Stream(QtMsgType t) : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    inline __attribute__((always_inline)) QDebug(QtMsgType t) : stream(new Stream(t)) {}
    inline QDebug(const QDebug &o) : stream(o.stream) { ++stream->ref; }
    ~QDebug();
    QDebug &operator<<(const char *t);
};
inline __attribute__((always_inline)) QDebug qCritical() { return QDebug(QtCriticalMsg); }

static const QString ICON_PATH = ":/res/icon/";

namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

namespace Json {
enum ValueType { nullValue = 0 };
class Value {
public:
    uint8_t pad[0x18];
    Value(ValueType type = nullValue);
    ~Value();
};
} // namespace Json

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
};
} // namespace ffsdk

class HttpCmdManager {
public:
    void stop();
};

class GlobalDomainManager {
public:
    void stop();
};

struct AppRegInfo {
    uint8_t pad[0x80];
    ~AppRegInfo();
};

struct AppPostStatus {
    uint8_t pad[0x108];
    ~AppPostStatus();
};

class AppClient : public QObject {
    Q_OBJECT
public:
    uint8_t pad_08[0x08];                 // +0x08..+0x0f
    AppRegInfo m_regInfo;                 // +0x10..+0x8f
    AppPostStatus m_postStatus;           // +0x90..+0x197
    std::string m_s198;                   // +0x198
    std::string m_s19c;                   // +0x19c
    std::string m_s1a0;                   // +0x1a0
    std::string m_s1a4;                   // +0x1a4
    std::string m_s1a8;                   // +0x1a8
    uint32_t m_w1ac;                      // +0x1ac
    std::string m_s1b0;                   // +0x1b0
    std::string m_s1b4;                   // +0x1b4
    std::string m_s1b8;                   // +0x1b8
    std::string m_s1bc;                   // +0x1bc
    uint8_t pad_1c0[0x3c];                // +0x1c0..+0x1fb
    std::string m_s1fc;                   // +0x1fc
    std::string m_s200;                   // +0x200
    std::string m_s204;                   // +0x204
    std::string m_s208;                   // +0x208
    std::string m_s20c;                   // +0x20c
    std::string m_s210;                   // +0x210
    std::string m_s214;                   // +0x214
    std::string m_s218;                   // +0x218
    std::string m_s21c;                   // +0x21c
    std::string m_s220;                   // +0x220
    std::string m_s224;                   // +0x224
    std::string m_s228;                   // +0x228
    std::string m_s22c;                   // +0x22c
    std::string m_s230;                   // +0x230
    std::string m_s234;                   // +0x234
    ffsdk::Mutex m_m238;                  // +0x238..+0x24f
    ffsdk::Mutex m_m250;                  // +0x250..+0x267
    uint8_t pad_268[0x10];                // +0x268..+0x277
    std::string m_s278;                   // +0x278
    std::string m_s27c;                   // +0x27c
    uint8_t pad_280[0x08];                // +0x280..+0x287
    std::string m_s288;                   // +0x288
    std::string m_s28c;                   // +0x28c
    std::string m_s290;                   // +0x290
    uint8_t pad_294[0x08];                // +0x294..+0x29b
    HttpCmdManager *m_httpCmdMgr;         // +0x29c
    std::string m_s2a0;                   // +0x2a0
    std::string m_s2a4;                   // +0x2a4
    std::string m_s2a8;                   // +0x2a8
    std::string m_s2ac;                   // +0x2ac
    std::string m_s2b0;                   // +0x2b0
    std::string m_s2b4;                   // +0x2b4
    std::string m_s2b8;                   // +0x2b8
    std::string m_s2bc;                   // +0x2bc
    std::string m_s2c0;                   // +0x2c0
    std::string m_s2c4;                   // +0x2c4
    std::string m_s2c8;                   // +0x2c8
    std::string m_s2cc;                   // +0x2cc
    uint8_t pad_2d0[0x10];                // +0x2d0..+0x2df
    std::string m_s2e0;                   // +0x2e0
    pthread_mutex_t m_pm2e4;              // +0x2e4..+0x2fb
    GlobalDomainManager *m_globalDomainMgr; // +0x2fc
    uint32_t m_w300;                      // +0x300
    pthread_mutex_t m_pm304;              // +0x304..+0x31b
    pthread_mutex_t m_pm31c;              // +0x31c..+0x333
    pthread_mutex_t m_pm334;              // +0x334..+0x34b
    ffsdk::Mutex m_m34c;                  // +0x34c..+0x363
    ffsdk::Mutex m_m364;                  // +0x364..+0x37b
    uint32_t m_w37c;                      // +0x37c
    pthread_mutex_t m_pm380;              // +0x380..+0x397
    ffsdk::Mutex m_m398;                  // +0x398..+0x3af
    ffsdk::Mutex m_m3b0;                  // +0x3b0..+0x3c7
    std::string m_s3c8;                   // +0x3c8
    std::string m_s3cc;                   // +0x3cc
    std::string m_s3d0;                   // +0x3d0
    uint8_t pad_3d4[0x0c];                // +0x3d4..+0x3df
    QString m_q3e0;                       // +0x3e0
    std::string m_s3e4;                   // +0x3e4
    std::string m_s3e8;                   // +0x3e8
    uint8_t pad_3ec[0x1c];                // +0x3ec..+0x407
    ffsdk::Mutex m_m408;                  // +0x408..+0x41f
    std::string m_s420;                   // +0x420
    std::string m_s424;                   // +0x424
    Json::Value m_j428;                   // +0x428..+0x43f

    virtual ~AppClient();
};

static_assert(offsetof(AppClient, m_httpCmdMgr) == 0x29c, "m_httpCmdMgr");
static_assert(offsetof(AppClient, m_globalDomainMgr) == 0x2fc, "m_globalDomainMgr");
static_assert(offsetof(AppClient, m_pm380) == 0x380, "m_pm380");
static_assert(offsetof(AppClient, m_q3e0) == 0x3e0, "m_q3e0");
static_assert(offsetof(AppClient, m_j428) == 0x428, "m_j428");

static const char *__attribute__((used)) s_app_client_dtor_rodata_anchor() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x001b5ff4
// SYMBOL: _ZN9AppClientD1Ev
AppClient::~AppClient()
{
    qCritical() << "../source/app/appClient.cpp" << __func__;
    if (m_httpCmdMgr) {
        m_httpCmdMgr->stop();
    }
    if (m_globalDomainMgr) {
        m_globalDomainMgr->stop();
    }
    pthread_mutex_destroy(&m_pm304);
    pthread_mutex_destroy(&m_pm380);
    pthread_mutex_destroy(&m_pm31c);
    pthread_mutex_destroy(&m_pm334);
    pthread_mutex_destroy(&m_pm2e4);
}
