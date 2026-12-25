// Whole-TU recombination of mainWindow.cpp (wave 82)
// Targets (ONLY these 2 carry UNPROMOTED tags):
//   1.  0x0005286c (1312 B) _ZN10MainWindow20checkFirmwareVersionEv
//   2.  0x00053284 (1060 B) _ZN10MainWindow18connectWifiSuccessEv
//
// Selected already-matched / prior MainWindow methods from tu_main_window_w67.cpp
// are included as // CONTEXT-ONLY (zero ADDRESS/UNPROMOTED tags) in original VA
// order so GCC 4.9.4's TU-level ipa-inline & .part.* cloning match stock.

#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

#include <cstdlib>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>
#include <QtGui/QWidget>

// Prime .rodata .LANCHOR0+0 so __func__/__FUNCTION__ pool via ldr [pc].
static const char *__attribute__((used)) s_tu_main_window_w67_anchor() { return __func__; }

extern "C" {
typedef void CURL;
typedef int CURLcode;
CURL *curl_easy_init(void);
CURLcode curl_easy_setopt(CURL *curl, int option, ...);
CURLcode curl_easy_perform(CURL *curl);
void curl_easy_cleanup(CURL *curl);
void curl_global_cleanup(void);
}

enum Icon_Type {
    Icon_Warn = 1
};

enum Machine_Status {
    Machine_Status_Idle = 0
};

enum Move_Mode {
    Move_Mode_Default = 0
};

enum NetworkType {
    NetworkType_Default = 0
};

enum ExtruderType {
    ExtruderType_Default = 0
};

enum Language_Type {
    Language_Default = 0
};

namespace Print {
extern void *instPrint;
}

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
            MutexLocker locker(&m_mutex);
            if (!m_instance) {
                T *p = new T();
                T *old = m_instance;
                m_instance = p;
                if (old) {
                    delete old;
                }
            }
        }
        return m_instance;
    }

    static T *m_instance;
    static Mutex m_mutex;
};

template <typename T> T *Singleton<T>::m_instance = 0;
template <typename T> Mutex Singleton<T>::m_mutex;

struct FileInfo {
    int type;
    int field_04;
    int field_08;
    std::string path;
    std::string name;
};

class FileManager {
public:
    static std::string fileName(const std::string &path);
    static int entryList(std::vector<FileInfo> &out, const std::string &path,
                         bool a, bool b, bool c, const std::string &d,
                         const std::vector<std::string> &suffix);
};

} // namespace ffsdk

class Config {
public:
    bool getCheckAppFrist();
    bool getLanModeStatus();
    bool getNetworkManualStatus();
    std::string getPrinterSerialNumber();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class GlobalDomainManager {
public:
    void requestRefreshNow();
};

class SerialObject {
public:
    void goHome();
};

class AppClient : public QObject {
public:
    bool m_isCnt;                       // +0x008
    uint8_t pad09[0x2fc - 0x009];
    GlobalDomainManager *m_domainMgr;   // +0x2fc
    unsigned long m_tid;                // +0x300
    void uploadFileList();
    void fastUpdateStatus();
    void startAppClient();
    void closeFromQrencode();
    void clearJobId();
};

class OrcaServer {
public:
    void setLanMode(bool enabled);
};

class CameraFacade {
public:
    CameraFacade();
    virtual ~CameraFacade();
    uint8_t pad[0xa0 - sizeof(void *)];
    bool getCameraErrorStatus();
};

class ConfirmDialog : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;

    ConfirmDialog(Icon_Type type, QString text, QString btnText, QWidget *parent);
    void setLabelText(Icon_Type type, QString text);
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    uint8_t pad[0x28 - sizeof(QDialog)];
    WaitMovieDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
};

class CloudTaskLoadingDialog : public QDialog {
public:
    static CloudTaskLoadingDialog *instCloudTaskLoadingDialog;
};

