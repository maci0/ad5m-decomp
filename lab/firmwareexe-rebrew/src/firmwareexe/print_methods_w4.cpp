#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <memory>
#include <string>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QMutex>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QFrame>
#include <QtGui/QLabel>
#include <QtGui/QMovie>
#include <QtGui/QProgressBar>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_print_rodata_anchor() { return __func__; }

void deleteLevelPrintData();
void *pthreadBuildMeshCalibration(void *arg);

class Config {
public:
    bool getBuzzerStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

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

template <typename T>
class Singleton {
public:
    static T *instance() {
        if (!m_instance) {
            MutexLocker lock(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }
private:
    static Mutex m_mutex;
    static std::unique_ptr<T> m_instance;
};

template <typename T>
Mutex Singleton<T>::m_mutex;
template <typename T>
std::unique_ptr<T> Singleton<T>::m_instance;

class FileManager {
public:
    static bool removeDir(const std::string &dir, bool flag);
};
}

class FanRunInfo {
public:
    bool b0, b1;
    bool chamberFan; // +0x02
    bool b3;         // +0x03
    bool light;      // +0x04
    bool b5, b6, b7, b8, b9;
    bool tvocFanOn;  // +0x0a
    bool b11;
    ffsdk::Mutex m_mutex; // +0x0c
    FanRunInfo();
    ~FanRunInfo();
    FanRunInfo *getFanInfo();
};

class buzzerPlay {
public:
    enum TuneId {
        TUNE_0 = 0,
        TUNE_1 = 1
    };
    static buzzerPlay *getInstance(std::string dev);
    void start();
    void play(TuneId id);
};

enum SetTempType {
    TEMP_EXTRUDER_R = 1,
    TEMP_EXTRUDER_L = 2,
    TEMP_PLATFORM = 3
};

enum ExtruderType {
    EXTRUDER_TYPE_0 = 0,
    EXTRUDER_TYPE_1 = 1
};
enum Enum_Print_State {};
enum APIType {
    API_TYPE_0 = 0
};
enum Machine_Status {
    MACHINE_STATUS_2 = 2
};
enum PrinterStatusManager {
    PRINTER_STATUS_3 = 3
};

struct PrintSetInfo {
    std::string s_0;
    int u0, u1, u2, u3, u4, u5, u6, u7, u8, u9, u10;
    std::string s_1;
    std::string s_2;
};

struct EXCLUDE_OBJECT {
    std::string name;
    ~EXCLUDE_OBJECT();
};

class OneLableDialog : public QDialog {
public:
    static OneLableDialog *instOneLableDialog;
};

class SetTempDialog : public QDialog {
public:
    static SetTempDialog *instSetTempDialog;
};

class FlashClient {
public:
    void doCmdCancel();
};

class PolarClient {
public:
    void sendCancelStatus();
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_14[0x2d8 - 0x14];
    PolarClient *m_polarClient; // +0x2d8
    uint8_t pad_2dc[4];
    FlashClient *m_flashClient; // +0x2e0

