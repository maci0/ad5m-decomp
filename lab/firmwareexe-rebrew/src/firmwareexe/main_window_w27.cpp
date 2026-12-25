#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string>

#include <QtCore/QCoreApplication>
#include <QtCore/QFile>
#include <QtCore/QMetaObject>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QProcess>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QGridLayout>
#include <QtGui/QMainWindow>
#include <QtGui/QWidget>

static const char _rodata_anchor_mw_w27[] = "x";
extern "C" const char *_get_rodata_anchor_mw_w27() { return _rodata_anchor_mw_w27; }

class QDebug {
    struct Stream {
        Stream(QtMsgType t) : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    QDebug &operator<<(const char *t);
    inline QDebug &operator<<(bool t) { stream->ts << (t ? "true" : "false"); return maybeSpace(); }
    inline QDebug &operator<<(char t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(unsigned int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(unsigned long t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << '"' << t << '"'; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }
inline QDebug qWarning() { return QDebug(QtWarningMsg); }
inline QDebug qCritical() { return QDebug(QtCriticalMsg); }

enum Machine_Status {
    Machine_Status_0 = 0,
    Machine_Status_15 = 15
};

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

enum PrinterStatusManager {
    PrinterStatusManager_0 = 0
};

enum MainWidget {
    MainWidget_0 = 0
};

enum dev_action_t {
    DEV_ADD = 0,
    DEV_REMOVE = 1
};

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};

class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *mutex);
    ~MutexLocker();
};

class FileManager {
public:
    static bool removeDir(const std::string &path, bool removeSelf);
};

class CommServer {
public:
    class CommListener {
    public:
        virtual ~CommListener();
    };
    virtual ~CommServer();
    virtual int start();
    void setListener(CommListener *listener);
};

class NetworkServer : public CommServer {
public:
    uint8_t pad[0x38 - sizeof(CommServer)];
    NetworkServer(const std::string &ip, unsigned int port, bool flag, int maxClients);
};
} // namespace ffsdk

class Config {
public:
    bool getLanModeStatus();
    bool getNetworkManualStatus();
    bool getEthernetStatus();
    bool getNetworkUdhcpcStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();
extern int getNetworkIp(std::string iface, std::string &ip);
extern bool setNetworkStaticIp(QString iface);
extern bool ethInsertStatus();

class GlobalDomainManager {
public:
    void requestRefreshNow();
};

class AppClient : public QObject {
public:
    bool m_isConnected;                   // +0x08
    uint8_t pad_9[0x2fc - 0x09];
    GlobalDomainManager *m_domainManager; // +0x2fc
    unsigned long m_tid;                  // +0x300
    void sendCloudSliceStartDeviceRet(std::string sliceTaskId, std::string ret);
    void doCloudSliceCancel(std::string sliceTaskId, std::string ret);
};

class OrcaServer : public QObject {
public:
    uint8_t pad[0x234 - sizeof(QObject)];
    OrcaServer();
    void setLanMode(bool lanMode);
    void initIPAddress(QString ip);
    void startOrcaServer();
};

class ServerListener : public QObject, public ffsdk::CommServer::CommListener {
public:
    uint8_t pad[0x120 - sizeof(QObject) - sizeof(ffsdk::CommServer::CommListener)];
    ServerListener();
};

class PolarClient {
public:
    uint8_t pad_0[0x24];
    bool m_connected; // +0x24
    void mustStopConnect();
    void polarCloudStop();
    void sendIdleStatus();
};

class FlashClient {
public:
    void idlePrint();
};

class SerialObject {
public:
    float getBedRealTemp();
    float getNozzleRightRealTemp();
};

class Print : public QWidget {
public:
    static Print *instPrint;
    uint8_t pad[0x42c - sizeof(QWidget)];
    Print(QString fileName, bool a, bool b, int c, QWidget *parent = 0);
    void connectOrcaServer(bool connected);
};

class ErrorDialog : public QDialog {
public:
    static ErrorDialog *instErrorDialog;
    uint8_t pad[0x18 - sizeof(QDialog)];
    ErrorDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
};

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    uint8_t pad[0x18 - sizeof(QDialog)];
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
};

