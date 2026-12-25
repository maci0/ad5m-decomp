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

class MutexLocker {
public:
    explicit MutexLocker(Mutex *m);
    ~MutexLocker();
    Mutex *m_mutex;
};

template <typename T>
class Singleton {
public:
    static T *instance() {
        if (!m_instance) {
            MutexLocker locker(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }
    static Mutex m_mutex;
    static std::unique_ptr<T> m_instance;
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

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2
};

enum Machine_Status {
    Machine_Status_Idle = 0,
    Machine_Status_CloudLoading = 16
};

enum APIType {
    API_TYPE_0 = 0
};

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_server_listener_rodata_anchor() { return __func__; }

QString ParseXYZEFField(QString cmd, QString field);

class Config {
public:
    bool getLanModeStatus();
    std::string getPrinterName();
    void setPrinterName(const std::string &name);
    std::string getPrinterSerialNumber();
    int getExtruderLight();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class Print {
public:
    static Print *instPrint;
    float getProgressValue();
    QString getLayerValue();
};

class FanRunInfo {
public:
    uint8_t pad[0x24];
    FanRunInfo();
    ~FanRunInfo();
    void getFanInfo();
};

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

class SerialObject {
public:
    static SerialObject *getInstance(const QString &port, int baud);
    QString sendGcodeCmd(QString cmd, bool b1, APIType api, bool b2, bool b3);
    void homeManager(bool x, bool y, bool z);
    void setPlatformHeat(int temp);
    void setConnectFlashPrint(bool connected);
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    uint8_t pad0[0x28];
    Machine_Status m_mainMachineStatus; // +0x28

    Machine_Status getMainMachineStatus();
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    bool getOpenLed();
    void setOpenLed(bool open);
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

    void sig_printAction(std::string _t1);
    void sig_printSpeed(int _t1);
    void sig_M601();
    void sig_M602();
    void sig_cloudDownloadProgressClose();
    void sig_fileTransferProcessUpdated(int _t1);
    void sig_changePrinterName();

    void setHeatBeatValue();
    inline int getHeatBeatValueInline() {
        m_heatBeatMutex.lock();
        int val = m_heatBeatValue;
        m_heatBeatMutex.unlock();
        return val;
    }
    inline bool getMulticaseCntStatusInline() {
        m_multicastMutex.lock();
        bool st = m_multicastCntStatus;
        m_multicastMutex.unlock();
        return st;
    }
    inline void setMulticaseCntStatusInline(bool st) {
        m_multicastMutex.lock();
        m_multicastCntStatus = st;
        m_multicastMutex.unlock();
    }

    virtual void cmdReceived(const std::string &ip, int port, const std::string &cmd, std::string &rsp, bool &handled);
    virtual void dataReceived(const char *data, int len, bool &ok);

    void initOrcaMulticast();
    int cmd_M104(const std::string &param, std::string &rsp);
    QString getMachineStatus(Machine_Status status);
    int cmd_M140(const std::string &param, std::string &rsp);
    int cmd_G1(const std::string &param, std::string &rsp);
    int cmd_G28(const std::string &param, std::string &rsp);
    int cmd_G90(std::string &rsp);
    int cmd_G91(std::string &rsp);
    int cmd_G92(const std::string &param, std::string &rsp);
    void slot_checkHeartBeat();
    int cmd_M17(std::string &rsp);
    int cmd_M18(std::string &rsp);
    int cmd_M23(const std::string &param, std::string &rsp);
    int cmd_M24(std::string &rsp);
    int cmd_M25(std::string &rsp);
    int cmd_M26(std::string &rsp);
    int cmd_M27(std::string &rsp);
    int cmd_M28(const std::string &param, std::string &rsp);
    int cmd_M29(std::string &rsp);
    int cmd_M105(std::string &rsp);
    int cmd_M106(const std::string &param, std::string &rsp);
    int cmd_M107(const std::string &param, std::string &rsp);
    int cmd_M108(const std::string &param, std::string &rsp);
    int cmd_M112(std::string &rsp);
    int cmd_M114(std::string &rsp);
    int cmd_M115(std::string &rsp);
    int cmd_M119(std::string &rsp);
    int cmd_M144(std::string &rsp);
    int cmd_M145(std::string &rsp);
    int cmd_M146(const std::string &param, std::string &rsp);
    int cmd_M601(std::string &rsp);
    int cmd_M602(std::string &rsp);
    int cmd_M611(std::string &rsp);
    int cmd_M612(std::string &rsp);
    int cmd_M650(std::string &rsp);
    int cmd_M651(std::string &rsp);
    int cmd_M652(std::string &rsp);
    int cmd_M653(const std::string &param, std::string &rsp);
    int cmd_M654(const std::string &param, std::string &rsp);
    int cmd_M661(std::string &rsp);
    int cmd_M662(const std::string &param, std::string &rsp);
    int cmd_M663(const std::string &param, std::string &rsp);
    void stopMultiCase();
    void startMultiCase(std::string ifname);
    int cmd_M610(const std::string &param, std::string &rsp);
};

// Companion unanchored ServerListener.cpp TU method (preserves TU IPA-inlining profile)
void ServerListener::initOrcaMulticast() {
    unsigned char mode = !getConfigFile()->configFile()->getLanModeStatus();
    m_printerName = getConfigFile()->configFile()->getPrinterName();
    std::string sn = getConfigFile()->configFile()->getPrinterSerialNumber();
    unsigned short vid = QString("2B71").toInt(0, 16);
    unsigned short pid = QString("0024").toInt(0, 16);
    unsigned short statusCode = QString("5A02").toInt(0, 16);
    m_multicast = new OrcaMulticast(m_printerName, vid, pid, 8899, 19000, 48899, statusCode, mode, 8898, 0, sn);
}

// ADDRESS: FIRMWAREEXE 0x000f9a90
// SYMBOL: _ZN14ServerListener8cmd_M104ERKSsRSs
int ServerListener::cmd_M104(const std::string &param, std::string &rsp) {
    cmd_default("M", 104, "", rsp);
    if (MainWindow::instMainWindow->getNozzleRightRealTemp() < -10.0f) {
        return 0;
    }
    QString cmd = "M104 " + QString().fromStdString(param).trimmed();
    m_serialObject->sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000f9c20
// SYMBOL: _ZN14ServerListener16getMachineStatusE14Machine_Status
QString ServerListener::getMachineStatus(Machine_Status status) {
    QString str = "BUSY";
    switch ((int)status) {
    case 0:  str = "READY"; break;
    case 1:  str = "BUSY"; break;
    case 2:  str = "BUILDING_FROM_SD"; break;
    case 3:  str = "BUILDING_FROM_SD"; break;
    case 4:  str = "BUSY"; break;
    case 5:  str = "BUILDING_FROM_SD"; break;
    case 6:  str = "BUILDING_FROM_SD"; break;
    case 7:  str = "BUILDING_FROM_SD"; break;
    case 8:  str = "ERROR"; break;
    case 9:  str = "BUSY"; break;
    case 10: str = "BUSY"; break;
    case 11: str = "BUSY"; break;
    case 12: str = "READY"; break;
    case 13: str = "BUILDING_COMPLETED"; break;
    case 14: str = "BUSY"; break;
    case 18: str = "BUSY"; break;
    default: str = "BUSY"; break;
    }
    return str;
}

// Companion unanchored ServerListener.cpp TU method (matches 412/412 at inline-unit-growth=52)
int ServerListener::cmd_M140(const std::string &param, std::string &rsp) {
    cmd_default("M", 140, "", rsp);
    if (MainWindow::instMainWindow->getBedRealTemp() < -10.0f) {
        m_serialObject->setPlatformHeat(0);
    } else {
        QString cmd = "M140 " + QString().fromStdString(param).trimmed();
        m_serialObject->sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000fa058
// SYMBOL: _ZN14ServerListener6cmd_G1ERKSsRSs
int ServerListener::cmd_G1(const std::string &param, std::string &rsp) {
    cmd_default("G", 1, "", rsp);
    if (MainWindow::instMainWindow->getMainMachineStatus() == Machine_Status_Idle) {
        m_serialObject->sendGcodeCmd("G1 " + QString().fromStdString(param).trimmed(), true, API_TYPE_0, false, false);
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000fa1b8
// SYMBOL: _ZN14ServerListener7cmd_G28ERKSsRSs
int ServerListener::cmd_G28(const std::string &param, std::string &rsp) {
    (void)param;
    cmd_default("G", 28, "", rsp);
    if (MainWindow::instMainWindow->getMainMachineStatus() == Machine_Status_Idle) {
        m_serialObject->homeManager(true, true, true);
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000fa2e0
// SYMBOL: _ZN14ServerListener7cmd_G90ERSs
int ServerListener::cmd_G90(std::string &rsp) {
    cmd_default("G", 90, "", rsp);
    if (MainWindow::instMainWindow->m_mainMachineStatus == Machine_Status_Idle) {
        m_serialObject->sendGcodeCmd(QString("G90"), true, API_TYPE_0, false, false);
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000fa468
// SYMBOL: _ZN14ServerListener7cmd_G91ERSs
int ServerListener::cmd_G91(std::string &rsp) {
    cmd_default("G", 91, "", rsp);
    if (MainWindow::instMainWindow->getMainMachineStatus() == Machine_Status_Idle) {
        m_serialObject->sendGcodeCmd(QString("G91"), true, API_TYPE_0, false, false);
    }
    return 0;
}

// Companion unanchored ServerListener.cpp TU method
int ServerListener::cmd_G92(const std::string &param, std::string &rsp) {
    cmd_default("G", 92, "", rsp);
    if (MainWindow::instMainWindow->getMainMachineStatus() == Machine_Status_Idle) {
        m_serialObject->sendGcodeCmd("G92 " + QString().fromStdString(param).trimmed(), true, API_TYPE_0, false, false);
    }
    return 0;
}

// Companion unanchored ServerListener.cpp TU method
ServerListener::ServerListener()
    : QObject(0),
      ffsdk::CommServer::CommListener(),
      m_i64_90(0),
      m_i64_98(0) {
    qDebug() << "../source/common/ServerListener.cpp" << __func__ << 30;
    m_statusNames[0] = "READY";
    m_statusNames[1] = "BUSY";
    m_statusNames[2] = "PAUSED";
    m_statusNames[3] = "PAUSING";
    m_statusNames[4] = "CANCELING";
    m_statusNames[5] = "BUILDING";
    m_statusNames[6] = "HEATING";
    m_statusNames[7] = "BUILDING_FROM_SD";
    m_statusNames[8] = "ERROR";
    m_statusNames[9] = "CANCEL_BUILD";
    m_statusNames[10] = "CALIBRATING";
    m_statusNames[11] = "BUILDING_ONBOARD";
    m_statusNames[12] = "HEAT_SHUTDOWN";
    m_statusNames[13] = "BUILDING_COMPLETED";
    m_statusNames[14] = "DOWNLOADING";
    m_statusNames[15] = "READY";
    m_statusNames[18] = "READY";
    m_statusNames[19] = "PAUSED";
    m_statusNames[20] = "MOVING";
    m_statusNames[21] = "DELAY";
    m_statusNames[22] = "HOMING";
    m_statusNames[23] = "WAIT_ON_TOOL";
    m_statusNames[24] = "WAIT_ON_PLATFORM";
    m_statusNames[25] = "WAIT_ON_BUTTON";
    m_statusNames[26] = "READY";
    m_word114 = 0;
    m_flag110 = false;
    m_sendFileCount = 0;
    m_multicast = 0;
    m_heatBeatValue = 0;
    m_heatBeatLastValue = 0;
    m_i64_a0 = 0;
    m_heatBeatRepeatCount = 0;
    m_serialObject = SerialObject::getInstance(QString(""), 202);
    m_checkSendFileTimer = new QTimer();
    QObject::connect(m_checkSendFileTimer, SIGNAL(timeout()), this, SLOT(slot_checkSendFile()));
    m_checkSendFileTimer->setInterval(1000);
    m_checkHeartBeatTimer = new QTimer();
    QObject::connect(m_checkHeartBeatTimer, SIGNAL(timeout()), this, SLOT(slot_checkHeartBeat()));
    m_checkHeartBeatTimer->setInterval(1000);
    initOrcaMulticast();
}

// Companion unanchored ServerListener.cpp TU method
void ServerListener::slot_checkHeartBeat() {
    if (m_heatBeatLastValue == getHeatBeatValueInline()) {
        m_heatBeatRepeatCount++;
        if (m_heatBeatRepeatCount > 11) {
            qDebug() << "../source/common/ServerListener.cpp" << __FUNCTION__ << "connection time out";
            sig_cloudDownloadProgressClose();
            sig_M602();
            m_serialObject->setConnectFlashPrint(false);
            if (m_multicast) {
                m_multicast->setStatus((OrcaMulticast::ConnectStatus)0);
            }
            m_heatBeatValue = 0;
            m_heatBeatLastValue = 0;
            m_heatBeatRepeatCount = 0;
            m_checkHeartBeatTimer->stop();
            m_flag110 = false;
        }
    } else {
        m_heatBeatLastValue = getHeatBeatValueInline();
        m_heatBeatRepeatCount = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x000fad48
// SYMBOL: _ZN14ServerListener7cmd_M17ERSs
int ServerListener::cmd_M17(std::string &rsp) {
    cmd_default("M", 17, "", rsp);
    m_serialObject->sendGcodeCmd(QString("M17"), true, API_TYPE_0, false, false);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000faf24
// SYMBOL: _ZN14ServerListener7cmd_M18ERSs
int ServerListener::cmd_M18(std::string &rsp) {
    cmd_default("M", 18, "", rsp);
    m_serialObject->sendGcodeCmd(QString("M18"), true, API_TYPE_0, false, false);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// Companion unanchored ServerListener.cpp TU methods
int ServerListener::cmd_M24(std::string &rsp) {
    cmd_default("M", 24, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    sig_printAction("continue");
    return 0;
}

int ServerListener::cmd_M25(std::string &rsp) {
    cmd_default("M", 25, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    sig_printAction("pause");
    return 0;
}

int ServerListener::cmd_M26(std::string &rsp) {
    cmd_default("M", 26, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    sig_printAction("cancel");
    return 0;
}

int ServerListener::cmd_M27(std::string &rsp) {
    char buf[1024];
    rsp = "CMD M27 Received.\r\n";
    if (Print::instPrint != NULL) {
        int val = (int)(Print::instPrint->getProgressValue() * 100.0f);
        sprintf(buf, "SD printing byte %lld/%lld\r\n", (long long)val, (long long)100);
    } else {
        sprintf(buf, "SD printing byte %lld/%lld\r\n", (long long)0, (long long)100);
    }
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

// ADDRESS: FIRMWAREEXE 0x000fb9a0
// SYMBOL: _ZN14ServerListener8cmd_M105ERSs
int ServerListener::cmd_M105(std::string &rsp) {
    rsp = "CMD M105 Received.\r\n";
    float t0 = MainWindow::instMainWindow->getNozzleRightRealTemp();
    float t0Target = MainWindow::instMainWindow->getNozzleRightTargetTemp();
    float bed = MainWindow::instMainWindow->getBedRealTemp();
    float bedTarget = MainWindow::instMainWindow->getBedTargetTemp();
    char buf[112];
    sprintf(buf, "T0:%.1f/%.1f T1:%.1f/%.1f B:%.1f/%.1f\r\n",
            (double)t0, (double)t0Target, 0.0, 0.0, (double)bed, (double)bedTarget);
    rsp += buf;
    rsp += "ok\r\n";
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// Companion unanchored ServerListener.cpp TU methods
int ServerListener::cmd_M106(const std::string &param, std::string &rsp) {
    qDebug() << "M106 args: " << QString().fromStdString(param);
    cmd_default("M", 106, "", rsp);
    QString str = QString().fromStdString(param);
    if (str.contains("T0")) {
        m_serialObject->sendGcodeCmd(QString("M106 S255 T0"), true, API_TYPE_0, false, false);
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo();
    } else {
        m_serialObject->sendGcodeCmd(QString("M106 S255 T1"), true, API_TYPE_0, false, false);
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo();
    }
    return 0;
}

int ServerListener::cmd_M107(const std::string &param, std::string &rsp) {
    cmd_default("M", 107, "", rsp);
    qDebug() << "M107 args: " << QString().fromStdString(param);
    QString str = QString().fromStdString(param);
    if (str.contains("T0")) {
        m_serialObject->sendGcodeCmd(QString("M107"), true, API_TYPE_0, false, false);
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo();
    } else {
        m_serialObject->sendGcodeCmd(QString("M107"), true, API_TYPE_0, false, false);
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo();
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000fc120
// SYMBOL: _ZN14ServerListener8cmd_M108ERKSsRSs
int ServerListener::cmd_M108(const std::string &param, std::string &rsp) {
    cmd_default("M", 108, "", rsp);
    qDebug() << "M108 args: " << QString().fromStdString(param);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000fc2ec
// SYMBOL: _ZN14ServerListener8cmd_M112ERSs
int ServerListener::cmd_M112(std::string &rsp) {
    cmd_default("M", 112, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// Companion unanchored ServerListener.cpp TU method
int ServerListener::cmd_M114(std::string &rsp) {
    QString str = m_serialObject->sendGcodeCmd(QString("M114"), true, API_TYPE_0, false, false);
    QString pos = str.replace(QString("E"), QString("A")).trimmed();
    rsp = "CMD M114 Received.\r\n";
    if (pos.isEmpty()) {
        rsp += "X:10 Y:10 Z:10 A:5 B:0\r\n";
    } else {
        rsp += (pos + " B:0\r\n").toStdString();
    }
    rsp += "ok\r\n";
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000fd630
// SYMBOL: _ZN14ServerListener8cmd_M144ERSs
int ServerListener::cmd_M144(std::string &rsp) {
    cmd_default("M", 144, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000fd7f8
// SYMBOL: _ZN14ServerListener8cmd_M145ERSs
int ServerListener::cmd_M145(std::string &rsp) {
    cmd_default("M", 145, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// Companion unanchored ServerListener.cpp TU method
int ServerListener::cmd_M146(const std::string &param, std::string &rsp) {
    (void)param;
    cmd_default("M", 146, "", rsp);
    qDebug() << "M146 ack: " << QString().fromStdString(rsp);
    if (MainWindow::instMainWindow->getOpenLed()) {
        MainWindow::instMainWindow->setOpenLed(false);
        m_serialObject->sendGcodeCmd(QString("SET_LED LED=chamber_led WHITE=0"), true, API_TYPE_0, false, false);
    } else {
        MainWindow::instMainWindow->setOpenLed(true);
        m_serialObject->sendGcodeCmd(QString("SET_LED LED=chamber_led WHITE=1"), true, API_TYPE_0, false, false);
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000fdbf4
// SYMBOL: _ZN14ServerListener8cmd_M601ERSs
int ServerListener::cmd_M601(std::string &rsp) {
    if (m_flag110) {
        rsp = "CMD M601 Received.\r\n";
        rsp += "Control failed.\r\n";
        rsp += "ok\r\n";
        return 0;
    }
    if (m_string88 == "wlan0") {
        if (m_multicast) {
            m_multicast->setStatus((OrcaMulticast::ConnectStatus)2);
        }
    } else if (m_string88 == "eth0") {
        if (m_multicast) {
            m_multicast->setStatus((OrcaMulticast::ConnectStatus)3);
        }
    } else {
        if (m_multicast) {
            m_multicast->setStatus((OrcaMulticast::ConnectStatus)0);
        }
    }
    rsp = "CMD M601 Received.\r\n";
    rsp += "Control Success V2.1.\r\n";
    rsp += "ok\r\n";
    sig_M601();
    qDebug() << "ack: " << QString().fromStdString(rsp);
    m_heatBeatValue = 0;
    m_heatBeatLastValue = 0;
    m_heatBeatRepeatCount = 0;
    m_flag110 = true;
    if (!m_checkHeartBeatTimer->isActive()) {
        m_checkHeartBeatTimer->start();
    }
    m_serialObject->setConnectFlashPrint(true);
    m_checkSendFileTimer->stop();
    m_word114 = getConfigFile()->configFile()->getExtruderLight();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000fde24
// SYMBOL: _ZN14ServerListener8cmd_M602ERSs
int ServerListener::cmd_M602(std::string &rsp) {
    rsp = "CMD M602 Received.\r\n";
    rsp += "Control Release.\r\n";
    rsp += "ok\r\n";
    sig_cloudDownloadProgressClose();
    sig_M602();
    m_serialObject->setConnectFlashPrint(false);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    if (m_multicast) {
        m_multicast->setStatus((OrcaMulticast::ConnectStatus)0);
    }
    m_flag110 = false;
    m_heatBeatValue = 0;
    m_heatBeatLastValue = 0;
    m_heatBeatRepeatCount = 0;
    m_checkHeartBeatTimer->stop();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000fdfa8
// SYMBOL: _ZN14ServerListener8cmd_M611ERSs
int ServerListener::cmd_M611(std::string &rsp) {
    cmd_default("M", 611, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000fe174
// SYMBOL: _ZN14ServerListener8cmd_M612ERSs
int ServerListener::cmd_M612(std::string &rsp) {
    cmd_default("M", 612, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000fe340
// SYMBOL: _ZN14ServerListener8cmd_M650ERSs
int ServerListener::cmd_M650(std::string &rsp) {
    rsp = "CMD M650 Received.\r\n";
    rsp += "X: 1.0 Y: 0.5\r\n";
    rsp += "ok\r\n";
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// Companion unanchored ServerListener.cpp TU methods
int ServerListener::cmd_M651(std::string &rsp) {
    cmd_default("M", 651, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    m_serialObject->sendGcodeCmd(QString("SET_FAN_SPEED FAN=chamber_fan SPEED=1"), true, API_TYPE_0, false, false);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo();
    return 0;
}

int ServerListener::cmd_M652(std::string &rsp) {
    cmd_default("M", 652, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    m_serialObject->sendGcodeCmd(QString("SET_FAN_SPEED FAN=chamber_fan SPEED=0"), true, API_TYPE_0, false, false);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000fe93c
// SYMBOL: _ZN14ServerListener8cmd_M653ERKSsRSs
int ServerListener::cmd_M653(const std::string &param, std::string &rsp) {
    (void)param;
    cmd_default("M", 653, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000feb08
// SYMBOL: _ZN14ServerListener8cmd_M654ERKSsRSs
int ServerListener::cmd_M654(const std::string &param, std::string &rsp) {
    (void)param;
    cmd_default("M", 654, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// Companion unanchored ServerListener.cpp TU method
int ServerListener::cmd_M663(const std::string &param, std::string &rsp) {
    rsp = "CMD M663 Received.\r\n";
    rsp += "ok\r\n";
    QString args = QString().fromStdString(param).trimmed();
    qDebug() << "M663 args: " << args;
    sig_printSpeed(ParseXYZEFField(args, "S").toInt());
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000ff2f8
// SYMBOL: _ZN14ServerListener13stopMultiCaseEv
void ServerListener::stopMultiCase() {
    qDebug() << "../source/common/ServerListener.cpp" << __FUNCTION__ << "getMulticaseCntStatus : " << getMulticaseCntStatusInline();
    if (getMulticaseCntStatusInline()) {
        qCritical() << "=========================" << "../source/common/ServerListener.cpp" << __FUNCTION__;
        m_multicast->stop();
        setMulticaseCntStatusInline(false);
    }
}

// Companion unanchored ServerListener.cpp TU method
int ServerListener::cmd_M610(const std::string &param, std::string &rsp) {
    QString name = QString().fromStdString(param).trimmed();
    getConfigFile()->configFile()->setPrinterName(name.toStdString());
    rsp = "CMD M610 Received.\r\n";
    rsp += "ok\r\n";
    stopMultiCase();
    startMultiCase("none");
    qDebug() << "ack: " << QString().fromStdString(rsp);
    sig_changePrinterName();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000ffb60
// SYMBOL: _ZN14ServerListenerD1Ev
ServerListener::~ServerListener() {
    m_multicast->stop();
    m_file.close();
}

// ADDRESS: FIRMWAREEXE 0x000ffc64
// SYMBOL: _ZN14ServerListener12dataReceivedEPKciRb
void ServerListener::dataReceived(const char *data, int len, bool &ok) {
    setHeatBeatValue();
    ok = false;
    if (!m_checkSendFileTimer->isActive()) {
        m_checkSendFileTimer->start();
    }
    if (!m_file.isOpen()) {
        qCritical() << __FUNCTION__ << "File Not Open";
        return;
    }
    if (m_file.write(data, len) != len) {
        qCritical() << __FUNCTION__ << "Write To File Fail";
    }
    m_i64_98 += len;
    if (m_i64_98 >= m_i64_90) {
        qCritical() << __FUNCTION__ << "ServerListener: file transfer ended\n";
        m_file.close();
        sync();
        ok = true;
    }
    sig_fileTransferProcessUpdated((int)((m_i64_98 * 100) / m_i64_90));
}

// ADDRESS: FIRMWAREEXE 0x00101d04
// SYMBOL: _ZN14ServerListener11cmdReceivedERKSsiS1_RSsRb
void ServerListener::cmdReceived(const std::string &cmdType, int code, const std::string &param, std::string &rsp, bool &handled) {
    setHeatBeatValue();
    if (m_file.isOpen()) {
        m_file.close();
    }
    int ret = 0;
    if (cmdType == "M") {
        switch (code) {
        case 17: ret = cmd_M17(rsp); break;
        case 18: ret = cmd_M18(rsp); break;
        case 23: ret = cmd_M23(param, rsp); break;
        case 24: ret = cmd_M24(rsp); break;
        case 25: ret = cmd_M25(rsp); break;
        case 26: ret = cmd_M26(rsp); break;
        case 27: ret = cmd_M27(rsp); break;
        case 28: ret = cmd_M28(param, rsp); break;
        case 29: ret = cmd_M29(rsp); break;
        case 104: ret = cmd_M104(param, rsp); break;
        case 105: ret = cmd_M105(rsp); break;
        case 106: ret = cmd_M106(param, rsp); break;
        case 107: ret = cmd_M107(param, rsp); break;
        case 108: ret = cmd_M108(param, rsp); break;
        case 112: ret = cmd_M112(rsp); break;
        case 114: ret = cmd_M114(rsp); break;
        case 115: ret = cmd_M115(rsp); break;
        case 119: ret = cmd_M119(rsp); break;
        case 140: ret = cmd_M140(param, rsp); break;
        case 144: ret = cmd_M144(rsp); break;
        case 145: ret = cmd_M145(rsp); break;
        case 146: ret = cmd_M146(param, rsp); break;
        case 601: ret = cmd_M601(rsp); break;
        case 602: ret = cmd_M602(rsp); break;
        case 610: ret = cmd_M610(param, rsp); break;
        case 650: ret = cmd_M650(rsp); break;
        case 651: ret = cmd_M651(rsp); break;
        case 652: ret = cmd_M652(rsp); break;
        case 661: ret = cmd_M661(rsp); break;
        case 662: ret = cmd_M662(param, rsp); break;
        case 663: ret = cmd_M663(param, rsp); break;
        default: ret = cmd_default(cmdType, code, param, rsp); break;
        }
    } else if (cmdType == "G") {
        switch (code) {
        case 1: cmd_G1(param, rsp); break;
        case 28: cmd_G28(param, rsp); break;
        case 90: cmd_G90(rsp); break;
        case 91: cmd_G91(rsp); break;
        case 92: cmd_G92(param, rsp); break;
        default: ret = cmd_default(cmdType, code, param, rsp); break;
        }
    }
    handled = (ret == 0);
}
