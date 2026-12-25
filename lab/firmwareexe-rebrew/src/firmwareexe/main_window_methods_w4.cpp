#include <stdint.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <iostream>
#include <string>
#include <memory>
#include <QtCore/QCoreApplication>
#include <QtCore/QMetaObject>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QProcess>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QFontMetrics>
#include <QtGui/QGridLayout>
#include <QtGui/QLabel>
#include <QtGui/QMainWindow>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

class QDebug {
    struct Stream {
        inline __attribute__((always_inline)) Stream(QtMsgType t) : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    inline __attribute__((always_inline)) QDebug(QtMsgType t) : stream(new Stream(t)) {}
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    inline QDebug &operator<<(char t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(bool t) { stream->ts << (t ? "true" : "false"); return maybeSpace(); }
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(unsigned int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(unsigned long t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(float t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(const void *t) { stream->ts << t; return maybeSpace(); }
    QDebug &operator<<(const char *t);
    inline QDebug &operator<<(const QLatin1String &t) { stream->ts << QString::fromAscii(t.latin1()); return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << '\"' << t << '\"'; return maybeSpace(); }
};

inline __attribute__((always_inline)) QDebug qDebug() { return QDebug(QtDebugMsg); }
inline __attribute__((always_inline)) QDebug qWarning() { return QDebug(QtWarningMsg); }
inline __attribute__((always_inline)) QDebug qCritical() { return QDebug(QtCriticalMsg); }

static const char *__attribute__((used)) s_rodata_anchor_fn() { return __func__; }

namespace Ui { class Print; }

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
    MutexLocker(Mutex *m);
    ~MutexLocker();
};
} // namespace ffsdk

struct FanInfo {
    bool b0, b1, chamberFan, b3, light;
};

class FanRunInfo {
public:
    bool b0, b1;
    bool chamberFan;
    bool b3;
    bool light;
    bool b5, b6, b7, b8, b9;
    bool tvocFanOn;
    bool b11;
    ffsdk::Mutex m_mutex;
    FanRunInfo();
    ~FanRunInfo();
    void initFanInfo();
    FanInfo *getFanInfo();
};

class CameraFacade : public QObject {
public:
    uint8_t pad_08[0xa0 - 0x08];
    CameraFacade();
    bool getCameraRunning();
    int openCamera();
    void setRtmpStreamStatus(bool on);
};

class CameraRun {
public:
    uint8_t pad_00[0x08];
    int detectingCameraDevices();
};

namespace std {
template <>
struct default_delete<FanRunInfo> {
    static __attribute__((noinline)) void destroy(FanRunInfo *p) {
        delete p;
    }
    void operator()(FanRunInfo *p) const { destroy(p); }
};
} // namespace std

namespace ffsdk {
template <typename T>
class Singleton {
public:
    static Mutex m_mutex;
    static std::unique_ptr<T> m_instance;
    static inline __attribute__((always_inline)) T *instance()
    {
        if (__builtin_expect(!m_instance, 0)) {
            MutexLocker locker(&m_mutex);
            if (__builtin_expect(!m_instance, 0)) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }
};

template <typename T>
Mutex Singleton<T>::m_mutex;

template <typename T>
std::unique_ptr<T> Singleton<T>::m_instance;
} // namespace ffsdk

class Config {
public:
    std::string getPrinterName();
    std::string getUserName();
    void setUserInfo(const std::string &user, const std::string &thum);
    bool getGuideStatus();
    bool getLanModeStatus();
    bool getFlashCloudStatus();
    bool getPolarCloudStatus();
    void setLedStatus(bool status);
    bool getCheckAppFrist();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class GlobalDomainManager : public QObject {
public:
    void requestRefreshNow();
};

enum APIType {
    APIType_0 = 0,
    APIType_1 = 1
};

enum dev_action_t {
    DEV_ADD = 0,
    DEV_REMOVE = 1
};

class SerialObject : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    void closeRealPthread();
    float getNozzleRightRealTemp();
    int getNozzleRightTargetTemp();
    int getWeightValue();
    int getTvocValue();
    float getBedRealTemp();
    int getBedTargetTemp();
    bool getHomedStatus();
    void homeManager(bool x, bool y, bool z);
    void startM105();
    void connectRecv();
    void startRecvPthread();
    QString sendGcodeCmd(QString cmd, bool wait, APIType type, bool a, bool b);
    void initPrinterFan();
};

class AppClient : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    bool m_isCnt;                       // +0x08
    uint8_t pad_09[0x2fc - 0x09];
    GlobalDomainManager *m_domainMgr;   // +0x2fc
    pthread_t m_tid;                    // +0x300
    void uploadOssFileList();
    void appFastUpdateStatus();
    void appStartRegister();
    void existOut();
    void clearJobId();
    void nimStopFromMain(bool flag);
    void changePrinterName();
};

class ServerListener {
public:
    void setBindStatus(unsigned char status);
    void changePrinterName(std::string name);
};

class PolarClient : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    void polarCloudStart();
    void sendIdleStatus();
};

class FlashClient : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    int start();
    void cloudRun();
    void idlePrint();
};

class PrinterStatusManager {
public:
    int value;
};

class UpdateManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    void startInstallUpdatePackets();
    void getCurrentPacketDownloadProgress(int &type, int &progress);
    void versionDetail(const QString &version, int &major, int &minor, int &patch);
};