namespace Ui {
class MainWindow {
public:
    uint8_t pad_0[0x04];
    QWidget *w_04;        // +0x04
    uint8_t pad_8[0x4c - 0x08];
    QWidget *w_4c;        // +0x4c
    uint8_t pad_50[0x54 - 0x50];
    QGridLayout *grid_54; // +0x54
    QWidget *w_58;        // +0x58
    uint8_t pad_5c[0x84 - 0x5c];
    QWidget *w_84;        // +0x84
};
}

class CameraFacade {
public:
    static CameraFacade *m_instance;
    static ffsdk::Mutex m_mutex;
    uint8_t pad[0xa0 - sizeof(void *)];
    static CameraFacade *getInstance() {
        if (m_instance == NULL) {
            ffsdk::MutexLocker locker(&m_mutex);
            if (m_instance == NULL) {
                CameraFacade *p = new CameraFacade();
                CameraFacade *old = m_instance;
                m_instance = p;
                if (old != NULL) {
                    delete old;
                }
            }
        }
        return m_instance;
    }
    CameraFacade();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~CameraFacade();
    bool getCameraErrorStatus();
};

class CloudSliceQueueDialog : public QDialog {
public:
    static CloudSliceQueueDialog *instCloudSliceQueueDialog;
};

class CloudTaskLoadingDialog : public QDialog {
public:
    static CloudTaskLoadingDialog *instCloudTaskLoadingDialog;
};

class CloudDownLoadProgress : public QDialog {
public:
    static CloudDownLoadProgress *instCloudDownLoadProgress;
    uint8_t pad[0x24 - sizeof(QDialog)];
    CloudDownLoadProgress(QString a, QString b, QWidget *parent = 0);
    void setMax(int max);
};

class CloudSliceProgressDialog : public QDialog {
public:
    static CloudSliceProgressDialog *instCloudSliceProgressDialog;
    uint8_t pad[0x1c - sizeof(QDialog)];
    CloudSliceProgressDialog(QWidget *parent = 0);
    void setProgressValue(int val);
};

class ShowFileList : public QDialog {
public:
    static ShowFileList *instShowFileList;
    void flashUDiskFileList(bool flag);
};

class PreBuild : public QDialog {
public:
    static PreBuild *instPreBuild;
    void flashCopyButton(bool flag);
};

class GuiderDialog : public QDialog {
public:
    static GuiderDialog *instGuiderDialog;
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    static const QMetaObject staticMetaObject;

