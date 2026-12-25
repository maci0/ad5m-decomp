// Whole-TU recombination of settings.cpp (0x000755ec..0x00080fc4).
// All already-matched/unrelated Settings methods are included in original VA order as
// CONTEXT-ONLY (no // ADDRESS: or // UNPROMOTED: tags).
// Target functions (3):
//   0x0007934c  _ZN8Settings12doRemainTimeEv
//   0x0007ef18  _ZN8Settings16on_start_clickedEv
//   0x0008090c  _ZN8SettingsC2EP7QWidget

#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <string>
#include <string.h>
#include <unistd.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QRect>
#include <QtCore/QRegExp>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QFrame>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QMainWindow>
#include <QtGui/QPushButton>
#include <QtGui/QTabWidget>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

enum APIType {
    API_0 = 0,
    API_1 = 1,
    API_2 = 2,
    API_3 = 3,
    API_4 = 4,
    API_5 = 5
};

enum Machine_Status {
    MACHINE_STATUS_0 = 0,
    MACHINE_STATUS_1 = 1
};

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

enum ShowCameraImageVideo {
    ShowCameraImageVideo_Picture = 0,
    ShowCameraImageVideo_Video = 1
};

void *pthreadSaveCfg(void *arg);
void *pthreadShaperXY(void *arg);
void *pthreadSettingsCalibration(void *arg);
void *pthreadPidCalibrate(void *arg);

QString ParseXYZEFField(QString resp, QString field);

namespace ffsdk {
class Mutex;
class MutexLocker {
public:
    MutexLocker(Mutex *m);
    ~MutexLocker();
private:
    Mutex *m_mutex;
};

template <typename T>
class Singleton {
public:
    static T *getInstance() {
        if (m_instance == 0) {
            MutexLocker locker(&m_mutex);
            if (m_instance == 0) {
                T *tmp = new T();
                T *old = m_instance;
                m_instance = tmp;
                if (old) {
                    delete old;
                }
            }
        }
        return m_instance;
    }
    static T *instance() { return getInstance(); }
    static T *m_instance;
    static Mutex m_mutex;
};
} // namespace ffsdk

class CameraFacade : public QObject {
public:
    CameraFacade();
    virtual ~CameraFacade();
    bool getCameraRunning();
private:
    char pad[0xa0 - sizeof(QObject)]; // sizeof(CameraFacade) == 0xa0 (160)
};

class SerialObject : public QObject {
public:
    QString sendGcodeCmd(QString cmd, bool wait = true, APIType type = API_0, bool a = false, bool b = false);
    void homeManager(bool x, bool y, bool z);
    void setSaveConfig(bool save);
    void cmdPidCalibration();
    void cmdShaperCalibration();
    QString cmdBedCalibration();
    void setNozzleHeat(int temp);
    void setRightNozzleTemp(int temp);
    void setPlatformHeat(int temp);
    void setCanPoweroff(bool can);
    bool waitArriveTemperature(bool b0, bool isNozzle, bool isBed);
    bool checkLevelPinStatus();
    int apiClientOpen();
    void closeLoopFan();
    void openInternalLoopFan();
    void openExternalLoopFan();
    static SerialObject *getInstance(const QString &port, int baud);
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
};

class Print : public QDialog {
public:
    static Print *instPrint;
};

class MainWindow : public QMainWindow {
public:
    void setPrinterStatus(bool busy, bool status);
    void setMainMachineStatus(Machine_Status status);
    bool getOpenLed();
    bool getHomeCompleted();
    bool isCameraOpBusy();
    void openCamera();
    void closeCamera();
    static MainWindow *instMainWindow;
};

class Config {
public:
    bool getInternalFilter();
    void setInternalFilter(bool v);
    bool getExternalFilter();
    void setExternalFilter(bool v);
    bool getCameraStatus();
    void setCameraStatus(bool v);
    bool getCameraVideoStatus();
    void setCameraVideoStatus(bool v);
    bool getFlashCloudStatus();
    bool getPrinterOsStatus();
    void setLevelPrintPointZ(float v);
    void setCheckZFrist(bool v);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class WaitMovieDialog : public QDialog {
public:
    uint8_t pad[0x28 - sizeof(QDialog)];
    WaitMovieDialog(QString msg, QWidget *parent = 0);
    static WaitMovieDialog *instWaitMovieDialog;
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    uint8_t pad[0x18 - sizeof(QDialog)];
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    ConfirmDialog(Icon_Type type, QString text, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type type, QString text);
};

class AutoCloseDialog : public QDialog {
public:
    static AutoCloseDialog *instAutoCloseDialog;
    uint8_t pad[0x28 - sizeof(QDialog)];
    AutoCloseDialog(QString msg, int sec, QWidget *parent = 0);
};

class NetworkWifi : public QWidget {
public:
    static NetworkWifi *instNetworkWifi;
    NetworkWifi(QWidget *parent = 0);
};

class NetworkEth : public QWidget {
public:
    static NetworkEth *instNetworkEth;
    NetworkEth(QWidget *parent = 0);
};

class NetworkHot : public QWidget {
public:
    static NetworkHot *instNetworkHot;
    NetworkHot(QWidget *parent = 0);
};

class NetworkStatic : public QWidget {
public:
    static NetworkStatic *instNetworkStatic;
    NetworkStatic(QWidget *parent = 0);
};

class NetworkMode : public QWidget {
public:
    static NetworkMode *instNetworkMode;
    NetworkMode(QWidget *parent = 0);
};

class FlashConfig : public QWidget {
public:
    static FlashConfig *instFlashConfig;
    FlashConfig(QWidget *parent = 0);
};

class PolarConfig : public QWidget {
public:
    static PolarConfig *instPolarConfig;
    PolarConfig(QWidget *parent = 0);
};

class ShowCameraPicture : public QWidget {
public:
    static ShowCameraPicture *instShowCameraPicture;
    ShowCameraPicture(ShowCameraImageVideo mode, QWidget *parent = 0);
    void showPicturePage();
    void showVideoPage();
};

struct Ui_Settings {
    QTabWidget *tabWidget;       // +0x00
    QWidget *tabManual;          // +0x04
    QWidget *moveWidget;         // +0x08
    QPushButton *move_y_up;      // +0x0c
    QPushButton *move_x_left;    // +0x10
    QPushButton *move_x_right;   // +0x14
    QPushButton *move_y_down;    // +0x18
    QPushButton *move_z_up;      // +0x1c
    QPushButton *move_z_down;    // +0x20
    QToolButton *xyIcon;         // +0x24
    QToolButton *move_10;        // +0x28
    QToolButton *move_50;        // +0x2c
    QToolButton *move_100;       // +0x30
    QToolButton *move_home;      // +0x34
    QToolButton *zIcon;          // +0x38
    QToolButton *xyzMutex;       // +0x3c
    QPushButton *pos;            // +0x40
    QPushButton *yAxis;          // +0x44
    QPushButton *zAxis;          // +0x48
    QPushButton *xAxis;          // +0x4c
    QPushButton *xAxis_2;        // +0x50
    QPushButton *yAxis_2;        // +0x54
    QPushButton *zAxis_2;        // +0x58
    QToolButton *move_test;      // +0x5c
    QToolButton *move_1;         // +0x60
    QWidget *tabNetwork;         // +0x64
    QWidget *widget_3;           // +0x68
    QToolButton *network_eth;    // +0x6c
    QToolButton *network_wifi;   // +0x70
    QToolButton *network_host;   // +0x74
    QToolButton *network_static; // +0x78
    QLabel *network_wifi_icon;   // +0x7c
    QLabel *network_eth_icon;    // +0x80
    QLabel *network_host_icon;   // +0x84
    QLabel *network_static_icon; // +0x88
    QLabel *network_mode_icon;   // +0x8c
    QToolButton *network_mode;   // +0x90
    QWidget *tabCloud;           // +0x94
    QWidget *widget_10;          // +0x98
    QLabel *boxPrinterOs;        // +0x9c
    QLabel *boxFlashCloud;       // +0xa0
    QToolButton *btnPrinterOs;   // +0xa4
    QToolButton *btnFlashCloud;  // +0xa8
    QToolButton *btnApp;         // +0xac
    QWidget *tabCalibration;     // +0xb0
    QWidget *readyWidget;        // +0xb4
    QLabel *readyTip;            // +0xb8
    QToolButton *start;          // +0xbc
    QPushButton *btnBoxLevel;    // +0xc0
    QPushButton *btnBoxVitration;// +0xc4
    QToolButton *boxLevel;       // +0xc8
    QToolButton *boxVitration;   // +0xcc
    QToolButton *boxPid;         // +0xd0
    QPushButton *btnBoxPid;      // +0xd4
    QWidget *calibrateWidget;    // +0xd8
    QLabel *stepTip;             // +0xdc
    QFrame *framePrePrint;       // +0xe0
    QLabel *step2_tip;           // +0xe4
    QToolButton *step1;          // +0xe8
    QToolButton *step3;          // +0xec
    QLabel *step3_tip;           // +0xf0
    QToolButton *step2;          // +0xf4
    QLabel *step1_tip;           // +0xf8
    QLabel *line;                // +0xfc
    QToolButton *step4;          // +0x100
    QLabel *step4_tip;           // +0x104
    QLabel *remain;              // +0x108
    QWidget *dataWidget;         // +0x10c
    QLabel *point4;              // +0x110
    QLabel *point5;              // +0x114
    QLabel *point1;              // +0x118
    QLabel *point3;              // +0x11c
    QLabel *point2;              // +0x120
    QLabel *point9;              // +0x124
    QLabel *point6;              // +0x128
    QLabel *point10;             // +0x12c
    QLabel *point8;              // +0x130
    QLabel *point7;              // +0x134
    QLabel *point11;             // +0x138
    QLabel *point12;             // +0x13c
    QLabel *point13;             // +0x140
    QLabel *point14;             // +0x144
    QLabel *point15;             // +0x148
    QLabel *point18;             // +0x14c
    QLabel *point17;             // +0x150
    QLabel *point19;             // +0x154
    QLabel *point16;             // +0x158
    QLabel *point20;             // +0x15c
    QLabel *point23;             // +0x160
    QLabel *point25;             // +0x164
    QLabel *point24;             // +0x168
    QLabel *point21;             // +0x16c
    QLabel *point22;             // +0x170
    QWidget *errorWidget;        // +0x174
    QToolButton *zAutoStop;      // +0x178
    QLabel *warn;                // +0x17c
    QToolButton *zAutoAgain;     // +0x180
    QLabel *warnRed;             // +0x184
    QWidget *pidWidget;          // +0x188
    QWidget *doWidget;           // +0x18c
    QLabel *pidTip;              // +0x190
    QLabel *tempTip;             // +0x194
    QWidget *comWidget;          // +0x198
    QLabel *comIcon;             // +0x19c
    QLabel *comTip;              // +0x1a0
    QWidget *tabCamera;          // +0x1a4
    QWidget *widget_11;          // +0x1a8
    QToolButton *cameraVideo;    // +0x1ac
    QToolButton *cameraSwitch;   // +0x1b0
    QToolButton *videoSwitch;    // +0x1b4
    QToolButton *camera;         // +0x1b8
    QToolButton *cameraPicture;  // +0x1bc
    QToolButton *video;          // +0x1c0
    QLabel *pictureIcon;         // +0x1c4
    QLabel *videoIcon;           // +0x1c8
    QWidget *tabFilter;          // +0x1cc
    QLabel *levelTip1;           // +0x1d0
    QWidget *widget;             // +0x1d4
    QToolButton *internal;       // +0x1d8
    QLabel *internalTip;         // +0x1dc
    QWidget *widget_2;           // +0x1e0
    QLabel *externalTip;         // +0x1e4
    QToolButton *external;       // +0x1e8
    QLabel *levelTip1_2;         // +0x1ec
    QLabel *hideFilter;          // +0x1f0
    QLabel *hideCamera;          // +0x1f4
    void setupUi(QDialog *Settings);
    void retranslateUi(QDialog *Settings);
};

class Settings : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    static Settings *instSettings;
    SerialObject *m_serial;          // +0x14
    Ui_Settings *ui;                 // +0x18
    QTimer *m_timer;                 // +0x1c
    int m_moveStep;                  // +0x20
    bool m_cameraStatus;             // +0x24
    bool m_cameraVideoStatus;        // +0x25
    uint8_t pad_26[2];               // +0x26..+0x28
    float m_xPos;                    // +0x28
    float m_yPos;                    // +0x2c
    float m_zPos;                    // +0x30
    float m_xLimit;                  // +0x34
    float m_yLimit;                  // +0x38
    float m_zLimit;                  // +0x3c
    int m_row;                       // +0x40
    int m_col;                       // +0x44
    int m_remainSeconds;             // +0x48
    float m_mesh[25][3];             // +0x4c..+0x178
    QLabel *m_meshLabels[25];        // +0x178..+0x1dc
    bool m_levelChecked;             // +0x1dc
    bool m_vitrationChecked;         // +0x1dd
    bool m_pidChecked;               // +0x1de
    bool m_hasZ;                     // +0x1df
    bool m_singleZ;                  // +0x1e0
    uint8_t pad_1e1[3];              // +0x1e1..+0x1e3
    float m_zVal;                    // +0x1e4
    bool m_calibrating;              // +0x1e8
    uint8_t pad_1e9[3];              // +0x1e9..+0x1eb
    int m_field1ec;                  // +0x1ec
    bool m_cameraWidgetInited;       // +0x1f0
    bool m_isCameraInit;             // +0x1f1
    bool m_cameraOpenRequested;      // +0x1f2
    uint8_t pad_1f3;                 // +0x1f3
    QMutex m_cameraMutex;            // +0x1f4

