#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <iostream>
#include <string>

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

extern "C" void nim_client_cleanup(void *arg);

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

class NimManager : public QObject {
public:
    static NimManager *instNimManager;

    std::string m_s08;  // +0x08
    std::string m_s0c;  // +0x0c
    char m_pad10[8];    // +0x10..0x17
    std::string m_s18;  // +0x18
    std::string m_s1c;  // +0x1c
    std::string m_s20;  // +0x20
    char m_pad24[8];    // +0x24..0x2b
    std::string m_s2c;  // +0x2c

    virtual ~NimManager();
};

NimManager *NimManager::instNimManager = 0;

// ADDRESS: FIRMWAREEXE 0x00255368
// SYMBOL: _ZN10NimManagerD2Ev
NimManager::~NimManager() {
    qDebug() << "../source/app/nimManager.cpp" << __func__;
    nim_client_cleanup(0);
    instNimManager = 0;
}