    uint8_t pad_14_serial[0x14 - 0x14];
    SerialObject *m_serial;            // +0x14
    uint8_t pad_18[0x28 - 0x18];
    int m_machineStatus;               // +0x28
    uint8_t pad_2c[0x60 - 0x2c];
    ffsdk::Mutex m_statusMutex;        // +0x60
    uint8_t pad_78[0x90 - 0x78];
    int m_printFlag;                   // +0x90
    ffsdk::Mutex m_printMutex;         // +0x94
    uint8_t pad_ac[0xe4 - 0xac];
    ffsdk::Mutex m_orcaMutex;          // +0xe4
    uint8_t pad_fc[0x134 - 0xfc];
    int m_cloudProgress;               // +0x134
    bool m_cloudFlag;                  // +0x138
    uint8_t pad_139[0x13c - 0x139];
    QTimer *m_cloudTimer;              // +0x13c
    bool m_isWanBind;                  // +0x140
    uint8_t pad_141[0x144 - 0x141];
    AppClient *m_appClient;            // +0x144
    OrcaServer *m_orcaServer;          // +0x148
    uint8_t pad_14c[0x150 - 0x14c];
    QTimer *m_videoTimer;              // +0x150
    int m_videoTimeCount;              // +0x154
    bool m_videoOpen;                  // +0x158
    uint8_t pad_159[0x194 - 0x159];
    bool m_memLowFlag;                 // +0x194
    uint8_t pad_195[0x198 - 0x195];
    Ui::MainWindow *ui;                // +0x198
    int m_currentWidget;               // +0x19c
    bool m_isError;                    // +0x1a0
    uint8_t pad_1a1[0x1a4 - 0x1a1];
    int m_isErrorCount;                // +0x1a4
    uint8_t pad_1a8[0x1a9 - 0x1a8];
    bool m_usbInsert;                  // +0x1a9
    uint8_t pad_1aa[0x1ab - 0x1aa];
    bool m_ethInsert;                  // +0x1ab
    uint8_t pad_1ac[0x1b4 - 0x1ac];
    int m_wifiVal;                     // +0x1b4
    uint8_t pad_1b8[0x1d8 - 0x1b8];
    QString m_wifiIp;                  // +0x1d8
    uint8_t pad_1dc[0x1e0 - 0x1dc];
    int m_wifiStatus;                  // +0x1e0
    uint8_t pad_1e4[0x20c - 0x1e4];
    pthread_mutex_t m_wifiMutex;       // +0x20c
    uint8_t pad_224[0x26c - 0x224];
    pthread_mutex_t m_widgetMutex;     // +0x26c
    uint8_t pad_284[0x2d0 - 0x284];
    ServerListener *m_serverListener;  // +0x2d0
    ffsdk::NetworkServer *m_netServer; // +0x2d4
    PolarClient *m_polarClient;        // +0x2d8
    uint8_t pad_2dc[0x2e0 - 0x2dc];
    FlashClient *m_flashClient;        // +0x2e0

    int getMainMachineStatus() {
        m_statusMutex.lock();
        int status = m_machineStatus;
        m_statusMutex.unlock();
        return status;
    }

    QString getMainNetworkIp();
    int getNetworkConnectStatus();
    void setMainMachineStatus(Machine_Status s);
    void setMainNetworkIp(std::string ip);
    void setErrorCode(QString code);
    void setPrinterStatusManager(PrinterStatusManager s);
    void sig_errorCancelPrint();
    void showMainIcon(MainWidget w);
    void closeHomeWidget();
    void closeFileListWidget();
    void closeSettingsWidget();
    void closeFilamentWidget();
    void closeInfoWidget();
    void closeCloudSliceWidget();
    void connectNetworkDo();
    void emitMemInfoMin();
    void closeVideoStream();
    void sig_usbUnmount();
    void sig_insertEthernet();

    void doNotifyWanBind();
    void doStartOrcaServer();
    bool detectTmpPrinter();
    bool detectMcu();
    void memInfo();
    void connectEthSuccess();
    void doVideoTimeOut();
    void appProgressShow(QString a, QString b, bool startTimer);
    void startFlashPrint();
    void slot_usbNotifyEvent(QString dev, dev_action_t action, QString path);
    void slot_ethNotifyEvent(QString dev, dev_action_t action);
    void doCloudSliceStart(std::string sliceTaskId);
    void doCloudSliceCancelSlice(std::string sliceTaskId);
    void doShowSerialError(QString msg, QString code, bool force);
    void showPrintWidget(QString fileName, bool a, bool b, int c);
    bool setSystemTimezone(const std::string &tz);
};

// UNPROMOTED-CTX: 0x0004de84 (stuck W24)
void MainWindow::doNotifyWanBind() {
#line 1740
    qDebug() << __FUNCTION__ << __LINE__;
    m_isWanBind = false;
    bool lanMode = getConfigFile()->configFile()->getLanModeStatus();
    if (!lanMode) {
        m_isWanBind = true;
        if (m_orcaServer != NULL) {
            m_orcaServer->setLanMode(false);
        }
        if (m_appClient != NULL && m_appClient->m_domainManager != NULL) {
            m_appClient->m_domainManager->requestRefreshNow();
        }
        unsigned long tid = m_appClient->m_tid;
        bool isCnt = m_appClient->m_isConnected;
#line 1755
        qDebug() << __FUNCTION__ << __LINE__ << "get tid: " << tid << " isCnt: " << isCnt;
        if (tid == 0 && !isCnt) {
            QTimer::singleShot(2000, this, SLOT(delayNotifyWanBind()));
        }
    }
}

