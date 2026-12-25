#include <stdint.h>
#include <stddef.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_nim_manager_w8_rodata_anchor() { return __func__; }

class NimManager : public QObject {
public:
    uint8_t m_pad08[0x28 - 0x08];
    bool m_connected;       // +0x28
    uint8_t m_pad29[0x30 - 0x29];
    bool m_b30;             // +0x30
    bool m_b31;             // +0x31
    bool m_b32;             // +0x32
    bool m_b33;             // +0x33
    bool m_b34;             // +0x34

    int nimInit();
    void nimLogin();
    void startConnectNim();
};

// ADDRESS: FIRMWAREEXE 0x0025c584
// SYMBOL: _ZN10NimManager15startConnectNimEv
void NimManager::startConnectNim() {
    m_connected = false;
    m_b30 = false;
    if (!m_b31) {
        if (nimInit() < 0) {
            qWarning() << "../source/app/nimManager.cpp" << __FUNCTION__ << "nimInit failed";
            return;
        }
        m_b31 = true;
    }
    nimLogin();
}
