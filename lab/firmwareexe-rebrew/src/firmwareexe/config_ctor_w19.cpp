#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <string>
#include <iostream>

#include <QString>
#include <QTextStream>

class QDebug {
    struct Stream {
        Stream(QtMsgType t) : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    inline QDebug(const QDebug &o) : stream(o.stream) { ++stream->ref; }
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    inline QDebug &operator<<(const char *t) { stream->ts << QString::fromAscii(t); return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << '\"' << t << '\"'; return maybeSpace(); }
};
inline QDebug qDebug() { return QDebug(QtDebugMsg); }

static const QString ICON_PATH = ":/res/icon/";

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

struct general_config {
    uint32_t w00;              // +0x38
    std::string s04;           // +0x3c
    uint32_t w08[6];           // +0x40..+0x57
    std::string s20;           // +0x58
    std::string s24;           // +0x5c
    std::string s28;           // +0x60
    std::string s2c;           // +0x64
    std::string s30;           // +0x68
    std::string s34;           // +0x6c
    std::string s38;           // +0x70
    uint32_t w3c[15];          // +0x74..+0xaf
    ~general_config();
};

struct flash_cloud_config {
    uint32_t w00;              // +0xc8
    std::string s04;           // +0xcc
    std::string s08;           // +0xd0
    std::string s0c;           // +0xd4
    ~flash_cloud_config();
};

struct polar_cloud_config {
    uint32_t w00;              // +0xf0
    std::string s04;           // +0xf4
    std::string s08;           // +0xf8
    std::string s0c;           // +0xfc
    ~polar_cloud_config();
};

struct printeros_cloud_config {
    uint32_t w00;              // +0x118
    std::string s04;           // +0x11c
    std::string s08;           // +0x120
    uint32_t w0c;              // +0x124
    ~printeros_cloud_config();
};

struct network_config {
    uint32_t w00[2];           // +0x160..+0x167
    std::string s08;           // +0x168
    std::string s0c;           // +0x16c
    std::string s10;           // +0x170
    std::string s14;           // +0x174
    ~network_config();
};

struct web_console_config {
    uint32_t w00;              // +0x1b8
    std::string s04;           // +0x1bc
    std::string s08;           // +0x1c0
    uint32_t w0c;              // +0x1c4
    ~web_console_config();
};

struct webConsole_info {
    std::string s00;           // +0x1e0
    std::string s04;           // +0x1e4
    std::string s08;           // +0x1e8
    uint32_t w0c[8];           // +0x1ec..+0x20b
    std::string s2c;           // +0x20c
    std::string s30;           // +0x210
    std::string s34;           // +0x214
    uint32_t w38;              // +0x218
    std::string s3c;           // +0x21c
    uint32_t w40;              // +0x220
    std::string s44;           // +0x224
    ~webConsole_info();
};

struct app_user_config {
    std::string s00;           // +0x248
    std::string s04;           // +0x24c
    ~app_user_config();
};

struct platform_config {
    std::string s00;           // +0x268
    std::string s04;           // +0x26c
    std::string s08;           // +0x270
    std::string s0c;           // +0x274
    std::string s10;           // +0x278
    std::string s14;           // +0x27c
    std::string s18;           // +0x280
    std::string s1c;           // +0x284
    uint32_t w20[2];           // +0x288..+0x28f
    ~platform_config();
};

class Config : public Json::Value {
public:
    uint32_t w18;                      // +0x18
    std::string s1c;                   // +0x1c
    Json::Value v20;                   // +0x20
    general_config m_general;          // +0x38
    Json::Value vb0;                   // +0xb0
    flash_cloud_config m_flash;        // +0xc8
    Json::Value vd8;                   // +0xd8
    polar_cloud_config m_polar;        // +0xf0
    Json::Value v100;                  // +0x100
    printeros_cloud_config m_pos;      // +0x118
    Json::Value v128;                  // +0x128
    uint32_t w140[2];                  // +0x140..+0x147
    Json::Value v148;                  // +0x148
    network_config m_net;              // +0x160
    Json::Value v178;                  // +0x178
    uint32_t w190[4];                  // +0x190..+0x19f
    Json::Value v1a0;                  // +0x1a0
    web_console_config m_wc;           // +0x1b8
    Json::Value v1c8;                  // +0x1c8
    webConsole_info m_wci;             // +0x1e0
    uint32_t w228;                     // +0x228
    std::string s22c;                  // +0x22c
    Json::Value v230;                  // +0x230
    app_user_config m_app;             // +0x248
    Json::Value v250;                  // +0x250
    platform_config m_plat;            // +0x268
    Json::Value v290;                  // +0x290
    uint32_t w2a8[6];                  // +0x2a8..+0x2bf
    Json::Value v2c0;                  // +0x2c0
    ffsdk::Mutex m_mutex1;             // +0x2d8
    ffsdk::Mutex m_mutex2;             // +0x2f0

    Config();
    void readFromConfig();
    void initLogConfig();
    void initGeneralConfig();
    void initFlashCloudConfig();
    void initPolarCloudConfig();
    void initPrinterosCloudConfig();
    void initCameraConfig();
    void initFilamentConfig();
    void initNetworkConfig();
    void initLeftExtruderOffset();
    void initWebConsoleConfig();
    void initAppUserInfoConfig();
    void initPlatformConfig();
    void initUpdateConfig();
    void initRootConfig();
    void writeToConfig();
    void initWebConsoleInfo();
};

static_assert(offsetof(Config, m_general) == 0x38, "m_general");
static_assert(offsetof(Config, m_flash) == 0xc8, "m_flash");
static_assert(offsetof(Config, m_polar) == 0xf0, "m_polar");
static_assert(offsetof(Config, m_pos) == 0x118, "m_pos");
static_assert(offsetof(Config, m_net) == 0x160, "m_net");
static_assert(offsetof(Config, m_wc) == 0x1b8, "m_wc");
static_assert(offsetof(Config, m_wci) == 0x1e0, "m_wci");
static_assert(offsetof(Config, m_app) == 0x248, "m_app");
static_assert(offsetof(Config, m_plat) == 0x268, "m_plat");
static_assert(offsetof(Config, m_mutex1) == 0x2d8, "m_mutex1");
static_assert(offsetof(Config, m_mutex2) == 0x2f0, "m_mutex2");

static const char *__attribute__((used)) s_config_ctor_rodata_anchor() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x000f706c
// SYMBOL: _ZN6ConfigC1Ev
Config::Config()
{
    qDebug() << "../source/config/Config.cpp" << __func__;
    readFromConfig();
    initLogConfig();
    initGeneralConfig();
    initFlashCloudConfig();
    initPolarCloudConfig();
    initPrinterosCloudConfig();
    initCameraConfig();
    initFilamentConfig();
    initNetworkConfig();
    initLeftExtruderOffset();
    initWebConsoleConfig();
    initAppUserInfoConfig();
    initPlatformConfig();
    initUpdateConfig();
    initRootConfig();
    writeToConfig();
    initWebConsoleInfo();
}
