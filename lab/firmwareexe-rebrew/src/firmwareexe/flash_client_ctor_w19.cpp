#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <string>
#include <iostream>

#include <QObject>
#include <QString>
#include <QTextStream>
#include <QDebug>

static const QString ICON_PATH = ":/res/icon/";

namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

class CloudClient {
public:
    uint8_t pad[0x1a4];
    CloudClient(const std::string &url, int a, long b);
};

struct PrinterInfo {
    std::string s0;   // +0x00
    std::string s1;   // +0x04
    std::string s2;   // +0x08
    std::string s3;   // +0x0c
    std::string s4;   // +0x10
    std::string s5;   // +0x14
    std::string s6;   // +0x18
    std::string s7;   // +0x1c
    uint32_t w20;     // +0x20
    uint32_t w24;     // +0x24
    std::string s8;   // +0x28
    std::string s9;   // +0x2c
};

struct StatusInfo {
    std::string m_str_50;     // +0x50
    std::string m_str_54;     // +0x54
    std::string m_str_58;     // +0x58
    std::string m_str_5c;     // +0x5c
    std::string m_str_60;     // +0x60
    uint32_t m_word64;        // +0x64
    std::string m_str_68;     // +0x68
    std::string m_str_6c;     // +0x6c
    std::string m_str_70;     // +0x70
    std::string m_str_74;     // +0x74
    std::string m_str_78;     // +0x78
    std::string m_str_7c;     // +0x7c
    std::string m_str_80;     // +0x80
    uint32_t m_word84;        // +0x84
    uint32_t m_word88;        // +0x88
    uint32_t m_word8c;        // +0x8c
    std::string m_str_90;     // +0x90
    std::string m_str_94;     // +0x94
    uint32_t m_word98;        // +0x98
    std::string m_str_9c;     // +0x9c
    std::string m_str_a0;     // +0xa0
    std::string m_str_a4;     // +0xa4
    std::string m_str_a8;     // +0xa8
    uint32_t m_wordAc;        // +0xac
    uint32_t m_wordB0;        // +0xb0
    uint32_t m_wordB4;        // +0xb4
    uint32_t m_wordsB8[8];    // +0xb8..+0xd7
    uint32_t m_wordD8;        // +0xd8
    std::string m_str_dc;     // +0xdc
};

class FlashClient : public QObject {
    Q_OBJECT
public:
    bool m_isStart;               // +0x08
    bool m_isRegistered;          // +0x09
    uint8_t pad_0a[2];            // +0x0a..+0x0b
    std::string m_cloudUrl;       // +0x0c
    CloudClient *m_cloud;         // +0x10
    std::string m_dataDir;        // +0x14
    pthread_t m_tidReg;           // +0x18
    uint32_t m_word1c;            // +0x1c
    PrinterInfo m_info;           // +0x20..+0x4f
    StatusInfo m_status;          // +0x50..+0xdf
    int m_downloadProgress;       // +0xe0
    pthread_mutex_t m_statusMutex; // +0xe4
    pthread_mutex_t m_dlMutex;    // +0xfc

    FlashClient(const PrinterInfo &info, const std::string &url);
};

static_assert(offsetof(FlashClient, m_info) == 0x20, "m_info");
static_assert(offsetof(FlashClient, m_status) == 0x50, "m_status");
static_assert(offsetof(FlashClient, m_statusMutex) == 0xe4, "m_statusMutex");
static_assert(offsetof(FlashClient, m_dlMutex) == 0xfc, "m_dlMutex");

static const char *__attribute__((used)) s_flash_client_ctor_rodata_anchor() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x00102b64
// SYMBOL: _ZN11FlashClientC1ERK11PrinterInfoRKSs
FlashClient::FlashClient(const PrinterInfo &info, const std::string &url)
    : m_cloudUrl(url), m_dataDir("/data"), m_info(info)
{
    qCritical() << "../source/cloud/FlashClient.cpp" << "FlashClient" << " cloudseverurl " << QString::fromStdString(m_cloudUrl);
    m_cloud = new CloudClient(m_cloudUrl, 10, 10);
    pthread_mutex_init(&m_statusMutex, NULL);
    pthread_mutex_init(&m_dlMutex, NULL);
    m_tidReg = 0;
    m_word1c = 0;
    m_isStart = false;
    m_isRegistered = false;
}
