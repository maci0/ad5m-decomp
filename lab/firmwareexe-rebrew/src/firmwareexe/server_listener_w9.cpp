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
    Machine_Status_Idle = 0,
    Machine_Status_CloudLoading = 16
};

enum APIType {
    API_TYPE_0 = 0
};

static const char *__attribute__((used)) s_server_listener_w9_rodata_anchor() { return __func__; }

class Config {
public:
    bool getLanModeStatus();
    std::string getPrinterName();
    void setPrinterName(const std::string &name);
    std::string getPrinterSerialNumber();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class MainWindow {
public:
    static MainWindow *instMainWindow;
    Machine_Status getMainMachineStatus();
};

class OrcaMulticast {
public:
    enum ConnectStatus {};
    void stop();
    void setStatus(ConnectStatus s);
};

class SerialObject {
public:
    QString sendGcodeCmd(QString cmd, bool b1, APIType api, bool b2, bool b3);
    void setPlatformHeat(int temp);
    void setConnectFlashPrint(bool connected);
};

class ServerListener : public QObject, public ffsdk::CommServer::CommListener {
public:
    static const QMetaObject staticMetaObject;
    ServerListener();
    ~ServerListener();
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);

    uint32_t m_listenerWord0c;      // +0x0c
    uint32_t m_listenerWord10;      // +0x10
    union {
        const char *m_statusNames[27]; // +0x14..+0x7f
        struct {
            const char *m_statusNamesPad[26];
            bool m_multicastCntStatus; // +0x7c
        };
    };
    OrcaMulticast *m_multicast;     // +0x80
    std::string m_printerName;      // +0x84
    std::string m_string88;         // +0x88
    uint32_t m_word8c;              // +0x8c
    int64_t m_i64_90;               // +0x90..+0x97
    int64_t m_i64_98;               // +0x98..+0x9f
    int64_t m_i64_a0;               // +0xa0..+0xa7
    QFile m_file;                   // +0xa8..+0xaf
    int m_sendFileCount;            // +0xb0
    QTimer *m_checkSendFileTimer;   // +0xb4
    QTimer *m_checkHeartBeatTimer;  // +0xb8
    int m_heatBeatValue;            // +0xbc
    int m_heatBeatLastValue;        // +0xc0
    int m_heatBeatRepeatCount;      // +0xc4
    ffsdk::Mutex m_heatBeatMutex;   // +0xc8
    ffsdk::Mutex m_multicastMutex;  // +0xe0
    uint8_t padF8[0x18];            // +0xf8..+0x10f
    bool m_flag110;                 // +0x110
    uint8_t pad111[0x03];           // +0x111..+0x113
    uint32_t m_word114;             // +0x114
    SerialObject *m_serialObject;   // +0x118

    virtual void cmdReceived(const std::string &ip, int port, const std::string &cmd, std::string &rsp, bool &handled);
    virtual void dataReceived(const char *data, int len, bool &ok);

    void stopMultiCase();
    void startMultiCase(std::string ifname);
    void sig_changePrinterName();

    int cmd_G92(const std::string &param, std::string &rsp);
    int cmd_M610(const std::string &param, std::string &rsp);
};

// UNPROMOTED: ServerListener::cmd_G92 0x000fa5f4 (362 B) - best 126/438 B at lui=100 iug=10
int ServerListener::cmd_G92(const std::string &param, std::string &rsp)
{
    cmd_default("G", 92, "", rsp);
    if (MainWindow::instMainWindow->getMainMachineStatus() == Machine_Status_Idle) {
        QString gcode = QString().fromStdString(param).trimmed();
        m_serialObject->sendGcodeCmd(QString("G92 ") + gcode, true, API_TYPE_0, false, false);
    }
    return 0;
}

// UNPROMOTED: ServerListener::cmd_M610 0x000ff95c (514 B) - best 146/550 B at lui=100 iug=30
int ServerListener::cmd_M610(const std::string &param, std::string &rsp)
{
    QString name = QString().fromStdString(param).trimmed();
    getConfigFile()->configFile()->setPrinterName(name.toStdString());
    rsp = "CMD M610 Received.\r\n";
    rsp += "ok\r\n";
    stopMultiCase();
    startMultiCase("none");
    qDebug() << "ack: " << QString().fromStdString(rsp);
    emit sig_changePrinterName();
    return 0;
}
