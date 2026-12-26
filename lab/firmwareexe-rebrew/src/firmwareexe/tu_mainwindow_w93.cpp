// Whole-TU recombination of mainWindow.cpp (wave 91)
// Targets (ONLY these 2 carry UNPROMOTED tags):
//   1.  0x00056670 (1700 B) _ZN10MainWindow19updateStatusBarInfoEv
//   2.  0x00049d04 (2106 B) _ZN10MainWindow18checkRocoveryPrintEv
//
// Selected already-matched / prior MainWindow methods from tu_mainwindow_w82.cpp
// are included as // CONTEXT-ONLY (zero ADDRESS/UNPROMOTED tags) in original VA
// order so GCC 4.9.4's TU-level ipa-inline & .part.* cloning match stock.

#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

#include <cstdlib>
#include <functional>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QMap>
#include <QtCore/QMetaObject>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QAbstractButton>
#include <QtGui/QDialog>
#include <QtGui/QIcon>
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
    static bool removeDir(const std::string &path, bool a);
    static bool mkdir(const std::string &path);
    static bool copy(const std::string &src, const std::string &dst,
                     const std::function<void(int, int)> &cb);
};

class Zip {
public:
    static int uncompress(const std::string &zipPath, const std::string &dstDir,
                          const std::string &password);
};

} // namespace ffsdk

struct MFConfig {
    int id;
    QString s0;
    QString s1;
    MFConfig() : id(0) {}
};

extern void read3mfConfig(QString path, QMap<int, MFConfig> &out);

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
    float getNozzleRightRealTemp();
    float getBedRealTemp();
    void setRightNozzleTemp(int temp);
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
    std::string getJobId();
    void reportJobUnzip(const std::string &jobId, const std::string &status);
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
    uint8_t pad[0x18 - sizeof(QWidget)];

    ConfirmDialog(Icon_Type type, QString text, QString btnText, QWidget *parent);
    void setLabelText(Icon_Type type, QString text);
};

class SelectDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static SelectDialog *instSelectDialog;
    uint8_t pad[0x18 - sizeof(QDialog)];

    SelectDialog(Icon_Type type, QString text, QString yesText, QString noText, QWidget *parent);
};

class OneLableDialog : public QWidget {
public:
    static OneLableDialog *instOneLableDialog;
    uint8_t pad[0x1c - sizeof(QWidget)];

    OneLableDialog(QString text, QWidget *parent);
    void setLabelText(QString text);
};

struct PrintContinueConfig {
    QString status;          // +0x00
    QString file;            // +0x04
    QString s1;              // +0x08
    QString s2;              // +0x0c
    int i0;                  // +0x10
    int i1;                  // +0x14
    float i2;                // +0x18
    int speedPrinting;       // +0x1c
    int i3;                  // +0x20
    int i4;                  // +0x24
    int i5;                  // +0x28
    int i6;                  // +0x2c
    int i7;                  // +0x30
    QString sE8;             // +0x34
    QString coolLeftFan;     // +0x38
    QString coolRightFan;    // +0x3c
    QString chamberFan;      // +0x40
    QString clearFan;        // +0x44
    QString zAdjustPrinting; // +0x48
    int i8;                  // +0x4c
    QString s3;              // +0x50
    QString s4;              // +0x54
    QString s5;              // +0x58
    QString s6;              // +0x5c
    int i9;                  // +0x60
    int i10;                 // +0x64
    QString excludeObjects;  // +0x68
};

class CPowerSavingModeFile {
public:
    void getPowerSavingMode(PrintContinueConfig &cfg);
    void setPowerSavingMode(PrintContinueConfig cfg);
};

CPowerSavingModeFile *PowerSavingModeFile();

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

enum MainWindowBarType {
    Bar_Usb = 0,
    Bar_Wifi = 1,
    Bar_Eth = 2,
    Bar_Hotspot = 3,
    Bar_FlashCloud = 4,
    Bar_PrinterOS = 5,
    Bar_PolarCloud = 6,
    Bar_Camera = 7
};