    void setMainMachineStatus(Machine_Status status);
    void setPrinterStatusManager(PrinterStatusManager status);
    void resetIsError();
    void setExtruderType(ExtruderType type);
};

class SerialObject : public QObject {
public:
    QString sendGcodeCmd(QString cmd, bool wait, APIType api, bool b1, bool b2);
    void initPrint(bool flag);
    void printFileTemperature(int temp);
    void setLeftNozzleTemp(int temp);
    void setRightNozzleTemp(int temp);
    void setPlatformHeat(int temp);
    void setAsynGcodeAdjustSpeed(QString cmd);
    void setSpeedPrinting(int speed);
};

class Ui_Print {
public:
    QWidget *widgetCalData; // +0x0
    QWidget *dataWidget; // +0x4
    QLabel *min; // +0x8
    QLabel *max; // +0xc
    QLabel *dataInfo; // +0x10
    QToolButton *dataCancel; // +0x14
    QToolButton *dataReply; // +0x18
    QWidget *widget; // +0x1c
    QLabel *point4; // +0x20
    QLabel *point5; // +0x24
    QLabel *point1; // +0x28
    QLabel *point3; // +0x2c
    QLabel *point2; // +0x30
    QLabel *point9; // +0x34
    QLabel *point6; // +0x38
    QLabel *point10; // +0x3c
    QLabel *point8; // +0x40
    QLabel *point7; // +0x44
    QLabel *point11; // +0x48
    QLabel *point12; // +0x4c
    QLabel *point13; // +0x50
    QLabel *point14; // +0x54
    QLabel *point15; // +0x58
    QLabel *point18; // +0x5c
    QLabel *point17; // +0x60
    QLabel *point19; // +0x64
    QLabel *point16; // +0x68
    QLabel *point20; // +0x6c
    QLabel *point23; // +0x70
    QLabel *point25; // +0x74
    QLabel *point24; // +0x78
    QLabel *point21; // +0x7c
    QLabel *point22; // +0x80
    QLabel *labelValueShow; // +0x84
    QLabel *labelRealStep; // +0x88
    QLabel *labelStepTotal; // +0x8c
    QLabel *labelValue; // +0x90
    QLabel *autoWarn; // +0x94
    QLabel *before; // +0x98
    QLabel *end; // +0x9c
    QLabel *set; // +0xa0
    QWidget *widgetAllPrint; // +0xa4
    QWidget *widgetPrint; // +0xa8
    QLabel *fileName; // +0xac
    QToolButton *pause; // +0xb0
    QToolButton *stop; // +0xb4
    QLabel *thumbnail; // +0xb8
    QToolButton *resume; // +0xbc
    QProgressBar *progressBar; // +0xc0
    QLabel *status; // +0xc4
    QLabel *showProgress; // +0xc8
    QLabel *buildTimelabel; // +0xcc
    QToolButton *exclude; // +0xd0
    QFrame *framePrePrint; // +0xd4
    QLabel *prePrint; // +0xd8
    QToolButton *step1; // +0xdc
    QToolButton *step2; // +0xe0
    QToolButton *step3; // +0xe4
    QToolButton *step4; // +0xe8
    QLabel *line; // +0xec
    QLabel *step1_tip; // +0xf0
    QLabel *step2_tip; // +0xf4
    QLabel *step3_tip; // +0xf8
    QLabel *step4_tip; // +0xfc
    QLabel *line2; // +0x100
    QLabel *line3; // +0x104
    QWidget *widgetADMPRO; // +0x108
    QToolButton *platform; // +0x10c
    QToolButton *extruderL; // +0x110
    QToolButton *led; // +0x114
    QToolButton *info; // +0x118
    QLabel *fan; // +0x11c
    QLabel *extruderT; // +0x120
    QLabel *bedT; // +0x124
    QWidget *widgetADM; // +0x128
    QToolButton *platformAdm; // +0x12c
    QToolButton *extruderAdm; // +0x130
    QToolButton *infoAdm; // +0x134
    QLabel *bedTAdm; // +0x138
    QLabel *extruderTAdm; // +0x13c
    QWidget *widgetTwo; // +0x140
    QFrame *framePrint; // +0x144
    QToolButton *detail; // +0x148
    QWidget *onePage; // +0x14c
    QLabel *labelSpeed; // +0x150
    QLabel *labelFill; // +0x154
    QToolButton *speedInc; // +0x158
    QLabel *showZ; // +0x15c
    QLabel *showFilamentType; // +0x160
    QLabel *labelLayerTotal; // +0x164
    QLabel *showLayerTotal; // +0x168
    QToolButton *speedDec; // +0x16c
    QToolButton *zDec; // +0x170
    QLabel *showFill; // +0x174
    QLabel *labelZ; // +0x178
    QToolButton *zInc; // +0x17c
    QLabel *labelRealSpeed; // +0x180
    QLabel *showSpeed; // +0x184
    QLabel *labelFilamentType; // +0x188
    QLabel *showRealSpeed; // +0x18c
    QToolButton *coolRightFanInc; // +0x190
    QToolButton *coolRightFanDec; // +0x194
    QLabel *coolRightFan; // +0x198
    QLabel *labelCoolRightFan; // +0x19c
    QLabel *chamberFan; // +0x1a0
    QToolButton *chamberDec; // +0x1a4
    QToolButton *chamberInc; // +0x1a8
    QLabel *labelChamberFan; // +0x1ac
    QToolButton *back; // +0x1b0
    QLabel *label; // +0x1b4
};

class Print : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~Print();
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }

