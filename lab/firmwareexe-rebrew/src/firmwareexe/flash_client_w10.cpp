#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <pthread.h>
#include <stdint.h>
#include <unistd.h>
#include <string>

// Prime .rodata .LANCHOR0+0 so __func__ pools via ldr [pc].
static const char *__attribute__((used)) s_flash_client_w10_rodata_anchor() { return __func__; }

class MainWindow {
public:
    static MainWindow *instMain;
    uint8_t m_pad00[0x130];
    int m_cloudStatus; // +0x130
};

class CloudClient {
public:
    void stop();
};

class FlashClient : public QObject {
public:
    bool m_isStart;          // +0x08
    bool m_isRegistered;     // +0x09
    uint8_t m_pad0a[0x10 - 0x0a];
    CloudClient *m_cloud;    // +0x10
    uint8_t m_pad14[0x1c - 0x14];
    pthread_t m_regThread;   // +0x1c

    void sig_cloudstartprint(QString path, bool b1, bool b2, bool b3);
    void cancelthreadPrint();
    void startPrintFile(QString path);
    void clouldStop();
};

// ADDRESS: FIRMWAREEXE 0x00105064
// SYMBOL: _ZN11FlashClient14startPrintFileE7QString
void FlashClient::startPrintFile(QString path) {
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << "signal start cloud print";
    sync();
    sig_cloudstartprint(path, true, true, false);
}

// UNPROMOTED: FlashClient::clouldStop (0x00108ec0, 568 B) near-miss (204/568 at iug=100, exact body except first ~QDebug() outlining)
void FlashClient::clouldStop() {
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__;
    if (!m_isRegistered && m_regThread != 0) {
        pthread_cancel(m_regThread);
        pthread_join(m_regThread, 0);
        qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << "...cancelRegistrionPthread....";
        m_regThread = 0;
    }
    if (m_isStart) {
        cancelthreadPrint();
        m_cloud->stop();
        MainWindow::instMain->m_cloudStatus = 0;
        m_isStart = false;
    }
}
