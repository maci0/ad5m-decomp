#include <stdint.h>
#include <stdlib.h>
#include <pthread.h>
#include <string>

#include <QtCore/QCoreApplication>
#include <QtCore/QMetaObject>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>
#include <QtGui/QWidget>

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
    inline QDebug &operator<<(const QString &t) { stream->ts << '"' << t << '"'; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }
inline QDebug qWarning() { return QDebug(QtWarningMsg); }
inline QDebug qCritical() { return QDebug(QtCriticalMsg); }

enum Machine_Status {
    Machine_Status_0 = 0,
    Machine_Status_15 = 15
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
} // namespace ffsdk

class Config {
public:
    std::string getUserName();
    void setUserInfo(const std::string &user, const std::string &id);
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class ServerListener {
public:
    void setBindStatus(unsigned char status);
};

class GlobalDomainManager {
public:
    void requestRefreshNow();
};

class AppClient {
public:
    uint8_t pad_0[0x2fc];
    GlobalDomainManager *m_domainManager; // +0x2fc
    std::string getJobId();
    void clearJobId();
    void appStartRegister();
};

class NetworkWifi : public QDialog {
public:
    static NetworkWifi *instNetworkWifi;
    void changeUIForWIFIConnectFailed(QString ssid);
    void changeUIForWIFIDisconnect();
};

class GuiderWifi : public QDialog {
public:
    static GuiderWifi *instGuiderWifi;
    void changeUIForWIFIConnectFailed(QString ssid);
};

class QrencodeApp : public QDialog {
public:
    static QrencodeApp *instQrencodeApp;
    void showNoNetwork();
    void showExistOut();
};

class GuiderQrencode : public QDialog {
public:
    static GuiderQrencode *instGuiderQrencode;
    void showExistOut();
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
};

class CloudSliceQueueDialog : public QDialog {
public:
    static CloudSliceQueueDialog *instCloudSliceQueueDialog;
    uint8_t pad[0x1c - sizeof(QDialog)];
    CloudSliceQueueDialog(QWidget *parent = 0);
    void setQueueNumber(int num);
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    uint8_t pad_14[0x28 - 0x14];
    int m_machineStatus;               // +0x28
    uint8_t pad_2c[0x60 - 0x2c];
    ffsdk::Mutex m_statusMutex;        // +0x60 (0x18 -> +0x78)
    uint8_t pad_78[0x134 - 0x78];
    int m_cloudProgress;               // +0x134
    bool m_cloudFlag;                  // +0x138
    uint8_t pad_139[0x13c - 0x139];
    QTimer *m_cloudTimer;              // +0x13c
    uint8_t pad_140[0x144 - 0x140];
    AppClient *m_appClient;            // +0x144
    uint8_t pad_148[0x14c - 0x148];
    bool m_orcaDownload;               // +0x14c
    uint8_t pad_14d[0x15c - 0x14d];
    QString m_ailiPushUrl;             // +0x15c
    uint8_t pad_160[0x168 - 0x160];
    QMutex m_ailiMutex;                // +0x168
    uint8_t pad_16c[0x1b4 - 0x16c];
    int m_wifiVal;                     // +0x1b4
    uint8_t pad_1b8[0x1d8 - 0x1b8];
    QString m_wifiIp;                  // +0x1d8
    uint8_t pad_1dc[0x1e0 - 0x1dc];
    int m_wifiStatus;                  // +0x1e0
    bool m_wifi_disconnect;            // +0x1e4
    uint8_t pad_1e5[0x20c - 0x1e5];
    pthread_mutex_t m_wifiMutex;       // +0x20c
    uint8_t pad_224[0x2d0 - 0x224];
    ServerListener *m_serverListener;  // +0x2d0

    int getMainMachineStatus() {
        m_statusMutex.lock();
        int status = m_machineStatus;
        m_statusMutex.unlock();
        return status;
    }

    void setMainMachineStatus(Machine_Status s);
    int getNetworkConnectStatus();
    void setWifiNoNetStatus(bool status);
    void setMainNetworkIp(std::string ip);
    void emitEndUncompress(QString a, bool b, bool c, bool d);
    void sig_showHome();
    void startAiliLive();

