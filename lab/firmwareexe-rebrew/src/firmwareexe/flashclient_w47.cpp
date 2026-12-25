#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QString>

static const char *__attribute__((used)) s_flashclient_w47_rodata_anchor() { return __func__; }

class CloudClient {
public:
    void run();
    void stop();
};

class FlashClient : public QObject {
public:
    bool m_isStart;              // +0x08
    bool m_isRegistered;         // +0x09
    uint8_t pad_0a[0x06];
    CloudClient *m_cloud;        // +0x10
    uint8_t pad_14[0x04];
    pthread_t m_printThread;     // +0x18
    pthread_t m_regThread;       // +0x1c

    static void *monitorThread(void *arg);

    int machineStatusMonitor();
};

// ADDRESS: FIRMWAREEXE 0x00104858
// SYMBOL: _ZN11FlashClient20machineStatusMonitorEv
int FlashClient::machineStatusMonitor()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__;
    m_cloud->run();
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 4 * 1024 * 1024);
    int ret = pthread_create(&m_printThread, &attr, monitorThread, this);
    if (ret == 0) {
        size_t stacksize;
        pthread_attr_getstacksize(&attr, &stacksize);
        pthread_attr_destroy(&attr);
        qDebug() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
        pthread_detach(m_printThread);
    } else {
        qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << "create pthread error";
        pthread_attr_destroy(&attr);
        ret = -1;
    }
    return ret;
}