namespace WIFINAMESPACE {
class Wifi {
public:
    void wifiApStop();
    void wifiStaStop();
};
} // namespace WIFINAMESPACE

class QrencodeApp : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static QrencodeApp *instQrencodeApp;
    void connectLost();
    void showExistOut();
    void showExistOutFailed();
    void changePrinterName();
};

class GuiderQrencode : public QWidget {
public:
    static GuiderQrencode *instGuiderQrencode;
    void showExistOut();
};

class MachineInfo : public QDialog {
public:
    static MachineInfo *instMachineInfo;
    void updatePrinterName();
};

class RTMPControl : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    bool sendVideoByRtmp(unsigned char *data, int flag, int len);
};

class HotPlug : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    HotPlug(QObject *parent = 0);
    void start();
};

class OrcaServer : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    uint8_t pad_08[0x234 - 0x08]; // sizeof == 0x234
    OrcaServer();
    void setLanMode(bool lan);
    void initIPAddress(QString ip);
    void startOrcaServer();
    void stopServer();
};

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2,
    Icon_Type_3 = 3,
    Icon_Type_4 = 4
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }
    static ConfirmDialog *instConfirmDialog;
    uint8_t pad_14[0x18 - 0x14]; // sizeof == 24
    ConfirmDialog(Icon_Type icon, QString text, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString text);
};

class SelectDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }
    static SelectDialog *instSelectDialog;
    uint8_t pad_14[0x18 - 0x14]; // sizeof == 24
    SelectDialog(Icon_Type icon, QString text, QString okText, QString cancelText, QWidget *parent = 0);
    void setLabelText(QString text);
};

class LcdProtect : public QDialog {
public:
    static LcdProtect *instLcdProtect;
};

class CloudTaskLoadingDialog : public QDialog {
public:
    static CloudTaskLoadingDialog *instCloudTaskLoadingDialog;
};

class CloudDownLoadProgress : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static CloudDownLoadProgress *instCloudDownLoadProgress;
    uint8_t pad_14[0x24 - 0x14]; // sizeof == 36
    CloudDownLoadProgress(QString title, QString file, QWidget *parent = 0);
    virtual void closeEvent(QCloseEvent *e);
    void setValue(int val);
    void setMax(int max);
};

class Home : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    void updateLedStatus();
    static Home *instHome;
};

class Print : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    void updateLedStatus();
    static Print *instPrint;
    QTimer *m_recoveryTimer;             // +0x14
    uint8_t pad_18[0x2c - 0x18];         // +0x18..0x2b
    Ui::Print *ui;                       // +0x2c
    uint8_t pad_30[0x50 - 0x30];         // +0x30..0x4f
    QMutex m_mutex;                      // +0x50
    uint8_t pad_54[0x60 - 0x54];         // +0x54..0x5f
    class SerialObject *m_serial;        // +0x60
    uint8_t pad_64;                      // +0x64
    bool m_bPrepared;                    // +0x65
    uint8_t pad_66[0x42c - 0x66];        // sizeof == 0x42c
    Print(QString file, bool b1, bool b2, int idx, QWidget *parent = 0);
    void connectOrcaServer(bool on);
};

class AutoCloseDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static AutoCloseDialog *instAutoCloseDialog;
    void *ui;       // +0x14
    void *pad_18;   // +0x18 (sizeof == 0x1c)
    AutoCloseDialog(QString text, int secs, QWidget *parent = 0);
};

class Filament : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    void setOperationFilament(bool b);
    static Filament *instFilament;
};

class WaitMovieDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static WaitMovieDialog *instWaitMovieDialog;
    uint8_t pad_14[0x28 - 0x14]; // sizeof == 40
    WaitMovieDialog(QString msg, QWidget *parent = 0);
};

class UncompressDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static UncompressDialog *instUncompressDialog;
    uint8_t pad_14[0x28 - 0x14]; // sizeof == 40
    UncompressDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
};