    Settings(QWidget *parent = 0);
    virtual ~Settings();

    void sig_homeFinished();
    void sig_doAutoCalibrationMesh(QString msg);
    void setMainWindowButtonEnable(bool b1, bool b2, bool b3, bool b4, bool b5, bool b6);
    void sig_recommendX();
    void sig_recommendY();
    void sig_shapeComplete();
    void sig_PidComplete();
    void sig_saveCfg();

    void showMoveBoundaryWarning();
    void updateCameraPage(bool hasCamera);
    void doTranslationLabel();
    void initSettingMaualWidget();
    void initSettingNetworkWidget();
    void initSettingCalibrationWidget();
    void initSettingFilterWidget();
    void initSettingCameraWidget();
    void showNetworkWifi();
    void showNetworkNone();
    void showNetworkEth();
    void showNetworkHotspot();
    void showNetworkStatic();
    void on_btnApp_clicked();
    void showFlashCloud();
    void on_btnFlashCloud_clicked();
    void showPrinterOsCloud();
    void on_btnPrinterOs_clicked();
    void initSettingCloudWidget();
    void on_move_1_clicked();
    void on_move_10_clicked();
    void on_move_50_clicked();
    void on_move_100_clicked();
    void goHomeFinished();
    void calibrateMoveLimit();
    void printingManualEnable();
    void doHomeFinished();
    bool checkGoHome();
    void on_network_wifi_clicked();
    void on_network_eth_clicked();
    void on_network_host_clicked();
    void on_network_static_clicked();
    void showNetworkMode();
    void on_network_mode_clicked();
    void on_tabWidget_currentChanged(int index);
    void on_cameraPicture_clicked();
    void on_cameraVideo_clicked();
    void on_camera_clicked();
    void closeWaitDialog();
    void changeCameraPage(bool status);
    void on_cameraSwitch_clicked();
    void on_video_clicked();
    void on_videoSwitch_clicked();
    void setCalibratonButtonEnable(bool enable, bool status);
    void doRemainTime();
    void showStepDetail();
    bool checkAllowOperation();
    void on_move_y_up_clicked();
    void on_move_y_down_clicked();
    void on_move_x_left_clicked();
    void on_move_x_right_clicked();
    void on_move_z_up_clicked();
    void on_move_z_down_clicked();
    void on_xyzMutex_clicked();
    void doZCalibrationShowUI();
    void preAutoCalibration();
    void saveCfg();
    void doSaveCfg();
    void on_zAutoStop_clicked();
    void on_zAutoAgain_clicked();
    void preTestShaper();
    void doRecommendX();
    void doRecommendY();
    void doStartShaper();
    void on_internal_clicked();
    void on_external_clicked();
    void on_btnBoxLevel_clicked();
    void on_btnBoxVitration_clicked();
    void on_btnBoxPid_clicked();
    void on_boxPid_clicked();
    void on_boxVitration_clicked();
    void on_boxLevel_clicked();
    void appDoCircleFanControl(std::string a, std::string b);
    void closeAllWidget();
    void on_move_test_clicked();
    void doAutoCalibrationMesh();
    void completePidCalibrate();
    void doStartPidCalibrate();
    void homeFirst();
    void startSavePrinter();
    void doAutoCalibration();
    void startTestShaper();
    void doPidCalibrate();
    void on_start_clicked();
    void slot_doAutoCalibrationMesh(QString msg);
    void completeTestShaper();
    void showBedMeshInfo(QString info);
};

static QString ICON_PATH = ":/res/icon/";
Settings *Settings::instSettings = 0;

// ============================================================
// Context functions in original VA order (NO ADDRESS:/UNPROMOTED:)
// ============================================================

// CONTEXT-ONLY (0x000755ec)
void Settings::updateCameraPage(bool hasCamera)
{
    if (hasCamera) {
        ui->hideCamera->setVisible(false);
        getConfigFile()->configFile()->setCameraStatus(false);
        getConfigFile()->configFile()->setCameraVideoStatus(false);
    } else {
        ui->hideCamera->setVisible(true);
        MainWindow::instMainWindow->closeCamera();
        getConfigFile()->configFile()->setCameraStatus(hasCamera);
        getConfigFile()->configFile()->setCameraVideoStatus(hasCamera);
        if (m_cameraWidgetInited) {
            ui->tabWidget->setCurrentIndex(0);
            update();
        }
    }
}

// CONTEXT-ONLY (0x00075674)
void Settings::doTranslationLabel()
{
    ui->pos->setText(tr("Position:"));
}

// CONTEXT-ONLY (0x000756c8)
void Settings::initSettingMaualWidget()
{
    m_cameraWidgetInited = false;
}

// CONTEXT-ONLY (0x000756d0)
void Settings::initSettingNetworkWidget()
{
    m_cameraWidgetInited = false;
}

// CONTEXT-ONLY (0x000756d8)
void Settings::initSettingCalibrationWidget()
{
    m_cameraWidgetInited = false;
    ui->readyWidget->setVisible(true);
    ui->start->setVisible(true);
    ui->calibrateWidget->setVisible(false);
    ui->errorWidget->setVisible(false);
    ui->pidWidget->setVisible(false);
    ui->boxLevel->setEnabled(true);
    ui->boxVitration->setEnabled(true);
    ui->boxPid->setEnabled(true);
    ui->boxPid->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
    ui->boxLevel->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
    ui->boxVitration->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
    m_levelChecked = true;
    m_vitrationChecked = true;
    m_pidChecked = false;
    ui->stepTip->setText(tr("0.00", ""));
}