struct MainWindowBar {
    int type;
    MainWindowBar(int t = 0) : type(t) {}
    bool operator==(const MainWindowBar &other) const { return type == other.type; }
};
// extern template class QList<MainWindowBar>;

extern QString ICON_PATH;
extern QString getEtcMacAddress();

struct PrinterInfo {
    std::string field_00;   // +0x00
    std::string field_04;   // +0x04
    std::string pid;        // +0x08
    std::string sub_pid;    // +0x0c
    std::string sn;         // +0x10
    std::string mac;        // +0x14
    std::string name;       // +0x18
    std::string size;       // +0x1c
    int field_20;           // +0x20
    int field_24;           // +0x24
    std::string fw_ver;     // +0x28
    std::string field_2c;   // +0x2c
    int field_30;           // +0x30
};

class CameraRun {
public:
    uint8_t data[0x8];
    bool m_isCameraOpen;    // +0x08 (MainWindow +0x208)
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

class Ui_MainWindow {
public:
    uint8_t pad_00[0x60];
    QAbstractButton *label_bar0;     // +0x60
    QAbstractButton *label_bed;      // +0x64
    QAbstractButton *label_extruder; // +0x68
    QAbstractButton *label_bar1;     // +0x6c
    QAbstractButton *label_bar2;     // +0x70
    QAbstractButton *label_bar3;     // +0x74
};
class RTMPControl;
class HotPlug;
class ServerListener;
class FlashClient : public QObject {
public:
    FlashClient(const PrinterInfo &info, const std::string &url);
    uint8_t pad[0x114 - sizeof(QObject)];
};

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
    uint8_t pad_1c[0x04];
    QString m_uncompressFile;              // +0x20
    bool m_uncompressA;                    // +0x24
    bool m_uncompressB;                    // +0x25
    bool m_uncompressC;                    // +0x26
    uint8_t pad_27[0x01];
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
    PrinterInfo m_printerInfo;             // +0x100..+0x134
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
    bool m_b_1a9;                          // +0x1a9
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
    bool m_isRecoveryPrint;                // +0x1d1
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
    QAbstractButton *m_barLabels[4];       // +0x2c0..+0x2d0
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
    bool getWifiNoNetStatus();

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

    // Context-only methods (from wave 67 / wave 82)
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
    QString getMainNetworkIp();
    void setMainNetworkIp(std::string ip);
    void connectNetworkDo();
    QString getLatestVersionNumber(QString &dir);
    void checkFirmwareVersion();
    void connectWifiSuccess();

    // 2 Wave 91 targets (+ startFlashCloud context-only)
    void checkRocoveryPrint();
    void startFlashCloud();
    void setMainMachineStatus(Machine_Status status);
    void mainStartUncompress();
    void updateStatusBarInfo();
};

MainWindow *MainWindow::instMainWindow = 0;
QString ICON_PATH;

// CONTEXT-ONLY (0x00044910)
void MainWindow::mainUploadFileList() {
    if (m_appClient) {
        m_appClient->uploadFileList();
    }
}

// UNPROMOTED: FIRMWAREEXE 0x00044b60
// UNPROMOTED_SYMBOL: _ZN10MainWindow11checkAppTipEv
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