class CloudDownLoadProgress : public QDialog {
public:
    static CloudDownLoadProgress *instCloudDownLoadProgress;
    uint8_t pad[0x24 - sizeof(QDialog)];
    CloudDownLoadProgress(QString title, QString msg, QWidget *parent = 0);
    void setMax(int max);
};

struct MainWindowBar {
    uint8_t data[0x10];
};
extern template class QList<MainWindowBar>;

class CameraRun {
public:
    uint8_t data[0x9];
    ~CameraRun();
};

class LcdDisplay {
public:
    uint8_t data[0x3];
    ~LcdDisplay();
};

class MainWidget {
public:
    uint8_t pad[4];
};

class PrinterStatusManager {
public:
    uint8_t pad[4];
};

class Ui_MainWindow;
class RTMPControl;
class HotPlug;
class ServerListener;
class FlashClient;

struct current_version {
    std::string s_0;
    std::string s_1;
    std::string s_2;
    std::string s_3;
    std::string s_4;
};

class UpdateManager {
public:
    void checkUpdate(current_version &ver);
    void startCheckUpdatePthread();
};

class NetworkWifi {
public:
    static NetworkWifi *instNetworkWifi;
    void changeUIForWIFIConnectFailed(QString ssid);
    void changeUIForWIFIConnected(QString ssid);
};

class GuiderWifi {
public:
    static GuiderWifi *instGuiderWifi;
    void changeUIForWIFIConnectFailed(QString ssid);
    void changeUIForWIFIConnected(QString ssid);
};

namespace WIFINAMESPACE {
class Wifi {
public:
    void checkAndSetWifiCountry();
};
}

extern void getNetworkIp(std::string iface, std::string &ip);
extern bool setNetworkStaticIp(QString iface);

class MainWindow;

struct CameraOpArg {
    MainWindow *mw;
    bool open;
};

void *cameraOpThread(void *arg);

class MainWindow : public QMainWindow {
public:
    static const QMetaObject staticMetaObject;
    static MainWindow *instMainWindow;

    virtual ~MainWindow();

