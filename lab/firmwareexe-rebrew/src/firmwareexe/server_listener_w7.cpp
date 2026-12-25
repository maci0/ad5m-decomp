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

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_server_listener_w7_rodata_anchor() { return __func__; }

class Config {
public:
    bool getLanModeStatus();
    std::string getPrinterName();
    std::string getPrinterSerialNumber();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class OrcaMulticast {
public:
    enum ConnectStatus {};
    std::string m_printerName;    // +0x00
    std::string s1;               // +0x04
    std::string s2;               // +0x08
    std::string s3;               // +0x0c
    uint16_t m_u16_10;            // +0x10
    uint16_t m_mcastSock;         // +0x12
    uint16_t m_bcastSock;         // +0x14
    uint16_t m_u16_16;            // +0x16
    uint16_t m_u16_18;            // +0x18
    uint16_t m_u16_1a;            // +0x1a
    uint16_t m_u16_1c;            // +0x1c
    uint16_t m_u16_1e;            // +0x1e
    uint8_t m_connectMode;        // +0x20
    uint8_t m_bindStatus;         // +0x21
    uint8_t m_pad1[2];            // +0x22..+0x23
    mutable ffsdk::Mutex m_mutex; // +0x24
    pthread_t m_tid;              // +0x3c
    int m_fd1;                    // +0x40
    int m_fd2;                    // +0x44
    int m_fd3;                    // +0x48
    int m_fd4;                    // +0x4c
    ConnectStatus m_status;       // +0x50

    OrcaMulticast(const std::string &name, unsigned short vid, unsigned short pid,
                  unsigned short port1, unsigned short mcPort, unsigned short bcPort,
                  unsigned short statusCode, unsigned char mode, unsigned short port2,
                  unsigned char bindStatus, const std::string &sn);
    void stop();
    void setStatus(ConnectStatus s);
};

QString ParseXYZEFField(QString cmd, QString field);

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

    void sig_M602();
    void sig_cloudDownloadProgressClose();
    void sig_printAction(std::string action);
    void sig_printSpeed(int speed);

    int getHeatBeatValue() {
        m_heatBeatMutex.lock();
        int value = m_heatBeatValue;
        m_heatBeatMutex.unlock();
        return value;
    }

    int cmd_M26(std::string &rsp);
    int cmd_M663(const std::string &param, std::string &rsp);
    void initOrcaMulticast();
    void slot_checkHeartBeat();
};

// ADDRESS: FIRMWAREEXE 0x000f989c
// SYMBOL: _ZN14ServerListener17initOrcaMulticastEv
void ServerListener::initOrcaMulticast()
{
    unsigned char isNotLan = getConfigFile()->configFile()->getLanModeStatus() ? 0 : 1;
    m_printerName = getConfigFile()->configFile()->getPrinterName();
    std::string sn = getConfigFile()->configFile()->getPrinterSerialNumber();
    m_multicast = new OrcaMulticast(
        m_printerName,
        QString("2B71").toInt(nullptr, 16),
        QString("0024").toInt(nullptr, 16),
        8899,
        19000,
        48899,
        QString("5A02").toInt(nullptr, 16),
        isNotLan,
        8898,
        0,
        sn);
    m_multicastCntStatus = false;
    m_multicastMutex.lock();
    m_multicastCntStatus = false;
    m_multicastMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000fab5c
// SYMBOL: _ZN14ServerListener19slot_checkHeartBeatEv
void ServerListener::slot_checkHeartBeat()
{
    if (m_heatBeatLastValue != getHeatBeatValue()) {
        m_heatBeatLastValue = getHeatBeatValue();
        m_heatBeatRepeatCount = 0;
    } else {
        m_heatBeatRepeatCount++;
        if (m_heatBeatRepeatCount > 11) {
            qDebug() << "../source/common/ServerListener.cpp" << __FUNCTION__ << "connection time out";
            emit sig_cloudDownloadProgressClose();
            emit sig_M602();
            m_serialObject->setConnectFlashPrint(false);
            if (m_multicast != nullptr) {
                m_multicast->setStatus(static_cast<OrcaMulticast::ConnectStatus>(0));
            }
            m_heatBeatValue = 0;
            m_heatBeatLastValue = 0;
            m_heatBeatRepeatCount = 0;
            m_checkHeartBeatTimer->stop();
            m_flag110 = false;
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x000fb508
// SYMBOL: _ZN14ServerListener7cmd_M26ERSs
int ServerListener::cmd_M26(std::string &rsp)
{
    cmd_default("M", 26, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    emit sig_printAction("cancel");
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000ff138
// SYMBOL: _ZN14ServerListener8cmd_M663ERKSsRSs
int ServerListener::cmd_M663(const std::string &param, std::string &rsp)
{
    rsp.assign("CMD M663 Received.\r\n");
    rsp.append("ok\r\n");
    QString cmd = QString().fromStdString(param).trimmed();
    qDebug() << "M663 args: " << cmd;
    int speed = ParseXYZEFField(cmd, "S").toInt(nullptr, 10);
    emit sig_printSpeed(speed);
    return 0;
}
