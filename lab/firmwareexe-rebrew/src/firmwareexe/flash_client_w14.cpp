#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QString>

static const char *__attribute__((used)) s_flash_client_w14_rodata_anchor() { return __func__; }

class CloudClient {
public:
    void run();
};

struct FlashStatus {
    uint8_t pad_0[0x10];
    std::string status;     // +0x10
    int int14;              // +0x14
    std::string str18;      // +0x18
    uint8_t pad_1c[0x28];
    std::string state;      // +0x44
    uint8_t pad_48[0x08];
    std::string fileName;   // +0x50
};

class FlashClient : public QObject {
public:
    bool m_isStart;              // +0x08
    uint8_t pad_09[0x07];
    CloudClient *m_cloud;        // +0x10
    uint8_t pad_14[0x04];
    pthread_t m_printThread;     // +0x18

    FlashStatus *getStatus();
    void setStatus();
    static void *monitorThread(void *arg);

    int machineStatusMonitor();
    void startPrint(QString fileName);
    int cancelthreadPrint();
};

// UNPROMOTED: 0x104858 size 796
// UNPROMOTED_SYMBOL: _ZN11FlashClient20machineStatusMonitorEv
int FlashClient::machineStatusMonitor()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__;
    m_cloud->run();
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 4 * 1024 * 1024);
    int ret = pthread_create(&m_printThread, &attr, monitorThread, this);
    if (ret != 0) {
        qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << "create pthread error";
        pthread_attr_destroy(&attr);
        return -1;
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(m_printThread);
    return 0;
}

// UNPROMOTED: 0x106fa4 size 692
// UNPROMOTED_SYMBOL: _ZN11FlashClient10startPrintE7QString
void FlashClient::startPrint(QString fileName)
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__;
    if (m_isStart) {
        FlashStatus *st = getStatus();
        QFileInfo info(fileName);
        if (st->state != "printing") {
            st->status = "busy";
            st->state = "printing";
            st->int14 = 0;
            st->str18 = "";
            st->fileName = info.fileName().toStdString();
            setStatus();
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x00108bd8
// SYMBOL: _ZN11FlashClient17cancelthreadPrintEv
int FlashClient::cancelthreadPrint()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__;
    if (m_printThread != 0) {
        pthread_cancel(m_printThread);
        pthread_join(m_printThread, NULL);
        qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << "...cancelPrintStatusMonitor....";
        m_printThread = 0;
    }
    return 0;
}