    SerialObject *m_serial;                // +0x14
    QString m_videoFile;                   // +0x18
    uint8_t pad0b[0x0c];
    Machine_Status m_machineStatus;        // +0x28
    ffsdk::Mutex m_fileNameMutex;          // +0x2c
    ffsdk::Mutex m_mtx_44;                 // +0x44
    QString m_printFileName;               // +0x5c
    ffsdk::Mutex m_statusMutex;            // +0x60
    ffsdk::Mutex m_calMutex;               // +0x78
    Move_Mode m_moveMode;                  // +0x90
    ffsdk::Mutex m_moveMutex;              // +0x94
    pthread_mutex_t m_pmtx_ac;             // +0xac
    QString m_errorCodeStr;                // +0xc4
    QMutex m_errorCodeMutex;               // +0xc8
    ffsdk::Mutex m_streamMutex;            // +0xcc
    ffsdk::Mutex m_orcaMutex;              // +0xe4
    uint8_t pad_fc[0x100 - 0xfc];
    std::string m_s_100;                   // +0x100
    std::string m_s_104;                   // +0x104
    std::string m_s_108;                   // +0x108
    std::string m_s_10c;                   // +0x10c
    std::string m_s_110;                   // +0x110
    std::string m_s_114;                   // +0x114
    std::string m_s_118;                   // +0x118
    std::string m_s_11c;                   // +0x11c
    uint8_t pad_120[0x128 - 0x120];
    std::string m_s_128;                   // +0x128
    std::string m_s_12c;                   // +0x12c
    int m_cloudRunFlag;                    // +0x130
    int m_cloudProgressCount;              // +0x134
    bool m_cloudProgressVisible;           // +0x138
    uint8_t pad0e4[0x03];
    QTimer *m_cloudProgressTimer;          // +0x13c
    bool m_wanBindFlag;                    // +0x140
    uint8_t pad0f[0x03];
    AppClient *m_appClient;                // +0x144
    OrcaServer *m_orcaServer;              // +0x148
    bool m_orcaDownloading;                // +0x14c
    bool m_cameraOpenDelay;                // +0x14d
    uint8_t pad0g1[0x02];
    QTimer *m_videoTimer;                  // +0x150
    int m_videoTimeCount;                  // +0x154
    bool m_videoOpen;                      // +0x158
    uint8_t pad0h[0x03];
    QString m_pushUrl;                     // +0x15c
    QString m_streamAddr;                  // +0x160
    QString m_hlsStreamAddr;               // +0x164
    QMutex m_ailiMutex;                    // +0x168
    RTMPControl *m_rtmpControl;            // +0x16c
    QMutex m_rtmpMutex;                    // +0x170
    pthread_mutex_t m_camMutex;            // +0x174
    bool m_camBusy;                        // +0x18c
    uint8_t pad1b[0x0b];
    Ui_MainWindow *ui;                     // +0x198
    MainWidget m_mainWidget;               // +0x19c
    bool m_isError;                        // +0x1a0
    uint8_t pad3[0x03];
    int m_errorCode;                       // +0x1a4
    bool m_printStatus;                    // +0x1a8
    uint8_t pad4a[0x01];
    bool m_cameraExist;                    // +0x1aa
    uint8_t pad4b[0x01];
    HotPlug *m_hotPlug;                    // +0x1ac
    WIFINAMESPACE::Wifi *m_wifi;           // +0x1b0
    NetworkType m_networkType;             // +0x1b4
    int m_printBuildTime;                  // +0x1b8
    int m_printTimeUsed;                   // +0x1bc
    uint8_t pad5[0x0c];
    int m_readyKlipperFlag;                // +0x1cc
    bool m_fanRunInit;                     // +0x1d0
    uint8_t pad5x[0x01];
    bool m_opFilament;                     // +0x1d2
    uint8_t pad5a[0x01];
    PrinterStatusManager m_printerStatusManager; // +0x1d4
    QString m_networkIp;                   // +0x1d8
    QTimer *m_timer;                       // +0x1dc
    int m_wifiFailCount;                   // +0x1e0
    bool m_wifi_disconnect;                // +0x1e4
    uint8_t pad5c[0x03];
    QString m_wifiSsid;                    // +0x1e8
    QString m_str_1ec;                     // +0x1ec
    QString m_str_1f0;                     // +0x1f0
    pthread_t m_ntpThread;                 // +0x1f4
    bool m_ntpSyncStarted;                 // +0x1f8
    uint8_t pad5d2[0x01];
    bool m_wifiNoNetStatus;                // +0x1fa
    uint8_t pad5d3[0x01];
    QMutex m_wifiNoNetMutex;               // +0x1fc
    CameraRun m_cameraRun;                 // +0x200
    LcdDisplay m_lcdDisplay;               // +0x209
    pthread_mutex_t m_netMutex;            // +0x20c
    pthread_mutex_t m_ipMutex;             // +0x224
    pthread_mutex_t m_psMutex;             // +0x23c
    pthread_mutex_t m_extMutex;            // +0x254
    pthread_mutex_t m_pageMutex;           // +0x26c
    ExtruderType m_extruderType;           // +0x284
    pthread_mutex_t m_homeMutex;           // +0x288
    pthread_mutex_t m_ledMutex;            // +0x2a0
    bool m_openLed;                        // +0x2b8
    uint8_t pad_2b9[0x2bc - 0x2b9];
    QList<MainWindowBar> m_bars;           // +0x2bc
    uint8_t pad_2c0[0x2d0 - 0x2c0];
    ServerListener *m_serverListener;      // +0x2d0
    uint8_t pad_2d4[0x2e0 - 0x2d4];
    FlashClient *m_flashClient;            // +0x2e0
    UpdateManager *m_updateManager;        // +0x2e4
    Language_Type m_language;              // +0x2e8

    // Helper declarations used by targets and context methods
    void sigCameraOpFinished(bool isOpen, bool ok);
    void closeVideoStream();
    bool getNetworkConnectStatus();
    void emitEndUncompress(QString, bool, bool, bool);
    void checkEthHotPlug();
    void memInfo();
    void dropCaches();