    QTimer *m_recoveryTimer;         // +0x14
    uint8_t pad_18[0x2c - 0x18];
    Ui_Print *ui;                    // +0x2c
    bool m_isCancel;                 // +0x30
    uint8_t pad_31[0x50 - 0x31];
    QMutex m_mutex;                  // +0x50
    QString m_rawFilePath;           // +0x54
    QString m_filePath;              // +0x58
    uint8_t pad_5c[0x60 - 0x5c];
    SerialObject *m_serial;          // +0x60
    bool m_flag_64;                  // +0x64
    bool m_bPrepared;                // +0x65
    uint8_t pad_66[0x98 - 0x66];
    bool m_autoCalibEveryPrint;      // +0x98
    bool m_detailShown;              // +0x99
    bool m_isRecoveryPrint;          // +0x9a
    bool m_isLevelPrintRecovery;     // +0x9b
    uint8_t pad_9c[0xa5 - 0x9c];
    bool m_dataReply;                // +0xa5
    bool m_autoCalibClose_a6;        // +0xa6
    bool m_autoCalibClose_a7;        // +0xa7
    bool m_autoCalibClose_a8;        // +0xa8
    uint8_t pad_a9[0xb0 - 0xa9];
    QMovie *m_tvocMovie;             // +0xb0
    bool m_tvocOrangeShown;          // +0xb4
    bool m_tvocGreenShown;           // +0xb5
    uint8_t pad_b6[0xb8 - 0xb6];
    int m_speed;                     // +0xb8
    float m_zOffset;                 // +0xbc
    float m_zOffsetBase;             // +0xc0
    uint8_t pad_c4[0xe8 - 0xc4];
    int m_printTemp;                 // +0xe8
    uint8_t pad_ec[0x100 - 0xec];
    int m_progressValue;             // +0x100
    uint8_t pad_104[0x110 - 0x104];
    int m_printStatus;               // +0x110
    uint8_t pad_114[4];
    SetTempType m_tempType;          // +0x118
    uint8_t pad_11c[0x3cc - 0x11c];
    int m_autoCalibStep;             // +0x3cc
    uint8_t pad_3d0[0x3d4 - 0x3d0];
    QTimer *m_completeTimer;         // +0x3d4
    float m_coolLeftFan;             // +0x3d8
    float m_coolFan;                 // +0x3dc
    bool m_coolFanFlag0;             // +0x3e0
    bool m_coolFanFlag;              // +0x3e1
    uint8_t pad_3e2[0x02];
    float m_chamberFan;              // +0x3e4
    bool m_chamberFanFlag;           // +0x3e8
    bool m_chamberFanFlag2;          // +0x3e9
    uint8_t pad_3ea[0x3ec - 0x3ea];
    PrintSetInfo m_printSetInfo;     // +0x3ec
    QList<EXCLUDE_OBJECT> m_exclude; // +0x424
    bool m_hasRecoveryExclude;       // +0x428

    void resetSpeed();
    void updateExcludeList(QList<EXCLUDE_OBJECT> list);
    void printPauseToMain();
    void setMainWindowButtonEnable(bool, bool, bool, bool, bool, bool);
    void getPrintFileDetailMsg(QString filePath);
    std::string trim(const std::string &str);
    void getPrintSetInfo(PrintSetInfo &info);
    void setPrintSetInfo(PrintSetInfo &info);
    void clearLevelPrintData();

    void doCoolRightFanValue(float value);
    void completeDialogClose();
    QString getPrintFilePathName();
    void startPrint();
    void slot_endM114(QString file);
    void slot_setM114(QString file);
    void slot_closeDataWidget();
    void doCoolLeftFanValue(float value);
    void closePrintPthread(unsigned long threadId);
    void printCompletedPowerOff();
    void doFlashPrintSetSpeed(int speed);
    void getTempValue(int value);
    void homeGcodeLoadedDoRecoveryExclude();
    void homePrintHappendError();
    void doPrintFileDetailMsg();
};

// ADDRESS: FIRMWAREEXE 0x001305c8
// SYMBOL: _ZN5Print19doCoolRightFanValueEf
void Print::doCoolRightFanValue(float value)
{
    m_coolFan = value;
    ui->labelCoolRightFan->setText(QString().number((int)(value * 100.0f)) + "%");
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.u9 = (int)(m_coolFan * 100.0f);
    setPrintSetInfo(info);
    update();
}

// ADDRESS: FIRMWAREEXE 0x00130b5c
// SYMBOL: _ZN5Print19completeDialogCloseEv
void Print::completeDialogClose()
{
    if (m_completeTimer) {
        m_completeTimer->stop();
    }
    ffsdk::FileManager::removeDir(QString("/data/3mf/model").toStdString(), true);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00130ca4
// SYMBOL: _ZN5Print10resetSpeedEv
void Print::resetSpeed()
{
    if (m_speed <= 50) {
        m_speed = 50;
    } else if (m_speed >= 150) {
        m_speed = 150;
    }
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.u5 = m_speed;
    setPrintSetInfo(info);
    ui->labelSpeed->setText(QString().number(m_speed) + "%");
    m_serial->setAsynGcodeAdjustSpeed("M220 S" + QString().number(m_speed));
    m_serial->setSpeedPrinting(m_speed);
    update();
}

// ADDRESS: FIRMWAREEXE 0x00131c70
// SYMBOL: _ZN5Print20getPrintFilePathNameEv
QString Print::getPrintFilePathName()
{
    QString suffix = m_rawFilePath.split("/").last().split('.').last().trimmed();
    if (suffix == "3mf") {
        return m_filePath;
    }
    return m_rawFilePath;
}

// ADDRESS: FIRMWAREEXE 0x00134684
// SYMBOL: _ZN5Print10startPrintEv
void Print::startPrint()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "start print";
    m_serial->initPrint(m_isRecoveryPrint);
    m_serial->printFileTemperature(m_printTemp);
    QTimer::singleShot(3000, this, SLOT(delayStartPrint()));
}