    void checkWifiDisconnect();
    void mainEndUncompress(QString a, bool b, bool c, bool d);
    void connectWifiFailed(QString ssid);
    void orcaStartDownload(QString a, QString b, bool startTimer);
    void connectWifiDisconnect(QString ssid);
    void cloudProgressShow(QString a, QString b, bool startTimer);
    void printFinishShowHome();
    void doExistOut();
    void ensureAiliLiveStarted();
    void doCloudSliceQueueStart(std::string sliceTaskId, int queueNumber);
};

// UNPROMOTED: near-miss (280 B exact size; partial inline of QDebug::operator<<(const char*) for __FUNCTION__ vs out-of-line): FIRMWAREEXE 0x0004ba48
void MainWindow::checkWifiDisconnect() {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "m_wifi_disconnect: " << m_wifi_disconnect;
}

// UNPROMOTED: near-miss (304 B exact size; partial inline of QDebug::operator<<(const char*) for file path vs out-of-line for __FUNCTION__): FIRMWAREEXE 0x000545ac
void MainWindow::mainEndUncompress(QString a, bool b, bool c, bool d) {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__;
    emitEndUncompress(a, b, c, d);
}

// UNPROMOTED: near-miss (156/348 B vs 328 B; ~QString() inlined in m_wifiIp = "" instead of out-of-line): FIRMWAREEXE 0x0004bb60
void MainWindow::connectWifiFailed(QString ssid) {
    qDebug() << __FUNCTION__ << "ssid: " << ssid;
    m_wifiStatus = 0;
    m_wifiIp = "";
    m_wifi_disconnect = false;
    setWifiNoNetStatus(false);
    if (NetworkWifi::instNetworkWifi != NULL) {
        NetworkWifi::instNetworkWifi->changeUIForWIFIConnectFailed(ssid);
    }
    if (GuiderWifi::instGuiderWifi != NULL) {
        GuiderWifi::instGuiderWifi->changeUIForWIFIConnectFailed(ssid);
    }
}

// ADDRESS: FIRMWAREEXE 0x0004e470
// SYMBOL: _ZN10MainWindow17orcaStartDownloadE7QStringS0_b
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=32
void MainWindow::orcaStartDownload(QString a, QString b, bool startTimer) {
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__;
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog != NULL) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
    }
    if (CloudDownLoadProgress::instCloudDownLoadProgress == NULL && getNetworkConnectStatus() != 0) {
        CloudDownLoadProgress::instCloudDownLoadProgress = new CloudDownLoadProgress(a, b, NULL);
        CloudDownLoadProgress::instCloudDownLoadProgress->setMax(100);
        CloudDownLoadProgress::instCloudDownLoadProgress->show();
        m_cloudProgress = 0;
        m_cloudFlag = false;
        m_orcaDownload = true;
        if (startTimer && !m_cloudTimer->isActive()) {
            m_cloudTimer->start(1000);
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x00051358
// SYMBOL: _ZN10MainWindow21connectWifiDisconnectE7QString
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=32
void MainWindow::connectWifiDisconnect(QString ssid) {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "SSID: " << ssid;
    m_wifiStatus = 0;
    pthread_mutex_lock(&m_wifiMutex);
    m_wifiVal = 0;
    pthread_mutex_unlock(&m_wifiMutex);
    m_wifi_disconnect = true;
    setWifiNoNetStatus(false);
    MainWindow::instMainWindow->setMainNetworkIp("");
    system("ipaddr flush dev wlan0");
    if (NetworkWifi::instNetworkWifi != NULL) {
        NetworkWifi::instNetworkWifi->changeUIForWIFIDisconnect();
    }
    if (QrencodeApp::instQrencodeApp != NULL) {
        QrencodeApp::instQrencodeApp->showNoNetwork();
    }
}

// ADDRESS: FIRMWAREEXE 0x00053874
// SYMBOL: _ZN10MainWindow17cloudProgressShowE7QStringS0_b
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=32
void MainWindow::cloudProgressShow(QString a, QString b, bool startTimer) {
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__;
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog != NULL) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
    }
    if (CloudDownLoadProgress::instCloudDownLoadProgress == NULL && getNetworkConnectStatus() != 0) {
        CloudDownLoadProgress::instCloudDownLoadProgress = new CloudDownLoadProgress(a, b, NULL);
        CloudDownLoadProgress::instCloudDownLoadProgress->setMax(100);
        CloudDownLoadProgress::instCloudDownLoadProgress->show();
        m_cloudProgress = 0;
        m_cloudFlag = false;
        m_orcaDownload = false;
        if (startTimer && !m_cloudTimer->isActive()) {
            m_cloudTimer->start(1000);
        }
        repaint();
        update();
        QCoreApplication::processEvents();
    }
}