class NetworkWifi : public QDialog { public: static NetworkWifi *instNetworkWifi; };
class NetworkEth : public QDialog { public: static NetworkEth *instNetworkEth; };
class NetworkHot : public QDialog { public: static NetworkHot *instNetworkHot; };
class NetworkStatic : public QDialog { public: static NetworkStatic *instNetworkStatic; };
class NetworkMode : public QDialog { public: static NetworkMode *instNetworkMode; };
class FlashConfig : public QDialog { public: static FlashConfig *instFlashConfig; };
class PolarConfig : public QDialog { public: static PolarConfig *instPolarConfig; };
class ShowCameraPicture : public QDialog { public: static ShowCameraPicture *instShowCameraPicture; };
class ShowBigPicture : public QDialog { public: static ShowBigPicture *instShowBigPicture; };
class PlayCameraVideo : public QDialog { public: static PlayCameraVideo *instPlayCameraVideo; };
class Settings : public QDialog { public: static Settings *instSettings; };

enum Machine_Status {
    Machine_Status_Idle = 0,
    Machine_Status_5 = 5,
    Machine_Status_CloudLoading = 16
};

enum MainWidget {
    MAIN_WIDGET_HOME = 0,
    MAIN_WIDGET_BUILD = 1,
    MAIN_WIDGET_SETTINGS = 2,
    MAIN_WIDGET_FILAMENT = 3,
    MAIN_WIDGET_CALIBRATION = 4,
    MAIN_WIDGET_INFO = 5
};

enum Move_Mode {
    MOVE_MODE_0 = 0
};

enum NetworkType {
    NETWORK_TYPE_0 = 0
};

enum ExtruderType {
    EXTRUDER_TYPE_0 = 0
};

enum Language_Type {
    LANG_ENGLISH = 0,
    LANG_CHINESE = 1,
    LANG_GERMAN = 2,
    LANG_KOREAN = 3,
    LANG_JAPANESE = 4,
    LANG_FRENCH = 5,
    LANG_SPANISH = 6,
    LANG_ITALIANO = 8,
    LANG_PORTUGUESE = 9,
    LANG_TURKISH = 10,
    LANG_RUSSIAN = 11,
    LANG_CHINESE_TRA = 12,
    LANG_POLISH = 13
};

struct Ui_MainWindow {
    QWidget *centralWidget;      // +0x00
    QWidget *guiderWidget;       // +0x04
    QToolButton *Next;           // +0x08
    QWidget *languageWidget;     // +0x0c
    QToolButton *btnChinese;     // +0x10
    QToolButton *btnEnglish;     // +0x14
    QToolButton *btnJapanese;    // +0x18
    QToolButton *btnGerman;      // +0x1c
    QToolButton *btnFrence;      // +0x20
    QToolButton *btnSpanish;     // +0x24
    QToolButton *btnKorean;      // +0x28
    QToolButton *btnItaliano;    // +0x2c
    QToolButton *btnPortuguese;  // +0x30
    QToolButton *btnTurkish;     // +0x34
    QToolButton *btnRussian;     // +0x38
    QToolButton *btnChineseTra;  // +0x3c
    QToolButton *btnPolish;      // +0x40
    QPushButton *drop;           // +0x44
    QLabel *selectLan;           // +0x48
    QWidget *mainWidget;         // +0x4c
    QWidget *gridLayoutWidget;   // +0x50
    QGridLayout *gridLayout;     // +0x54
    QWidget *widgetbar;          // +0x58
    QLabel *printerName;         // +0x5c
    QToolButton *top_wifi;       // +0x60
    QToolButton *top_bed;        // +0x64
    QToolButton *top_R;          // +0x68
    QToolButton *top_usb;        // +0x6c
    QToolButton *top_cloud;      // +0x70
    QToolButton *top_camera;     // +0x74
    QToolButton *paValue;        // +0x78
    QPushButton *pushButton;     // +0x7c
    QPushButton *memInfo;        // +0x80
    QWidget *widgetBtn;          // +0x84
    QToolButton *home;           // +0x88
    QToolButton *settings;       // +0x8c
    QToolButton *filament;       // +0x90
    QToolButton *calibration;    // +0x94
    QToolButton *build;          // +0x98
    QToolButton *info;           // +0x9c
};

