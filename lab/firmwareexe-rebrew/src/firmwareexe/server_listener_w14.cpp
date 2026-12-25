#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <memory>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>

static const char *__attribute__((used)) s_server_listener_w14_rodata_anchor() { return __func__; }

namespace ffsdk {
struct DeviceEvent;
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    bool tryLock();
    void unlock();
    pthread_mutex_t *mutex();
};

class MutexLocker {
public:
    explicit MutexLocker(Mutex *mutex);
    ~MutexLocker();
private:
    Mutex *m_mutex;
};

template <typename T>
class Singleton {
public:
    static T *instance() {
        if (!m_instance) {
            MutexLocker lock(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }
private:
    static std::unique_ptr<T> m_instance;
    static Mutex m_mutex;
};

class CommServer {
public:
    enum CommMode {
        MODE_CMD = 0,
        MODE_DATA = 1
    };
    class CommListener {
    public:
        static const char *MachineStatusMsg[8];
        static const char *MotionModeMsg[8];
        CommListener();
        virtual ~CommListener() {}
        virtual void cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled);
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        virtual void deviceEvent(const DeviceEvent &event);
        virtual int cmd_default(const std::string &ip, int port,
                                const std::string &cmd, std::string &rsp);
    };
};
} // namespace ffsdk

enum APIType {
    API_TYPE_0 = 0
};

struct FanInfoData {
    bool fan0;
    bool fan1;
    bool chamberFan;
    uint8_t pad[0x21];
};

class FanRunInfo {
public:
    uint8_t pad[0x24];
    FanRunInfo();
    ~FanRunInfo();
    FanInfoData &getFanInfo();
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    bool getOpenLed();
    void setOpenLed(bool open);
};

class Print {
public:
    static Print *instPrint;
    float getProgressValue();
    QString getLayerValue();
};

class SerialObject {
public:
    QString sendGcodeCmd(QString cmd, bool b1, APIType api, bool b2, bool b3);
};

class ServerListener : public QObject, public ffsdk::CommServer::CommListener {
public:
    uint8_t pad_0c[0x84];           // +0x0c..+0x8f
    int64_t m_totalSize;            // +0x90..+0x97
    int64_t m_currentSize;          // +0x98..+0x9f
    int64_t m_oldSize;              // +0xa0..+0xa7
    QFile m_file;                   // +0xa8..+0xaf
    int m_sendFileCount;            // +0xb0
    QTimer *m_checkSendFileTimer;   // +0xb4
    uint8_t pad_b8[0x60];           // +0xb8..+0x117
    SerialObject *m_serialObject;   // +0x118

    void sig_cloudDownloadProgressClose();

    int cmd_M27(std::string &rsp);
    int cmd_M114(std::string &rsp);
    int cmd_M146(const std::string &param, std::string &rsp);
    int cmd_M651(std::string &rsp);
    int cmd_M652(std::string &rsp);
    void slot_checkSendFile();
};

// UNPROMOTED: 0x0fb70c size 658
// UNPROMOTED_SYMBOL: _ZN14ServerListener7cmd_M27ERSs
int ServerListener::cmd_M27(std::string &rsp)
{
    char buf[1024];
    int val = 0;
    rsp = "CMD M27 Received.\r\n";
    if (Print::instPrint != NULL) {
        val = (int)(Print::instPrint->getProgressValue() * 100.0f);
    }
    sprintf(buf, "SD printing byte %lld/%lld\r\n", (long long)val, 100LL);
    rsp += buf;
    QString layer("Layer: 0/0\r\n");
    if (Print::instPrint != NULL) {
        layer = QString("Layer: ") + Print::instPrint->getLayerValue() + QString("\r\n");
    }
    rsp += layer.toStdString();
    rsp += "ok\r\n";
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// UNPROMOTED: 0x0fc4b4 size 664
// UNPROMOTED_SYMBOL: _ZN14ServerListener8cmd_M114ERSs
int ServerListener::cmd_M114(std::string &rsp)
{
    QString str = m_serialObject->sendGcodeCmd(QString("M114"), true, API_TYPE_0, false, false);
    QString pos = str.replace(QString("A"), QString("E")).trimmed();
    rsp = "CMD M114 Received.\r\n";
    if (pos.isEmpty()) {
        rsp += "X:10 Y:10 Z:10 A:5 B:0\r\n";
    } else {
        rsp += (pos + QString(" B:0\r\n")).toStdString();
    }
    rsp += "ok\r\n";
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000fd9c0
// SYMBOL: _ZN14ServerListener8cmd_M146ERKSsRSs
int ServerListener::cmd_M146(const std::string &param, std::string &rsp)
{
    cmd_default("M", 146, "", rsp);
    qDebug() << "M146 ack: " << QString().fromStdString(param);
    if (MainWindow::instMainWindow->getOpenLed()) {
        MainWindow::instMainWindow->setOpenLed(false);
        m_serialObject->sendGcodeCmd(QString("SET_LED LED=chamber_led WHITE=0"), true, API_TYPE_0, false, false);
    } else {
        MainWindow::instMainWindow->setOpenLed(true);
        m_serialObject->sendGcodeCmd(QString("SET_LED LED=chamber_led WHITE=1"), true, API_TYPE_0, false, false);
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000fe4ac
// SYMBOL: _ZN14ServerListener8cmd_M651ERSs
int ServerListener::cmd_M651(std::string &rsp)
{
    cmd_default("M", 651, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    m_serialObject->sendGcodeCmd(QString("SET_FAN_SPEED FAN=chamber_fan SPEED=1"), true, API_TYPE_0, false, false);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo().chamberFan = true;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000fe6f4
// SYMBOL: _ZN14ServerListener8cmd_M652ERSs
int ServerListener::cmd_M652(std::string &rsp)
{
    cmd_default("M", 652, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    m_serialObject->sendGcodeCmd(QString("SET_FAN_SPEED FAN=chamber_fan SPEED=0"), true, API_TYPE_0, false, false);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo().chamberFan = false;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000fff30
// SYMBOL: _ZN14ServerListener18slot_checkSendFileEv
void ServerListener::slot_checkSendFile()
{
    qDebug() << "FlashPrint send file current size:" << m_currentSize
             << " old size:" << m_oldSize
             << " total size:" << m_totalSize;
    if (m_currentSize < m_totalSize) {
        if (m_currentSize != m_oldSize) {
            m_oldSize = m_currentSize;
            m_sendFileCount = 0;
        } else {
            m_sendFileCount++;
            if (m_sendFileCount > 10) {
                qDebug() << "../source/common/ServerListener.cpp" << __FUNCTION__ << "send file time out";
                printf("send file time out");
                m_oldSize = 0;
                m_sendFileCount = 0;
                m_checkSendFileTimer->stop();
                m_file.close();
                m_file.remove();
                emit sig_cloudDownloadProgressClose();
            }
        }
    } else {
        m_oldSize = 0;
        m_sendFileCount = 0;
        m_checkSendFileTimer->stop();
    }
}