// UNPROMOTED-CTX: 0x0004e2b0 (matched in w23)
void MainWindow::doStartOrcaServer() {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__;
    m_orcaMutex.lock();
    QString ip = getMainNetworkIp();
    if (!ip.isEmpty()) {
        m_orcaServer = new OrcaServer();
        m_orcaServer->setLanMode(getConfigFile()->configFile()->getLanModeStatus());
        m_orcaServer->initIPAddress(ip);
        m_orcaServer->startOrcaServer();
        connect(m_orcaServer, SIGNAL(sig_cloudDownloadProgressShow(QString,QString,bool)),
                this, SLOT(orcaStartDownload(QString,QString,bool)));
        connect(m_orcaServer, SIGNAL(sig_cloudDownloadProgressClose()),
                this, SLOT(cloudProgressClose()));
        connect(m_orcaServer, SIGNAL(sig_cloudDownloadErrorDialogShow(Icon_Type,QString)),
                this, SLOT(dialogOneButtonShow(Icon_Type,QString)));
        connect(m_orcaServer, SIGNAL(sig_cloudstartprint(QString,bool,bool,bool)),
                this, SLOT(slot_ThreadM23(QString,bool,bool,bool)));
        connect(m_orcaServer, SIGNAL(sig_notifyWanBind()),
                this, SLOT(doNotifyWanBind()));
        if (Print::instPrint != NULL) {
            Print::instPrint->connectOrcaServer(true);
        }
    }
    m_orcaMutex.unlock();
}

// UNPROMOTED-CTX: FIRMWAREEXE 0x00049494
// UNPROMOTED-CTX-SYMBOL: _ZN10MainWindow16detectTmpPrinterEv
bool MainWindow::detectTmpPrinter() {
    std::string cmd = "/bin/ls /tmp/printer";
    FILE *fp = popen(cmd.c_str(), "r");
    if (fp == NULL) {
        return true;
    }
    std::string result;
    char buf[128];
    while (!feof(fp)) {
        size_t n = fread(buf, 1, sizeof(buf), fp);
        if (ferror(fp)) {
            return false;
        }
        buf[n] = '\0';
        result.append(buf, strlen(buf));
    }
    pclose(fp);
    QString out = QString().fromStdString(result);
    qDebug() << __FUNCTION__ << out;
    bool ret = false;
    if (out.contains("printer")) {
        ret = true;
    }
    return ret;
}

// UNPROMOTED-CTX: FIRMWAREEXE 0x00049280
// UNPROMOTED-CTX-SYMBOL: _ZN10MainWindow9detectMcuEv
bool MainWindow::detectMcu() {
    std::string cmd = "/bin/ls /dev/tty*board";
    FILE *fp = popen(cmd.c_str(), "r");
    if (fp == NULL) {
        return true;
    }
    std::string result;
    char buf[128];
    while (!feof(fp)) {
        size_t n = fread(buf, 1, sizeof(buf), fp);
        if (ferror(fp)) {
            return false;
        }
        buf[n] = '\0';
        result.append(buf, strlen(buf));
    }
    pclose(fp);
    QString out = QString().fromStdString(result);
    qDebug() << __FUNCTION__ << out;
    bool ret = false;
    if (out.contains("ttyboard") && out.contains("ttyeboard")) {
        ret = true;
    }
    return ret;
}

// UNPROMOTED-CTX: FIRMWAREEXE 0x000560b0
// UNPROMOTED-CTX-SYMBOL: _ZN10MainWindow7memInfoEv
void MainWindow::memInfo() {
    FILE *fp = popen("cat /proc/meminfo | grep MemAvailable | awk '{print $2}'", "r");
    if (fp == NULL) {
        qWarning() << "../source/mainWindow.cpp" << __FUNCTION__ << "popen file error";
        return;
    }
    char buf[10] = {0};
    fread(buf, 1, sizeof(buf), fp);
    pclose(fp);
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << " MemAvailable :" << QString(buf).trimmed() << m_memLowFlag;
    sync();
    if (QString(buf).trimmed().toInt(0, 10) <= 6000 && !m_memLowFlag) {
        m_memLowFlag = true;
        emitMemInfoMin();
    }
}