class MainWindow : public QMainWindow {
public:
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }
    static MainWindow *instMainWindow;
    SerialObject *m_serial;           // +0x14
    QString m_videoFile;              // +0x18
    uint8_t pad0b[0x0c];
    Machine_Status m_machineStatus;   // +0x28
    ffsdk::Mutex m_fileNameMutex;     // +0x2c
    uint8_t pad0c[0x18];
    QString m_printFileName;          // +0x5c
    ffsdk::Mutex m_statusMutex;       // +0x60
    ffsdk::Mutex m_calMutex;          // +0x78
    Move_Mode m_moveMode;             // +0x90
    ffsdk::Mutex m_moveMutex;         // +0x94
    uint8_t pad0e[0x18];              // +0xac..+0xc4
    QString m_errorCodeStr;           // +0xc4
    QMutex m_errorCodeMutex;          // +0xc8
    ffsdk::Mutex m_streamMutex;       // +0xcc
    ffsdk::Mutex m_orcaMutex;         // +0xe4
    bool m_ethOnline;                 // +0xfc
    bool m_ethOnlinePrev;             // +0xfd
    uint8_t pad0e2[0x32];             // +0xfe..+0x130
    int m_cloudRunFlag;               // +0x130
    int m_cloudProgress;              // +0x134
    bool m_appDownloading;            // +0x138
    uint8_t pad0e4[0x03];             // +0x139..+0x13c
    QTimer *m_cloudTimer;             // +0x13c
    bool m_appOpen;                   // +0x140
    uint8_t pad0f[0x03];
    AppClient *m_appClient;           // +0x144
    OrcaServer *m_orcaServer;         // +0x148
    bool m_orcaDownloading;           // +0x14c
    bool m_cameraOpenDelay;           // +0x14d
    uint8_t pad0g1[0x02];             // +0x14e..+0x150
    QTimer *m_facadeTimer;            // +0x150
    int m_facadeRetryCount;           // +0x154
    bool m_videoOpen;                 // +0x158
    uint8_t pad0h[0x03];              // +0x159..+0x15c
    QString m_pushUrl;                // +0x15c
    QString m_streamAddr;             // +0x160
    QString m_hlsStreamAddr;          // +0x164
    QMutex m_ailiMutex;               // +0x168
    RTMPControl *m_rtmpControl;       // +0x16c
    QMutex m_rtmpMutex;               // +0x170
    pthread_mutex_t m_cameraMutex;    // +0x174
    bool m_cameraOpBusy;              // +0x18c
    uint8_t pad1b[0x0b];
    Ui_MainWindow *ui;                // +0x198
    MainWidget m_mainWidget;          // +0x19c
    bool m_isError;                   // +0x1a0
    uint8_t pad3[0x03];
    int m_errorCode;                  // +0x1a4
    bool m_printStatus;               // +0x1a8
    uint8_t pad4a[0x01];              // +0x1a9
    bool m_cameraExist;               // +0x1aa
    uint8_t pad4b[0x01];
    HotPlug *m_hotPlug;               // +0x1ac
    WIFINAMESPACE::Wifi *m_wifi;      // +0x1b0
    NetworkType m_networkType;        // +0x1b4
    int m_printBuildTime;             // +0x1b8
    int m_printTimeUsed;              // +0x1bc
    bool m_printFileIsGxFile;         // +0x1c0
    uint8_t pad5a0[0x03];             // +0x1c1..+0x1c4
    float m_printProgressValue;       // +0x1c4
    bool m_printFilamentStatus;       // +0x1c8
    uint8_t pad5a1[0x03];             // +0x1c9..+0x1cc
    int m_readyKlipperFlag;           // +0x1cc
    bool m_fanRunInit;                // +0x1d0
    uint8_t pad5x[0x01];
    bool m_opFilament;                // +0x1d2
    uint8_t pad5a[0x01];
    PrinterStatusManager m_printerStatusManager; // +0x1d4
    QString m_networkIp;              // +0x1d8
    QTimer *m_timer;                  // +0x1dc
    int m_wifiFailCount;              // +0x1e0
    bool m_wifiDisconnected;          // +0x1e4
    uint8_t pad5c[0x03];
    QString m_wifiSsid;               // +0x1e8
    uint8_t pad5d[0x08];              // +0x1ec..+0x1f4
    pthread_t m_ntpThread;            // +0x1f4
    bool m_ntpSyncStarted;            // +0x1f8
    uint8_t pad5d2[0x01];
    bool m_wifiNoNetStatus;           // +0x1fa
    uint8_t pad5d3[0x01];
    QMutex m_wifiNoNetMutex;          // +0x1fc
    CameraRun m_cameraRun;            // +0x200
    bool m_cameraStatus;              // +0x208
    uint8_t pad5d5[0x03];
    pthread_mutex_t m_netMutex;       // +0x20c
    pthread_mutex_t m_ipMutex;        // +0x224
    pthread_mutex_t m_psMutex;        // +0x23c
    pthread_mutex_t m_extMutex;       // +0x254
    pthread_mutex_t m_pageMutex;      // +0x26c
    ExtruderType m_extruderType;      // +0x284
    pthread_mutex_t m_homeMutex;      // +0x288
    pthread_mutex_t m_ledMutex;       // +0x2a0
    bool m_openLed;                   // +0x2b8
    uint8_t pad5h[0x17];              // +0x2b9..+0x2d0
    ServerListener *m_serverListener; // +0x2d0
    uint8_t pad5i0[0x04];             // +0x2d4..+0x2d8
    PolarClient *m_polarClient;       // +0x2d8
    uint8_t pad5i1[0x04];             // +0x2dc..+0x2e0
    FlashClient *m_flashClient;       // +0x2e0
    UpdateManager *m_updateManager;   // +0x2e4
    Language_Type m_language;         // +0x2e8

    // External declarations
    QString getMainNetworkIp();
    bool getNetworkConnectStatus();
    void startNtpSyncAfterNetwork();
    void checkFirmwareVersion();
    void closeVideoStream();
    void sigCameraOpFinished(bool a, bool b);
    void emitEndUncompress(QString file, bool b1, bool b2, bool b3);
    void emitUncompressFinishedPrint(QString file, bool b1, bool b2, int idx);
    void ethNotifyEvent(QString dev, dev_action_t action);
    bool syncSystemTimeByNtpClient();
    void startAiliLive();
    void doSetCameraStatus(bool status);
    void emitOpenCameraError();
    void sig_updateLedStatus();
    void initClearEthStatus();
    void startFlashPrint();
    void startFlashCloud();
    void startPrinterOs();
    void startPolarCloud();
    void startApp();
    void initMainWindow();
    void startHotPlug();
    void startPthread();
    void initFilamentDetect();
    void initLed();
    void setPrinterName();
    void setPrinterStatus(bool a, bool b);
    void showMainwindow();
    void showGuiderWidget();
    void changeMainwindow(MainWidget w);
    void setMainMachineStatus(Machine_Status status);
    void setPrinterStatusManager(PrinterStatusManager status);
    void showMainIcon(MainWidget w);
    void closeHomeWidget();
    void closeFileListWidget();
    void closeFilamentWidget();
    void closeInfoWidget();
    void closeCloudSliceWidget();

    // Defined in this TU
    void firstMainShow();
    void doPowerOff();
    void initTimer();
    void initSerialObject();
    static void *ntpSyncThread(void *arg);
    void closeCamera();
    void connectNetworkDo();
    void startPthreadMainUncompress(bool isPrintNow);
    void setOpenLed(bool open);
    void checkEthHotPlug();
    void doSetMainWindowButtonEnable(bool isHome, bool isFileList, bool isSetting, bool isFilament, bool isCalibration, bool isInfo);
    void on_build_clicked();
    void on_settings_clicked();
    void on_filament_clicked();
    void on_info_clicked();
    void checkSendCmd();
    void on_home_clicked();
};