// CONTEXT-ONLY (0x0007586c)
void Settings::initSettingFilterWidget()
{
    m_cameraWidgetInited = false;
    if (getConfigFile()->configFile()->getInternalFilter()) {
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
    if (getConfigFile()->configFile()->getExternalFilter()) {
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
}

// CONTEXT-ONLY (0x00075b14)
void Settings::initSettingCameraWidget()
{
    m_cameraWidgetInited = 1;
    m_cameraStatus = ffsdk::Singleton<CameraFacade>::instance()->getCameraRunning();
    if (m_cameraStatus) {
        ui->cameraSwitch->setIcon(QIcon(ICON_PATH + "ON.png"));
    } else {
        ui->cameraSwitch->setIcon(QIcon(ICON_PATH + "OFF.png"));
    }
    m_cameraVideoStatus = getConfigFile()->configFile()->getCameraVideoStatus();
    if (m_cameraVideoStatus) {
        ui->videoSwitch->setIcon(QIcon(ICON_PATH + "ON.png"));
    } else {
        ui->videoSwitch->setIcon(QIcon(ICON_PATH + "OFF.png"));
    }
    ui->pictureIcon->setVisible(false);
    ui->videoIcon->setVisible(false);
    if (m_cameraVideoStatus) {
        if (ffsdk::Singleton<CameraFacade>::instance()->getCameraRunning()) {
            return;
        }
        if (m_isCameraInit) {
            return;
        }
        if (MainWindow::instMainWindow->isCameraOpBusy()) {
            return;
        }
        m_cameraStatus = false;
        m_cameraOpenRequested = true;
        m_isCameraInit = true;
        ui->cameraSwitch->setEnabled(false);
        MainWindow::instMainWindow->openCamera();
    }
}

// CONTEXT-ONLY (0x00075ef0)
void Settings::showNetworkWifi()
{
    if (NetworkEth::instNetworkEth) { NetworkEth::instNetworkEth->close(); NetworkEth::instNetworkEth = 0; }
    if (NetworkHot::instNetworkHot) { NetworkHot::instNetworkHot->close(); NetworkHot::instNetworkHot = 0; }
    if (NetworkStatic::instNetworkStatic) { NetworkStatic::instNetworkStatic->close(); NetworkStatic::instNetworkStatic = 0; }
    if (NetworkMode::instNetworkMode) { NetworkMode::instNetworkMode->close(); NetworkMode::instNetworkMode = 0; }
    if (!NetworkWifi::instNetworkWifi) {
        NetworkWifi::instNetworkWifi = new NetworkWifi(ui->tabNetwork);
        NetworkWifi::instNetworkWifi->setVisible(true);
        update();
    }
}

// CONTEXT-ONLY (0x00075f84)
void Settings::showNetworkNone()
{
    showNetworkWifi();
}

// CONTEXT-ONLY (0x00075f88)
void Settings::showNetworkEth()
{
    if (NetworkWifi::instNetworkWifi) { NetworkWifi::instNetworkWifi->close(); NetworkWifi::instNetworkWifi = 0; }
    if (NetworkHot::instNetworkHot) { NetworkHot::instNetworkHot->close(); NetworkHot::instNetworkHot = 0; }
    if (NetworkStatic::instNetworkStatic) { NetworkStatic::instNetworkStatic->close(); NetworkStatic::instNetworkStatic = 0; }
    if (NetworkMode::instNetworkMode) { NetworkMode::instNetworkMode->close(); NetworkMode::instNetworkMode = 0; }
    if (!NetworkEth::instNetworkEth) {
        NetworkEth::instNetworkEth = new NetworkEth(ui->tabNetwork);
        NetworkEth::instNetworkEth->setVisible(true);
        update();
    }
}

// CONTEXT-ONLY (0x0007601c)
void Settings::showNetworkHotspot()
{
    if (NetworkWifi::instNetworkWifi) { NetworkWifi::instNetworkWifi->close(); NetworkWifi::instNetworkWifi = 0; }
    if (NetworkEth::instNetworkEth) { NetworkEth::instNetworkEth->close(); NetworkEth::instNetworkEth = 0; }
    if (NetworkStatic::instNetworkStatic) { NetworkStatic::instNetworkStatic->close(); NetworkStatic::instNetworkStatic = 0; }
    if (NetworkMode::instNetworkMode) { NetworkMode::instNetworkMode->close(); NetworkMode::instNetworkMode = 0; }
    if (!NetworkHot::instNetworkHot) {
        NetworkHot::instNetworkHot = new NetworkHot(ui->tabNetwork);
        NetworkHot::instNetworkHot->setVisible(true);
        update();
    }
}

// CONTEXT-ONLY (0x000760b0)
void Settings::showNetworkStatic()
{
    if (NetworkWifi::instNetworkWifi) { NetworkWifi::instNetworkWifi->close(); NetworkWifi::instNetworkWifi = 0; }
    if (NetworkEth::instNetworkEth) { NetworkEth::instNetworkEth->close(); NetworkEth::instNetworkEth = 0; }
    if (NetworkHot::instNetworkHot) { NetworkHot::instNetworkHot->close(); NetworkHot::instNetworkHot = 0; }
    if (NetworkMode::instNetworkMode) { NetworkMode::instNetworkMode->close(); NetworkMode::instNetworkMode = 0; }
    if (!NetworkStatic::instNetworkStatic) {
        NetworkStatic::instNetworkStatic = new NetworkStatic(ui->tabNetwork);
        NetworkStatic::instNetworkStatic->setVisible(true);
        update();
    }
}

// CONTEXT-ONLY (0x00076144)
void Settings::on_btnApp_clicked()
{
    if (PolarConfig::instPolarConfig) {
        PolarConfig::instPolarConfig->close();
        PolarConfig::instPolarConfig = 0;
    }
    if (FlashConfig::instFlashConfig) {
        FlashConfig::instFlashConfig->close();
        FlashConfig::instFlashConfig = 0;
    }
}

// CONTEXT-ONLY (0x00076170)
void Settings::showFlashCloud()
{
    if (PolarConfig::instPolarConfig) {
        PolarConfig::instPolarConfig->close();
        PolarConfig::instPolarConfig = 0;
    }
    if (!FlashConfig::instFlashConfig) {
        FlashConfig::instFlashConfig = new FlashConfig(ui->tabCloud);
        FlashConfig::instFlashConfig->show();
        update();
    }
}

// CONTEXT-ONLY (0x000761c8)
void Settings::on_btnFlashCloud_clicked()
{
    ui->boxFlashCloud->show();
    ui->boxPrinterOs->hide();
    ui->btnFlashCloud->setIcon(QIcon(":/res/icon/settings/cloud/flashcloud_c.png"));
    ui->btnFlashCloud->setIconSize(QSize(28, 28));
    ui->btnFlashCloud->setStyleSheet("border-top:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    ui->btnPrinterOs->setIcon(QIcon(":/res/icon/settings/cloud/polarcloud.png"));
    ui->btnPrinterOs->setIconSize(QSize(28, 28));
    ui->btnPrinterOs->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    showFlashCloud();
}

// CONTEXT-ONLY (0x0007634c)
void Settings::showPrinterOsCloud()
{
    if (FlashConfig::instFlashConfig) {
        FlashConfig::instFlashConfig->close();
        FlashConfig::instFlashConfig = 0;
    }
    if (!PolarConfig::instPolarConfig) {
        PolarConfig::instPolarConfig = new PolarConfig(ui->tabCloud);
        PolarConfig::instPolarConfig->show();
        update();
    }
}

// CONTEXT-ONLY (0x000763a4)
void Settings::on_btnPrinterOs_clicked()
{
    ui->boxFlashCloud->hide();
    ui->boxPrinterOs->show();
    ui->btnFlashCloud->setIcon(QIcon(":/res/icon/settings/cloud/flashcloud.png"));
    ui->btnFlashCloud->setIconSize(QSize(28, 28));
    ui->btnFlashCloud->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->btnPrinterOs->setIcon(QIcon(":/res/icon/settings/cloud/polarcloud_c.png"));
    ui->btnPrinterOs->setIconSize(QSize(28, 28));
    ui->btnPrinterOs->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    showPrinterOsCloud();
}

// CONTEXT-ONLY (0x00076528)
void Settings::initSettingCloudWidget()
{
    m_cameraWidgetInited = false;
    bool flash = getConfigFile()->configFile()->getFlashCloudStatus();
    bool polar = getConfigFile()->configFile()->getPrinterOsStatus();
    if (flash) {
        on_btnFlashCloud_clicked();
    } else if (polar) {
        on_btnPrinterOs_clicked();
    }
}

// CONTEXT-ONLY (0x00076568)
void Settings::on_move_1_clicked()
{
    m_moveStep = 1;
    ui->move_10->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_50->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_100->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_1->setStyleSheet("font:20px;border:1px solid;background-color: #328DF8;color:#FFFFFF;");
}

// CONTEXT-ONLY (0x00076674)
void Settings::on_move_10_clicked()
{
    m_moveStep = 10;
    ui->move_10->setStyleSheet("font:20px;border:1px solid;background-color: #328DF8;color:#FFFFFF;");
    ui->move_50->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_100->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_1->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
}

// CONTEXT-ONLY (0x00076780)
void Settings::on_move_50_clicked()
{
    m_moveStep = 50;
    ui->move_10->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_50->setStyleSheet("font:20px;border:1px solid;background-color: #328DF8;color:#FFFFFF;");
    ui->move_100->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_1->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
}

// CONTEXT-ONLY (0x0007688c)
void Settings::on_move_100_clicked()
{
    m_moveStep = 100;
    ui->move_10->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_50->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_100->setStyleSheet("font:20px;border:1px solid;background-color: #328DF8;color:#FFFFFF;");
    ui->move_1->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
}

// CONTEXT-ONLY (0x00076998)
void Settings::goHomeFinished()
{
    sig_homeFinished();
}

// CONTEXT-ONLY (0x0007699c)
void Settings::calibrateMoveLimit()
{
    if (qAbs(m_xPos) > m_xLimit) {
        m_xLimit = qAbs(m_xPos);
    }
    if (qAbs(m_yPos) > m_yLimit) {
        m_yLimit = qAbs(m_yPos);
    }
}

// CONTEXT-ONLY (0x00076a14)
void Settings::printingManualEnable()
{
    if (Print::instPrint) {
        ui->xAxis->setText("0.0");
        ui->yAxis->setText("0.0");
        ui->zAxis->setText("0.0");
        return;
    }
    QString resp = m_serial->sendGcodeCmd("M114", true, API_0, false, false);
    m_xPos = ParseXYZEFField(resp, "X:").toDouble();
    m_yPos = ParseXYZEFField(resp, "Y:").toDouble();
    m_zPos = ParseXYZEFField(resp, "Z:").toDouble();
    calibrateMoveLimit();
    ui->xAxis->setText(QString().number(m_xPos, 'f', 2));
    ui->yAxis->setText(QString().number(m_yPos, 'f', 2));
    ui->zAxis->setText(QString().number(m_zPos, 'f', 2));
}

// CONTEXT-ONLY (0x00076ee4)
void Settings::doHomeFinished()
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    QString resp = m_serial->sendGcodeCmd("M114", true, API_0, false, false);
    m_xPos = ParseXYZEFField(resp, "X:").toDouble();
    m_yPos = ParseXYZEFField(resp, "Y:").toDouble();
    m_zPos = ParseXYZEFField(resp, "Z:").toDouble();
    ui->xAxis->setText(QString().number(m_xPos, 'f', 2));
    ui->yAxis->setText(QString().number(m_yPos, 'f', 2));
    ui->zAxis->setText(QString().number(m_zPos, 'f', 2));
    calibrateMoveLimit();
    MainWindow::instMainWindow->setMainMachineStatus(MACHINE_STATUS_0);
}

// CONTEXT-ONLY (0x00077304)
bool Settings::checkGoHome()
{
    bool isHome = MainWindow::instMainWindow->getHomeCompleted();
    if (!isHome) {
        if (ConfirmDialog::instConfirmDialog == NULL) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("Please go home first"), QObject::tr("Ok"));
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, tr("Please go home first"));
        }
        ConfirmDialog::instConfirmDialog->show();
    }
    return isHome;
}