// ADDRESS: FIRMWAREEXE 0x00052fa8
// SYMBOL: _ZN10MainWindow17connectEthSuccessEv
void MainWindow::connectEthSuccess() {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__;
    std::string ip;
    m_wifiStatus++;
    if (m_wifiStatus >= 50) {
        m_wifiIp = "";
        return;
    }
    getNetworkIp("eth0", ip);
    if (ip.size() == 0) {
        QTimer::singleShot(1000, this, SLOT(connectEthSuccess()));
        return;
    }
    m_wifiStatus = 0;
    pthread_mutex_lock(&m_wifiMutex);
    m_wifiVal = 2;
    pthread_mutex_unlock(&m_wifiMutex);
    if (getConfigFile()->configFile()->getNetworkManualStatus()) {
        if (setNetworkStaticIp("eth0")) {
            getNetworkIp("eth0", ip);
        }
    }
    setMainNetworkIp(ip);
    connectNetworkDo();
}

// UNPROMOTED: FIRMWAREEXE 0x00051a1c
// UNPROMOTED_SYMBOL: _ZN10MainWindow14doVideoTimeOutEv
void MainWindow::doVideoTimeOut() {
    bool err = CameraFacade::getInstance()->getCameraErrorStatus();
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__
             << "m_videoOpen: " << m_videoOpen
             << " timeCount: " << m_videoTimeCount
             << " error: " << err;
    m_videoTimeCount++;
    if (!m_videoOpen) {
        m_videoTimer->stop();
        m_videoTimeCount = 0;
        return;
    }
    if (err) {
        qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "camera error will closeVideoStream";
        closeVideoStream();
    } else if (m_videoTimeCount >= 270) {
        qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "time out will closeVideoStream";
        closeVideoStream();
    }
}

// UNPROMOTED: FIRMWAREEXE 0x000539e4
// UNPROMOTED_SYMBOL: _ZN10MainWindow15appProgressShowE7QStringS0_b
void MainWindow::appProgressShow(QString a, QString b, bool startTimer) {
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__;
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog != NULL) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
    }
    if (startTimer && m_cloudTimer == NULL) {
        m_cloudTimer = new QTimer(this);
        disconnect(m_cloudTimer, SIGNAL(timeout()), this, SLOT(showCloudDownloadProgress()));
        connect(m_cloudTimer, SIGNAL(timeout()), this, SLOT(showCloudDownloadProgress()));
    }
    if (getNetworkConnectStatus() == 0) {
        return;
    }
    if (CloudDownLoadProgress::instCloudDownLoadProgress == NULL) {
        CloudDownLoadProgress::instCloudDownLoadProgress = new CloudDownLoadProgress(a, b, this);
        CloudDownLoadProgress::instCloudDownLoadProgress->setMax(100);
        CloudDownLoadProgress::instCloudDownLoadProgress->show();
        connect(m_appClient, SIGNAL(sig_cloudDownloadProgressValue(int)),
                CloudDownLoadProgress::instCloudDownLoadProgress, SLOT(setValue(int)));
        m_cloudProgress = 0;
        m_cloudFlag = true;
    }
    if (startTimer && m_cloudTimer != NULL && !m_cloudTimer->isActive()) {
        m_cloudTimer->start(1000);
    }
}