extern void *cameraOpThread(void *arg);
extern void *pthreadCheckKlipperStart(void *arg);
extern void *pthreadMainUncompress(void *arg);

struct CameraOpArg {
    MainWindow *mw;
    bool open;
};

// ADDRESS: FIRMWAREEXE 0x0004914c
// SYMBOL: _ZN10MainWindow13firstMainShowEv
void MainWindow::firstMainShow()
{
    WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Initialization..."), 0);
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();

    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, pthreadCheckKlipperStart, this) != 0) {
        qCritical() << "../source/mainWindow.cpp" << "firstMainShow" << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}

// ADDRESS: FIRMWAREEXE 0x00049b14
// SYMBOL: _ZN10MainWindow10doPowerOffEv
void MainWindow::doPowerOff()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (LcdProtect::instLcdProtect) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents();
    }
    QString tip = tr("Do you want to turn off the printer ?");
    if (SelectDialog::instSelectDialog) {
        SelectDialog::instSelectDialog->setLabelText(tip);
    } else {
        SelectDialog::instSelectDialog = new SelectDialog(Icon_Type_1, tip, SelectDialog::tr("Yes"), SelectDialog::tr("No"), 0);
    }
    int ret = SelectDialog::instSelectDialog->exec();
    QCoreApplication::processEvents();
    if (ret == 1) {
        m_serial->sendGcodeCmd("SET_PIN PIN=power_off VALUE=0", true, APIType_0, false, false);
    }
}

// ADDRESS: FIRMWAREEXE 0x0004a540
// SYMBOL: _ZN10MainWindow9initTimerEv
void MainWindow::initTimer()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home_c.png);}");
    ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build.png);}");
    ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings.png);}");
    ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament.png);}");
    ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration.png);}");
    ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info.png);}");
    m_timer = new QTimer();
    connect(m_timer, SIGNAL(timeout()), this, SLOT(updateStatusBarInfo()));
    m_timer->start(1000);
    m_cloudTimer = new QTimer(this);
    connect(m_cloudTimer, SIGNAL(timeout()), this, SLOT(showCloudDownloadProgress()));
    m_cloudTimer->stop();
    m_serial->startM105();
    QTimer::singleShot(1000, this, SLOT(startCamera()));
    connect(this, SIGNAL(guiderTranlate()), this, SLOT(doGuiderTranlate()));
}