// ADDRESS: FIRMWAREEXE 0x00059654
// SYMBOL: _ZN10MainWindow19printFinishShowHomeEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=32
void MainWindow::printFinishShowHome() {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__;
    if (m_appClient != NULL) {
        qCritical() << "../source/mainWindow.cpp" << __FUNCTION__
                    << "clear jobID from printFinishShowHome, jobID before clear:"
                    << QString::fromStdString(m_appClient->getJobId());
        m_appClient->clearJobId();
    }
    sig_showHome();
}

// ADDRESS: FIRMWAREEXE 0x0004db98
// SYMBOL: _ZN10MainWindow10doExistOutEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=40
void MainWindow::doExistOut() {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__;
    if (!getConfigFile()->configFile()->getUserName().empty()) {
        getConfigFile()->configFile()->setUserInfo("", "");
    }
    if (m_serverListener != NULL) {
        m_serverListener->setBindStatus(0);
    }
    if (QrencodeApp::instQrencodeApp != NULL) {
        QrencodeApp::instQrencodeApp->showExistOut();
    }
    if (GuiderQrencode::instGuiderQrencode != NULL) {
        GuiderQrencode::instGuiderQrencode->showExistOut();
    }
    if (m_appClient != NULL && m_appClient->m_domainManager != NULL) {
        m_appClient->m_domainManager->requestRefreshNow();
    }
}

// ADDRESS: FIRMWAREEXE 0x0004fad0
// SYMBOL: _ZN10MainWindow21ensureAiliLiveStartedEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=40
void MainWindow::ensureAiliLiveStarted() {
    QMutexLocker locker(&m_ailiMutex);
    bool empty = m_ailiPushUrl.isEmpty();
    locker.unlock();
    if (empty) {
#line 2154
        qDebug() << __FUNCTION__ << __LINE__ << "push url empty, start aili live";
        startAiliLive();
    } else {
#line 2157
        qDebug() << __FUNCTION__ << __LINE__ << "push url already exist";
    }
    if (m_appClient != NULL) {
        m_appClient->appStartRegister();
    }
}

// ADDRESS: FIRMWAREEXE 0x0005ae38
// SYMBOL: _ZN10MainWindow22doCloudSliceQueueStartESsi
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=32
void MainWindow::doCloudSliceQueueStart(std::string sliceTaskId, int queueNumber) {
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__
                << "sliceTaskId:" << QString::fromStdString(sliceTaskId)
                << "queueNumber:" << queueNumber;
    if (getMainMachineStatus() == Machine_Status_15) {
        if (CloudSliceProgressDialog::instCloudSliceProgressDialog != NULL) {
            CloudSliceProgressDialog::instCloudSliceProgressDialog->close();
        }
        if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog != NULL) {
            CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
        }
        setMainMachineStatus(Machine_Status_0);
    }
    if (getMainMachineStatus() == Machine_Status_0) {
        if (CloudSliceQueueDialog::instCloudSliceQueueDialog == NULL) {
            CloudSliceQueueDialog::instCloudSliceQueueDialog = new CloudSliceQueueDialog(this);
            connect(CloudSliceQueueDialog::instCloudSliceQueueDialog, SIGNAL(sig_cancelQueue()), this, SLOT(doDeviceCancelSlice()));
            CloudSliceQueueDialog::instCloudSliceQueueDialog->setQueueNumber(queueNumber);
            CloudSliceQueueDialog::instCloudSliceQueueDialog->show();
        }
        setMainMachineStatus(Machine_Status_15);
        repaint();
    }
}
