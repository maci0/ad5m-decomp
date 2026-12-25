#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>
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
#include <pthread.h>
#include <stdint.h>
#include <string>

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

void *pthreadSaveCfg(void *arg);
void *pthreadShaperXY(void *arg);

class SerialObject : public QObject {
public:
    QString sendGcodeCmd(QString cmd, bool wait = true, APIType type = API_0, bool a = false, bool b = false);
    void homeManager(bool x, bool y, bool z);
    void setSaveConfig(bool save);
    void cmdPidCalibration();
    void setNozzleHeat(int temp);
    void setPlatformHeat(int temp);
    void setCanPoweroff(bool can);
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
    static MainWindow *instMainWindow;
};

class Config {
public:
    bool getInternalFilter();
    bool getExternalFilter();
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
    static QString tr(const char *s, const char *c = 0) {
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
    float m_recommendX;              // +0x40
    float m_recommendY;              // +0x44
    int m_remainSeconds;             // +0x48
    struct MeshPoint { float x; float y; float z; };
    MeshPoint m_mesh[25];            // +0x4c..+0x178
    QLabel *m_meshLabels[25];        // +0x178..+0x1dc
    bool m_levelChecked;             // +0x1dc
    bool m_vitrationChecked;         // +0x1dd
    bool m_pidChecked;               // +0x1de
    bool m_flag1df;                  // +0x1df
    bool m_flag1e0;                  // +0x1e0
    uint8_t pad_1e1[0x1e8 - 0x1e1];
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
    void sig_PidComplete();
    void setMainWindowButtonEnable(bool b1, bool b2, bool b3, bool b4, bool b5, bool b6);
    void setCalibratonButtonEnable(bool enable, bool status);
    void calibrateMoveLimit() __attribute__((nothrow));
    void printingManualEnable();
    void doHomeFinished();
    void doZCalibrationShowUI();
    void doSaveCfg();
    void appDoCircleFanControl(std::string a, std::string b);
    void completePidCalibrate();
    void doStartPidCalibrate();
    void homeFirst();
    void startSavePrinter();
    void startTestShaper();
};

QString ParseXYZEFField(QString resp, QString field);

static QString ICON_PATH;
static QString _bss_pad1;
static QString _bss_pad2;
static QString _bss_pad3;
Settings *Settings::instSettings = 0;

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

// Unannotated helper for partial-inlined setCalibratonButtonEnable(true, ...) calls
void Settings::setCalibratonButtonEnable(bool enable, bool status) {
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

// ADDRESS: FIRMWAREEXE 0x00076a14
// SYMBOL: _ZN8Settings20printingManualEnableEv
void Settings::printingManualEnable() {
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

// ADDRESS: FIRMWAREEXE 0x00076ee4
// SYMBOL: _ZN8Settings14doHomeFinishedEv
void Settings::doHomeFinished() {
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

// ADDRESS: FIRMWAREEXE 0x0007aa70
// SYMBOL: _ZN8Settings20doZCalibrationShowUIEv
void Settings::doZCalibrationShowUI() {
    m_serial->sendGcodeCmd("G1 Z50 F6000", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 X-20 Y111 F6000", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 Z5 F3000", true, API_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_0, false, false);
    QTimer::singleShot(200, this, SLOT(preAutoCalibration()));
}

// ADDRESS: FIRMWAREEXE 0x0007add0
// SYMBOL: _ZN8Settings9doSaveCfgEv
void Settings::doSaveCfg() {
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

// ADDRESS: FIRMWAREEXE 0x0007bda8
// SYMBOL: _ZN8Settings21appDoCircleFanControlESsSs
void Settings::appDoCircleFanControl(std::string a, std::string b) {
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

// ADDRESS: FIRMWAREEXE 0x0007d24c
// SYMBOL: _ZN8SettingsD1Ev
Settings::~Settings() {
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

// ADDRESS: FIRMWAREEXE 0x0007cf08
// SYMBOL: _ZN8Settings20completePidCalibrateEv
void Settings::completePidCalibrate() {
    qDebug() << "../source/UI/settings.cpp" << __FUNCTION__;
    QTimer::singleShot(500, this, SLOT(startSavePrinter()));
}

// ADDRESS: FIRMWAREEXE 0x0007d0a8
// SYMBOL: _ZN8Settings19doStartPidCalibrateEv
void Settings::doStartPidCalibrate() {
    qDebug() << "../source/UI/settings.cpp" << __FUNCTION__;
    m_serial->cmdPidCalibration();
    sig_PidComplete();
}

// ADDRESS: FIRMWAREEXE 0x0007d44c
// SYMBOL: _ZN8Settings9homeFirstEv
void Settings::homeFirst() {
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
        m_flag1df = false;
        m_flag1e0 = false;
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

// ADDRESS: FIRMWAREEXE 0x0007d910
// SYMBOL: _ZN8Settings16startSavePrinterEv
void Settings::startSavePrinter() {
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

// ADDRESS: FIRMWAREEXE 0x0007e658
// SYMBOL: _ZN8Settings15startTestShaperEv
void Settings::startTestShaper() {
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