// ADDRESS: FIRMWAREEXE 0x0004a9b0
// SYMBOL: _ZN10MainWindow16initSerialObjectEv
void MainWindow::initSerialObject()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    m_isError = false;
    m_errorCode = 0;
    m_serial->connectRecv();
    m_serial->startRecvPthread();
    m_serial->sendGcodeCmd("", true, APIType_1, false, false);
    m_serial->initPrinterFan();
    connect(m_serial, SIGNAL(showSerialError(QString,QString,bool)), this, SLOT(doShowSerialError(QString,QString,bool)));
    connect(m_serial, SIGNAL(powerOff()), this, SLOT(doPowerOff()));
    connect(m_serial, SIGNAL(getPaValue(QString,QString)), this, SLOT(setPaValue(QString,QString)));
}

// ADDRESS: FIRMWAREEXE 0x0004f280
// SYMBOL: _ZN10MainWindow13ntpSyncThreadEPv
void *MainWindow::ntpSyncThread(void *arg)
{
    MainWindow *self = static_cast<MainWindow *>(arg);
    if (!self) {
        qCritical() << __func__ << 2091 << "self is NULL";
        return 0;
    }
    bool ok = self->syncSystemTimeByNtpClient();
    qDebug() << __func__ << 2095 << "ntp sync result:" << ok;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00051d48
// SYMBOL: _ZN10MainWindow11closeCameraEv
void MainWindow::closeCamera()
{
    pthread_mutex_lock(&m_cameraMutex);
    bool busy = m_cameraOpBusy;
    pthread_mutex_unlock(&m_cameraMutex);
    if (busy) {
        qDebug() << "../source/mainWindow.cpp" << __func__ << "camera op busy, ignore";
        sigCameraOpFinished(false, true);
        return;
    }
    pthread_mutex_lock(&m_cameraMutex);
    m_cameraOpBusy = true;
    pthread_mutex_unlock(&m_cameraMutex);

    CameraOpArg *arg = new CameraOpArg;
    arg->mw = this;
    arg->open = false;

    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x200000);
    pthread_t tid = 0;
    if (pthread_create(&tid, &attr, cameraOpThread, arg) != 0) {
        qCritical() << "../source/mainWindow.cpp" << __func__ << "create pthread error";
        delete arg;
        pthread_mutex_lock(&m_cameraMutex);
        m_cameraOpBusy = false;
        pthread_mutex_unlock(&m_cameraMutex);
        return;
    }
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}

// ADDRESS: FIRMWAREEXE 0x00052d8c
// SYMBOL: _ZN10MainWindow16connectNetworkDoEv
void MainWindow::connectNetworkDo()
{
    qCritical() << "../source/mainWindow.cpp" << __func__;
    if (getMainNetworkIp().isEmpty()) {
        return;
    }
    startNtpSyncAfterNetwork();
    if (getConfigFile()->configFile()->getFlashCloudStatus()) {
        if (m_flashClient->start() < 0) {
            std::cerr << "Start printer failure" << std::endl;
            delete m_flashClient;
            return;
        }
    }
    if (getConfigFile()->configFile()->getPolarCloudStatus()) {
        m_polarClient->polarCloudStart();
    }
    connect(m_polarClient, SIGNAL(sig_cloudstartprint(QString,bool,bool,bool)), this, SLOT(slot_ThreadM23(QString,bool,bool,bool)));
    connect(m_polarClient, SIGNAL(sig_cloudDownloadProgressShow(QString,QString,bool)), this, SLOT(cloudProgressShow(QString,QString,bool)));
    connect(m_polarClient, SIGNAL(sig_cloudDownloadProgressClose()), this, SLOT(cloudProgressClose()));
    connect(m_polarClient, SIGNAL(sig_cloudDownloadErrorDialogShow(Icon_Type,QString)), this, SLOT(dialogOneButtonShow(Icon_Type,QString)));
    connect(m_polarClient, SIGNAL(sig_start_Register(QString)), this, SLOT(showDynamicWaitingDialog(QString)));
    connect(m_polarClient, SIGNAL(sig_error_close_polarcloud()), this, SLOT(hideDynamicWaitingDialog()));
    connect(m_polarClient, SIGNAL(sig_conneted_polarcloud()), this, SLOT(hideDynamicWaitingDialog()));
    if (!getConfigFile()->configFile()->getLanModeStatus()) {
        if (m_appClient) {
            if (m_appClient->m_domainMgr) {
                m_appClient->m_domainMgr->requestRefreshNow();
            }
        }
        startAiliLive();
        if (m_appClient) {
            m_appClient->appStartRegister();
        }
    }
    if (!getConfigFile()->configFile()->getGuideStatus()) {
        checkFirmwareVersion();
    }
}