    // Context-only matched methods
    void mainUploadFileList();
    void goHome();
    void stopRealPthread();
    void resetIsError();
    int setPrintTimeUsed(int sec);
    void setPrintBuildTime(int sec);
    int getMainMachineStatus();
    void setMoveMode(Move_Mode mode);
    Move_Mode getMoveMode();
    void mainStartAppClient();
    void mainAppCloseFromQrencode();
    bool isCameraOpBusy();
    void cameraOpenDelay();
    void hideDynamicWaitingDialog();
    void mainClearAppJobId();
    NetworkType getNetworkType();
    void setNetworkType(NetworkType t);
    void setExtruderType(ExtruderType t);
    void setOperationFilament(bool v);
    bool getOpenLed();

    // Context-only methods (from wave 67)
    void checkAppTip();
    void checkWifiDisconnect();
    QString mcuVersion();
    void doNotifyWanBind();
    std::string getUrlTimezone();
    bool setSystemTimezone(const std::string &tz);
    void doVideoTimeOut();
    int openCamera();
    void showDynamicWaitingDialog(QString text);
    void appProgressShow(QString title, QString msg, bool showTimer);
    void mainEndUncompress(QString path, bool a, bool b, bool c);

    // Helpers for wave 82 targets
    QString getMainNetworkIp();
    void setMainNetworkIp(std::string ip);
    void connectNetworkDo();
    QString getLatestVersionNumber(QString &dir);

    // 2 Wave 82 targets
    void checkFirmwareVersion();
    void connectWifiSuccess();
};

// CONTEXT-ONLY (0x00044910)
void MainWindow::mainUploadFileList() {
    if (m_appClient) {
        m_appClient->uploadFileList();
    }
}

// CONTEXT-ONLY (0x00044b60)
void MainWindow::checkAppTip() {
    if (!getConfigFile()->configFile()->getCheckAppFrist()) {
        return;
    }
    QString tip = MainWindow::staticMetaObject.tr(
        "Please upgrade the slicer software to version V1.7.3 or later.", 0);
    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Warn, tip);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            Icon_Warn,
            tip,
            ConfirmDialog::staticMetaObject.tr("Ok", 0),
            0);
    }
    ConfirmDialog::instConfirmDialog->setVisible(true);
}

// CONTEXT-ONLY (0x00044c74)
void MainWindow::goHome() {
    if (m_serial) {
        m_serial->goHome();
    }
}

// CONTEXT-ONLY (0x00044c98)
void MainWindow::stopRealPthread() {
    if (m_timer) {
        m_timer->stop();
    }
}

// CONTEXT-ONLY (0x00044e94)
void MainWindow::resetIsError() {
    m_isError = false;
    m_errorCode = 0;
}

// CONTEXT-ONLY (0x00044ea0)
int MainWindow::setPrintTimeUsed(int sec) {
    m_printTimeUsed = sec;
    return sec;
}

// CONTEXT-ONLY (0x00044ea8)
void MainWindow::setPrintBuildTime(int sec) {
    m_printBuildTime = sec;
}

// CONTEXT-ONLY (0x00045168)
int MainWindow::getMainMachineStatus() {
    m_statusMutex.lock();
    int st = (int)m_machineStatus;
    m_statusMutex.unlock();
    return st;
}

// CONTEXT-ONLY (0x00045184)
void MainWindow::setMoveMode(Move_Mode mode) {
    m_moveMutex.lock();
    m_moveMode = mode;
    m_moveMutex.unlock();
}

// CONTEXT-ONLY (0x000451a4)
Move_Mode MainWindow::getMoveMode() {
    m_moveMutex.lock();
    Move_Mode mode = m_moveMode;
    m_moveMutex.unlock();
    return mode;
}

// CONTEXT-ONLY (0x0004561c)
void MainWindow::mainStartAppClient() {
    if (m_appClient) {
        m_appClient->startAppClient();
    }
}