// CONTEXT-ONLY (0x00077424)
void Settings::on_network_wifi_clicked()
{
    ui->network_wifi_icon->show();
    ui->network_eth_icon->hide();
    ui->network_host_icon->hide();
    ui->network_static_icon->hide();
    ui->network_mode_icon->hide();
    ui->network_wifi->setIcon(QIcon(":/res/icon/settings/network/wifi_c.png"));
    ui->network_wifi->setIconSize(QSize(28, 28));
    ui->network_wifi->setStyleSheet("border-top:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    ui->network_eth->setIcon(QIcon(":/res/icon/settings/network/eth.png"));
    ui->network_eth->setIconSize(QSize(28, 28));
    ui->network_eth->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_host->setIcon(QIcon(":/res/icon/settings/network/hotspot.png"));
    ui->network_host->setIconSize(QSize(28, 28));
    ui->network_host->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_static->setIcon(QIcon(":/res/icon/settings/network/static.png"));
    ui->network_static->setIconSize(QSize(28, 28));
    ui->network_static->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_mode->setIcon(QIcon(":/res/icon/settings/network/mode.png"));
    ui->network_mode->setIconSize(QSize(28, 28));
    ui->network_mode->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    showNetworkWifi();
}

// CONTEXT-ONLY (0x00077790)
void Settings::on_network_eth_clicked()
{
    ui->network_wifi_icon->hide();
    ui->network_eth_icon->show();
    ui->network_host_icon->hide();
    ui->network_static_icon->hide();
    ui->network_mode_icon->hide();
    ui->network_wifi->setIcon(QIcon(":/res/icon/settings/network/wifi.png"));
    ui->network_wifi->setIconSize(QSize(28, 28));
    ui->network_wifi->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_eth->setIcon(QIcon(":/res/icon/settings/network/eth_c.png"));
    ui->network_eth->setIconSize(QSize(28, 28));
    ui->network_eth->setStyleSheet("border-top:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    ui->network_host->setIcon(QIcon(":/res/icon/settings/network/hotspot.png"));
    ui->network_host->setIconSize(QSize(28, 28));
    ui->network_host->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_static->setIcon(QIcon(":/res/icon/settings/network/static.png"));
    ui->network_static->setIconSize(QSize(28, 28));
    ui->network_static->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_mode->setIcon(QIcon(":/res/icon/settings/network/mode.png"));
    ui->network_mode->setIconSize(QSize(28, 28));
    ui->network_mode->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    showNetworkEth();
}

// CONTEXT-ONLY (0x00077afc)
void Settings::on_network_host_clicked()
{
    ui->network_wifi_icon->hide();
    ui->network_eth_icon->hide();
    ui->network_host_icon->show();
    ui->network_static_icon->hide();
    ui->network_mode_icon->hide();
    ui->network_wifi->setIcon(QIcon(":/res/icon/settings/network/wifi.png"));
    ui->network_wifi->setIconSize(QSize(28, 28));
    ui->network_wifi->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_eth->setIcon(QIcon(":/res/icon/settings/network/eth.png"));
    ui->network_eth->setIconSize(QSize(28, 28));
    ui->network_eth->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_host->setIcon(QIcon(":/res/icon/settings/network/hotspot_c.png"));
    ui->network_host->setIconSize(QSize(28, 28));
    ui->network_host->setStyleSheet("border-top:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    ui->network_static->setIcon(QIcon(":/res/icon/settings/network/static.png"));
    ui->network_static->setIconSize(QSize(28, 28));
    ui->network_static->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_mode->setIcon(QIcon(":/res/icon/settings/network/mode.png"));
    ui->network_mode->setIconSize(QSize(28, 28));
    ui->network_mode->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    showNetworkHotspot();
}

// CONTEXT-ONLY (0x00077e68)
void Settings::on_network_static_clicked()
{
    ui->network_wifi_icon->hide();
    ui->network_eth_icon->hide();
    ui->network_host_icon->hide();
    ui->network_static_icon->show();
    ui->network_mode_icon->hide();
    ui->network_wifi->setIcon(QIcon(":/res/icon/settings/network/wifi.png"));
    ui->network_wifi->setIconSize(QSize(28, 28));
    ui->network_wifi->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_eth->setIcon(QIcon(":/res/icon/settings/network/eth.png"));
    ui->network_eth->setIconSize(QSize(28, 28));
    ui->network_eth->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_host->setIcon(QIcon(":/res/icon/settings/network/hotspot.png"));
    ui->network_host->setIconSize(QSize(28, 28));
    ui->network_host->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_static->setIcon(QIcon(":/res/icon/settings/network/static_c.png"));
    ui->network_static->setIconSize(QSize(28, 28));
    ui->network_static->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    ui->network_mode->setIcon(QIcon(":/res/icon/settings/network/mode.png"));
    ui->network_mode->setIconSize(QSize(28, 28));
    ui->network_mode->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    showNetworkStatic();
}

// CONTEXT-ONLY (0x000781d4)
void Settings::showNetworkMode()
{
    if (NetworkWifi::instNetworkWifi) { NetworkWifi::instNetworkWifi->close(); NetworkWifi::instNetworkWifi = 0; }
    if (NetworkEth::instNetworkEth) { NetworkEth::instNetworkEth->close(); NetworkEth::instNetworkEth = 0; }
    if (NetworkHot::instNetworkHot) { NetworkHot::instNetworkHot->close(); NetworkHot::instNetworkHot = 0; }
    if (NetworkStatic::instNetworkStatic) { NetworkStatic::instNetworkStatic->close(); NetworkStatic::instNetworkStatic = 0; }
    if (!NetworkMode::instNetworkMode) {
        NetworkMode::instNetworkMode = new NetworkMode(ui->tabNetwork);
        NetworkMode::instNetworkMode->setVisible(true);
        update();
    }
}

// CONTEXT-ONLY (0x00078268)
void Settings::on_network_mode_clicked()
{
    ui->network_wifi_icon->hide();
    ui->network_eth_icon->hide();
    ui->network_host_icon->hide();
    ui->network_static_icon->hide();
    ui->network_mode_icon->show();
    ui->network_wifi->setIcon(QIcon(":/res/icon/settings/network/wifi.png"));
    ui->network_wifi->setIconSize(QSize(28, 28));
    ui->network_wifi->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_eth->setIcon(QIcon(":/res/icon/settings/network/eth.png"));
    ui->network_eth->setIconSize(QSize(28, 28));
    ui->network_eth->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_host->setIcon(QIcon(":/res/icon/settings/network/hotspot.png"));
    ui->network_host->setIconSize(QSize(28, 28));
    ui->network_host->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_static->setIcon(QIcon(":/res/icon/settings/network/static.png"));
    ui->network_static->setIconSize(QSize(28, 28));
    ui->network_static->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_mode->setIcon(QIcon(":/res/icon/settings/network/mode_c.png"));
    ui->network_mode->setIconSize(QSize(28, 28));
    ui->network_mode->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    showNetworkMode();
}

// CONTEXT-ONLY (0x000785d4)
void Settings::on_tabWidget_currentChanged(int index)
{
    switch (index) {
    case 0:
        m_cameraWidgetInited = false;
        break;
    case 1:
        m_cameraWidgetInited = false;
        break;
    case 2:
        initSettingCloudWidget();
        break;
    case 3:
        initSettingCalibrationWidget();
        break;
    case 4:
        initSettingCameraWidget();
        break;
    case 5:
        initSettingFilterWidget();
        break;
    default:
        m_cameraWidgetInited = false;
        break;
    }
}

// CONTEXT-ONLY (0x000785fc)
void Settings::on_cameraPicture_clicked()
{
    ui->pictureIcon->show();
    ui->videoIcon->hide();
    ui->cameraPicture->setIcon(QIcon(":/res/icon/settings/camera/picture_c.png"));
    ui->cameraPicture->setIconSize(QSize(28, 28));
    ui->cameraPicture->setStyleSheet("border-top:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    ui->cameraVideo->setIcon(QIcon(":/res/icon/settings/camera/video2.png"));
    ui->cameraVideo->setIconSize(QSize(28, 28));
    ui->cameraVideo->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    if (ShowCameraPicture::instShowCameraPicture != NULL) {
        ShowCameraPicture::instShowCameraPicture->showPicturePage();
    } else {
        ShowCameraPicture::instShowCameraPicture = new ShowCameraPicture(ShowCameraImageVideo_Picture, ui->tabCamera);
        ShowCameraPicture::instShowCameraPicture->show();
        update();
    }
}

// CONTEXT-ONLY (0x000787c0)
void Settings::on_cameraVideo_clicked()
{
    ui->pictureIcon->hide();
    ui->videoIcon->show();
    ui->cameraPicture->setIcon(QIcon(":/res/icon/settings/camera/picture.png"));
    ui->cameraPicture->setIconSize(QSize(28, 28));
    ui->cameraPicture->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->cameraVideo->setIcon(QIcon(":/res/icon/settings/camera/video2_c.png"));
    ui->cameraVideo->setIconSize(QSize(28, 28));
    ui->cameraVideo->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    if (ShowCameraPicture::instShowCameraPicture != NULL) {
        ShowCameraPicture::instShowCameraPicture->showVideoPage();
    } else {
        ShowCameraPicture::instShowCameraPicture = new ShowCameraPicture(ShowCameraImageVideo_Video, ui->tabCamera);
        ShowCameraPicture::instShowCameraPicture->show();
        update();
    }
}

// CONTEXT-ONLY (0x00078980)
void Settings::on_camera_clicked()
{
    m_cameraMutex.lock();
    if (m_isCameraInit || MainWindow::instMainWindow->isCameraOpBusy()) {
        m_cameraMutex.unlock();
        return;
    }
    if (WaitMovieDialog::instWaitMovieDialog == 0) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Please wait..."), 0);
        WaitMovieDialog::instWaitMovieDialog->show();
    }
    repaint();
    if (ffsdk::Singleton<CameraFacade>::getInstance()->getCameraRunning()) {
        m_cameraStatus = false;
        m_isCameraInit = true;
        ui->cameraSwitch->setEnabled(false);
        MainWindow::instMainWindow->closeCamera();
        ui->cameraSwitch->setIcon(QIcon(ICON_PATH + "OFF.png"));
        m_cameraVideoStatus = false;
        m_cameraOpenRequested = false;
        getConfigFile()->configFile()->setCameraVideoStatus(false);
        ui->videoSwitch->setIcon(QIcon(ICON_PATH + "OFF.png"));
    } else {
        m_cameraStatus = false;
        m_isCameraInit = true;
        ui->cameraSwitch->setEnabled(false);
        MainWindow::instMainWindow->openCamera();
    }
    QTimer::singleShot(2000, this, SLOT(closeWaitDialog()));
    m_cameraMutex.unlock();
}

// CONTEXT-ONLY (0x00078f3c)
void Settings::closeWaitDialog()
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
}

// CONTEXT-ONLY (0x00078f54)
void Settings::changeCameraPage(bool status)
{
    if (status && m_cameraWidgetInited) {
        m_cameraStatus = true;
        getConfigFile()->configFile()->setCameraStatus(true);
        ui->cameraSwitch->setIcon(QIcon(ICON_PATH + "ON.png"));
    }
}

// CONTEXT-ONLY (0x00079034)
void Settings::on_cameraSwitch_clicked()
{
    on_camera_clicked();
}

// CONTEXT-ONLY (0x00079038)
void Settings::on_video_clicked()
{
    if (m_cameraVideoStatus) {
        m_cameraVideoStatus = false;
        m_cameraOpenRequested = false;
        ui->videoSwitch->setIcon(QIcon(ICON_PATH + "OFF.png"));
    } else {
        m_cameraVideoStatus = true;
        ui->videoSwitch->setIcon(QIcon(ICON_PATH + "ON.png"));
        m_cameraOpenRequested = true;
        if (!ffsdk::Singleton<CameraFacade>::getInstance()->getCameraRunning()) {
            if (!m_isCameraInit && !MainWindow::instMainWindow->isCameraOpBusy()) {
                m_cameraStatus = false;
                on_camera_clicked();
            }
        } else if (!getConfigFile()->configFile()->getCameraStatus()) {
            m_cameraStatus = true;
            getConfigFile()->configFile()->setCameraStatus(true);
            ui->cameraSwitch->setIcon(QIcon(ICON_PATH + "ON.png"));
        }
    }
    getConfigFile()->configFile()->setCameraVideoStatus(m_cameraVideoStatus);
}

// CONTEXT-ONLY (0x000792fc)
void Settings::on_videoSwitch_clicked()
{
    on_video_clicked();
}

// CONTEXT-ONLY (0x00079300)
void Settings::setCalibratonButtonEnable(bool enable, bool status)
{
    if (enable) {
        setMainWindowButtonEnable(true, true, true, true, true, true);
        ui->tabWidget->setEnabled(true);
        m_serial->setCanPoweroff(true);
        MainWindow::instMainWindow->setPrinterStatus(false, status);
    } else {
        setMainWindowButtonEnable(false, false, false, false, false, false);
        ui->tabWidget->setEnabled(false);
        m_serial->setCanPoweroff(false);
        MainWindow::instMainWindow->setPrinterStatus(true, status);
    }
}

// UNPROMOTED: FIRMWAREEXE 0x0007934c
// UNPROMOTED_SYMBOL: _ZN8Settings12doRemainTimeEv
void Settings::doRemainTime()
{
    if (m_calibrating) {
        float nozReal = m_serial->getNozzleRightRealTemp();
        int nozTarget = (int)m_serial->getNozzleRightTargetTemp();
        int bedReal = (int)m_serial->getBedRealTemp();
        int bedTarget = (int)m_serial->getBedTargetTemp();
        ui->remain->setText(tr("Extruder: ") + QString::number((int)nozReal) + "/" + QString::number(nozTarget) + "\xe2\x84\x83" + "\n" +
                            tr("Platform: ") + QString::number(bedReal) + "/" + QString::number(bedTarget) + "\xe2\x84\x83");
        ui->remain->setStyleSheet("color: #FFFFFF;font: 23px;font-weight:bold;");
        update();
    } else {
        m_remainSeconds--;
        if (m_remainSeconds == 0) {
            m_timer->stop();
        }
        int min = m_remainSeconds / 60;
        int sec = m_remainSeconds % 60;
        QString secStr = "";
        if (sec < 10) {
            secStr = "0" + QString::number(sec);
        } else {
            secStr = QString::number(sec);
        }
        ui->remain->setText(QString::number(min) + " : " + secStr);
        ui->remain->setStyleSheet("color: #FFFFFF;font: 28px;font-weight:bold;");
        update();
    }
}

// CONTEXT-ONLY (0x00079b20)
void Settings::showStepDetail()
{
    if (m_levelChecked && m_vitrationChecked) {
        ui->framePrePrint->move(0, 160);
        ui->step4->setVisible(true);
        ui->step4_tip->setVisible(true);
        ui->line->setGeometry(QRect(77, 20, 540, 1));
    } else {
        ui->framePrePrint->move(80, 160);
        ui->step4->setVisible(false);
        ui->step4_tip->setVisible(false);
        ui->line->setGeometry(QRect(77, 20, 360, 1));
    }
}

// CONTEXT-ONLY (0x00079bc0)
bool Settings::checkAllowOperation()
{
    if (Print::instPrint != NULL) {
        QString msg = tr("Printing,operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2);
        AutoCloseDialog::instAutoCloseDialog->show();
        return false;
    }
    return true;
}

// CONTEXT-ONLY (0x00079c90)
void Settings::on_move_y_up_clicked()
{
    if (!checkAllowOperation()) return;
    if (!checkGoHome()) return;
    if (m_yPos + m_moveStep > m_yLimit) {
        showMoveBoundaryWarning();
        return;
    }
    m_yPos += m_moveStep;
    m_serial->sendGcodeCmd("G1 Y" + QString().number(m_yPos) + " F2000", true, API_0, false, false);
    ui->yAxis->setText(QString().number(m_yPos, 'f', 2));
}

// CONTEXT-ONLY (0x00079ec8)
void Settings::on_move_y_down_clicked()
{
    if (!checkAllowOperation()) return;
    if (!checkGoHome()) return;
    if (m_yPos - m_moveStep < -m_yLimit) {
        showMoveBoundaryWarning();
        return;
    }
    m_yPos -= m_moveStep;
    m_serial->sendGcodeCmd("G1 Y" + QString().number(m_yPos) + " F2000", true, API_0, false, false);
    ui->yAxis->setText(QString().number(m_yPos, 'f', 2));
}

// CONTEXT-ONLY (0x0007a104)
void Settings::on_move_x_left_clicked()
{
    if (!checkAllowOperation()) return;
    if (!checkGoHome()) return;
    if (m_xPos - m_moveStep < -m_xLimit) {
        showMoveBoundaryWarning();
        return;
    }
    m_xPos -= m_moveStep;
    m_serial->sendGcodeCmd("G1 X" + QString().number(m_xPos) + " F2000", true, API_0, false, false);
    ui->xAxis->setText(QString().number(m_xPos, 'f', 2));
}

// CONTEXT-ONLY (0x0007a340)
void Settings::on_move_x_right_clicked()
{
    if (!checkAllowOperation()) return;
    if (!checkGoHome()) return;
    if (m_xPos + m_moveStep > m_xLimit) {
        showMoveBoundaryWarning();
        return;
    }
    m_xPos += m_moveStep;
    m_serial->sendGcodeCmd("G1 X" + QString().number(m_xPos) + " F2000", true, API_0, false, false);
    ui->xAxis->setText(QString().number(m_xPos, 'f', 2));
}

// CONTEXT-ONLY (0x0007a578)
void Settings::on_move_z_up_clicked()
{
    if (!checkAllowOperation()) return;
    if (!checkGoHome()) return;
    if (m_zPos - m_moveStep < -0.5f) {
        showMoveBoundaryWarning();
        return;
    }
    m_zPos -= m_moveStep;
    m_serial->sendGcodeCmd("G1 Z" + QString().number(m_zPos) + " F800", true, API_0, false, false);
    ui->zAxis->setText(QString().number(m_zPos, 'f', 2));
}

// CONTEXT-ONLY (0x0007a7b4)
void Settings::on_move_z_down_clicked()
{
    if (!checkAllowOperation()) return;
    if (!checkGoHome()) return;
    if (m_zPos + m_moveStep > 220.0f) {
        showMoveBoundaryWarning();
        return;
    }
    m_zPos += m_moveStep;
    m_serial->sendGcodeCmd("G1 Z" + QString().number(m_zPos) + " F800", true, API_0, false, false);
    ui->zAxis->setText(QString().number(m_zPos, 'f', 2));
}

// CONTEXT-ONLY (0x0007a9f0)
void Settings::on_xyzMutex_clicked()
{
    if (!checkAllowOperation()) {
        return;
    }
    m_serial->sendGcodeCmd("M18", true, API_0, false, false);
}

// CONTEXT-ONLY (0x0007aa70)
void Settings::doZCalibrationShowUI()
{
    m_serial->sendGcodeCmd("G1 Z50 F6000", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 X-20 Y111 F6000", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 Z5 F3000", true, API_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_0, false, false);
    QTimer::singleShot(200, this, SLOT(preAutoCalibration()));
}

// CONTEXT-ONLY (0x0007ac1c)
void Settings::preAutoCalibration()
{
    m_row = 0;
    m_col = 0;
    for (int i = 0; i < 25; ++i) {
        *reinterpret_cast<int *>(&m_mesh[i][0]) = 0;
        *reinterpret_cast<int *>(&m_mesh[i][1]) = 0;
        *reinterpret_cast<int *>(&m_mesh[i][2]) = 0;
        m_meshLabels[i]->setText(QString("0.00"));
    }
    m_calibrating = true;
    ui->remain->setVisible(true);
    QTimer::singleShot(100, this, "1doAutoCalibration()");
}

// CONTEXT-ONLY (0x0007acb0)
void Settings::saveCfg()
{
    m_serial->setSaveConfig(true);
    sleep(2);
    m_serial->sendGcodeCmd("SAVE_CONFIG", true, API_5, false, false);
    sleep(13);
    while (m_serial->apiClientOpen() < 0) {
        sleep(1);
    }
    m_serial->sendGcodeCmd("", true, API_1, false, false);
    m_serial->setSaveConfig(false);
    sync();
    sig_saveCfg();
}

// CONTEXT-ONLY (0x0007add0)
void Settings::doSaveCfg()
{
    m_serial->setSaveConfig(false);
    if (MainWindow::instMainWindow->getOpenLed()) {
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=1", true, API_0, false, false);
    } else {
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=0", true, API_0, false, false);
    }
    if (m_pidChecked) {
        ui->doWidget->hide();
        ui->comWidget->show();
    } else {
        ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step3->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step4->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step4_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->stepTip->setText(tr("Completed") + " !");
    }
    setCalibratonButtonEnable(true, false);
    m_timer->stop();
    m_remainSeconds = 0;
    m_calibrating = false;
    ui->remain->hide();
}

// CONTEXT-ONLY (0x0007b234)
void Settings::on_zAutoStop_clicked()
{
    setCalibratonButtonEnable(true, false);
    initSettingCalibrationWidget();
}

// CONTEXT-ONLY (0x0007b248)
void Settings::on_zAutoAgain_clicked()
{
    setCalibratonButtonEnable(false, true);
    QTimer::singleShot(10, this, "1on_start_clicked()");
}

// CONTEXT-ONLY (0x0007b268)
void Settings::preTestShaper()
{
    if (!m_levelChecked && m_vitrationChecked) {
        ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step2->setStyleSheet("background-image: url(:/res/icon/home/step2.png);");
        ui->step3->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
        ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
        ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
        ui->step3_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
        ui->step4_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    } else {
        ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step3->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
        ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
        ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
        ui->step4_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    }
    ui->remain->setVisible(true);
    QTimer::singleShot(50, this, SLOT(startTestShaper()));
}

// CONTEXT-ONLY (0x0007b608)
void Settings::doRecommendX()
{
}

// CONTEXT-ONLY (0x0007b60c)
void Settings::doRecommendY()
{
}

// CONTEXT-ONLY (0x0007b610)
void Settings::doStartShaper()
{
    m_serial->cmdShaperCalibration();
    sig_shapeComplete();
}

// CONTEXT-ONLY (0x0007b650)
void Settings::on_internal_clicked()
{
    if (getConfigFile()->configFile()->getInternalFilter()) {
        m_serial->closeLoopFan();
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setInternalFilter(false);
    } else {
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        getConfigFile()->configFile()->setInternalFilter(true);
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setExternalFilter(false);
        m_serial->openInternalLoopFan();
    }
}

// CONTEXT-ONLY (0x0007b898)
void Settings::on_external_clicked()
{
    if (getConfigFile()->configFile()->getExternalFilter()) {
        m_serial->closeLoopFan();
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setExternalFilter(false);
    } else {
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        getConfigFile()->configFile()->setExternalFilter(true);
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setInternalFilter(false);
        m_serial->openExternalLoopFan();
    }
}

// CONTEXT-ONLY (0x0007bae0)
void Settings::on_btnBoxLevel_clicked()
{
    if (m_levelChecked) {
        ui->boxLevel->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_levelChecked = false;
    } else {
        ui->boxLevel->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_levelChecked = true;
    }
    if (!m_levelChecked && !m_vitrationChecked && !m_pidChecked) {
        ui->start->hide();
    } else {
        ui->start->show();
    }
}

// CONTEXT-ONLY (0x0007bbd0)
void Settings::on_btnBoxVitration_clicked()
{
    if (m_vitrationChecked) {
        ui->boxVitration->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_vitrationChecked = false;
    } else {
        ui->boxVitration->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_vitrationChecked = true;
    }
    if (!m_levelChecked && !m_vitrationChecked && !m_pidChecked) {
        ui->start->hide();
    } else {
        ui->start->show();
    }
}

// CONTEXT-ONLY (0x0007bcb4)
void Settings::on_btnBoxPid_clicked()
{
    if (m_pidChecked) {
        ui->boxPid->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_pidChecked = false;
    } else {
        ui->boxPid->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_pidChecked = true;
    }
    if (!m_levelChecked && !m_vitrationChecked && !m_pidChecked) {
        ui->start->hide();
    } else {
        ui->start->show();
    }
}

// CONTEXT-ONLY (0x0007bd9c)
void Settings::on_boxPid_clicked()
{
    on_btnBoxPid_clicked();
}

// CONTEXT-ONLY (0x0007bda0)
void Settings::on_boxVitration_clicked()
{
    on_btnBoxVitration_clicked();
}

// CONTEXT-ONLY (0x0007bda4)
void Settings::on_boxLevel_clicked()
{
    on_btnBoxLevel_clicked();
}

// CONTEXT-ONLY (0x0007bda8)
void Settings::appDoCircleFanControl(std::string a, std::string b)
{
    (void)a;
    (void)b;
    if (getConfigFile()->configFile()->getInternalFilter()) {
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
    if (getConfigFile()->configFile()->getExternalFilter()) {
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
    if (!getConfigFile()->configFile()->getExternalFilter() &&
        !getConfigFile()->configFile()->getInternalFilter()) {
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
}

// CONTEXT-ONLY (0x0007c1b4)
void Settings::closeAllWidget()
{
    if (NetworkEth::instNetworkEth) { NetworkEth::instNetworkEth->close(); NetworkEth::instNetworkEth = 0; }
    if (NetworkWifi::instNetworkWifi) { NetworkWifi::instNetworkWifi->close(); NetworkWifi::instNetworkWifi = 0; }
    if (NetworkHot::instNetworkHot) { NetworkHot::instNetworkHot->close(); NetworkHot::instNetworkHot = 0; }
    if (NetworkMode::instNetworkMode) { NetworkMode::instNetworkMode->close(); NetworkMode::instNetworkMode = 0; }
    if (NetworkStatic::instNetworkStatic) { NetworkStatic::instNetworkStatic->close(); NetworkStatic::instNetworkStatic = 0; }
    if (FlashConfig::instFlashConfig) { FlashConfig::instFlashConfig->close(); FlashConfig::instFlashConfig = 0; }
    if (PolarConfig::instPolarConfig) { PolarConfig::instPolarConfig->close(); PolarConfig::instPolarConfig = 0; }
    if (ShowCameraPicture::instShowCameraPicture) { ShowCameraPicture::instShowCameraPicture->close(); ShowCameraPicture::instShowCameraPicture = 0; }
}

// CONTEXT-ONLY (0x0007c258)
void Settings::on_move_test_clicked()
{
    m_serial->sendGcodeCmd("G1 X50 Y50 F1200", true, API_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_0, false, false);
    QString cmd = "";
    float pos = 50.0f;
    for (int i = 0; i < 80; ++i) {
        cmd = "G1 X" + QString::number(pos) + " Y" + QString::number(pos) + " F600";
        m_serial->sendGcodeCmd(cmd, true, API_0, false, false);
        m_serial->sendGcodeCmd("", true, API_3, false, false);
        pos += 0.025;
    }
}

// CONTEXT-ONLY (0x0007c678)
void Settings::doAutoCalibrationMesh()
{
    m_hasZ = false;
    m_singleZ = true;
    m_zVal = 0.0f;
    m_serial->setPlatformHeat(60);
    sleep(2);
    while (!m_serial->waitArriveTemperature(false, false, true)) {
        sleep(1);
    }
    m_serial->setRightNozzleTemp(230);
    sleep(2);
    while (!m_serial->waitArriveTemperature(false, true, false)) {
        sleep(1);
    }
    m_serial->checkLevelPinStatus();
    sleep(1);
    QString ret = m_serial->sendGcodeCmd("PROBE_CALIBRATE", true, API_0, false, false);
    if (ret.contains("No trigger") || ret.contains("Probe triggered prior to movement") || ret.contains("!!")) {
        sig_doAutoCalibrationMesh(ret);
        return;
    }
    do {
        sleep(1);
    } while (!m_hasZ);
    m_hasZ = false;
    m_singleZ = false;
    qDebug() << "doAutoCalibrationMesh" << "probe calibrate z: " << m_zVal;
    m_serial->sendGcodeCmd("ABORT", true, API_0, false, false);
    m_serial->sendGcodeCmd("M106 P0 S255", true, API_0, false, false);
    m_serial->sendGcodeCmd("G92 E0", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 X-10 F3000", true, API_0, false, false);
    float z = m_zVal + 0.15;
    m_serial->sendGcodeCmd("G1 X-10 Y111 Z" + QString().number(z) + " F3000", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 X20 F1200", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 X20 Y110 F1200", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 X0 Y110 F1200", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 X0 Y109 F1200", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 X20 Y109 F1200", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 X-10 Y108 F1200", true, API_0, false, false);
    float z2 = z - 0.1;
    m_serial->sendGcodeCmd("G1 Z" + QString().number(z2) + " F3000", true, API_0, false, false);
    m_serial->setRightNozzleTemp(120);
    sleep(2);
    while (!m_serial->waitArriveTemperature(false, true, false)) {
        sleep(1);
    }
    sleep(1);
    m_field1ec = m_remainSeconds;
    m_serial->sendGcodeCmd("G1 X-20 Y107 F1200", true, API_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 Z5 F6000", true, API_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_0, false, false);
    m_serial->checkLevelPinStatus();
    sleep(1);
    m_calibrating = false;
    ret = m_serial->cmdBedCalibration();
    sig_doAutoCalibrationMesh(ret);
}

// CONTEXT-ONLY (0x0007cf08)
void Settings::completePidCalibrate()
{
    qDebug() << "../source/UI/settings.cpp" << __FUNCTION__;
    QTimer::singleShot(500, this, SLOT(startSavePrinter()));
}

// CONTEXT-ONLY (0x0007d0a8)
void Settings::doStartPidCalibrate()
{
    qDebug() << "../source/UI/settings.cpp" << __FUNCTION__;
    m_serial->cmdPidCalibration();
    sig_PidComplete();
}

// CONTEXT-ONLY (0x0007d24c)
Settings::~Settings()
{
    qCritical() << "../source/UI/settings.cpp" << __FUNCTION__;
    m_cameraWidgetInited = false;
    if (!Print::instPrint) {
        m_serial->setNozzleHeat(0);
        m_serial->setPlatformHeat(0);
    }
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
    instSettings = 0;
    delete ui;
}

// CONTEXT-ONLY (0x0007d44c)
void Settings::homeFirst()
{
    qDebug() << "../source/UI/settings.cpp" << __FUNCTION__;
    m_serial->sendGcodeCmd("BED_MESH_CLEAR", true, API_0, false, false);
    m_serial->homeManager(true, true, true);
    m_serial->sendGcodeCmd("M400", true, API_0, false, false);
    ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step2->setStyleSheet("background-image: url(:/res/icon/home/step2.png);");
    ui->step3->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
    ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
    ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
    ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    ui->step3_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    ui->step4_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    if (m_levelChecked) {
        m_hasZ = false;
        m_singleZ = false;
        m_calibrating = true;
        QTimer::singleShot(100, this, SLOT(doZCalibrationShowUI()));
    } else if (m_vitrationChecked) {
        m_calibrating = false;
        if (!m_timer->isActive()) {
            m_timer->start(1000);
        }
        QTimer::singleShot(100, this, SLOT(preTestShaper()));
    }
}

// CONTEXT-ONLY (0x0007d910)
void Settings::startSavePrinter()
{
    qDebug() << "../source/UI/settings.cpp" << __FUNCTION__;
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, pthreadSaveCfg, this) != 0) {
        qCritical() << "../source/UI/settings.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}

// CONTEXT-ONLY (0x0007dcf0)
void Settings::doAutoCalibration()
{
    QString msg = "";
    if (!m_serial->checkLevelPinStatus()) {
        msg = tr("Level probe can not clear.\nPlease check the level probe.");
        if (!ConfirmDialog::instConfirmDialog) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, msg, ConfirmDialog::tr("Ok"), 0);
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
        }
        ConfirmDialog::instConfirmDialog->setVisible(true);
        repaint();
        QCoreApplication::processEvents();
        m_serial->sendGcodeCmd("G1 Z150 F6000", true, API_0, false, false);
        m_serial->sendGcodeCmd("M400", true, API_0, false, false);
        ui->readyWidget->setVisible(true);
        ui->calibrateWidget->setVisible(false);
        ui->errorWidget->setVisible(false);
        m_timer->stop();
        m_remainSeconds = 0;
        m_calibrating = false;
        ui->remain->setVisible(false);
        setCalibratonButtonEnable(true, false);
        return;
    }

    if (!m_timer->isActive()) {
        m_timer->start(1000);
    }
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, pthreadSettingsCalibration, this) != 0) {
        qCritical() << "../source/UI/settings.cpp" << __func__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}

// CONTEXT-ONLY (0x0007e658)
void Settings::startTestShaper()
{
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, pthreadShaperXY, this) != 0) {
        qCritical() << "../source/UI/settings.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/settings.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// CONTEXT-ONLY (0x0007ea9c)
void Settings::doPidCalibrate()
{
    m_timer->stop();
    m_remainSeconds = 0;
    m_calibrating = false;
    ui->remain->setVisible(false);
    ui->calibrateWidget->setVisible(false);
    ui->errorWidget->setVisible(false);
    ui->pidWidget->setVisible(true);
    ui->doWidget->setVisible(true);
    ui->comWidget->setVisible(false);

    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, pthreadPidCalibrate, this) != 0) {
        qCritical() << "../source/UI/settings.cpp" << __func__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/settings.cpp" << __func__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// ADDRESS: FIRMWAREEXE 0x0007ef18
// SYMBOL: _ZN8Settings16on_start_clickedEv
void Settings::on_start_clicked()
{
    if (!checkAllowOperation())
        return;
    setCalibratonButtonEnable(false, true);
    showStepDetail();
    ui->readyWidget->setVisible(false);
    ui->calibrateWidget->setVisible(true);
    ui->errorWidget->setVisible(false);
    ui->step1->setStyleSheet("background-image: url(:/res/icon/home/step1.png);");
    ui->step2->setStyleSheet("background-image: url(:/res/icon/home/step2.png);");
    ui->step3->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
    ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
    ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    ui->step2_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    ui->step3_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    ui->step4_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    ui->remain->setVisible(false);
    ui->remain->setText("");
    m_calibrating = false;
    m_field1ec = 0;
    if (m_levelChecked && m_vitrationChecked) {
        ui->step1_tip->setText(tr("Homing"));
        ui->step2_tip->setText(tr("Leveling"));
        ui->step3_tip->setText(tr("Vibration"));
        ui->step4_tip->setText(tr("Completed"));
        ui->step4->setVisible(true);
        ui->step4_tip->setVisible(true);
        ui->dataWidget->setVisible(false);
        m_remainSeconds = 490;
        ui->remain->setText("");
        QTimer::singleShot(100, this, SLOT(homeFirst()));
    } else if (m_levelChecked) {
        ui->step1_tip->setText(tr("Homing"));
        ui->step2_tip->setText(tr("Leveling"));
        ui->step3_tip->setText(tr("Completed "));
        ui->step4_tip->setText(tr("Completed"));
        ui->step4->setVisible(false);
        ui->step4_tip->setVisible(false);
        ui->dataWidget->setVisible(false);
        m_remainSeconds = 140;
        ui->remain->setText("");
        QTimer::singleShot(100, this, SLOT(homeFirst()));
    } else if (m_vitrationChecked) {
        ui->step1_tip->setText(tr("Homing"));
        ui->step2_tip->setText(tr("Vibration"));
        ui->step3_tip->setText(tr("Completed "));
        ui->step4_tip->setText(tr("Completed"));
        ui->step4->setVisible(false);
        ui->step4_tip->setVisible(false);
        m_remainSeconds = 390;
        ui->remain->setText("6 : 30");
        QTimer::singleShot(100, this, SLOT(homeFirst()));
    } else if (m_pidChecked) {
        doPidCalibrate();
    }
}

// CONTEXT-ONLY (0x0007f94c)
void Settings::slot_doAutoCalibrationMesh(QString msg)
{
    QString tip;
    m_hasZ = false;
    m_singleZ = false;
    m_serial->setPlatformHeat(0);
    m_serial->setRightNozzleTemp(0);
    m_serial->sendGcodeCmd("G1 Z100 F3000", true, API_0, false, false);

    if (msg.contains("No trigger")) {
        tip = tr("No trigger on probe.\nplease check level sensor.");
    } else if (msg.contains("Probe triggered prior to movement")) {
        tip = tr("Probe triggered prior to movement.\nplease check level sensor.");
    } else if (msg.contains("Endstop x still triggered")) {
        tip = tr("Endstop x still triggered after retract.");
    } else if (msg.contains("Endstop y still triggered")) {
        tip = tr("Endstop y still triggered after retract.");
    } else if (msg.contains("Endstop z still triggered")) {
        tip = tr("Endstop z still triggered after retract.");
    } else if (msg.contains("!!")) {
        tip = tr("No trigger on probe.\nplease check level sensor.");
    } else {
        float arr[25];
        memset(arr, 0, sizeof(arr));
        for (int i = 0; i < 25; i++) {
            arr[i] = (m_mesh[i][0] + m_mesh[i][1] + m_mesh[i][2]) / 3.0f;
            qDebug() << __func__ << "value: " << arr[i];
        }
        for (int i = 0; i < 25; i++) {
            for (int j = 0; j < 24 - i; j++) {
                if (arr[j] > arr[j + 1]) {
                    float tmp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = tmp;
                }
            }
        }
        if (arr[0] > 4.0f || arr[24] - arr[0] > 4.0f) {
            m_serial->sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_0, false, false);
            m_serial->sendGcodeCmd("BED_MESH_CLEAR", true, API_0, false, false);
            ui->readyWidget->setVisible(false);
            ui->calibrateWidget->setVisible(false);
            ui->errorWidget->setVisible(true);
            setCalibratonButtonEnable(true, false);
            ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
            ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
            ui->step3->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
            ui->step4->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
            ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
            ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
            ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
            ui->step4_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
            m_timer->stop();
            m_remainSeconds = 0;
            ui->remain->setVisible(false);
            m_calibrating = false;
        } else {
            ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
            ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
            ui->step3->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
            ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
            ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
            ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
            ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
            ui->step4_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
            float centerZ = (m_mesh[12][0] + m_mesh[12][1] + m_mesh[12][2]) / 3.0f;
            getConfigFile()->configFile()->setLevelPrintPointZ(centerZ);
            getConfigFile()->configFile()->setCheckZFrist(false);
            m_serial->sendGcodeCmd("BED_MESH_PROFILE SAVE=MESH_DATA", true, API_0, false, false);
            m_serial->sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_0, false, false);
            if (m_vitrationChecked) {
                QTimer::singleShot(100, this, SLOT(preTestShaper()));
            } else if (m_pidChecked) {
                doPidCalibrate();
            } else {
                QTimer::singleShot(500, this, SLOT(startSavePrinter()));
            }
        }
        return;
    }

    if (ConfirmDialog::instConfirmDialog != NULL) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, tip);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tip, ConfirmDialog::tr("Ok"), NULL);
    }
    ConfirmDialog::instConfirmDialog->show();
    repaint();
    QCoreApplication::processEvents();
    m_serial->sendGcodeCmd("G1 Z100 F6000", true, API_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_0, false, false);
    ui->readyWidget->setVisible(false);
    ui->calibrateWidget->setVisible(false);
    ui->errorWidget->setVisible(true);
    setCalibratonButtonEnable(true, false);
    ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step3->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step4->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
    ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
    ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
    ui->step4_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
    m_timer->stop();
    m_remainSeconds = 0;
    ui->remain->setVisible(false);
}