// CONTEXT-ONLY (0x00049d04)
void MainWindow::checkRocoveryPrint() {
    qDebug() << "../source/mainWindow.cpp" << __func__;

    float nozzleTemp = m_serial->getNozzleRightRealTemp();
    float bedTemp = m_serial->getBedRealTemp();

    if ((int)nozzleTemp < -10) {
        QString msg = "E0015: " + MainWindow::staticMetaObject.tr("Extruder temperature error !", 0);
        if (ConfirmDialog::instConfirmDialog) {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Warn, msg);
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                Icon_Warn, msg, ConfirmDialog::staticMetaObject.tr("Ok", 0), 0);
        }
        ConfirmDialog::instConfirmDialog->setVisible(true);
        return;
    }

    if ((int)bedTemp < -10) {
        QString msg = "E0016: " + MainWindow::staticMetaObject.tr("Platform temperature error !", 0);
        if (ConfirmDialog::instConfirmDialog) {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Warn, msg);
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                Icon_Warn, msg, ConfirmDialog::staticMetaObject.tr("Ok", 0), 0);
        }
        ConfirmDialog::instConfirmDialog->setVisible(true);
        return;
    }

    PrintContinueConfig cfg;
    PowerSavingModeFile()->getPowerSavingMode(cfg);
    int targetNozzleTemp = cfg.i4;

    if (cfg.status == "ON") {
        SelectDialog::instSelectDialog = new SelectDialog(
            Icon_Warn,
            MainWindow::staticMetaObject.tr("Do you want to recovery print ?", 0),
            SelectDialog::staticMetaObject.tr("Yes", 0),
            SelectDialog::staticMetaObject.tr("No", 0),
            0);
        if (SelectDialog::instSelectDialog->exec() == QDialog::Accepted) {
            m_isRecoveryPrint = true;
        } else {
            cfg.status = "OFF";
            PowerSavingModeFile()->setPowerSavingMode(cfg);
            m_isRecoveryPrint = false;
        }
        QString msg = MainWindow::staticMetaObject.tr("Please wait the temperature.", 0);
        if (OneLableDialog::instOneLableDialog) {
            OneLableDialog::instOneLableDialog->setLabelText(msg);
        } else {
            OneLableDialog::instOneLableDialog = new OneLableDialog(msg, 0);
        }
        OneLableDialog::instOneLableDialog->setVisible(true);
        m_serial->setRightNozzleTemp(targetNozzleTemp - 20);
        QTimer::singleShot(100, this, SLOT(recoveryPrintHeating()));
    }
}

// UNPROMOTED: FIRMWAREEXE 0x0004ba48
// UNPROMOTED_SYMBOL: _ZN10MainWindow19checkWifiDisconnectEv
void MainWindow::checkWifiDisconnect() {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__
             << "m_wifi_disconnect: " << m_wifi_disconnect;
}