// CONTEXT-ONLY (0x00045628)
void MainWindow::mainAppCloseFromQrencode() {
    if (m_appClient) {
        m_appClient->closeFromQrencode();
    }
}

// CONTEXT-ONLY (0x000457b0)
bool MainWindow::isCameraOpBusy() {
    pthread_mutex_lock(&m_camMutex);
    bool busy = m_camBusy;
    pthread_mutex_unlock(&m_camMutex);
    return busy;
}

// CONTEXT-ONLY (0x000457cc)
void MainWindow::cameraOpenDelay() {
    m_cameraOpenDelay = false;
}

// CONTEXT-ONLY (0x000458ac)
void MainWindow::hideDynamicWaitingDialog() {
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
    }
}

// CONTEXT-ONLY (0x00046138)
void MainWindow::mainClearAppJobId() {
    if (m_appClient) {
        m_appClient->clearJobId();
    }
}

// CONTEXT-ONLY (0x00046190)
bool MainWindow::getOpenLed() {
    pthread_mutex_lock(&m_ledMutex);
    bool open = m_openLed;
    pthread_mutex_unlock(&m_ledMutex);
    return open;
}

// CONTEXT-ONLY (0x000461ac)
void MainWindow::setNetworkType(NetworkType t) {
    pthread_mutex_lock(&m_netMutex);
    m_networkType = t;
    pthread_mutex_unlock(&m_netMutex);
}

// CONTEXT-ONLY (0x000461cc)
NetworkType MainWindow::getNetworkType() {
    pthread_mutex_lock(&m_netMutex);
    NetworkType t = m_networkType;
    pthread_mutex_unlock(&m_netMutex);
    return t;
}

// CONTEXT-ONLY (0x000464d4)
void MainWindow::setExtruderType(ExtruderType t) {
    pthread_mutex_lock(&m_extMutex);
    m_extruderType = t;
    pthread_mutex_unlock(&m_extMutex);
}

// CONTEXT-ONLY (0x000465a8)
void MainWindow::setOperationFilament(bool v) {
    m_opFilament = v;
}

// CONTEXT-ONLY (0x00048ee8)
MainWindow::~MainWindow() {
    curl_global_cleanup();
    pthread_mutex_destroy(&m_netMutex);
    pthread_mutex_destroy(&m_ipMutex);
    pthread_mutex_destroy(&m_psMutex);
    pthread_mutex_destroy(&m_extMutex);
    pthread_mutex_destroy(&m_homeMutex);
    pthread_mutex_destroy(&m_ledMutex);
    pthread_mutex_destroy(&m_pmtx_ac);
    pthread_mutex_destroy(&m_camMutex);
    pthread_mutex_destroy(&m_pageMutex);
    delete reinterpret_cast<char *>(ui);
}

// CONTEXT-ONLY (0x0004ba48)
void MainWindow::checkWifiDisconnect() {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__
             << "m_wifi_disconnect: " << m_wifi_disconnect;
}

// CONTEXT-ONLY (0x0004c7f8)
QString MainWindow::mcuVersion() {
    qCritical() << "../source/mainWindow.cpp" << __func__;

    std::vector<std::string> suffix;
    suffix.push_back(".xz");

    QString ver("0.0.0");
    QString fileName;
    std::vector<ffsdk::FileInfo> files;

    if (ffsdk::FileManager::entryList(files, "/opt/PROGRAM/control",
                                      false, false, false, "",
                                      std::vector<std::string>()) == 0) {
        for (size_t i = 0; i < files.size(); ++i) {
            fileName = QString().fromStdString(ffsdk::FileManager::fileName(files[i].path));
            qCritical() << __func__ << "fileName:" << fileName;
            if (files[i].type == 2) {
                ver = fileName;
            }
        }
    } else {
        ver = "0.0.0";
    }

    qCritical() << "../source/mainWindow.cpp" << __func__ << "end";
    return ver;
}