// CONTEXT-ONLY (0x00080560)
void Settings::completeTestShaper()
{
    if (m_levelChecked && m_vitrationChecked) {
        ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step3->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
        ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step4_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    } else {
        ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step3->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
        ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
        ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
        ui->step4_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    }
    if (m_pidChecked) {
        doPidCalibrate();
    } else {
        QTimer::singleShot(500, this, SLOT(startSavePrinter()));
    }
}

// UNPROMOTED: FIRMWAREEXE 0x0008090c
// UNPROMOTED_SYMBOL: _ZN8SettingsC2EP7QWidget
Settings::Settings(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui_Settings)
{
    qDebug() << "../source/UI/settings.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(QPoint(0, 0));
    instSettings = this;
    m_moveStep = 10;
    ui->move_10->setStyleSheet("font:20px;border:1px solid;background-color: #328DF8;color:#FFFFFF;");
    ui->move_50->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_100->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_1->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");

    ui->network_eth_icon->setVisible(false);
    ui->network_host_icon->setVisible(false);
    ui->network_static_icon->setVisible(false);
    ui->network_wifi_icon->setVisible(false);
    ui->network_mode_icon->setVisible(false);
    ui->boxFlashCloud->setVisible(false);
    ui->boxPrinterOs->setVisible(false);
    ui->pictureIcon->setVisible(false);
    ui->videoIcon->setVisible(false);

    m_calibrating = false;
    m_cameraWidgetInited = false;
    m_isCameraInit = false;
    m_cameraOpenRequested = false;
    m_hasZ = false;
    m_singleZ = false;
    ui->move_test->setVisible(false);

    m_meshLabels[0] = ui->point1;
    m_meshLabels[1] = ui->point2;
    m_meshLabels[2] = ui->point3;
    m_meshLabels[3] = ui->point4;
    m_meshLabels[4] = ui->point5;
    m_meshLabels[5] = ui->point6;
    m_meshLabels[6] = ui->point7;
    m_meshLabels[7] = ui->point8;
    m_meshLabels[8] = ui->point9;
    m_meshLabels[9] = ui->point10;
    m_meshLabels[10] = ui->point11;
    m_meshLabels[11] = ui->point12;
    m_meshLabels[12] = ui->point13;
    m_meshLabels[13] = ui->point14;
    m_meshLabels[14] = ui->point15;
    m_meshLabels[15] = ui->point16;
    m_meshLabels[16] = ui->point17;
    m_meshLabels[17] = ui->point18;
    m_meshLabels[18] = ui->point19;
    m_meshLabels[19] = ui->point20;
    m_meshLabels[20] = ui->point21;
    m_meshLabels[21] = ui->point22;
    m_meshLabels[22] = ui->point23;
    m_meshLabels[23] = ui->point24;
    m_meshLabels[24] = ui->point25;

    m_zVal = 0.0f;
    m_xPos = 0.0f;
    m_yPos = 0.0f;
    m_zPos = 0.0f;
    m_xLimit = 110.0f;
    m_yLimit = 110.0f;
    m_field1ec = 0;
    m_remainSeconds = 0;

    ui->xAxis->setText("0.0");
    ui->yAxis->setText("0.0");
    ui->zAxis->setText("0.0");

    m_row = 0;
    m_serial = SerialObject::getInstance("", 202);
    ui->remain->setVisible(false);
    m_col = 0;
    for (int i = 0; i < 25; ++i) {
        m_mesh[i][0] = 0.0f;
        m_mesh[i][1] = 0.0f;
        m_mesh[i][2] = 0.0f;
    }

    ui->tabWidget->setCurrentIndex(0);
    m_timer = new QTimer();
    m_timer->stop();
    connect(m_timer, SIGNAL(timeout()), this, SLOT(doRemainTime()));
    printingManualEnable();
    connect(m_serial, SIGNAL(bedMeshInfo(QString)), this, SLOT(showBedMeshInfo(QString)));
    connect(MainWindow::instMainWindow, SIGNAL(sigCameraOpFinished(bool,bool)), this, SLOT(doCameraOpFinished(bool,bool)));
    connect(this, SIGNAL(sig_homeFinished()), this, SLOT(doHomeFinished()));
    connect(this, SIGNAL(sig_doAutoCalibrationMesh(QString)), this, SLOT(slot_doAutoCalibrationMesh(QString)));
    connect(this, SIGNAL(setMainWindowButtonEnable(bool,bool,bool,bool,bool,bool)), MainWindow::instMainWindow, SLOT(doSetMainWindowButtonEnable(bool,bool,bool,bool,bool,bool)));
    connect(this, SIGNAL(sig_recommendX()), this, SLOT(doRecommendX()));
    connect(this, SIGNAL(sig_recommendY()), this, SLOT(doRecommendY()));
    connect(this, SIGNAL(sig_shapeComplete()), this, SLOT(completeTestShaper()));
    connect(this, SIGNAL(sig_PidComplete()), this, SLOT(completePidCalibrate()));
    connect(this, SIGNAL(sig_saveCfg()), this, SLOT(doSaveCfg()));

    ui->dataWidget->setVisible(false);
    ui->hideCamera->setVisible(false);
    ui->hideFilter->setVisible(false);
    ui->btnApp->setVisible(false);
    ui->move_1->setVisible(false);
}