// ADDRESS: FIRMWAREEXE 0x00053f2c
// SYMBOL: _ZN10MainWindow26startPthreadMainUncompressEb
void MainWindow::startPthreadMainUncompress(bool isPrintNow)
{
    qDebug() << "../source/mainWindow.cpp" << __func__ << "isPrintNow: " << isPrintNow;
    if (isPrintNow) {
        QString msg = tr("Extracting file,please wait...");
        if (!UncompressDialog::instUncompressDialog) {
            UncompressDialog::instUncompressDialog = new UncompressDialog(msg, 0);
        } else {
            UncompressDialog::instUncompressDialog->setLabelText(msg);
        }
        UncompressDialog::instUncompressDialog->show();
        repaint();
        QCoreApplication::processEvents();
    }
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x400000);
    if (pthread_create(&tid, &attr, pthreadMainUncompress, this) != 0) {
        qCritical() << "../source/mainWindow.cpp" << __func__ << "create pthread error";
        if (UncompressDialog::instUncompressDialog) {
            UncompressDialog::instUncompressDialog->hide();
            UncompressDialog::instUncompressDialog->close();
            UncompressDialog::instUncompressDialog = 0;
        }
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/mainWindow.cpp" << __func__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// ADDRESS: FIRMWAREEXE 0x00055a30
// SYMBOL: _ZN10MainWindow10setOpenLedEb
void MainWindow::setOpenLed(bool open)
{
    pthread_mutex_lock(&m_ledMutex);
    m_openLed = open;
    qDebug() << "../source/mainWindow.cpp" << __func__ << "m_isLedOpen:" << m_openLed;
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->light = m_openLed;
    qDebug() << "../source/mainWindow.cpp" << __func__ << "isOpenLed:" << ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->light;
    getConfigFile()->configFile()->setLedStatus(m_openLed);
    sig_updateLedStatus();
    pthread_mutex_unlock(&m_ledMutex);
}

// ADDRESS: FIRMWAREEXE 0x00055f5c
// SYMBOL: _ZN10MainWindow15checkEthHotPlugEv
void MainWindow::checkEthHotPlug()
{
    int fd = open("/sys/class/net/eth0/carrier", O_RDONLY);
    char ch;
    if (read(fd, &ch, 1) >= 0 && ch == '1') {
        m_ethOnline = true;
    } else {
        m_ethOnline = false;
    }
    ::close(fd);
    if (m_ethOnline != m_ethOnlinePrev) {
        qDebug() << "../source/mainWindow.cpp" << __func__ << "eth: " << ch;
        m_ethOnlinePrev = m_ethOnline;
        if (m_ethOnline) {
            ethNotifyEvent("Eth", DEV_ADD);
        } else {
            ethNotifyEvent("Eth", DEV_REMOVE);
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x00057188
// SYMBOL: _ZN10MainWindow27doSetMainWindowButtonEnableEbbbbbb
void MainWindow::doSetMainWindowButtonEnable(bool isHome, bool isFileList, bool isSetting, bool isFilament, bool isCalibration, bool isInfo)
{
    qDebug() << "../source/mainWindow.cpp" << __func__
             << "isHome:" << isHome
             << " isFileList" << isFileList
             << "isSetting:" << isSetting
             << "isFilament:" << isFilament
             << " isCalibration:" << isCalibration
             << "isInfo:" << isInfo;
    ui->home->setEnabled(isHome);
    ui->build->setEnabled(isFileList);
    ui->settings->setEnabled(isSetting);
    ui->filament->setEnabled(isFilament);
    ui->calibration->setEnabled(isCalibration);
    ui->info->setEnabled(isInfo);

    if (isHome) {
        if (m_mainWidget == MAIN_WIDGET_HOME) {
            ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home_c.png);}");
        } else {
            ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home.png);}");
        }
    } else {
        ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home_d.png);}");
    }

    if (isFileList) {
        if (m_mainWidget == MAIN_WIDGET_BUILD) {
            ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build_c.png);}");
        } else {
            ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build.png);}");
        }
    } else {
        ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build_d.png);}");
    }

    if (isSetting) {
        if (m_mainWidget == MAIN_WIDGET_SETTINGS) {
            ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings_c.png);}");
        } else {
            ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings.png);}");
        }
    } else {
        ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings_d.png);}");
    }

    if (isFilament) {
        if (m_mainWidget == MAIN_WIDGET_FILAMENT) {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_c.png);}");
        } else {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament.png);}");
        }
    } else {
        ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_d.png);}");
    }

    if (isCalibration) {
        if (m_mainWidget == MAIN_WIDGET_CALIBRATION) {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_c.png);}");
        } else {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration.png);}");
        }
    } else {
        ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_d.png);}");
    }

    if (isInfo) {
        if (m_mainWidget == MAIN_WIDGET_INFO) {
            ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info_c.png);}");
        } else {
            ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info.png);}");
        }
    } else {
        ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info_d.png);}");
    }

    update();
}