// CONTEXT-ONLY (0x0004de84)
void MainWindow::doNotifyWanBind() {
    qDebug() << __func__ << 1740;
    m_wanBindFlag = false;
    if (!getConfigFile()->configFile()->getLanModeStatus()) {
        m_wanBindFlag = true;
        if (m_orcaServer) {
            m_orcaServer->setLanMode(false);
        }
        if (m_appClient && m_appClient->m_domainMgr) {
            m_appClient->m_domainMgr->requestRefreshNow();
        }
        unsigned long tid = m_appClient->m_tid;
        bool isCnt = m_appClient->m_isCnt;
        qDebug() << __func__ << 1755 << "get tid: " << tid << " isCnt: " << isCnt;
        if (tid == 0 && !isCnt) {
            QTimer::singleShot(2000, this, SLOT(delayNotifyWanBind()));
        }
    }
}

static size_t timezoneWriteCb(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    if (!userp) {
        return 0;
    }
    static_cast<std::string *>(userp)->append(static_cast<char *>(contents), realsize);
    return realsize;
}

// CONTEXT-ONLY (0x0004e6f0)
std::string MainWindow::getUrlTimezone() {
    CURL *curl = curl_easy_init();
    if (!curl) {
#line 1947
        qDebug() << __FUNCTION__ << __LINE__ << "curl_easy_init failed";
        return "";
    }

    std::string response;
    curl_easy_setopt(curl, 10002, "https://ipinfo.io/timezone");
    curl_easy_setopt(curl, 13, 5L);
    curl_easy_setopt(curl, 78, 3L);
    curl_easy_setopt(curl, 64, 0L);
    curl_easy_setopt(curl, 81, 0L);
    curl_easy_setopt(curl, 20011, timezoneWriteCb);
    curl_easy_setopt(curl, 10001, &response);

    CURLcode res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    if (res != 0) {
#line 1963
        qDebug() << __FUNCTION__ << __LINE__ << "request ipinfo failed, res:" << (int)res;
        return "";
    }

    while (!response.empty() &&
           (response[response.size() - 1] == '\n' ||
            response[response.size() - 1] == '\r' ||
            response[response.size() - 1] == ' ')) {
        response.erase(response.size() - 1, 1);
    }

    if (response.empty()) {
        return "";
    }

    for (size_t i = 0; i < response.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(response[i]);
        bool valid = (c >= 'A' && c <= 'Z') ||
                     (c >= 'a' && c <= 'z') ||
                     (c >= '0' && c <= '9') ||
                     c == '/' || c == '_' || c == '-';
        if (!valid) {
#line 1980
            qDebug() << __FUNCTION__ << __LINE__ << "invalid timezone:" << QString::fromStdString(response);
            return "";
        }
    }

#line 1985
    qDebug() << __FUNCTION__ << __LINE__ << "detected timezone:" << QString::fromStdString(response);
    return response;
}

// CONTEXT-ONLY (0x0004ea40)
bool MainWindow::setSystemTimezone(const std::string &tz) {
    if (tz.empty()) {
        return false;
    }

    std::string zonePath = "/usr/share/zoneinfo/" + tz;
    if (!QFile::exists(QString::fromStdString(zonePath))) {
#line 2003
        qCritical() << __func__ << __LINE__ << "zoneinfo not exist:" << QString::fromStdString(zonePath);
        return false;
    }

    std::string cmd = "ln -sf " + zonePath + " /etc/localtime";
    int ret = system(cmd.c_str());
    if (ret != 0) {
#line 2011
        qCritical() << __func__ << __LINE__ << "set timezone failed, ret:" << ret;
        return false;
    }

    setenv("TZ", tz.c_str(), 1);
    tzset();
#line 2019
    qCritical() << __func__ << __LINE__ << "timezone set success:" << QString::fromStdString(tz);
    return true;
}