// UNPROMOTED-CTX: 0x0004bf20 (already matched in main_window_dbg_w13.cpp)
void MainWindow::startFlashPrint() {
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__;
    struct in_addr addr;
    addr.s_addr = INADDR_ANY;
    std::string ip(inet_ntoa(addr));
    qDebug("ip = %s\n", ip.c_str());
    m_netServer = new ffsdk::NetworkServer(ip, 8899, false, 4096);
    if (m_netServer->start() != 0) {
        qCritical("start network server fail!\n");
    }
    m_serverListener = new ServerListener();
    connect(m_serverListener, SIGNAL(sig_cloudDownloadProgressClose()),
            this, SLOT(cloudProgressClose()));
    connect(m_serverListener, SIGNAL(sig_fileTransferProcessUpdated(int)),
            this, SLOT(dialogUpdateProcess(int)));
    connect(m_serverListener, SIGNAL(sig_cloudDownloadProgressShow(QString,QString,bool)),
            this, SLOT(cloudProgressShow(QString,QString,bool)));
    connect(m_serverListener, SIGNAL(sig_dialogOneButtonShow(Icon_Type,QString)),
            this, SLOT(dialogOneButtonShow(Icon_Type,QString)));
    connect(m_serverListener, SIGNAL(sig_cloudstartprint(QString,bool,bool,bool)),
            this, SLOT(slot_ThreadM23(QString,bool,bool,bool)));
    connect(m_serverListener, SIGNAL(sig_M601()),
            this, SLOT(slot_connected()));
    connect(m_serverListener, SIGNAL(sig_M602()),
            this, SLOT(slot_disconnected()));
    connect(m_serverListener, SIGNAL(sig_changePrinterName()),
            this, SLOT(slot_changePrinterName()));
    m_netServer->setListener(m_serverListener);
    sleep(3);
}

// UNPROMOTED-CTX: FIRMWAREEXE 0x000557d4
// UNPROMOTED-CTX-SYMBOL: _ZN10MainWindow19slot_usbNotifyEventE7QString12dev_action_tS0_
void MainWindow::slot_usbNotifyEvent(QString dev, dev_action_t action, QString path) {
    (void)dev;
    (void)path;
    if (action == DEV_ADD) {
        qDebug() << __FUNCTION__ << " DEV ADD USB";
        m_usbInsert = true;
        if (GuiderDialog::instGuiderDialog != NULL) {
            GuiderDialog::instGuiderDialog->close();
            GuiderDialog::instGuiderDialog = NULL;
            QCoreApplication::processEvents();
        }
        if (ShowFileList::instShowFileList != NULL) {
            ShowFileList::instShowFileList->flashUDiskFileList(true);
        }
        if (PreBuild::instPreBuild != NULL) {
            PreBuild::instPreBuild->flashCopyButton(true);
        }
    } else if (action == DEV_REMOVE) {
        qDebug() << __FUNCTION__ << " DEV REMOVE USB";
        m_usbInsert = false;
        sig_usbUnmount();
        ffsdk::FileManager::removeDir(QString("/data/3mf/usb/thum").toStdString(), true);
        sync();
        if (ShowFileList::instShowFileList != NULL) {
            ShowFileList::instShowFileList->flashUDiskFileList(false);
        }
    } else {
        qDebug() << __FUNCTION__ << " DEV ERROR USB";
        m_usbInsert = false;
    }
}

// UNPROMOTED-CTX: 0x000553a0 (already matched in main_window_dbg_w13.cpp)
void MainWindow::slot_ethNotifyEvent(QString dev, dev_action_t action) {
    (void)dev;
    if (action == DEV_ADD) {
        qDebug() << __FUNCTION__ << " DEV ADD ETH";
        m_ethInsert = true;
        if (GuiderDialog::instGuiderDialog != NULL) {
            GuiderDialog::instGuiderDialog->close();
            GuiderDialog::instGuiderDialog = NULL;
            QCoreApplication::processEvents();
        }
        sig_insertEthernet();
        if (getConfigFile()->configFile()->getEthernetStatus()) {
            system("killall udhcpc");
            system("ipaddr flush dev wlan0");
            system("ipaddr flush dev eth0");
            if (ethInsertStatus() && getConfigFile()->configFile()->getNetworkUdhcpcStatus()) {
                m_wifiStatus = 0;
                QProcess::startDetached("udhcpc -i eth0 -p /var/run/udhcpc.pid");
                connectEthSuccess();
            }
        }
    } else if (action == DEV_REMOVE) {
        qDebug() << __FUNCTION__ << " DEV REMOVE ETH";
        m_ethInsert = false;
        system("killall udhcpc");
        system("ipaddr flush dev eth0");
        setMainNetworkIp("");
        if (m_polarClient->m_connected) {
            m_polarClient->mustStopConnect();
            m_polarClient->polarCloudStop();
        }
    } else {
        qDebug() << __FUNCTION__ << " DEV OTHER ETH";
        m_ethInsert = false;
    }
}