// ADDRESS: FIRMWAREEXE 0x001357ac
// SYMBOL: _ZN5Print12slot_endM114E7QString
void Print::slot_endM114(QString file)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << file;
    ui->end->setText(file);
    update();
}

// ADDRESS: FIRMWAREEXE 0x001358e8
// SYMBOL: _ZN5Print12slot_setM114E7QString
void Print::slot_setM114(QString file)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << file;
    ui->set->setText(file);
    update();
}

// ADDRESS: FIRMWAREEXE 0x00135a24
// SYMBOL: _ZN5Print20slot_closeDataWidgetEv
void Print::slot_closeDataWidget()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    ui->widgetAllPrint->show();
    ui->widgetCalData->hide();
    ui->framePrePrint->hide();
    ui->framePrint->show();
}

// ADDRESS: FIRMWAREEXE 0x001380b8
// SYMBOL: _ZN5Print18doCoolLeftFanValueEf
void Print::doCoolLeftFanValue(float value)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "value: " << value;
    m_coolLeftFan = value;
}

// ADDRESS: FIRMWAREEXE 0x00138350
// SYMBOL: _ZN5Print17closePrintPthreadEm
void Print::closePrintPthread(unsigned long threadId)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "threadId: " << threadId;
    if (threadId != 0) {
        pthread_cancel(threadId);
        pthread_join(threadId, 0);
    }
}

// ADDRESS: FIRMWAREEXE 0x00138fb0
// SYMBOL: _ZN5Print22printCompletedPowerOffEv
void Print::printCompletedPowerOff()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    ffsdk::FileManager::removeDir(QString("/data/3mf/model").toStdString(), true);
    m_serial->sendGcodeCmd("SET_PIN PIN=power_off VALUE=0", true, API_TYPE_0, false, false);
}

// ADDRESS: FIRMWAREEXE 0x00139e18
// SYMBOL: _ZN5Print20doFlashPrintSetSpeedEi
void Print::doFlashPrintSetSpeed(int speed)
{
    qDebug() << __FUNCTION__ << "speed: " << speed;
    m_speed = speed;
    resetSpeed();
}

// ADDRESS: FIRMWAREEXE 0x0013b130
// SYMBOL: _ZN5Print12getTempValueEi
void Print::getTempValue(int value)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "value: " << value;
    switch (m_tempType) {
    case TEMP_EXTRUDER_L:
        m_serial->setRightNozzleTemp(value);
        break;
    case TEMP_PLATFORM:
        m_serial->setPlatformHeat(value);
        break;
    case TEMP_EXTRUDER_R:
        m_serial->setLeftNozzleTemp(value);
        break;
    default:
        break;
    }
    disconnect(SetTempDialog::instSetTempDialog, SIGNAL(sig_sendValue(int)), this, SLOT(getTempValue(int)));
}

// ADDRESS: FIRMWAREEXE 0x0013c25c
// SYMBOL: _ZN5Print32homeGcodeLoadedDoRecoveryExcludeEv
void Print::homeGcodeLoadedDoRecoveryExclude()
{
    if (!m_hasRecoveryExclude)
        return;
    m_hasRecoveryExclude = false;
    updateExcludeList(m_exclude);
    qDebug() << __FUNCTION__ << 2525 << " recovery exclude objects resent";
}

// ADDRESS: FIRMWAREEXE 0x0014182c
// SYMBOL: _ZN5Print21homePrintHappendErrorEv
void Print::homePrintHappendError()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    clearLevelPrintData();
    if (getConfigFile()->configFile()->getBuzzerStatus()) {
        buzzerPlay::getInstance("pwm6")->start();
        buzzerPlay::getInstance("pwm6")->play(buzzerPlay::TUNE_1);
    }
    setMainWindowButtonEnable(true, true, true, true, true, true);
    MainWindow::instMainWindow->m_flashClient->doCmdCancel();
    MainWindow::instMainWindow->m_polarClient->sendCancelStatus();
    MainWindow::instMainWindow->setPrinterStatusManager(PRINTER_STATUS_3);
    MainWindow::instMainWindow->resetIsError();
    m_printStatus = 0;
    m_flag_64 = false;
    m_bPrepared = false;
    MainWindow::instMainWindow->setExtruderType(EXTRUDER_TYPE_1);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00147198
// SYMBOL: _ZN5Print20doPrintFileDetailMsgEv
void Print::doPrintFileDetailMsg()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    QString filePath = m_filePath;
    getPrintFileDetailMsg(filePath);
}