// CONTEXT-ONLY (0x00051a1c)
void MainWindow::doVideoTimeOut() {
    bool error = ffsdk::Singleton<CameraFacade>::instance()->getCameraErrorStatus();
    qDebug() << "../source/mainWindow.cpp" << __func__
             << "m_videoOpen: " << m_videoOpen
             << " timeCount: " << m_videoTimeCount
             << " error: " << error;
    m_videoTimeCount++;
    if (!m_videoOpen) {
        m_videoTimer->stop();
        m_videoTimeCount = 0;
    } else if (error) {
        qDebug() << "../source/mainWindow.cpp" << __func__
                 << "camera error will closeVideoStream";
        closeVideoStream();
    } else if (m_videoTimeCount >= 270) {
        qDebug() << "../source/mainWindow.cpp" << __func__
                 << "time out will closeVideoStream";
        closeVideoStream();
    }
}

// CONTEXT-ONLY (0x00051c28)
int MainWindow::openCamera() {
    pthread_mutex_lock(&m_camMutex);
    bool busy = m_camBusy;
    pthread_mutex_unlock(&m_camMutex);
    if (busy) {
        qDebug() << "../source/mainWindow.cpp" << __FUNCTION__
                 << "camera op busy, ignore";
        sigCameraOpFinished(true, false);
        return -1;
    }

    pthread_mutex_lock(&m_camMutex);
    m_camBusy = true;
    pthread_mutex_unlock(&m_camMutex);

    CameraOpArg *arg = new CameraOpArg;
    arg->mw = this;
    arg->open = true;

    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);

    pthread_t tid = 0;
    int ret = pthread_create(&tid, &attr, cameraOpThread, arg);
    if (ret != 0) {
        qCritical() << "../source/mainWindow.cpp" << __FUNCTION__
                    << "create pthread error";
        delete arg;
        pthread_mutex_lock(&m_camMutex);
        m_camBusy = false;
        pthread_mutex_unlock(&m_camMutex);
        return -1;
    }

    pthread_attr_destroy(&attr);
    pthread_detach(tid);
    return 0;
}

// CONTEXT-ONLY (0x00052710)
void MainWindow::showDynamicWaitingDialog(QString text) {
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(text);
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(text, 0);
        WaitMovieDialog::instWaitMovieDialog->show();
    }
}

// UNPROMOTED: FIRMWAREEXE 0x0005286c
// UNPROMOTED_SYMBOL: _ZN10MainWindow20checkFirmwareVersionEv
void MainWindow::checkFirmwareVersion() {
    qCritical() << "../source/mainWindow.cpp" << __func__;
    if (getMainNetworkIp().isEmpty()) {
        return;
    }

    current_version cur;
    QString kernelPath = QString("/opt/PROGRAM/") + QString("kernel/");
    QString controlPath = QString("/opt/PROGRAM/") + QString("control/");
    QString libraryPath = QString("/opt/PROGRAM/") + QString("library/");

    QString kernelVer = getLatestVersionNumber(kernelPath);
    QString controlVer = getLatestVersionNumber(controlPath);
    QString libraryVer = getLatestVersionNumber(libraryPath);

    cur.s_0 = getConfigFile()->configFile()->getPrinterSerialNumber();
    cur.s_1 = kernelVer.toStdString();
    cur.s_2 = controlVer.toStdString();
    cur.s_3 = libraryVer.toStdString();
    cur.s_4 = QString("5.2.0 20261110").section(' ', 0, 0).trimmed().toStdString();

    m_updateManager->checkUpdate(cur);
    m_updateManager->startCheckUpdatePthread();
}