// CONTEXT-ONLY (0x00080fc4)
void Settings::showBedMeshInfo(QString info)
{
    qDebug() << "../source/UI/settings.cpp" << __func__ << "bedInfo: " << info;
    if (info.contains("z=")) {
        float z = info.section(QRegExp("[=/]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();
        if (m_singleZ) {
            m_zVal = z;
            m_hasZ = true;
        } else {
            if (m_row >= 25) {
                return;
            }
            m_mesh[m_row][m_col] = z;
            m_meshLabels[m_row]->setText(QString().number(z, 'f', 2));
            m_col++;
            if (m_col >= 3) {
                m_col = 0;
                m_row++;
            }
        }
    }
    if (info.contains("Calculating the best", Qt::CaseInsensitive) && info.contains("for x axis", Qt::CaseInsensitive)) {
        sig_recommendX();
    }
    if (info.contains("Calculating the best", Qt::CaseInsensitive) && info.contains("for y axis", Qt::CaseInsensitive)) {
        sig_recommendY();
    }
    if (info.contains("Recommended", Qt::CaseInsensitive)) {
        QStringList parts = info.split(',');
        if (parts.size() >= 2) {
            QString type = parts.at(0).trimmed();
            type = type.mid(type.indexOf('=') + 1, type.length()).trimmed();
            qDebug() << "type: " << type;
            QString hz = parts.at(1).trimmed();
            hz = hz.mid(hz.indexOf('=') + 1, hz.length()).replace("Hz", "").trimmed();
            qDebug() << "Hz: " << hz;
            if (info.contains("shaper_type_y")) {
                QString cmd = "SHAPER_FREQ_Y=" + hz + " SHAPER_TYPE_Y=" + type;
            }
            if (info.contains("shaper_type_x")) {
                QString cmd = "SHAPER_FREQ_X=" + hz + " SHAPER_TYPE_X=" + type;
            }
        }
    }
    if (info.contains("B:") && info.contains("T0:") && info.contains("V:")) {
        int start = info.indexOf("T0") + 3;
        int end = info.indexOf("V:");
        info = info.mid(start, end - start);
        int slash = info.indexOf("/");
        int temp = info.mid(0, slash).toFloat();
        int target = info.mid(slash + 1, info.length() - slash).toFloat();
        QString str = QString().number(temp) + "/" + QString().number(target) + " \xe2\x84\x83";
        ui->tempTip->setText(str);
    }
}