// ADDRESS: FIRMWAREEXE 0x00058a94
// SYMBOL: _ZN10MainWindow16on_build_clickedEv
void MainWindow::on_build_clicked()
{
    if (Print::instPrint && !Print::instPrint->m_bPrepared) {
        QString msg = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    if (m_opFilament) {
        QString msg = tr("Operation filament.Please wait.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    pthread_mutex_lock(&m_pageMutex);
    if (m_mainWidget != MAIN_WIDGET_BUILD) {
        m_mainWidget = MAIN_WIDGET_BUILD;
        changeMainwindow(MAIN_WIDGET_BUILD);
        update();
    }
    pthread_mutex_unlock(&m_pageMutex);
}

// ADDRESS: FIRMWAREEXE 0x00058bcc
// SYMBOL: _ZN10MainWindow19on_settings_clickedEv
void MainWindow::on_settings_clicked()
{
    if (Print::instPrint && !Print::instPrint->m_bPrepared) {
        QString msg = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    if (m_opFilament) {
        QString msg = tr("Operation filament.Please wait.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    pthread_mutex_lock(&m_pageMutex);
    if (m_mainWidget != MAIN_WIDGET_SETTINGS) {
        m_mainWidget = MAIN_WIDGET_SETTINGS;
        changeMainwindow(MAIN_WIDGET_SETTINGS);
        update();
    }
    pthread_mutex_unlock(&m_pageMutex);
}

// ADDRESS: FIRMWAREEXE 0x00058e4c
// SYMBOL: _ZN10MainWindow19on_filament_clickedEv
void MainWindow::on_filament_clicked()
{
    if (Print::instPrint && !m_fanRunInit) {
        QString msg = tr("Please pause the print.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    pthread_mutex_lock(&m_pageMutex);
    if (m_mainWidget != MAIN_WIDGET_FILAMENT) {
        m_mainWidget = MAIN_WIDGET_FILAMENT;
        changeMainwindow(MAIN_WIDGET_FILAMENT);
        update();
    }
    pthread_mutex_unlock(&m_pageMutex);
}

// ADDRESS: FIRMWAREEXE 0x00058f48
// SYMBOL: _ZN10MainWindow15on_info_clickedEv
void MainWindow::on_info_clicked()
{
    if (Print::instPrint && !Print::instPrint->m_bPrepared) {
        QString msg = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    if (m_opFilament) {
        QString msg = tr("Operation filament.Please wait.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    pthread_mutex_lock(&m_pageMutex);
    if (m_mainWidget != MAIN_WIDGET_INFO) {
        m_mainWidget = MAIN_WIDGET_INFO;
        changeMainwindow(MAIN_WIDGET_INFO);
        update();
    }
    pthread_mutex_unlock(&m_pageMutex);
}

// ADDRESS: FIRMWAREEXE 0x00059218
// SYMBOL: _ZN10MainWindow12checkSendCmdEv
void MainWindow::checkSendCmd()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    initClearEthStatus();
    m_fanRunInit = true;
    ffsdk::Singleton<FanRunInfo>::instance()->initFanInfo();
    startFlashPrint();
    initSerialObject();
    startFlashCloud();
    startPrinterOs();
    startPolarCloud();
    startApp();
    initMainWindow();
    startHotPlug();
    startPthread();
    initFilamentDetect();
    initLed();
    setPrinterName();
    initTimer();
    sleep(3);
    setPrinterStatus(false, false);
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    if (getConfigFile()->configFile()->getGuideStatus()) {
        showGuiderWidget();
    } else {
        showMainwindow();
        QTimer::singleShot(1000, this, SLOT(checkRocoveryPrint()));
    }
}

// ADDRESS: FIRMWAREEXE 0x000593a0
// SYMBOL: _ZN10MainWindow15on_home_clickedEv
void MainWindow::on_home_clicked()
{
    if (Print::instPrint && !Print::instPrint->m_bPrepared) {
        QString msg = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        qDebug() << "../source/mainWindow.cpp" << __func__ << "AutoCloseDialog show 1";
        return;
    }
    if (m_opFilament) {
        QString msg = tr("Operation filament.Please wait.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        qDebug() << "../source/mainWindow.cpp" << __func__ << "AutoCloseDialog show 2";
        return;
    }
    pthread_mutex_lock(&m_pageMutex);
    qDebug() << "../source/mainWindow.cpp" << __func__ << (int)m_mainWidget;
    if (m_mainWidget != MAIN_WIDGET_HOME) {
        m_mainWidget = MAIN_WIDGET_HOME;
        changeMainwindow(MAIN_WIDGET_HOME);
        update();
    }
    pthread_mutex_unlock(&m_pageMutex);
}