// ADDRESS: FIRMWAREEXE 0x00053284
// SYMBOL: _ZN10MainWindow18connectWifiSuccessEv
void MainWindow::connectWifiSuccess() {
    qDebug() << __func__ << "ip_cound : " << m_wifiFailCount;
    std::string ipAddress;
    m_wifiFailCount++;
    if (m_wifiFailCount > 49) {
        m_networkIp = "";
        pthread_mutex_lock(&m_netMutex);
        m_networkType = NetworkType_Default;
        pthread_mutex_unlock(&m_netMutex);
        if (NetworkWifi::instNetworkWifi) {
            NetworkWifi::instNetworkWifi->changeUIForWIFIConnectFailed(m_wifiSsid);
        }
        if (GuiderWifi::instGuiderWifi) {
            GuiderWifi::instGuiderWifi->changeUIForWIFIConnectFailed(m_wifiSsid);
        }
    } else {
        getNetworkIp("wlan0", ipAddress);
        qDebug() << __func__ << "ipAddress : " << QString().fromStdString(ipAddress);
        if (ipAddress.empty()) {
            QTimer::singleShot(1000, this, SLOT(connectWifiSuccess()));
        } else {
            m_wifiFailCount = 0;
            m_wifi_disconnect = false;
            pthread_mutex_lock(&m_netMutex);
            m_networkType = static_cast<NetworkType>(1);
            pthread_mutex_unlock(&m_netMutex);
            if (getConfigFile()->configFile()->getNetworkManualStatus()) {
                if (setNetworkStaticIp("wlan0")) {
                    getNetworkIp("wlan0", ipAddress);
                }
            }
            setMainNetworkIp(ipAddress);
            if (NetworkWifi::instNetworkWifi) {
                NetworkWifi::instNetworkWifi->changeUIForWIFIConnected(m_wifiSsid);
            }
            if (GuiderWifi::instGuiderWifi) {
                GuiderWifi::instGuiderWifi->changeUIForWIFIConnected(m_wifiSsid);
            }
            connectNetworkDo();
            if (m_wifi) {
                m_wifi->checkAndSetWifiCountry();
            }
        }
    }
}

// CONTEXT-ONLY (0x000539e4)
void MainWindow::appProgressShow(QString title, QString msg, bool showTimer) {
    qCritical() << "../source/mainWindow.cpp" << __func__;
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
    }
    if (showTimer) {
        if (!m_cloudProgressTimer) {
            m_cloudProgressTimer = new QTimer(this);
            disconnect(m_cloudProgressTimer, SIGNAL(timeout()), this, SLOT(showCloudDownloadProgress()));
            connect(m_cloudProgressTimer, SIGNAL(timeout()), this, SLOT(showCloudDownloadProgress()));
        }
    }
    if (!getNetworkConnectStatus()) {
        return;
    }
    if (!CloudDownLoadProgress::instCloudDownLoadProgress) {
        CloudDownLoadProgress::instCloudDownLoadProgress = new CloudDownLoadProgress(title, msg, this);
        CloudDownLoadProgress::instCloudDownLoadProgress->setMax(100);
        CloudDownLoadProgress::instCloudDownLoadProgress->show();
        connect(m_appClient, SIGNAL(sig_cloudDownloadProgressValue(int)),
                CloudDownLoadProgress::instCloudDownLoadProgress, SLOT(setValue(int)));
        m_cloudProgressCount = 0;
        m_cloudProgressVisible = true;
    }
    if (showTimer) {
        if (m_cloudProgressTimer && !m_cloudProgressTimer->isActive()) {
            m_cloudProgressTimer->start(1000);
        }
    }
}

// CONTEXT-ONLY (0x000545ac)
void MainWindow::mainEndUncompress(QString path, bool a, bool b, bool c) {
    qDebug() << "../source/mainWindow.cpp" << __func__;
    emitEndUncompress(path, a, b, c);
}

// CONTEXT-ONLY (0x00056464)
void *pthreadUpdateMainwindow(void *arg) {
    MainWindow *mw = static_cast<MainWindow *>(arg);
    int sec10 = 1;
    int secFree = 1;
    while (1) {
        mw->checkEthHotPlug();
        if (sec10 % 10 == 0) {
            mw->memInfo();
        }
        if (sec10 >= 300) {
            mw->dropCaches();
            sec10 = 1;
        } else {
            sec10++;
        }
        if (secFree > 43200) {
            if (!Print::instPrint) {
                system("/opt/freecach.sh");
            }
            secFree = 1;
        } else {
            secFree++;
        }
        sleep(1);
    }
}
