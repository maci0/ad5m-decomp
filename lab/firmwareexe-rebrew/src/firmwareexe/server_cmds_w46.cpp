#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <pthread.h>
#include <memory>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>

static const char *__attribute__((used)) s_server_cmds_w46_rodata_anchor() { return __func__; }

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

enum Machine_Status {
    Machine_Status_Idle = 0
};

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
    Machine_Status getMainMachineStatus();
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

    void sig_printAction(std::string action);

    int cmd_G92(const std::string &param, std::string &rsp);
    int cmd_M24(std::string &rsp);
    int cmd_M27(std::string &rsp);
    int cmd_M106(const std::string &param, std::string &rsp);
    int cmd_M107(const std::string &param, std::string &rsp);
    int cmd_M114(std::string &rsp);
};

// ADDRESS: FIRMWAREEXE 0x000fa5f4
// SYMBOL: _ZN14ServerListener7cmd_G92ERKSsRSs
int ServerListener::cmd_G92(const std::string &param, std::string &rsp)
{
    cmd_default("G", 92, "", rsp);
    if (MainWindow::instMainWindow->getMainMachineStatus() == Machine_Status_Idle) {
        m_serialObject->sendGcodeCmd("G92 " + QString::fromStdString(param).trimmed(), true, API_TYPE_0, false, false);
    }
    return 0;
}

// UNPROMOTED: 0x000fb100
// UNPROMOTED_SYMBOL: _ZN14ServerListener7cmd_M24ERSs
int ServerListener::cmd_M24(std::string &rsp)
{
    cmd_default("M", 24, "", rsp);
    qDebug() << "ack: " << QString::fromStdString(rsp);
    emit sig_printAction("continue");
    return 0;
}

// UNPROMOTED: 0x000fb70c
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
        layer = "Layer: " + Print::instPrint->getLayerValue() + "\r\n";
    }
    rsp += layer.toStdString();
    rsp += "ok\r\n";
    qDebug() << "ack: " << QString::fromStdString(rsp);
    return 0;
}

// UNPROMOTED: 0x000fbb50
// UNPROMOTED_SYMBOL: _ZN14ServerListener8cmd_M106ERKSsRSs
int ServerListener::cmd_M106(const std::string &param, std::string &rsp)
{
    qDebug() << "M106 args: " << QString::fromStdString(param);
    cmd_default("M", 106, "", rsp);
    QString str = QString().fromStdString(param);
    if (str.contains("T0")) {
        m_serialObject->sendGcodeCmd(QString("M106 S255 T0"), true, API_TYPE_0, false, false);
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo().fan1 = true;
    } else {
        m_serialObject->sendGcodeCmd(QString("M106 S255 T1"), true, API_TYPE_0, false, false);
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo().fan0 = true;
    }
    return 0;
}

// UNPROMOTED: 0x000fbe3c
// UNPROMOTED_SYMBOL: _ZN14ServerListener8cmd_M107ERKSsRSs
int ServerListener::cmd_M107(const std::string &param, std::string &rsp)
{
    cmd_default("M", 107, "", rsp);
    qDebug() << "M107 args: " << QString::fromStdString(param);
    QString str = QString().fromStdString(param);
    if (str.contains("T0")) {
        m_serialObject->sendGcodeCmd(QString("M107"), true, API_TYPE_0, false, false);
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo().fan1 = false;
    } else {
        m_serialObject->sendGcodeCmd(QString("M107"), true, API_TYPE_0, false, false);
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo().fan0 = false;
    }
    return 0;
}

// UNPROMOTED: 0x000fc4b4
// UNPROMOTED_SYMBOL: _ZN14ServerListener8cmd_M114ERSs
int ServerListener::cmd_M114(std::string &rsp)
{
    QString str = m_serialObject->sendGcodeCmd(QString("M114"), true, API_TYPE_0, false, false);
    QString pos = str.replace(QString("A"), QString("E")).trimmed();
    rsp = "CMD M114 Received.\r\n";
    if (pos.isEmpty()) {
        rsp += "X:10 Y:10 Z:10 A:5 B:0\r\n";
    } else {
        rsp += (pos + " B:0\r\n").toStdString();
    }
    rsp += "ok\r\n";
    qDebug() << "ack: " << QString::fromStdString(rsp);
    return 0;
}
