#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <memory>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QRegExp>
#include <QtCore/QStringList>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QPixmap>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const QString ICON_PATH = ":/res/icon/";
static const char *__attribute__((used)) s_tu_srv_w79_rodata_anchor() { return __func__; }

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

struct FileInfo {
    uint8_t pad_00[0x0c];
    std::string path;
    std::string name;
};

class FileManager {
public:
    static int entryList(std::vector<FileInfo> &list,
                         const std::string &dir,
                         bool b1, bool b2, bool b3,
                         const std::string &ext,
                         const std::vector<std::string> &filters);
    static bool exists(const std::string &path);
    static std::string fileName(const std::string &path);
    static bool remove(const std::string &path);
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

struct FanInfoData {
    bool fan0;
    bool fan1;
    bool chamberFan;
    uint8_t pad3;
    bool led;
    uint8_t pad[0x1f];
};

struct M661Header {
    uint32_t magic;
    uint32_t count;
};

QString ParseXYZEFField(QString cmd, QString field);
int64_t check_free_space(const char *path);
QString getEtcMacAddress();
QPixmap readFileGetPixmap(const QString &path, int w, int h, bool keepAspect);

class Config {
public:
    bool getLanModeStatus();
    std::string getPrinterName();
    void setPrinterName(const std::string &name);
    std::string getPrinterSerialNumber();
    int getExtruderLight();
    void updateFileModifyTime(const std::string &path);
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
    FanInfoData &getFanInfo();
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
    void setPrinterName(const std::string &name);
    int start(const std::string &device, const std::string &arg);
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
    bool getE0Filament();
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    uint8_t pad0[0x28];
    Machine_Status m_mainMachineStatus; // +0x28

    Machine_Status getMainMachineStatus();
    int getMoveMode();
    QString getPrintFileName();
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
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }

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
    std::string m_device;           // +0x88
    uint32_t m_word8c;              // +0x8c
    int64_t m_fileSize;             // +0x90..+0x97
    int64_t m_recvSize;             // +0x98..+0x9f
    int64_t m_totalSize;            // +0xa0..+0xa7
    QFile m_tofile;                 // +0xa8..+0xaf
    int m_sendFileCount;            // +0xb0
    QTimer *m_checkSendFileTimer;   // +0xb4
    QTimer *m_checkHeartBeatTimer;  // +0xb8
    int m_heatBeatValue;            // +0xbc
    int m_heatBeatLastValue;        // +0xc0
    int m_heatBeatRepeatCount;      // +0xc4
    ffsdk::Mutex m_heatBeatMutex;   // +0xc8..+0xdf
    ffsdk::Mutex m_multicastMutex;  // +0xe0..+0xf7
    M661Header m_hdr;               // +0xf8..+0xff
    M661Header m_itemHdr;           // +0x100..+0x107
    M661Header m_m662Hdr;           // +0x108..+0x10f
    bool m_flag110;                 // +0x110
    uint8_t pad111[0x03];           // +0x111..+0x113
    uint32_t m_word114;             // +0x114
    SerialObject *m_serialObject;   // +0x118

    void sig_printAction(std::string _t1);
    void sig_printSpeed(int _t1);
    void sig_M601();
    void sig_M602();
    void sig_cloudDownloadProgressClose();
    void sig_showMemoryList();
    void sig_cloudstartprint(QString fileName, bool b1, bool b2, bool b3);
    void sig_fileTransferProcessUpdated(int _t1);
    void sig_changePrinterName();
    void sig_dialogOneButtonShow(Icon_Type type, QString msg);
    void sig_cloudDownloadProgressShow(QString fileName, QString msg, bool b);

    void setHeatBeatValue();
    int getHeatBeatValue();
    void setMulticaseCntStatus(bool status);
    bool getMulticaseCntStatus();
    void changePrinterName(std::string name);
    void setMulticaseStatus(OrcaMulticast::ConnectStatus status);
    void setConnectMode(unsigned char mode);
    void setBindStatus(unsigned char status);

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
    void startMultiCase(std::string dev);
    int cmd_M610(const std::string &param, std::string &rsp);
    void slot_checkSendFile();
};

static inline uint32_t bswap32_m661(uint32_t v) {
    return __builtin_bswap32(v);
}