// CONTEXT-ONLY (matched in wave 90)
void MainWindow::startFlashCloud() {
    qCritical() << "../source/mainWindow.cpp" << __func__;

    std::string sn = getConfigFile()->configFile()->getPrinterSerialNumber();
    std::string useSn;
    if (sn == "123456") {
        useSn = "abcdefg";
    } else {
        useSn = sn;
    }

    m_printerInfo.field_30 = 0;
    m_printerInfo.field_00 = "";
    m_printerInfo.field_04 = "";
    m_printerInfo.pid = "2B71";
    m_printerInfo.sub_pid = "0024";
    m_printerInfo.sn = useSn;
    m_printerInfo.mac = getEtcMacAddress().toStdString();
    m_printerInfo.name = "Adventurer 5M Pro";
    m_printerInfo.size = "220X220X220";
    m_printerInfo.field_20 = 1;
    m_printerInfo.field_24 = 1;
    m_printerInfo.fw_ver = QString("5.2.0 20261110").section(" ", 0, 0).toStdString();
    m_printerInfo.field_2c = "";

    std::string url = "https://cloud.sz3dp.com";
    qCritical() << "../source/mainWindow.cpp" << __func__
                << "flashCloud url: " << QString().fromStdString(url);
    qCritical() << "../source/mainWindow.cpp" << __func__
                << "flashCloud MAC:" << QString().fromStdString(m_printerInfo.mac);
    qCritical() << "../source/mainWindow.cpp" << __func__
                << "flashCloud SN:" << QString().fromStdString(m_printerInfo.sn);
    qCritical() << "../source/mainWindow.cpp" << __func__
                << "flashCloud PID:" << QString().fromStdString(m_printerInfo.sub_pid);

    m_flashClient = new FlashClient(m_printerInfo, url);
    connect(m_flashClient, SIGNAL(sig_cloudregister_success()),
            this, SLOT(cloudConnectedSuccessful()));
    connect(m_flashClient, SIGNAL(sig_cloudDownloadProgressShow(QString,QString,bool)),
            this, SLOT(cloudProgressShow(QString,QString,bool)));
    connect(m_flashClient, SIGNAL(sig_cloudDownloadProgressClose()),
            this, SLOT(cloudProgressClose()));
    connect(m_flashClient, SIGNAL(sig_cloudDownloadErrorDialogShow(Icon_Type,QString)),
            this, SLOT(dialogOneButtonShow(Icon_Type,QString)));
    connect(m_flashClient, SIGNAL(sig_cloudstartprint(QString,bool,bool,bool)),
            this, SLOT(slot_ThreadM23(QString,bool,bool,bool)));
    connect(m_flashClient, SIGNAL(sig_getShotFromFlash()),
            this, SLOT(slot_getShotPictureFromFlash()));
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

// ADDRESS: FIRMWAREEXE 0x00051c28
// SYMBOL: _ZN10MainWindow10openCameraEv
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
    if (pthread_create(&tid, &attr, cameraOpThread, arg) != 0) {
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

// ADDRESS: FIRMWAREEXE 0x00052710
// SYMBOL: _ZN10MainWindow24showDynamicWaitingDialogE7QString
void MainWindow::showDynamicWaitingDialog(QString text) {
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(text);
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(text, 0);
        WaitMovieDialog::instWaitMovieDialog->show();
    }
}

// CONTEXT-ONLY (0x0005286c)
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

// CONTEXT-ONLY (0x00053284)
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

// UNPROMOTED: FIRMWAREEXE 0x000546dc
// UNPROMOTED_SYMBOL: _ZN10MainWindow19mainStartUncompressEv
void MainWindow::mainStartUncompress() {
    qDebug() << "../source/mainWindow.cpp" << __func__;

    m_mtx_44.lock();
    QString filePath = m_uncompressFile;
    bool a = m_uncompressA;
    bool b = m_uncompressB;
    bool c = m_uncompressC;

    if (QFileInfo(filePath).suffix() == "3mf") {
        QString dirPath = QString(b ? "/data/3mf/model" : "/data/3mf/temp") + "/" + QFileInfo(filePath).baseName();
        if (QDir(dirPath).exists()) {
            ffsdk::FileManager::removeDir(dirPath.toStdString(), false);
        }
        sync();
        ffsdk::FileManager::mkdir(dirPath.toStdString());

        QString thumTar = QString("/data/3mf/thum") + "/" + QFileInfo(filePath).completeBaseName() + ".png";
        QString thumSrc;

        int ret = ffsdk::Zip::uncompress(filePath.toStdString(), dirPath.toStdString(), std::string(""));
        if (ret < 0) {
            qWarning() << "../source/mainWindow.cpp" << __func__ << "uncompress error set isPrintNow=false";
            b = false;
        } else {
            setMainMachineStatus(static_cast<Machine_Status>(17));
            m_appClient->reportJobUnzip(m_appClient->getJobId(), "unzipping");

            QMap<int, MFConfig> configMap;
            read3mfConfig(dirPath + "/Metadata/model_settings.config", configMap);
            for (int i = 0; i < configMap.size(); ++i) {
                MFConfig cfg = configMap.value(i);
                if (!cfg.s0.isEmpty() && !cfg.s1.isEmpty()) {
                    thumSrc = dirPath + "/" + cfg.s1;
                    break;
                }
            }

            qDebug() << "../source/mainWindow.cpp" << __func__ << "3mf copy thum src:" << thumSrc;
            qDebug() << "../source/mainWindow.cpp" << __func__ << "3mf copy thum tar:" << thumTar;
            ffsdk::FileManager::copy(thumSrc.toStdString(), thumTar.toStdString(), std::function<void(int, int)>());
            sync();
            if (!b) {
                ffsdk::FileManager::removeDir(QString("/data/3mf/temp").toStdString(), true);
            }
        }
    }

    mainEndUncompress(filePath, a, b, c);
    m_mtx_44.unlock();
}

// CONTEXT-ONLY (0x00056670)
void MainWindow::updateStatusBarInfo() {
    m_bars = QList<MainWindowBar>();
    float nozzleTemp = MainWindow::instMainWindow->m_serial->getNozzleRightRealTemp();
    float bedTemp = MainWindow::instMainWindow->m_serial->getBedRealTemp();

    if ((int)nozzleTemp > 50) {
        ui->label_extruder->setIcon(QIcon(ICON_PATH + "main/extruder_red.png"));
    } else {
        ui->label_extruder->setIcon(QIcon(ICON_PATH + "main/extruder_green.png"));
    }

    if ((int)bedTemp > 50) {
        ui->label_bed->setIcon(QIcon(ICON_PATH + "main/bed_red.png"));
    } else {
        ui->label_bed->setIcon(QIcon(ICON_PATH + "main/bed_green.png"));
    }

    if (m_b_1a9) {
        if (!m_bars.contains(MainWindowBar(Bar_Usb))) {
            m_bars.append(MainWindowBar(Bar_Usb));
        }
    }

    if (!getMainNetworkIp().isEmpty()) {
        if (getNetworkType() == 1) {
            if (!m_bars.contains(MainWindowBar(Bar_Wifi))) {
                m_bars.append(MainWindowBar(Bar_Wifi));
            }
        } else if (getNetworkType() == 2) {
            if (!m_bars.contains(MainWindowBar(Bar_Eth))) {
                m_bars.append(MainWindowBar(Bar_Eth));
            }
        } else if (getNetworkType() == 3) {
            if (!m_bars.contains(MainWindowBar(Bar_Hotspot))) {
                m_bars.append(MainWindowBar(Bar_Hotspot));
            }
        }
    }

    if (m_printerInfo.field_30 == 1) {
        if (!m_bars.contains(MainWindowBar(Bar_FlashCloud))) {
            m_bars.append(MainWindowBar(Bar_FlashCloud));
        }
    } else if (m_printerInfo.field_30 == 2) {
        if (!m_bars.contains(MainWindowBar(Bar_PrinterOS))) {
            m_bars.append(MainWindowBar(Bar_PrinterOS));
        }
    } else if (m_printerInfo.field_30 == 3) {
        if (!m_bars.contains(MainWindowBar(Bar_PolarCloud))) {
            m_bars.append(MainWindowBar(Bar_PolarCloud));
        }
    }

    if (m_cameraRun.m_isCameraOpen) {
        if (!m_bars.contains(MainWindowBar(Bar_Camera))) {
            m_bars.append(MainWindowBar(Bar_Camera));
        }
    }

    ui->label_bar0->setVisible(false);
    ui->label_bar1->setVisible(false);
    ui->label_bar2->setVisible(false);
    ui->label_bar3->setVisible(false);

    for (int i = 0; i < m_bars.size(); ++i) {
        switch (m_bars.at(i).type) {
        case Bar_Usb:
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/usb.png"));
            break;
        case Bar_Wifi:
            if (getWifiNoNetStatus()) {
                m_barLabels[i]->setIcon(QIcon(ICON_PATH + "network/no_net.png"));
            } else {
                m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/wifi.png"));
            }
            break;
        case Bar_Eth:
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/eth.png"));
            break;
        case Bar_Hotspot:
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/hotspot.png"));
            break;
        case Bar_FlashCloud:
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/flashcloud.png"));
            break;
        case Bar_PrinterOS:
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/printeros.png"));
            break;
        case Bar_PolarCloud:
            qDebug() << __func__ << "polarcloud.png";
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/polarcloud.png"));
            break;
        case Bar_Camera:
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/camera.png"));
            break;
        default:
            break;
        }
        m_barLabels[i]->setVisible(true);
    }
}