// UNPROMOTED: FIRMWAREEXE 0x0005afec
// UNPROMOTED_SYMBOL: _ZN10MainWindow17doCloudSliceStartESs
void MainWindow::doCloudSliceStart(std::string sliceTaskId) {
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__
                << "sliceTaskId:" << QString::fromStdString(sliceTaskId);
    int status = getMainMachineStatus();
    if (status == Machine_Status_15 || status == Machine_Status_0) {
        if (CloudSliceQueueDialog::instCloudSliceQueueDialog != NULL) {
            CloudSliceQueueDialog::instCloudSliceQueueDialog->close();
        }
        if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog != NULL) {
            CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
        }
        if (CloudSliceProgressDialog::instCloudSliceProgressDialog == NULL) {
            CloudSliceProgressDialog::instCloudSliceProgressDialog = new CloudSliceProgressDialog(this);
            connect(CloudSliceProgressDialog::instCloudSliceProgressDialog, SIGNAL(sig_cancelSlice()),
                    this, SLOT(doDeviceCancelSlice()));
            CloudSliceProgressDialog::instCloudSliceProgressDialog->setProgressValue(0);
            CloudSliceProgressDialog::instCloudSliceProgressDialog->show();
            m_appClient->sendCloudSliceStartDeviceRet(sliceTaskId, "success");
            setMainMachineStatus(Machine_Status_15);
        }
        repaint();
    } else {
#line 5467
        qDebug() << __FUNCTION__ << __LINE__ << "ignore slice start, machineStatus:" << status;
    }
}

// UNPROMOTED: FIRMWAREEXE 0x0005b3f4
// UNPROMOTED_SYMBOL: _ZN10MainWindow23doCloudSliceCancelSliceESs
void MainWindow::doCloudSliceCancelSlice(std::string sliceTaskId) {
#line 5519
    qCritical() << __FUNCTION__ << __LINE__ << "sliceTaskId:" << QString().fromStdString(sliceTaskId);
    if (m_appClient != NULL) {
        m_appClient->doCloudSliceCancel(sliceTaskId, "success");
    }
    if (CloudSliceQueueDialog::instCloudSliceQueueDialog != NULL) {
        CloudSliceQueueDialog::instCloudSliceQueueDialog->close();
        CloudSliceQueueDialog::instCloudSliceQueueDialog = NULL;
    }
    if (CloudSliceProgressDialog::instCloudSliceProgressDialog != NULL) {
        CloudSliceProgressDialog::instCloudSliceProgressDialog->close();
        CloudSliceProgressDialog::instCloudSliceProgressDialog = NULL;
        qCritical() << "../source/mainWindow.cpp" << __FUNCTION__ << "CloudSliceProgressDialog closed";
    }
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog != NULL) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog = NULL;
    }
    repaint();
    setMainMachineStatus(Machine_Status_0);
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__ << "status set to READY";
}

// UNPROMOTED: FIRMWAREEXE 0x0004b484
// UNPROMOTED_SYMBOL: _ZN10MainWindow17doShowSerialErrorE7QStringS0_b
void MainWindow::doShowSerialError(QString msg, QString code, bool force) {
    qDebug() << __FUNCTION__ << "error: " << msg << " m_isError: " << m_isError << " m_isErrorCount:" << m_isErrorCount;
    if (m_isError) {
        return;
    }
    if (Print::instPrint != NULL) {
        if (!force && code == "E0011") {
            m_isErrorCount++;
            if (m_isErrorCount <= 4) {
                return;
            }
        }
        m_isError = true;
        m_isErrorCount = 0;
        setErrorCode(code);
        QString text = msg;
        if (ErrorDialog::instErrorDialog == NULL) {
            ErrorDialog::instErrorDialog = new ErrorDialog(Icon_Type_1, text, MainWindow::staticMetaObject.tr("Ok", 0));
        } else {
            ErrorDialog::instErrorDialog->setLabelText(Icon_Type_1, text);
        }
        ErrorDialog::instErrorDialog->setVisible(true);
        repaint();
        QCoreApplication::processEvents();
        if (Print::instPrint != NULL) {
            sig_errorCancelPrint();
        }
    }
}