// =========================================================================
// Original VA order from firmwareExe (0x000f989c .. 0x001020a0)
// =========================================================================

// CONTEXT-ONLY: 0x000f989c (matched in server_listener_w7.cpp)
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

// CONTEXT-ONLY: 0x000f9a48
void ServerListener::setHeatBeatValue()
{
    m_heatBeatMutex.lock();
    m_heatBeatValue++;
    m_heatBeatMutex.unlock();
}

// CONTEXT-ONLY: 0x000f9a74
int ServerListener::getHeatBeatValue()
{
    m_heatBeatMutex.lock();
    int val = m_heatBeatValue;
    m_heatBeatMutex.unlock();
    return val;
}

// CONTEXT-ONLY: 0x000f9a90 (matched in server_listener_w4.cpp)
int ServerListener::cmd_M104(const std::string &param, std::string &rsp)
{
    cmd_default("M", 104, "", rsp);
    if (MainWindow::instMainWindow->getNozzleRightRealTemp() < -10.0f) {
        return 0;
    }
    QString cmd = "M104 " + QString().fromStdString(param).trimmed();
    m_serialObject->sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
    return 0;
}

// CONTEXT-ONLY: 0x000f9c20 (matched in server_listener_w4.cpp)
QString ServerListener::getMachineStatus(Machine_Status status)
{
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

// CONTEXT-ONLY: 0x000f9ebc (matched in server_listener_w5.cpp)
int ServerListener::cmd_M140(const std::string &param, std::string &rsp)
{
    cmd_default("M", 140, "", rsp);
    if (MainWindow::instMainWindow->getBedRealTemp() < -10.0f) {
        m_serialObject->setPlatformHeat(0);
    } else {
        QString cmd = "M140 " + QString().fromStdString(param).trimmed();
        m_serialObject->sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
    }
    return 0;
}

// CONTEXT-ONLY: 0x000fa058 (matched in server_listener_w4.cpp)
int ServerListener::cmd_G1(const std::string &param, std::string &rsp)
{
    cmd_default("G", 1, "", rsp);
    if (MainWindow::instMainWindow->getMainMachineStatus() == Machine_Status_Idle) {
        m_serialObject->sendGcodeCmd("G1 " + QString().fromStdString(param).trimmed(), true, API_TYPE_0, false, false);
    }
    return 0;
}

// CONTEXT-ONLY: 0x000fa1b8 (matched in server_listener_w4.cpp)
int ServerListener::cmd_G28(const std::string &param, std::string &rsp)
{
    (void)param;
    cmd_default("G", 28, "", rsp);
    if (MainWindow::instMainWindow->getMainMachineStatus() == Machine_Status_Idle) {
        m_serialObject->homeManager(true, true, true);
    }
    return 0;
}

// CONTEXT-ONLY: 0x000fa2e0 (matched in server_listener_w4.cpp)
int ServerListener::cmd_G90(std::string &rsp)
{
    cmd_default("G", 90, "", rsp);
    if (MainWindow::instMainWindow->m_mainMachineStatus == Machine_Status_Idle) {
        m_serialObject->sendGcodeCmd(QString("G90"), true, API_TYPE_0, false, false);
    }
    return 0;
}

// CONTEXT-ONLY: 0x000fa468 (matched in server_listener_w4.cpp)
int ServerListener::cmd_G91(std::string &rsp)
{
    cmd_default("G", 91, "", rsp);
    if (MainWindow::instMainWindow->getMainMachineStatus() == Machine_Status_Idle) {
        m_serialObject->sendGcodeCmd(QString("G91"), true, API_TYPE_0, false, false);
    }
    return 0;
}

// CONTEXT-ONLY: 0x000fa5f4 (matched in server_cmds_w46.cpp)
int ServerListener::cmd_G92(const std::string &param, std::string &rsp)
{
    cmd_default("G", 92, "", rsp);
    if (MainWindow::instMainWindow->getMainMachineStatus() == Machine_Status_Idle) {
        m_serialObject->sendGcodeCmd("G92 " + QString().fromStdString(param).trimmed(), true, API_TYPE_0, false, false);
    }
    return 0;
}

// CONTEXT-ONLY: 0x000fa760
void ServerListener::setMulticaseCntStatus(bool status)
{
    m_multicastMutex.lock();
    m_multicastCntStatus = status;
    m_multicastMutex.unlock();
}

// CONTEXT-ONLY: 0x000fa780
bool ServerListener::getMulticaseCntStatus()
{
    m_multicastMutex.lock();
    bool ret = m_multicastCntStatus;
    m_multicastMutex.unlock();
    return ret;
}

// CONTEXT-ONLY: 0x000fa79c
void ServerListener::changePrinterName(std::string name)
{
    m_printerName = name;
    if (m_multicast) {
        m_multicast->setPrinterName(m_printerName);
    }
}

// CONTEXT-ONLY: 0x000fa7c0
void ServerListener::setMulticaseStatus(OrcaMulticast::ConnectStatus status)
{
    if (m_multicast) {
        m_multicast->setStatus(status);
    }
}

// CONTEXT-ONLY: 0x000fa7cc
void ServerListener::setConnectMode(unsigned char mode)
{
    if (m_multicast) {
        m_multicast->m_connectMode = mode;
    }
}

// CONTEXT-ONLY: 0x000fa7d8
void ServerListener::setBindStatus(unsigned char status)
{
    if (m_multicast) {
        m_multicast->m_bindStatus = status;
    }
}

// CONTEXT-ONLY: FIRMWAREEXE 0x000fa7e4
// CONTEXT-SYMBOL: _ZN14ServerListenerC1Ev
ServerListener::ServerListener()
    : QObject(0)
    , m_fileSize(0)
    , m_recvSize(0)
{
    qCritical() << "../source/common/ServerListener.cpp" << "ServerListener" << 30;

    m_statusNames[0]  = "READY";
    m_statusNames[1]  = "BUSY";
    m_statusNames[2]  = "PAUSED";
    m_statusNames[3]  = "PAUSING";
    m_statusNames[4]  = "CANCELING";
    m_statusNames[5]  = "BUILDING";
    m_statusNames[6]  = "HEATING";
    m_statusNames[7]  = "BUILDING_FROM_SD";
    m_statusNames[8]  = "ERROR";
    m_statusNames[9]  = "CANCEL_BUILD";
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
    m_totalSize = 0;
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

// CONTEXT-ONLY: 0x000fab5c (matched in server_listener_w7.cpp)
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

// CONTEXT-ONLY: 0x000fad48 (matched in server_listener_w4.cpp)
int ServerListener::cmd_M17(std::string &rsp)
{
    cmd_default("M", 17, "", rsp);
    m_serialObject->sendGcodeCmd(QString("M17"), true, API_TYPE_0, false, false);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// CONTEXT-ONLY: 0x000faf24 (matched in server_listener_w4.cpp)
int ServerListener::cmd_M18(std::string &rsp)
{
    cmd_default("M", 18, "", rsp);
    m_serialObject->sendGcodeCmd(QString("M18"), true, API_TYPE_0, false, false);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// CONTEXT-ONLY: 0x000fb100 (matched in srv_m24_w62.cpp)
int ServerListener::cmd_M24(std::string &rsp)
{
    cmd_default("M", 24, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    emit sig_printAction("continue");
    return 0;
}

// CONTEXT-ONLY: 0x000fb304 (matched in server_listener_w10.cpp)
int ServerListener::cmd_M25(std::string &rsp)
{
    cmd_default("M", 25, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    emit sig_printAction("pause");
    return 0;
}

// CONTEXT-ONLY: 0x000fb508 (matched in server_listener_w7.cpp)
int ServerListener::cmd_M26(std::string &rsp)
{
    cmd_default("M", 26, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    emit sig_printAction("cancel");
    return 0;
}

// CONTEXT-ONLY: FIRMWAREEXE 0x000fb70c
// CONTEXT-UNPROMOTED_SYMBOL: _ZN14ServerListener7cmd_M27ERSs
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
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// CONTEXT-ONLY: 0x000fb9a0 (matched in server_listener_w4.cpp)
int ServerListener::cmd_M105(std::string &rsp)
{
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

// CONTEXT-ONLY: 0x000fbb50 (matched in srv_m106_w62.cpp)
int ServerListener::cmd_M106(const std::string &param, std::string &rsp)
{
    qDebug() << "M106 args: " << QString().fromStdString(param);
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

// CONTEXT-ONLY: 0x000fbe3c (matched in srv_m107_w62.cpp)
int ServerListener::cmd_M107(const std::string &param, std::string &rsp)
{
    cmd_default("M", 107, "", rsp);
    qDebug() << "M107 args: " << QString().fromStdString(param);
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

// CONTEXT-ONLY: 0x000fc120 (matched in server_listener_w4.cpp)
int ServerListener::cmd_M108(const std::string &param, std::string &rsp)
{
    cmd_default("M", 108, "", rsp);
    qDebug() << "M108 args: " << QString().fromStdString(param);
    return 0;
}

// CONTEXT-ONLY: 0x000fc2ec (matched in server_listener_w4.cpp)
int ServerListener::cmd_M112(std::string &rsp)
{
    cmd_default("M", 112, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// CONTEXT-ONLY: FIRMWAREEXE 0x000fc4b4
// CONTEXT-UNPROMOTED_SYMBOL: _ZN14ServerListener8cmd_M114ERSs
int ServerListener::cmd_M114(std::string &rsp)
{
    QString str = m_serialObject->sendGcodeCmd(QString("M114"), true, API_TYPE_0, false, false);
    QString pos = str.replace(QString("A"), QString("E")).trimmed();
    rsp = "CMD M114 Received.\r\n";
    if (pos.isNull() || pos.isEmpty()) {
        rsp += "X:10 Y:10 Z:10 A:5 B:0\r\n";
    } else {
        rsp += (pos + " B:0\r\n").toStdString();
    }
    rsp += "ok\r\n";
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// CONTEXT-ONLY: 0x000fc74c (matched in tu_srv_w80.cpp)
int ServerListener::cmd_M115(std::string &rsp)
{
    rsp = "CMD M115 Received.\r\n";
    QString machineType = QString("Machine Type: Flashforge Adventurer 5M Pro") + "\r\n";
    QString machineName = QString("Machine Name: ") + QString::fromStdString(getConfigFile()->configFile()->getPrinterName()) + "\r\n";
    QString fw = QString("Firmware: v") + QString("5.2.0 20261110").section(" ", 0, 0) + "\r\n";
    QString sn = QString::fromStdString(getConfigFile()->configFile()->getPrinterSerialNumber());
    QString snLine = "SN: " + sn + "\r\n";
    QString x = QString("X: ") + QString("220 X 220 X 220").section(QChar('X'), 0, 0).trimmed();
    QString y = QString("Y: ") + QString("220 X 220 X 220").section(QChar('X'), 1, 1).trimmed();
    QString z = QString("Z: ") + QString("220 X 220 X 220").section(QChar('X'), 2, 2).trimmed();
    QString xyz = x + " " + y + " " + z + "\r\n";
    QString toolCount = QString("Tool Count: 1") + "\r\n";
    rsp += machineType.toStdString();
    rsp += machineName.toStdString();
    rsp += fw.toStdString();
    rsp += snLine.toStdString();
    rsp += xyz.toStdString();
    rsp += toolCount.toStdString();
    rsp += ("Mac Address:" + getEtcMacAddress().toStdString() + " \r\n");
    rsp += "ok\r\n";
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// CONTEXT-ONLY: 0x000fd128 (matched in tu_srv_w80.cpp)
int ServerListener::cmd_M119(std::string &rsp)
{
    rsp = "CMD M119 Received.\r\n";
    QString machineStatus = getMachineStatus(MainWindow::instMainWindow->getMainMachineStatus());
    rsp += "Endstop: X-max: 110 Y-max: 110 Z-min: 0";
    rsp += "\r\n";
    rsp += QString("MachineStatus: %1\r\n").arg(machineStatus).toStdString();
    rsp += QString("MoveMode: %1\r\n").arg(m_statusNames[18 + MainWindow::instMainWindow->getMoveMode()]).toStdString();
    if (m_serialObject->getE0Filament()) {
        rsp += "Status: S:1 L:0 J:0 F:0\r\n";
    } else {
        rsp += "Status: S:0 L:0 J:0 F:0\r\n";
    }
    if (ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo().led) {
        rsp += "LED: 1\r\n";
    } else {
        rsp += "LED: 0\r\n";
    }
    if (Print::instPrint) {
        QString file = "CurrentFile: " + QFileInfo(MainWindow::instMainWindow->getPrintFileName()).fileName() + "\r\n";
        rsp += file.toStdString();
    } else {
        rsp += "CurrentFile: \r\n";
    }
    rsp += "ok\r\n";
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// CONTEXT-ONLY: 0x000fd630 (matched in server_listener_w4.cpp)
int ServerListener::cmd_M144(std::string &rsp)
{
    cmd_default("M", 144, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// CONTEXT-ONLY: 0x000fd7f8 (matched in server_listener_w4.cpp)
int ServerListener::cmd_M145(std::string &rsp)
{
    cmd_default("M", 145, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// CONTEXT-ONLY: 0x000fd9c0 (matched in server_listener_w14.cpp)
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

// CONTEXT-ONLY: 0x000fdbf4 (matched in server_listener_w4.cpp)
int ServerListener::cmd_M601(std::string &rsp)
{
    if (m_flag110) {
        rsp = "CMD M601 Received.\r\n";
        rsp += "Control failed.\r\n";
        rsp += "ok\r\n";
        return 0;
    }
    if (m_device == "wlan0") {
        if (m_multicast) {
            m_multicast->setStatus((OrcaMulticast::ConnectStatus)2);
        }
    } else if (m_device == "eth0") {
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

// CONTEXT-ONLY: 0x000fde24 (matched in server_listener_w4.cpp)
int ServerListener::cmd_M602(std::string &rsp)
{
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

// CONTEXT-ONLY: 0x000fdfa8 (matched in server_listener_w4.cpp)
int ServerListener::cmd_M611(std::string &rsp)
{
    cmd_default("M", 611, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// CONTEXT-ONLY: 0x000fe174 (matched in server_listener_w4.cpp)
int ServerListener::cmd_M612(std::string &rsp)
{
    cmd_default("M", 612, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// CONTEXT-ONLY: 0x000fe340 (matched in server_listener_w4.cpp)
int ServerListener::cmd_M650(std::string &rsp)
{
    rsp = "CMD M650 Received.\r\n";
    rsp += "X: 1.0 Y: 0.5\r\n";
    rsp += "ok\r\n";
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// CONTEXT-ONLY: 0x000fe4ac (matched in server_listener_w14.cpp)
int ServerListener::cmd_M651(std::string &rsp)
{
    cmd_default("M", 651, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    m_serialObject->sendGcodeCmd(QString("SET_FAN_SPEED FAN=chamber_fan SPEED=1"), true, API_TYPE_0, false, false);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo().chamberFan = true;
    return 0;
}

// CONTEXT-ONLY: 0x000fe6f4 (matched in server_listener_w14.cpp)
int ServerListener::cmd_M652(std::string &rsp)
{
    cmd_default("M", 652, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    m_serialObject->sendGcodeCmd(QString("SET_FAN_SPEED FAN=chamber_fan SPEED=0"), true, API_TYPE_0, false, false);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo().chamberFan = false;
    return 0;
}

// CONTEXT-ONLY: 0x000fe93c (matched in server_listener_w4.cpp)
int ServerListener::cmd_M653(const std::string &param, std::string &rsp)
{
    (void)param;
    cmd_default("M", 653, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// CONTEXT-ONLY: 0x000feb08 (matched in server_listener_w4.cpp)
int ServerListener::cmd_M654(const std::string &param, std::string &rsp)
{
    (void)param;
    cmd_default("M", 654, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000fecd4
// SYMBOL: _ZN14ServerListener8cmd_M661ERSs
int ServerListener::cmd_M661(std::string &rsp)
{
    std::vector<ffsdk::FileInfo> info_list;
    std::vector<std::string> filters;
    filters.push_back(".g");
    filters.push_back(".gx");
    filters.push_back(".gcode");
    filters.push_back(".3mf");

    int ret = ffsdk::FileManager::entryList(info_list, "/data", false, true, true, "", filters);
    if (ret != 0) {
        rsp = "CMD M661 Error.\r\n";
        rsp += "ok\r\n";
    } else {
        rsp = "CMD M661 Received.\r\n";
        rsp += "ok\r\n";
        qDebug() << "../source/common/ServerListener.cpp" << "info_list.size: " << (unsigned int)info_list.size();

        m_hdr.magic = 0x44aaaa44;
        m_hdr.count = bswap32_m661(info_list.size());
        size_t hdrLen = sizeof(M661Header);
        char hdr[hdrLen];
        memcpy(hdr, &m_hdr, hdrLen);
        rsp.insert(rsp.size(), hdr, hdrLen);

        char itemHdr[hdrLen];
        for (size_t i = 0; i < info_list.size(); ++i) {
            m_itemHdr.magic = 0xa3a33a3a;
            m_itemHdr.count = bswap32_m661(info_list[i].path.size());
            memcpy(itemHdr, &m_itemHdr, hdrLen);
            rsp.insert(rsp.size(), itemHdr, hdrLen);
            rsp += info_list[i].path;
        }
    }
    return 0;
}

// CONTEXT-ONLY: 0x000ff138 (matched in server_listener_w7.cpp)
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

// CONTEXT-ONLY: 0x000ff2f8 (matched in server_listener_w4.cpp)
void ServerListener::stopMultiCase()
{
    qDebug() << "../source/common/ServerListener.cpp" << __FUNCTION__ << "getMulticaseCntStatus : " << getMulticaseCntStatus();
    if (getMulticaseCntStatus()) {
        qCritical() << "=========================" << "../source/common/ServerListener.cpp" << __FUNCTION__;
        m_multicast->stop();
        setMulticaseCntStatus(false);
    }
}

// CONTEXT-ONLY: FIRMWAREEXE 0x000ff54c
// CONTEXT-UNPROMOTED_SYMBOL: _ZN14ServerListener14startMultiCaseESs
void ServerListener::startMultiCase(std::string dev)
{
    qDebug() << "../source/common/ServerListener.cpp" << __func__ << "getMulticaseCntStatus : " << (getMulticaseCntStatus() ? "true" : "false");
    if (getMulticaseCntStatus()) {
        return;
    }
    qDebug() << "====" << "../source/common/ServerListener.cpp" << __func__ << "Device:" << QString().fromStdString(dev);
    m_printerName = getConfigFile()->configFile()->getPrinterName();
    m_multicast->setPrinterName(m_printerName);
    if (dev != "none") {
        m_device = dev;
    }
    int ret = m_multicast->start(m_device, "");
    qDebug() << "../source/common/ServerListener.cpp" << __func__ << "ret : " << ret;
    setMulticaseCntStatus(true);
}

// CONTEXT-ONLY: 0x000ff95c (matched in server_listener_w11.cpp)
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

// CONTEXT-ONLY: 0x000ffb60 (matched in server_listener_w4.cpp)
ServerListener::~ServerListener()
{
    m_multicast->stop();
    m_tofile.close();
}

// CONTEXT-ONLY: 0x000ffc64 (matched in server_listener_w4.cpp)
void ServerListener::dataReceived(const char *data, int len, bool &ok)
{
    setHeatBeatValue();
    ok = false;
    if (!m_checkSendFileTimer->isActive()) {
        m_checkSendFileTimer->start();
    }
    if (!m_tofile.isOpen()) {
        qCritical() << __FUNCTION__ << "File Not Open";
        return;
    }
    if (m_tofile.write(data, len) != len) {
        qCritical() << __FUNCTION__ << "Write To File Fail";
    }
    m_recvSize += len;
    if (m_recvSize >= m_fileSize) {
        qCritical() << __FUNCTION__ << "ServerListener: file transfer ended\n";
        m_tofile.close();
        sync();
        ok = true;
    }
    sig_fileTransferProcessUpdated((int)((m_recvSize * 100) / m_fileSize));
}

// CONTEXT-ONLY: 0x000fff30 (matched in server_listener_w14.cpp)
void ServerListener::slot_checkSendFile()
{
    qDebug() << "FlashPrint send file current size:" << m_recvSize
             << " old size:" << m_totalSize
             << " total size:" << m_fileSize;
    if (m_recvSize < m_fileSize) {
        if (m_recvSize != m_totalSize) {
            m_totalSize = m_recvSize;
            m_sendFileCount = 0;
        } else {
            m_sendFileCount++;
            if (m_sendFileCount > 10) {
                qDebug() << "../source/common/ServerListener.cpp" << __FUNCTION__ << "send file time out";
                puts("send file time out");
                m_totalSize = 0;
                m_sendFileCount = 0;
                m_checkSendFileTimer->stop();
                m_tofile.close();
                m_tofile.remove();
                emit sig_cloudDownloadProgressClose();
            }
        }
    } else {
        m_totalSize = 0;
        m_sendFileCount = 0;
        m_checkSendFileTimer->stop();
    }
}

// CONTEXT-ONLY: FIRMWAREEXE 0x00100200
// CONTEXT-SYMBOL: _ZN14ServerListener7cmd_M23ERKSsRSs
int ServerListener::cmd_M23(const std::string &param, std::string &rsp)
{
    QString fileName = QString().fromStdString(param).trimmed();
    if (fileName.contains("0:/user/")) {
        fileName = fileName.replace("0:/user/", "").trimmed();
    }
    if (fileName.contains("/data/")) {
        fileName = fileName.replace("/data/", "").trimmed();
    }
    qDebug() << "../source/common/ServerListener.cpp" << __func__ << "fileName:" << fileName;

    QString fullPath = QString("/data") + "/" + fileName;
    QFile file(fullPath);

    rsp = "CMD M23 Received.\r\n";
    char buf[1024];
    sprintf(buf, "File opened: %s Size: %lld\r\n",
            fileName.toUtf8().data(),
            (long long)file.size());
    rsp += buf;
    rsp += "File selected\r\n";
    rsp += "ok\r\n";

    emit sig_cloudstartprint(fullPath, true, true, false);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return 0;
}

// CONTEXT-ONLY: 0x0010068c (matched in srv_m29_w63.cpp)
int ServerListener::cmd_M29(std::string &rsp)
{
    int ret = 0;
    rsp = "CMD M29 Received.\r\n";
    rsp += "Done saving file.\r\n";
    rsp += "ok\r\n";
    qDebug("ack: %s", rsp.c_str());

    sync();
    m_tofile.close();
    sync();

    qDebug() << "filesize = " << m_fileSize << "  tofile.size = " << m_tofile.size();
    if (m_fileSize != m_tofile.size()) {
        qCritical("File Is Not Aviable");
        m_tofile.remove();
        ret = -1;
    } else {
        getConfigFile()->configFile()->updateFileModifyTime(m_tofile.fileName().toStdString());
    }

    emit sig_cloudDownloadProgressClose();
    emit sig_showMemoryList();
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return ret;
}

// CONTEXT-ONLY: 0x00100984 (matched in tu_srv_w81.cpp)
int ServerListener::cmd_M28(const std::string &param, std::string &rsp)
{
    QString rootPath = "/data";
    QRegExp rx("^\\s*(\\d+)\\s+(0:/user/([^\\n]+))");
    rsp = "CMD M28 Received.\r\n";
    m_totalSize = 0;
    m_sendFileCount = 0;
    m_checkSendFileTimer->stop();
    if (rx.indexIn(param.c_str()) < 0) {
        qCritical() << "invalid args: " << QString().fromStdString(param);
        return -1;
    }
    int64_t fileSize = rx.cap(1).toLongLong();
    QString filepath = QString::fromAscii(rx.cap(2).trimmed().toStdString().c_str());
    QString filename = QString::fromAscii(rx.cap(3).trimmed().toStdString().c_str());
    m_fileSize = fileSize;
    qDebug() << "filepath: " << filepath;
    qDebug() << "filename: " << filename;
    qDebug() << "path: " << rootPath;
    qDebug("m_fileSize = %lld", m_fileSize);
    int64_t freeSpace = check_free_space(rootPath.toStdString().c_str());
    if (freeSpace < m_fileSize) {
        rsp += "out of space\r\n";
        rsp += "ok\r\n";
        qDebug("ack: %s", rsp.c_str());
        emit sig_dialogOneButtonShow(Icon_Type_1, tr("Insufficient RAM"));
        return -1;
    }
    QString fullPath = QString("%1/%2").arg(rootPath, filename);
    m_tofile.setFileName(fullPath);
    if (!m_tofile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        rsp += "open failed, File: ";
        rsp += fullPath.toStdString().c_str();
        rsp += "\r\n";
        rsp += "ok\r\n";
        qDebug("ack: %s", rsp.c_str());
        return -1;
    }
    rsp += "Writing to file: ";
    rsp += fullPath.toStdString().c_str();
    rsp += "\r\n";
    rsp += "ok\r\n";
    qDebug() << "ack: " << QString().fromStdString(rsp);
    m_recvSize = 0;
    emit sig_cloudDownloadProgressShow(filename, tr("Downloading..."), false);
    return 0;
}

// UNPROMOTED: FIRMWAREEXE 0x00101114
// UNPROMOTED_SYMBOL: _ZN14ServerListener8cmd_M662ERKSsRSs
int ServerListener::cmd_M662(const std::string &param, std::string &rsp)
{
    qDebug() << "../source/common/ServerListener.cpp" << __func__ << "args:" << QString().fromStdString(param);
    QString filePath = QString().fromStdString(param).trimmed();
    QString thumPath = QString::fromUtf8("");
    QString ext = filePath.split("/").last().split('.').last().trimmed();
    if (ext == "gx") {
        // handled below
    }
    QFile file(filePath);
    if (file.exists()) {
        rsp = "CMD M662 Received.\r\n";
        rsp += "ok\r\n";
        int dataSize = 0;
        if (ext == "gx") {
            file.open(QIODevice::ReadOnly);
            int headerLen = 60;
            uint8_t header[headerLen];
            int readLen = file.read((char *)header, headerLen);
            if (readLen > 59) {
                uint16_t ver = *(uint16_t *)(header + 50);
                if (ver < 800) {
                    uint32_t endOff = *(uint32_t *)(header + 24);
                    uint32_t startOff = *(uint32_t *)(header + 20);
                    if (endOff != startOff) {
                        file.seek(startOff);
                        dataSize = (int)(endOff - startOff);
                    } else {
                        startOff = *(uint32_t *)(header + 16);
                        file.seek(startOff);
                        dataSize = (int)(endOff - startOff);
                    }
                }
            }
        } else if (ext == "3mf") {
            QString name = QString().fromStdString(ffsdk::FileManager::fileName(filePath.toStdString()));
            if (QFileInfo(name).suffix() == "3mf") {
                QString tmp;
                tmp = QString::fromUtf8("/data/3mf/thum") + "/" + QFileInfo(name).completeBaseName() + ".png";
                QFile tf(tmp);
                if (!tf.exists()) {
                    thumPath = QString(ICON_PATH) + "G_File.png";
                } else {
                    thumPath = tmp;
                }
            }
        } else if (ext == "gcode") {
            QPixmap pix = readFileGetPixmap(filePath, 116, 112, true);
            QString bmpPath = "/data/M662.bmp";
            if (ffsdk::FileManager::exists(bmpPath.toStdString())) {
                ffsdk::FileManager::remove(bmpPath.toStdString());
                sync();
            }
            pix.save(bmpPath);
            sync();
            thumPath = bmpPath;
        } else {
            thumPath = QString(ICON_PATH) + "G_File.png";
        }
        if (dataSize == 0) {
            file.close();
            file.setFileName(thumPath);
            dataSize = (int)file.size();
            file.open(QIODevice::ReadOnly);
            qDebug() << "M662 file no picture, get G_File.png bufferSize:" << dataSize;
        }
        char buf[dataSize];
        memset(buf, 0, dataSize);
        file.read(buf, dataSize);
        file.close();
        m_m662Hdr.magic = 0xa2a22a2a;
        m_m662Hdr.count = bswap32_m661((uint32_t)dataSize);
        rsp.append((const char *)&m_m662Hdr, 8);
        qDebug() << "ack header length: " << rsp.size();
        rsp.append(buf, dataSize);
    } else {
        rsp = "CMD M662 Received.\r\n";
        rsp += "File not exists\r\n";
        rsp += "ok\r\n";
    }
    qDebug() << "ack total length: " << rsp.size();
    return 0;
}

// CONTEXT-ONLY: 0x00101d04 (matched in server_listener_w4.cpp)
void ServerListener::cmdReceived(const std::string &cmdType, int code, const std::string &param, std::string &rsp, bool &handled)
{
    setHeatBeatValue();
    if (m_tofile.isOpen()) {
        m_tofile.close();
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