// UNPROMOTED: FIRMWAREEXE 0x0005a4d8
// UNPROMOTED_SYMBOL: _ZN10MainWindow15showPrintWidgetE7QStringbbi
void MainWindow::showPrintWidget(QString fileName, bool a, bool b, int c) {
    int bedTemp = static_cast<int>(MainWindow::instMainWindow->m_serial->getBedRealTemp());
    int nozzleTemp = static_cast<int>(MainWindow::instMainWindow->m_serial->getNozzleRightRealTemp());
    QString errMsg = "";
    if (bedTemp < -10) {
        errMsg = tr("Platform temperature error !") + "\n";
    }
    if (nozzleTemp < -10) {
        errMsg.append(tr("Extruder temperature error !"));
    }
    if (!errMsg.isEmpty()) {
        if (ConfirmDialog::instConfirmDialog == NULL) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, errMsg, tr("Ok"));
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, errMsg);
        }
        ConfirmDialog::instConfirmDialog->setVisible(true);
        MainWindow::instMainWindow->m_printMutex.lock();
        MainWindow::instMainWindow->m_printFlag = 0;
        MainWindow::instMainWindow->m_printMutex.unlock();
        MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_0);
        MainWindow::instMainWindow->m_flashClient->idlePrint();
        MainWindow::instMainWindow->m_polarClient->sendIdleStatus();
        MainWindow::instMainWindow->setPrinterStatusManager(PrinterStatusManager_0);
        return;
    }
    pthread_mutex_lock(&m_widgetMutex);
    ui->w_58->setVisible(true);
    ui->w_84->setVisible(true);
    ui->w_4c->setVisible(true);
    ui->w_04->setVisible(false);
    ui->w_4c->move(0, 0);
    m_currentWidget = 0;
    showMainIcon(MainWidget_0);
    closeHomeWidget();
    closeFileListWidget();
    closeSettingsWidget();
    closeFilamentWidget();
    closeInfoWidget();
    closeCloudSliceWidget();
    if (Print::instPrint == NULL) {
        Print::instPrint = new Print(fileName, a, b, c, 0);
        Print::instPrint->setVisible(true);
        ui->grid_54->addWidget(Print::instPrint, 1, 1, 0);
    }
    update();
    pthread_mutex_unlock(&m_widgetMutex);
}

// UNPROMOTED: FIRMWAREEXE 0x0004ea40
// UNPROMOTED_SYMBOL: _ZN10MainWindow17setSystemTimezoneERKSs
bool MainWindow::setSystemTimezone(const std::string &tz) {
    if (tz.empty()) {
        return false;
    }
    std::string zonePath = "/usr/share/zoneinfo/" + tz;
    if (!QFile::exists(QString::fromStdString(zonePath))) {
#line 2003
        qDebug() << __FUNCTION__ << __LINE__ << "zoneinfo not exist:" << QString::fromStdString(tz);
        return false;
    }
    std::string cmd = "ln -sf " + zonePath + " /etc/localtime";
    int ret = system(cmd.c_str());
    if (ret != 0) {
#line 2011
        qDebug() << __FUNCTION__ << __LINE__ << "set timezone failed, ret:" << ret;
        return false;
    }
    setenv("TZ", tz.c_str(), 1);
    tzset();
#line 2019
    qDebug() << __FUNCTION__ << __LINE__ << "timezone set success:" << QString::fromStdString(tz);
    return true;
}
