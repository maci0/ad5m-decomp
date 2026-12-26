#include <cstdio>
#include <cstring>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <pthread.h>
#include <stdint.h>
#include <string>
#include <unistd.h>
#include <vector>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QIODevice>
#include <QtCore/QList>
#include <QtCore/QMap>
#include <QtCore/QMetaObject>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QMainWindow>
#include <QtGui/QMovie>
#include <QtGui/QProgressBar>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

namespace Json {
enum ValueType {
    nullValue = 0
};

class Value {
public:
    class CZString {
    public:
        struct StringStorage {
            unsigned policy_ : 2;
            unsigned length_ : 30;
        };
        const char *cstr_;
        union {
            unsigned int index_;
            StringStorage storage_;
        };
        bool operator<(const CZString &other) const;
    };
    typedef std::map<CZString, Value> ObjectValues;
    struct CommentInfo {
        char *comment_;
        ~CommentInfo();
    };
    union ValueHolder {
        int64_t int_;
        uint64_t uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_;
    } value_;
    struct {
        unsigned int value_type_ : 8;
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_;
    ptrdiff_t start_;
    ptrdiff_t limit_;

    Value(ValueType type = nullValue);
    Value(const Value &other);
    ~Value();
    Value &operator[](unsigned int index);
    Value &operator[](const char *key);
    unsigned int size() const;
    bool isObject() const;
    float asFloat() const;
};

class Reader {
public:
    struct ErrorInfo {
        uint8_t token_[0x0c];
        std::string message_;
        uint8_t extra_[0x04];
    };
    struct Features {
        bool allowComments_;
        bool strictRoot_;
        bool allowDroppedNullPlaceholders_;
        bool allowNumericKeys_;
    };
    typedef std::deque<Value *> Nodes;
    Nodes nodes_;
    std::deque<ErrorInfo> errors_;
    std::string document_;
    const char *begin_;
    const char *end_;
    const char *current_;
    const char *lastValueEnd_;
    Value *lastValue_;
    std::string commentsBefore_;
    Features features_;
    bool collectComments_;

    Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);
};
} // namespace Json

namespace ffsdk {
class Mutex {
public:
    ~Mutex();
    void lock();
    void unlock();
private:
    uint8_t pad[0x18];
};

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

template <typename T>
Mutex Singleton<T>::m_mutex;
template <typename T>
std::unique_ptr<T> Singleton<T>::m_instance;

class FileManager {
public:
    static bool exists(const std::string &path);
    static void removeDir(const std::string &path, bool recursive);
    static bool mkdir(const std::string &path);
    static int copy(const std::string &src, const std::string &dst, const std::function<void(int, int)> &cb = std::function<void(int, int)>());
};

class Zip {
public:
    static int uncompress(const std::string &zipPath, const std::string &outDir, const std::string &pwd);
};
} // namespace ffsdk

enum Enum_Print_State {
    Print_State_None = 0,
    Print_State_Heating = 1,
    Print_State_Play = 2,
    Print_State_Pause = 3,
    Print_State_Paused = 4,
    Print_State_Resuming = 5,
    Print_State_Stop = 6,
    Print_State_Complete = 7
};

enum APIType {
    API_TYPE_0 = 0
};

enum ExtruderType {
    EXTRUDER_1 = 1,
    EXTRUDER_2 = 2
};

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2
};

enum Machine_Status {
    Machine_Status_0 = 0,
    Machine_Status_1 = 1,
    Machine_Status_2 = 2,
    Machine_Status_3 = 3,
    Machine_Status_9 = 9,
    Machine_Status_13 = 13
};

enum Move_Mode {
    Move_Mode_0 = 0,
    Move_Mode_1 = 1
};

struct FanInfo {
    uint8_t pad00;
    bool isRightCoolFanOpen;
    bool isChamberFanOpen;
    bool isFanOpen;
    bool isLedOpen;
    bool isTvocFanOpen;
};

class FanRunInfo {
public:
    uint8_t pad00[0x24];
    FanRunInfo();
    ~FanRunInfo();
    FanInfo &getFanInfo();
};

namespace std {
template <>
struct default_delete<FanRunInfo> {
    static __attribute__((noinline)) void destroy(FanRunInfo *p) {
        delete p;
    }
    void operator()(FanRunInfo *p) const {
        destroy(p);
    }
};
} // namespace std

struct PrintSetInfo {
    std::string m_s0;        // +0x00
    float m_progress;        // +0x04
    int m_f08;               // +0x08
    int m_layer;             // +0x0c
    int m_f10;               // +0x10
    int m_f14;               // +0x14
    int m_f18;               // +0x18
    int m_f1c;               // +0x1c
    float m_zOffset;         // +0x20
    int m_chamberFan;        // +0x24
    int m_f28;               // +0x28
    float m_f2c;             // +0x2c
    std::string m_s1;        // +0x30
    std::string m_s2;        // +0x34
};

struct PrintContinueConfig {
    QString powerFlag;
    QString fileName;
    QString position;
    QString position2;
    int lineNum;
    float zOffset;
    float eOffset;
    int speedOffset;
    int nozzleLeftTemp;
    int nozzleRightTemp;
    int bedTemp;
    int chamberTemp;
    int extruderUsed;
    QString polarId;
    QString leftFan;
    QString rightFan;
    QString chamberFan;
    QString clearFan;
    QString zAdjust;
    int gcodeTime;
    QString appJobId;
    QString appThum;
    QString absolute_extrude;
    QString levelPrint;
    int platerId;
    int filePos;
    QString excludeObjects;
};

class CPowerSavingModeFile {
public:
    int getPowerSavingMode(PrintContinueConfig &cfg);
};

CPowerSavingModeFile &PowerSavingModeFile();

struct MFConfig {
    int f00;
    QString s04;
    QString s08;
};

void read3mfConfig(QString filePath, QMap<int, MFConfig> &configMap);

class Config {
public:
    void setPrinterTotalTime(int t);
    bool getRightFilamentDetect();
    int getCameraVideoStatus();
    int getCameraStatus();
    float getzProbeOffset();
    void setzProbeOffset(float val);
    bool getBuzzerStatus();
    bool getPowerStatus();
    int getPowerDelayTime();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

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

enum PrinterStatusManager {
    PrinterStatusManager_1 = 1,
    PrinterStatusManager_3 = 3,
    PrinterStatusManager_6 = 6
};

class FlashClient {
public:
    void doCmdPause();
    void doCmdResume();
    void doCmdCancel();
    void completePrint();
};

class PolarClient {
public:
    void sendPauseStatus();
    void sendResumeStatus();
    void sendCancelStatus();
    void sendCompleteStatus();
};

class AppClient {
public:
    void appFastUpdateStatus();
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    uint8_t pad14[0x144 - sizeof(QMainWindow)];
    AppClient *m_appClient;         // +0x144
    uint8_t pad148[0x2d8 - 0x148];
    PolarClient *m_polarClient;     // +0x2d8
    uint8_t pad2dc[0x2e0 - 0x2dc];
    FlashClient *m_flashClient;     // +0x2e0
    float getTvocValue();
    void mainClearAppJobId();
    void setPrintFileName(QString name);
    int setPrintTimeUsed(int t);
    void setPrintBuildTime(int t);
    void setPrintProgressValue(float value);
    void setPrintFilamentStatus(bool status);
    void setMainMachineStatus(Machine_Status status);
    void setMoveMode(Move_Mode mode);
    void setPrinterStatusManager(PrinterStatusManager mgr);
    void setExtruderType(ExtruderType type);
    void createPrintVideo(QString path);
};

class CancelDialog : public QDialog {
public:
    static CancelDialog *instCancelDialog;
    CancelDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    void setStateClear();
    uint8_t pad14[0x18 - 0x14];
};

class CompletePrintDialog : public QDialog {
public:
    static CompletePrintDialog *instCompletePrintDialog;
    CompletePrintDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    void setStateClear();
    uint8_t pad14[0x18 - 0x14];
};

class LcdProtect : public QWidget {
public:
    static LcdProtect *instLcdProtect;
};

class ResumeDialog : public QDialog {
public:
    static ResumeDialog *instResumeDialog;
};

class OneLableDialog : public QDialog {
public:
    static OneLableDialog *instOneLableDialog;
    OneLableDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
    uint8_t pad14[0x1c - 0x14];
};

class AutoCloseDialog : public QDialog {
public:
    static AutoCloseDialog *instAutoCloseDialog;
    AutoCloseDialog(QString text, int time = 2, QWidget *parent = 0);
    void setLabelText(QString text);
    uint8_t pad14[0x1c - 0x14];
};

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    ConfirmDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    uint8_t pad14[0x18 - 0x14];
};

class UncompressPrint : public QDialog {
public:
    static UncompressPrint *instUncompressPrint;
    UncompressPrint(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
    uint8_t pad14[0x28 - 0x14];
};

class CloudDecompressingDialog {
public:
    static void closeDialog();
};

class SerialObject {
public:
    bool getE0Filament();
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    bool waitArriveTemperature(bool b1, bool b2, bool b3);
    int getRealPrintSpeed();
    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_TYPE_0, bool b2 = false, bool b3 = false);
    void setRightNozzleTemp(int temp);
    void setPlatformHeat(int temp);
    void pauseBuild();
    void setAsynGcodeAdjustZ(QString cmd);
    void setzAdjustPrinting(QString val);
    void setChamberFanControl(float val);
    void setAsynGcodeAdjustChamberFan(QString cmd, QString speed);
    void setCoolRightFanControl(float val);
    void setAsynGcodeAdjustRightCoolFan(QString cmd, QString speed);
    void openInternalLoopFan();
    void openExternalLoopFan();
    void closeLoopFan();
    void startPrintPthread(QString path, bool isRecovery, bool levelPrint, int platerId);
};

namespace Ui {
class Print {
public:
    QWidget *widget_00;             // +0x00
    uint8_t pad04[0x04];
    QLabel *label_min;              // +0x08
    QLabel *label_max;              // +0x0c
    QLabel *label_10;               // +0x10
    QWidget *widget_14;             // +0x14
    QWidget *widget_18;             // +0x18
    uint8_t pad1c[0xa4 - 0x1c];
    QWidget *widget_a4;             // +0xa4
    uint8_t pada8[0xb0 - 0xa8];
    QPushButton *btn_pause;         // +0xb0
    QPushButton *btn_stop;          // +0xb4
    uint8_t padb8[0xbc - 0xb8];
    QPushButton *btn_resume;        // +0xbc
    QProgressBar *progressBar;      // +0xc0
    QLabel *label_state;            // +0xc4
    QLabel *label_progress;         // +0xc8
    QLabel *label_time;             // +0xcc
    QToolButton *btn_d0;            // +0xd0
    QWidget *widget_d4;             // +0xd4
    uint8_t padd8[0x10c - 0xd8];
    QToolButton *platform;          // +0x10c
    QToolButton *extruderL;         // +0x110
    uint8_t pad114[0x118 - 0x114];
    QWidget *widget_118;            // +0x118
    QLabel *tvocLabel;              // +0x11c
    QLabel *extruderT;              // +0x120
    QLabel *bedT;                   // +0x124
    uint8_t pad128[0x12c - 0x128];
    QToolButton *platformAdm;       // +0x12c
    QToolButton *extruderAdm;       // +0x130
    QWidget *widget_134;            // +0x134
    QLabel *bedTAdm;                // +0x138
    QLabel *extruderTAdm;           // +0x13c
    QWidget *widget_140;            // +0x140
    QWidget *widget_144;            // +0x144
    uint8_t pad148[0x150 - 0x148];
    QLabel *label_speed;            // +0x150
    uint8_t pad154[0x178 - 0x154];
    QLabel *labelZ;                 // +0x178
    uint8_t pad17c[0x180 - 0x17c];
    QLabel *labelRealSpeed;         // +0x180
    uint8_t pad184[0x19c - 0x184];
    QLabel *label_rightCoolFan;     // +0x19c
    QPushButton *exclude;           // +0x1a0
    uint8_t pad1a4[0x1ac - 0x1a4];
    QLabel *label_chamberFan;       // +0x1ac
    uint8_t pad1b0[0x1f0 - 0x1b0];
    QLabel *labelLayerTotal;        // +0x1f0
};
} // namespace Ui

struct EXCLUDE_OBJECT {
    std::string name;      // +0x00
    bool flag04;           // +0x04
    int f08;               // +0x08
    int f0c;               // +0x0c
    bool flag10;           // +0x10
    std::string path;      // +0x14
    EXCLUDE_OBJECT() : f08(0), f0c(0) {}
};

template <> void QList<EXCLUDE_OBJECT>::clear();

class Print : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    uint8_t pad14[0x2c - sizeof(QDialog)];
    Ui::Print *ui;                  // +0x2c
    bool m_isCancel;                // +0x30
    uint8_t pad31[0x34 - 0x31];
    int m_34;                       // +0x34
    ffsdk::Mutex m_mutex;           // +0x38
    uint8_t pad50[0x54 - 0x50];
    QString m_printFilePath;        // +0x54
    QString m_file58;               // +0x58
    QString m_file5c;               // +0x5c
    SerialObject *m_serial;         // +0x60
    bool m_b64;                     // +0x64
    bool m_prepared;                // +0x65
    bool m_66;                      // +0x66
    uint8_t pad67;
    pthread_mutex_t m_startMutex;   // +0x68
    QMutex m_qtMutex;               // +0x80
    uint8_t pad84[0x9a - 0x80 - sizeof(QMutex)];
    bool m_isRecovery;              // +0x9a
    bool m_9b;                      // +0x9b
    bool m_9c;                      // +0x9c
    uint8_t pad9d[0xa6 - 0x9d];
    bool m_a6;                      // +0xa6
    bool m_a7;                      // +0xa7
    bool m_a8;                      // +0xa8
    bool m_a9;                      // +0xa9
    bool m_aa;                      // +0xaa
    bool m_ab;                      // +0xab
    bool m_ac;                      // +0xac
    bool m_ad;                      // +0xad
    uint8_t padae[0xb0 - 0xae];
    QMovie *m_tvocMovie;            // +0xb0
    bool m_bB4;                     // +0xb4
    bool m_bB5;                     // +0xb5
    uint8_t padb6[0xb8 - 0xb6];
    int m_b8;                       // +0xb8
    float m_zOffset;                // +0xbc
    float m_zOffsetBase;            // +0xc0
    int m_buildTime;                // +0xc4
    int m_totalTime;                // +0xc8
    uint8_t padcc[0xe8 - 0xcc];
    int m_pauseNozzleTemp;          // +0xe8
    int m_ec;                       // +0xec
    int m_pauseBedTemp;             // +0xf0
    int m_f4;                       // +0xf4
    int m_minCounter;               // +0xf8
    bool m_showRemaining;           // +0xfc
    uint8_t padfd[0x100 - 0xfd];
    float m_progress;               // +0x100
    bool m_isLocal;                 // +0x104
    uint8_t pad105[0x10c - 0x105];
    QString m_filamentType;         // +0x10c
    Enum_Print_State m_printState;  // +0x110
    int m_printMode;                // +0x114
    int m_118;                      // +0x118
    uint8_t pad11c[0x180 - 0x11c];
    float m_levelData[25][3];       // +0x180
    uint8_t pad2ac[0x3d0 - (0x180 + sizeof(float) * 75)];
    bool m_dataReply;               // +0x3d0
    uint8_t pad3d1[0x3d4 - 0x3d1];
    QTimer *m_powerOffTimer;        // +0x3d4
    uint8_t pad3d8[0x3dc - 0x3d8];
    float m_rightCoolFan;           // +0x3dc
    uint8_t pad3e0[0x3e4 - 0x3e0];
    float m_chamberFan;             // +0x3e4
    std::vector<int> m_exclude;     // +0x3e8
    uint8_t pad3f4[0x424 - (0x3e8 + sizeof(std::vector<int>))];
    QList<EXCLUDE_OBJECT> m_excludeList; // +0x424

    void sig_preparationFinished();
    std::string trim(const std::string &str);
    void getPrintSetInfo(PrintSetInfo &info);
    void setPrintSetInfo(PrintSetInfo &info);
    void collectPrintImage(int progress, bool flag);
    void showPrintState(Enum_Print_State state);
    void printPauseToMain();
    void doCancelPrint();
    void on_resume_clicked();
    void startPrint();
    void noFilament(ExtruderType type);
    void startPthreadUncompress();
    void getPrintFileDetailMsg(QString path);
    void initFanControl();

    void doPrintStateClear(std::string state);
    void checkTvocFan();
    void checkLevelEachPrint();
    void preparationFinished();
    void on_dataReply_clicked();
    QString getLayerValue();
    void homePrintRealSpeed(int speed);
    void delayPauseStatus();
    void homePrintStartSendGcode();
    void cancelDialogClose();
    void delayResumeStatus();
    std::string removeCommentPrefix(const std::string &line);
    void getTemperature();
    void doEndUncompress(int ret);
    void makeJpgDir();
    void showPrintProgress(float progress, bool flag);
    void doChamberFanValue(float value);
    void on_pause_clicked();
    void resetZOffset();
    void resetChamberFan();
    void resetCoollingFan();
    void saveLevelPrintData();
    void clearLevelPrintData();
    void setMainWindowButtonEnable(bool b1, bool b2, bool b3, bool b4, bool b5, bool b6);
    void homePrintCancel();
    void doAppPrintAction(std::string action);
    void homePrintCompleted();
    void initWidget();
    QString getPrintFilePathName();
    void delayStartPrint();
    int do3MfPrintFile();
    void getBedMeshMapValue();
    void continuePrint();
    void saveExcludeObjectsToRecovery();
    void updateExcludeList(QList<EXCLUDE_OBJECT> list);
};

// CONTEXT-ONLY (0x0012f108 _ZN5Print17doPrintStateClearESs)
void Print::doPrintStateClear(std::string state)
{
    if (state.compare("setClearPlatform") == 0) {
        if (CancelDialog::instCancelDialog) {
            CancelDialog::instCancelDialog->setStateClear();
        }
        if (CompletePrintDialog::instCompletePrintDialog) {
            CompletePrintDialog::instCompletePrintDialog->setStateClear();
        }
    }
}

// CONTEXT-ONLY (0x0012f140 _ZN5Print12checkTvocFanEv)
void Print::checkTvocFan()
{
    int tvoc = static_cast<int>(MainWindow::instMainWindow->getTvocValue());
    if (ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isTvocFanOpen) {
        if (tvoc < 30) {
            if (m_bB4) {
                m_tvocMovie->stop();
                m_tvocMovie->setFileName(":/res/icon/home/tvoc_green.gif");
                if (m_tvocMovie->state() == QMovie::NotRunning) {
                    ui->tvocLabel->setMovie(m_tvocMovie);
                    m_tvocMovie->start();
                    ui->tvocLabel->setVisible(true);
                    m_bB4 = false;
                    m_bB5 = true;
                }
            }
        } else {
            if (m_bB5) {
                m_tvocMovie->stop();
                m_tvocMovie->setFileName(":/res/icon/home/tvoc_orange.gif");
                if (m_tvocMovie->state() == QMovie::NotRunning) {
                    ui->tvocLabel->setMovie(m_tvocMovie);
                    m_tvocMovie->start();
                    ui->tvocLabel->setVisible(true);
                    m_bB5 = false;
                    m_bB4 = true;
                }
            }
        }
    } else {
        m_bB5 = true;
        m_bB4 = true;
        m_tvocMovie->stop();
        if (tvoc < 30) {
            ui->tvocLabel->setStyleSheet(
                "background-image: url(:/res/icon/home/tvoc_green.png);"
                "background-color: #343434;border:none;"
                "border-bottom-left-radius:15px;border-bottom-right-radius:15px;"
                "border-top-left-radius:0px;border-top-right-radius:0px;");
        } else {
            ui->tvocLabel->setStyleSheet(
                "background-image: url(:/res/icon/home/tvoc_orange.png);"
                "background-color: #343434;border:none;"
                "border-bottom-left-radius:15px;border-bottom-right-radius:15px;"
                "border-top-left-radius:0px;border-top-right-radius:0px;");
        }
    }
}

// CONTEXT-ONLY (0x0012f5b8 _ZN5Print19checkLevelEachPrintEv)
void Print::checkLevelEachPrint()
{
    QTimer::singleShot(10, this, "1getTemperature()");
    QTimer::singleShot(50, this, "1initWidget()");
}

// CONTEXT-ONLY (0x0012fdac _ZN5Print19preparationFinishedEv)
void Print::preparationFinished()
{
    sig_preparationFinished();
}

// CONTEXT-ONLY (0x00130150 _ZN5Print20on_dataReply_clickedEv)
void Print::on_dataReply_clicked()
{
    m_dataReply = true;
    QTimer::singleShot(10, this, "1preHeatingPrint()");
}

// CONTEXT-ONLY (0x001305b0 _ZN5Print13getLayerValueEv)
QString Print::getLayerValue()
{
    return ui->labelLayerTotal->text();
}

// CONTEXT-ONLY (0x001307fc _ZN5Print18homePrintRealSpeedEi)
void Print::homePrintRealSpeed(int speed)
{
    PrintSetInfo info;
    getPrintSetInfo(info);
    if (m_printMode == Print_State_Play) {
        QLabel *lbl = ui->labelRealSpeed;
        lbl->setText(QString().number(speed / 60) + "mm/s");
        info.m_f14 = speed / 60;
    } else {
        info.m_f14 = 0;
        ui->labelRealSpeed->setText("0mm/s");
    }
    setPrintSetInfo(info);
    update();
}

// CONTEXT-ONLY (0x00130a44 _ZN5Print16delayPauseStatusEv)
void Print::delayPauseStatus()
{
    MainWindow::instMainWindow->m_flashClient->doCmdPause();
    MainWindow::instMainWindow->m_polarClient->sendPauseStatus();
}

// CONTEXT-ONLY (0x00130a68 _ZN5Print23homePrintStartSendGcodeEv)
void Print::homePrintStartSendGcode()
{
    m_printMode = 2;
    if (ResumeDialog::instResumeDialog) {
        ResumeDialog::instResumeDialog->close();
        ResumeDialog::instResumeDialog = 0;
    }
    if (m_exclude.size() > 1) {
        ui->exclude->setVisible(true);
    } else {
        ui->exclude->setVisible(false);
    }
    update();
}

// CONTEXT-ONLY (0x00130b58 _ZN5Print17cancelDialogCloseEv)
void Print::cancelDialogClose()
{
    close();
}

// CONTEXT-ONLY (0x00130c64 _ZN5Print17delayResumeStatusEv)
void Print::delayResumeStatus()
{
    MainWindow::instMainWindow->m_flashClient->doCmdResume();
    MainWindow::instMainWindow->m_polarClient->sendResumeStatus();
}

// CONTEXT-ONLY (0x00131a08 _ZN5Print19removeCommentPrefixERKSs)
std::string Print::removeCommentPrefix(const std::string &line)
{
    std::string res = line;
    if (res.substr(0, 4) == "#*# ") {
        res = res.substr(4);
    } else if (res.substr(0, 3) == "#*#") {
        res = res.substr(3);
    }
    return trim(res);
}

// CONTEXT-ONLY (0x00134800 _ZN5Print14getTemperatureEv)
void Print::getTemperature()
{
    int curExt = m_serial->getNozzleRightRealTemp();
    int tarExt = m_serial->getNozzleRightTargetTemp();
    int curBed = m_serial->getBedRealTemp();
    int tarBed = m_serial->getBedTargetTemp();

    if (tarExt == 0) {
        ui->extruderL->setText(QString().number(curExt) + "℃");
        ui->extruderAdm->setText(QString().number(curExt) + "℃");
        if (ui->extruderTAdm->isVisible() || ui->extruderT->isVisible()) {
            ui->extruderTAdm->setVisible(false);
            ui->extruderT->setVisible(false);
        }
    } else {
        ui->extruderL->setText(QString().number(curExt) + "℃");
        ui->extruderAdm->setText(QString().number(curExt) + "℃");
        ui->extruderTAdm->setText(QString().number(tarExt) + "℃");
        ui->extruderT->setText(QString().number(tarExt) + "℃");
        if (!ui->extruderTAdm->isVisible() || !ui->extruderT->isVisible()) {
            ui->extruderTAdm->setVisible(true);
            ui->extruderT->setVisible(true);
        }
    }

    if (tarBed == 0) {
        ui->platform->setText(QString().number(curBed) + "℃");
        ui->platformAdm->setText(QString().number(curBed) + "℃");
        if (ui->bedTAdm->isVisible() || ui->bedT->isVisible()) {
            ui->bedT->setVisible(false);
            ui->bedTAdm->setVisible(false);
        }
    } else {
        ui->platform->setText(QString().number(curBed) + "℃");
        ui->platformAdm->setText(QString().number(curBed) + "℃");
        ui->bedTAdm->setText(QString().number(tarBed) + "℃");
        ui->bedT->setText(QString().number(tarBed) + "℃");
        if (!ui->bedTAdm->isVisible() || !ui->bedT->isVisible()) {
            ui->bedT->setVisible(true);
            ui->bedTAdm->setVisible(true);
        }
    }

    checkTvocFan();
    homePrintRealSpeed(m_serial->getRealPrintSpeed());

    if (m_aa && (curBed - tarBed) <= 6) {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=0");
        m_aa = false;
    }

    if (m_printState == 2) {
        m_qtMutex.lock();
        m_buildTime++;
        m_qtMutex.unlock();
        MainWindow::instMainWindow->setPrintBuildTime(m_buildTime);

        m_minCounter++;
        if (m_minCounter >= 60) {
            m_minCounter = 0;
            getConfigFile()->configFile()->setPrinterTotalTime(1);
        }

        if (m_showRemaining) {
            int rem = m_totalTime * (1.0 - m_progress);
            ui->label_time->setText(staticMetaObject.tr("Remaining: ", 0) +
                                    QString::number(rem / 3600) + "h " +
                                    QString::number((rem % 3600) / 60) + "min");
        } else {
            ui->label_time->setText(staticMetaObject.tr("Printing: ", 0) +
                                    QString::number(m_buildTime / 3600) + "h " +
                                    QString::number((m_buildTime % 3600) / 60) + "min");
        }

        if (!m_serial->getE0Filament() && getConfigFile()->configFile()->getRightFilamentDetect()) {
            noFilament(EXTRUDER_2);
            sleep(1);
        }
    }

    if (m_printMode == 1 && !m_ac) {
        if (m_serial->waitArriveTemperature(false, false, true) && !m_ad) {
            m_ad = true;
            if (m_isRecovery) {
                m_serial->setRightNozzleTemp(m_pauseNozzleTemp - 40);
            } else {
                m_serial->setRightNozzleTemp(m_pauseNozzleTemp);
            }
            sleep(1);
            QCoreApplication::processEvents();
            sleep(1);
            QCoreApplication::processEvents();
        }
        if (m_serial->waitArriveTemperature(false, true, false) && m_ad) {
            m_printMode = 2;
            startPrint();
        }
    }

    QTimer::singleShot(1000, this, SLOT(getTemperature()));
}

// CONTEXT-ONLY (0x00136930 _ZN5Print15doEndUncompressEi)
void Print::doEndUncompress(int ret)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "ret: " << ret;
    if (m_isLocal) {
        if (UncompressPrint::instUncompressPrint) {
            UncompressPrint::instUncompressPrint->setVisible(false);
            UncompressPrint::instUncompressPrint->close();
            UncompressPrint::instUncompressPrint = 0;
            qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "UncompressPrint::instUncompressPrint will close";
        }
    } else {
        CloudDecompressingDialog::closeDialog();
    }
    repaint();
    QCoreApplication::processEvents();
    if (ret < 0) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("File error"), tr("Ok"), 0);
        ConfirmDialog::instConfirmDialog->setVisible(true);
        close();
    }
    QTimer::singleShot(100, this, "1doPrintFileDetailMsg()");
}

// CONTEXT-ONLY (0x00136cbc _ZN5Print10makeJpgDirEv)
void Print::makeJpgDir()
{
    QFileInfo fi(m_printFilePath);
    QString baseName = fi.baseName().trimmed();
    if (baseName.contains(" ")) {
        baseName.replace(" ", " ");
    }
    QString dir = QString("/data/camera/jpeg") + "/" + baseName;
    if (ffsdk::FileManager::exists(dir.toStdString())) {
        if (m_isRecovery) {
            qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "Recovery Print Not removeDir";
        } else {
            ffsdk::FileManager::removeDir(dir.toStdString(), true);
            if (!ffsdk::FileManager::mkdir(dir.toStdString())) {
                qCritical() << "../source/UI/print.cpp" << __FUNCTION__ << "create video folder:" << dir << "\n";
            }
        }
    } else {
        ffsdk::FileManager::mkdir(dir.toStdString());
    }
}

// CONTEXT-ONLY (0x001379bc _ZN5Print17showPrintProgressEfb)
void Print::showPrintProgress(float progress, bool flag)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "progress: " << progress;
    if (progress > 0.99) {
        m_progress = 1.0f;
    } else {
        m_progress = progress;
    }
    MainWindow::instMainWindow->setPrintProgressValue(m_progress);
    int pct = (int)(m_progress * 100.0f);
    if (pct < 1) {
        pct = 1;
    }
    ui->progressBar->setValue(pct);
    ui->label_progress->setText(QString().number(pct) + "%");
    if (getConfigFile()->configFile()->getCameraVideoStatus()
        && getConfigFile()->configFile()->getCameraStatus()) {
        collectPrintImage(pct, flag);
    }
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_progress = m_progress;
    setPrintSetInfo(info);
    update();
}

// CONTEXT-ONLY (0x00137d74 _ZN5Print17doChamberFanValueEf)
void Print::doChamberFanValue(float value)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "value: " << value;
    m_chamberFan = value;
    ui->label_chamberFan->setText(QString().number((int)(value * 100.0f)) + "%");
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_chamberFan = (int)(m_chamberFan * 100.0f);
    setPrintSetInfo(info);
    update();
}

// CONTEXT-ONLY (0x00139620 _ZN5Print16on_pause_clickedEv)
void Print::on_pause_clicked()
{
    ffsdk::MutexLocker locker(&m_mutex);
    showPrintState(m_printState);
    if (m_prepared) {
        if (m_printMode == 0) {
            return;
        }
        if (m_printState == Print_State_Pause || m_printState == Print_State_Paused
            || m_printState == Print_State_Stop || m_printState == Print_State_Complete) {
            return;
        }
        if (m_printMode == 2 && m_printState == Print_State_Resuming) {
            return;
        }
        if (!ui->btn_pause->isEnabled()) {
            return;
        }
        m_ac = true;
        ui->btn_pause->setVisible(false);
        ui->btn_resume->setVisible(true);
        m_printState = Print_State_Pause;
        MainWindow::instMainWindow->setMoveMode(Move_Mode_1);
        MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_3);
        if (m_printMode == 1) {
            int nozzleTemp = (int)m_serial->getNozzleRightTargetTemp();
            int bedTemp = (int)m_serial->getBedTargetTemp();
            if (nozzleTemp > 50) {
                m_pauseNozzleTemp = nozzleTemp;
            }
            if (bedTemp > 20) {
                m_pauseBedTemp = bedTemp;
            }
            m_serial->setRightNozzleTemp(0);
            m_serial->setPlatformHeat(0);
            QString msg = tr("Paused");
            if (AutoCloseDialog::instAutoCloseDialog) {
                AutoCloseDialog::instAutoCloseDialog->setLabelText(msg);
            } else {
                AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
            }
            AutoCloseDialog::instAutoCloseDialog->setVisible(true);
            QTimer::singleShot(500, this, "1delayPauseStatus()");
            ui->label_state->setText(tr("- Paused -"));
            MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_2);
            printPauseToMain();
            m_printState = Print_State_Paused;
        } else {
            QString msg = tr("Pause...");
            if (OneLableDialog::instOneLableDialog) {
                OneLableDialog::instOneLableDialog->setLabelText(msg);
            } else {
                OneLableDialog::instOneLableDialog = new OneLableDialog(msg, 0);
                OneLableDialog::instOneLableDialog->setVisible(true);
            }
            m_serial->pauseBuild();
        }
    } else {
        QString msg = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->setVisible(true);
    }
}

// CONTEXT-ONLY (0x00139f3c _ZN5Print12resetZOffsetEv)
void Print::resetZOffset()
{
    qDebug() << "../source/UI/print.cpp" << __func__ << "==================" << m_zOffset;
    if (m_zOffset < -5.0f) {
        m_zOffset = -5.0f;
    } else if (m_zOffset > 5.0f) {
        m_zOffset = 5.0f;
    }
    m_serial->setAsynGcodeAdjustZ(
        "SET_GCODE_OFFSET Z=" + QString().number(m_zOffset, 'f', 3) + " MOVE=1");
    qDebug() << __func__ << "send offset : " << m_zOffset << " adjust: " << m_zOffsetBase;
    if (m_zOffset > 0 && m_zOffset < 0.009999) {
        m_zOffset = 0;
    } else if (m_zOffset > -0.00999 && m_zOffset < 0) {
        m_zOffset = 0;
    }
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_zOffset = m_zOffset + m_zOffsetBase;
    setPrintSetInfo(info);
    ui->labelZ->setText(QString().number(m_zOffset + m_zOffsetBase, 'f', 3) + "mm");
    m_serial->setzAdjustPrinting(QString().number(m_zOffset + m_zOffsetBase, 'f', 3));
    getConfigFile()->configFile()->setzProbeOffset(m_zOffset + m_zOffsetBase);
    update();
}

// CONTEXT-ONLY (0x0013a510 _ZN5Print15resetChamberFanEv)
void Print::resetChamberFan()
{
    if (m_chamberFan < 0.1) {
        m_chamberFan = 0.0f;
    } else if (m_chamberFan > 1.0f) {
        m_chamberFan = 1.0f;
    }
    qDebug() << QString(__func__) << QString("chamberFan:") << m_chamberFan;
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_chamberFan = static_cast<int>(m_chamberFan * 100.0f);
    setPrintSetInfo(info);
    m_serial->setChamberFanControl(m_chamberFan);
    ui->label_chamberFan->setText(QString().number(static_cast<int>(m_chamberFan * 100.0f)) + "%");
    m_serial->setAsynGcodeAdjustChamberFan(
        "SET_FAN_SPEED FAN=chamber_fan SPEED=" + QString().number(m_chamberFan),
        QString().number(m_chamberFan));
    if (m_chamberFan > 0.0f) {
        ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isChamberFanOpen = true;
    } else {
        ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isChamberFanOpen = false;
    }
    update();
}

// CONTEXT-ONLY: FIRMWAREEXE 0x0013aa88 _ZN5Print16resetCoollingFanEv
void Print::resetCoollingFan()
{
    if (m_rightCoolFan < 0.1) {
        m_rightCoolFan = 0.0f;
    } else if (m_rightCoolFan > 1.0f) {
        m_rightCoolFan = 1.0f;
    }
    qDebug() << QString(__func__) << QString("rightCoolFan:") << m_rightCoolFan;
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_f28 = static_cast<int>(m_rightCoolFan * 100.0f);
    setPrintSetInfo(info);
    m_serial->setCoolRightFanControl(m_rightCoolFan);
    ui->label_rightCoolFan->setText(QString().number(static_cast<int>(m_rightCoolFan * 100.0f)) + "%");
    m_serial->setAsynGcodeAdjustRightCoolFan(
        "M106 S" + QString().number(m_rightCoolFan * 255.0f) + " T0",
        QString().number(m_rightCoolFan));
    if (m_rightCoolFan > 0.0f) {
        ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isRightCoolFanOpen = true;
    } else {
        ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isRightCoolFanOpen = false;
    }
    update();
}

// CONTEXT-ONLY (0x0013eb80 _ZN5Print18saveLevelPrintDataEv)
void Print::saveLevelPrintData()
{
    QString points[25];
    for (int i = 0; i < 25; i++) {
        float avg = (m_levelData[i][0] + m_levelData[i][1] + m_levelData[i][2]) / 3.0 + 0.25;
        points[i] = QString().number(avg, 'f', 6);
    }

    QFile file("/opt/config/levelPrint.cfg");
    if (file.exists()) {
        file.remove();
        sync();
    }

    QStringList list;
    list.append("#*#\n");
    list.append("#*# [bed_mesh default]\n");
    list.append("#*# version = 1\n");
    list.append("#*# points =\n");
    list.append("#*#       " + points[0] + ", " + points[1] + ", " + points[2] + ", " + points[3] + ", " + points[4] + "\n");
    list.append("#*#       " + points[9] + ", " + points[8] + ", " + points[7] + ", " + points[6] + ", " + points[5] + "\n");
    list.append("#*#       " + points[10] + ", " + points[11] + ", " + points[12] + ", " + points[13] + ", " + points[14] + "\n");
    list.append("#*#       " + points[19] + ", " + points[18] + ", " + points[17] + ", " + points[16] + ", " + points[15] + "\n");
    list.append("#*#       " + points[20] + ", " + points[21] + ", " + points[22] + ", " + points[23] + ", " + points[24] + "\n");
    list.append("#*# x_count = 5\n");
    list.append("#*# y_count = 5\n");
    list.append("#*# mesh_x_pps = 3\n");
    list.append("#*# mesh_y_pps = 3\n");
    list.append("#*# algo = bicubic\n");
    list.append("#*# tension = 0.20000000000000001\n");
    list.append("#*# min_x = -105.0\n");
    list.append("#*# max_x = 105.0\n");
    list.append("#*# min_y = -105.0\n");
    list.append("#*# max_y = 105.0\n");
    list.append("#*#\n");

    file.open(QIODevice::ReadWrite | QIODevice::Truncate);
    for (int i = 0; i < list.size(); i++) {
        file.write(list.at(i).toStdString().c_str());
    }
    sync();
    file.close();
}

// CONTEXT-ONLY (0x00141a94 _ZN5Print15homePrintCancelEv)
void Print::homePrintCancel()
{
    qDebug() << "../source/UI/print.cpp" << __func__;
    if (OneLableDialog::instOneLableDialog) {
        OneLableDialog::instOneLableDialog->close();
        OneLableDialog::instOneLableDialog = 0;
    }
    if (ResumeDialog::instResumeDialog) {
        ResumeDialog::instResumeDialog->close();
        ResumeDialog::instResumeDialog = 0;
    }
    clearLevelPrintData();
    if (getConfigFile()->configFile()->getBuzzerStatus()) {
        buzzerPlay::getInstance("pwm6")->start();
        buzzerPlay::getInstance("pwm6")->play(buzzerPlay::TUNE_1);
    }
    ffsdk::FileManager::removeDir(QString("/data/3mf/model").toStdString(), true);
    setMainWindowButtonEnable(true, true, true, true, true, true);
    QString msg;
    if (m_a7) {
        msg = tr("Level probe can not clear.\nPlease check the level probe.");
    } else if (m_a6) {
        msg = tr("Level probe no trigger.\nPlease check the level probe.");
    } else if (m_a8) {
        msg = tr("Calibration data is error!\nMax-Min>1.5mm\nPlease clear platform and extruder.\nThen try again.");
    } else if (m_a9) {
        msg = tr("Print file out of range.");
    } else {
        msg = tr("Printing cancelled.");
    }
    MainWindow::instMainWindow->m_flashClient->doCmdCancel();
    MainWindow::instMainWindow->m_polarClient->sendCancelStatus();
    MainWindow::instMainWindow->setPrinterStatusManager(PrinterStatusManager_3);
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_9);
    m_printState = Print_State_Stop;
    m_b64 = false;
    m_prepared = false;
    MainWindow::instMainWindow->setExtruderType(EXTRUDER_1);
    if (CancelDialog::instCancelDialog) {
        CancelDialog::instCancelDialog->setLabelText(Icon_Type_1, msg);
    } else {
        CancelDialog::instCancelDialog = new CancelDialog(Icon_Type_1, msg, tr("Ok"), 0);
    }
    connect(CancelDialog::instCancelDialog, SIGNAL(sig_close()), this, SLOT(cancelDialogClose()));
    CancelDialog::instCancelDialog->setVisible(true);
    close();
    QCoreApplication::processEvents();
}

// CONTEXT-ONLY (0x00142f6c _ZN5Print16doAppPrintActionESs)
void Print::doAppPrintAction(std::string action)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "action: " << QString::fromStdString(action);
    showPrintState(m_printState);
    if (m_isCancel) {
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "has cancel ignore command ";
        return;
    }

    if (action == "cancel") {
        if (m_printState == Print_State_Stop || m_printState == Print_State_Complete) {
            return;
        }
        m_isCancel = true;
        doCancelPrint();
    } else if (action == "continue") {
        if (m_printState == Print_State_Paused) {
            on_resume_clicked();
        }
    } else if (action == "pause") {
        if (m_printState == Print_State_Stop || m_printState == Print_State_Complete ||
            m_printState == Print_State_Pause || m_printState == Print_State_Paused) {
            return;
        }
        on_pause_clicked();
    }
}

// CONTEXT-ONLY (0x00143738 _ZN5Print18homePrintCompletedEv)
void Print::homePrintCompleted()
{
    qDebug() << "../source/UI/print.cpp" << __func__;
    clearLevelPrintData();
    if (getConfigFile()->configFile()->getBuzzerStatus()) {
        buzzerPlay::getInstance("pwm6")->start();
        buzzerPlay::getInstance("pwm6")->play(buzzerPlay::TUNE_1);
    }
    if (getConfigFile()->configFile()->getPowerStatus()) {
        int delayMin = getConfigFile()->configFile()->getPowerDelayTime();
        if (m_powerOffTimer && m_powerOffTimer->timerId() < 0) {
            m_powerOffTimer->setInterval(delayMin * 60000);
            m_powerOffTimer->start();
        }
    }
    MainWindow::instMainWindow->setMoveMode(Move_Mode_1);
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_13);
    m_printState = Print_State_Complete;
    MainWindow::instMainWindow->setExtruderType(EXTRUDER_1);
    MainWindow::instMainWindow->setPrintProgressValue(1.0f);
    MainWindow::instMainWindow->m_flashClient->completePrint();
    MainWindow::instMainWindow->m_polarClient->sendCompleteStatus();
    if (getConfigFile()->configFile()->getCameraVideoStatus() &&
        getConfigFile()->configFile()->getCameraStatus()) {
        collectPrintImage(100, false);
    }
    MainWindow::instMainWindow->setPrinterStatusManager(PrinterStatusManager_6);
    MainWindow::instMainWindow->createPrintVideo(m_printFilePath);
    if (LcdProtect::instLcdProtect) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents();
    }
    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->close();
        ConfirmDialog::instConfirmDialog = 0;
    }
    qDebug() << "../source/UI/print.cpp" << __func__ << " show CompletePrintDialog";
    QString msg = tr("Printing completed.") + "\n" + tr("Time used: ") +
                  QString::number(m_buildTime / 3600) + "h" +
                  QString::number((m_buildTime % 3600) / 60) + "min";
    if (CompletePrintDialog::instCompletePrintDialog) {
        CompletePrintDialog::instCompletePrintDialog->setLabelText(Icon_Type_2, msg);
    } else {
        CompletePrintDialog::instCompletePrintDialog = new CompletePrintDialog(Icon_Type_2, msg, tr("Ok"), 0);
    }
    connect(CompletePrintDialog::instCompletePrintDialog, SIGNAL(sig_next()), this, SLOT(completeDialogNext()));
    connect(CompletePrintDialog::instCompletePrintDialog, SIGNAL(sig_close()), this, SLOT(completeDialogClose()));
    CompletePrintDialog::instCompletePrintDialog->setVisible(true);
    close();
    QCoreApplication::processEvents();
}

// CONTEXT-ONLY (0x00146fe8 _ZN5Print10initWidgetEv)
void Print::initWidget()
{
    QString suffix = m_printFilePath.split("/").last().split('.').last().trimmed();
    QString temp;
    if (suffix == "3mf") {
        startPthreadUncompress();
    } else {
        temp = m_printFilePath;
        getPrintFileDetailMsg(temp);
    }
}

// CONTEXT-ONLY (0x00140c88 _ZN5Print15delayStartPrintEv)
void Print::delayStartPrint()
{
    pthread_mutex_lock(&m_startMutex);
    if (m_b64) {
        pthread_mutex_unlock(&m_startMutex);
        return;
    }

    ui->btn_stop->setStyleSheet("background-image: url(:/res/icon/home/stop.png);border:0px;");
    ui->btn_pause->setStyleSheet("background-image: url(:/res/icon/home/paused.png);border:0px;");
    ui->btn_stop->setEnabled(true);
    ui->btn_pause->setEnabled(true);

    PrintContinueConfig config;
    PowerSavingModeFile().getPowerSavingMode(config);
    qDebug() << "../source/UI/print.cpp" << __func__ << "powerOff: " << config.powerFlag;
    if (config.powerFlag == "ON") {
        m_isRecovery = true;
        ui->labelZ->setText(config.zAdjust + "mm");
        ui->label_speed->setText(QString().number(config.speedOffset) + "%");
        m_b8 = config.speedOffset;
        m_zOffset = config.zAdjust.toFloat(0) + m_zOffsetBase;
        if (config.levelPrint == "ON") {
            m_9c = true;
        }
        if (m_showRemaining) {
            m_buildTime = config.gcodeTime;
        } else {
            m_buildTime = 0;
        }
    } else {
        m_buildTime = 0;
        m_isRecovery = false;
    }

    MainWindow::instMainWindow->setMoveMode((Move_Mode)2);
    MainWindow::instMainWindow->setMainMachineStatus((Machine_Status)5);
    ui->label_state->setText(tr("- Printing -"));
    MainWindow::instMainWindow->setPrinterStatusManager(PrinterStatusManager_1);
    m_b64 = true;
    m_minCounter = 0;
    m_printState = Print_State_Heating;
    ui->widget_d4->setVisible(false);
    ui->widget_144->setVisible(true);

    if (getConfigFile()->configFile()->getCameraVideoStatus() &&
        getConfigFile()->configFile()->getCameraStatus()) {
        makeJpgDir();
        collectPrintImage(0, m_isRecovery);
    }

    if (m_filamentType.contains("ABS", Qt::CaseInsensitive) || m_filamentType.contains("ASA", Qt::CaseInsensitive)) {
        m_serial->openInternalLoopFan();
    } else if (m_filamentType == "None") {
        m_serial->closeLoopFan();
    } else {
        m_serial->openExternalLoopFan();
    }

    QString actualPrintName = getPrintFilePathName();
    qDebug() << __func__ << "actualPrintName: " << actualPrintName;
    QFile file(actualPrintName);
    file.close();
    sync();

    m_serial->sendGcodeCmd(
        "SET_GCODE_OFFSET Z=" + QString().number(m_zOffset, 'f', 3) + " MOVE=1",
        true, API_TYPE_0, false, false);
    qDebug() << __func__ << "send offset : " << m_zOffset << " adjust: " << m_zOffsetBase;
    m_serial->setzAdjustPrinting(QString().number(m_zOffset - m_zOffsetBase, 'f', 3));
    m_serial->startPrintPthread(actualPrintName, m_isRecovery, m_9c, m_34);

    pthread_mutex_unlock(&m_startMutex);
}

// CONTEXT-ONLY (0x00135f54 _ZN5Print14do3MfPrintFileEv)
int Print::do3MfPrintFile()
{
    qDebug() << "../source/UI/print.cpp" << __func__;
    QString suffix = m_printFilePath.split("/").last().split('.').last().trimmed();
    if (suffix == "3mf") {
        QString unPath = QString("/data/3mf/model") + "/" + QFileInfo(m_printFilePath).completeBaseName();
        qDebug() << "../source/UI/print.cpp" << __func__ << "unPath: " << unPath;
        if (!QDir(unPath).exists()) {
            ffsdk::FileManager::mkdir(unPath.toStdString());
            sync();
            int retry = 3;
            while (retry > 0) {
                qDebug() << "../source/UI/print.cpp" << __func__ << "m_fileName: " << m_printFilePath;
                qDebug() << "../source/UI/print.cpp" << __func__ << "unPath: " << unPath;
                int ret = ffsdk::Zip::uncompress(m_printFilePath.toStdString(), unPath.toStdString(), "");
                if (ret >= 0) {
                    qCritical() << "../source/UI/print.cpp" << __func__ << "compress success";
                    break;
                }
                qCritical() << "../source/UI/print.cpp" << __func__ << "uncompress error";
                ffsdk::FileManager::removeDir(QString("/data/3mf/model").toStdString(), true);
                retry--;
            }
            if (retry == 0) {
                return -1;
            }
        } else {
            qCritical() << "../source/UI/print.cpp" << __func__ << "unPath is exists";
        }

        QMap<int, MFConfig> configMap;
        read3mfConfig(unPath + "/Metadata/model_settings.config", configMap);
        for (int i = 0; i < configMap.size(); i++) {
            MFConfig cfg = configMap[i];
            if (m_34 == -1) {
                if (!cfg.s04.isEmpty() && !cfg.s08.isEmpty()) {
                    m_file58 = unPath + "/" + cfg.s04;
                    m_file5c = unPath + "/" + cfg.s08;
                    break;
                }
            } else if (m_34 == cfg.f00) {
                m_file58 = unPath + "/" + cfg.s04;
                m_file5c = unPath + "/" + cfg.s08;
                break;
            }
        }
        sync();
        qDebug() << "../source/UI/print.cpp" << __func__ << "print 3mf filaName: " << m_file58;
        qDebug() << "../source/UI/print.cpp" << __func__ << "print 3mf thumName: " << m_file5c;
    }
    sync();
    return 0;
}

// CONTEXT-ONLY: FIRMWAREEXE 0x00133acc
// CONTEXT-UNPROMOTED_SYMBOL: _ZN5Print18getBedMeshMapValueEv
void Print::getBedMeshMapValue()
{
    QString str = m_serial->sendGcodeCmd("BED_MESH_MAP", true, API_TYPE_0, false, false);
    str = QString(str.replace("mesh_map_output", ""));
    str = QString(str.replace("ok", ""));
    qDebug() << __func__ << "bed_mesh_map: " << str;

    Json::Value root;
    float zValues[25] = {0};
    Json::Reader reader;
    if (!reader.parse(str.toStdString(), root)) {
        qDebug() << __func__ << "parse register response data error\n";
        return;
    }

    if (root.isObject()) {
        Json::Value zPositions = root["z_positions"];
        int arrayNum = 0;
        for (unsigned int i = 0; i < zPositions.size(); ++i) {
            for (int j = 0; j < 5; ++j) {
                qDebug() << QString("arrayNum") << zPositions[i][j].asFloat();
                if (arrayNum <= 24) {
                    zValues[arrayNum] = zPositions[i][j].asFloat();
                }
                ++arrayNum;
            }
        }
    }

    for (int i = 24; i >= 0; --i) {
        for (int j = 0; j < i; ++j) {
            if (zValues[j] > zValues[j + 1]) {
                float tmp = zValues[j];
                zValues[j] = zValues[j + 1];
                zValues[j + 1] = tmp;
            }
        }
    }

    ui->label_min->setText(tr("Min: ") + QString().number(zValues[0]));
    ui->label_max->setText(tr("Max: ") + QString().number(zValues[24]));
}

// ADDRESS: FIRMWAREEXE 0x0014731c
// SYMBOL: _ZN5Print13continuePrintEv
void Print::continuePrint()
{
    initFanControl();
    if (m_powerOffTimer) {
        m_powerOffTimer->stop();
    }
    showPrintProgress(0.0f, false);
    qCritical() << "../source/UI/print.cpp" << __func__ << "clear jobID from continuePrint";
    MainWindow::instMainWindow->mainClearAppJobId();
    m_isRecovery = false;
    m_zOffsetBase = 0.0f;
    m_9b = false;
    m_b64 = false;
    m_prepared = false;
    m_showRemaining = false;
    m_isCancel = false;
    m_ab = false;
    m_ac = false;
    m_minCounter = 0;
    m_totalTime = 0;
    m_buildTime = 0;
    m_ec = 0;
    m_pauseNozzleTemp = 0;
    m_pauseBedTemp = 0;
    m_f4 = 0;
    m_isLocal = true;
    m_66 = true;
    m_zOffset = getConfigFile()->configFile()->getzProbeOffset();
    ui->widget_00->setVisible(false);
    ui->widget_a4->setVisible(true);
    ui->widget_14->setVisible(false);
    ui->widget_18->setVisible(false);
    ui->label_10->setText("");
    ui->widget_140->setVisible(false);
    ui->widget_140->move(0, 0);
    m_printState = Print_State_None;
    m_118 = 0;
    m_printMode = 0;
    MainWindow::instMainWindow->setMoveMode((Move_Mode)4);
    MainWindow::instMainWindow->setMainMachineStatus((Machine_Status)5);
    ui->widget_144->setVisible(true);
    ui->widget_d4->setVisible(false);
    ui->btn_stop->setEnabled(false);
    ui->btn_pause->setEnabled(false);
    ui->btn_stop->setStyleSheet("background-image: url(:/res/icon/home/stop_d.png);border:0px;");
    ui->btn_pause->setStyleSheet("background-image: url(:/res/icon/home/paused_d.png);border:0px;");
    ui->btn_stop->setEnabled(false);
    ui->btn_pause->setEnabled(false);
    ui->widget_118->setEnabled(true);
    ui->widget_134->setEnabled(true);
    MainWindow::instMainWindow->setPrintFileName(m_printFilePath);
    MainWindow::instMainWindow->setPrintTimeUsed(0);
    MainWindow::instMainWindow->setPrintBuildTime(0);
    MainWindow::instMainWindow->setPrintProgressValue(0.0f);
    MainWindow::instMainWindow->setPrintFilamentStatus(false);
    m_serial->setRightNozzleTemp(0);
    m_serial->setPlatformHeat(0);
    m_serial->sendGcodeCmd("G90", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M82", true, API_TYPE_0, false, false);
    PrintSetInfo info;
    info.m_s0 = "";
    info.m_f1c = 0;
    info.m_progress = 0.0f;
    info.m_f2c = 0.0f;
    info.m_zOffset = m_zOffset;
    info.m_f10 = 0;
    info.m_layer = 0;
    info.m_f14 = 0;
    info.m_chamberFan = 0;
    info.m_f28 = 0;
    info.m_f18 = 100;
    setPrintSetInfo(info);
    ui->labelZ->setText(QString().number(m_zOffset, 'f', 3) + "mm");
    QString temp;
    QString suffix = m_printFilePath.split("/").last().split('.').last().trimmed();
    if (suffix == "3mf") {
        temp = m_file58;
    } else {
        temp = m_printFilePath;
    }
    getPrintFileDetailMsg(temp);
}

// CONTEXT-ONLY: FIRMWAREEXE 0x001371b4 _ZN5Print17collectPrintImageEib
void Print::collectPrintImage(int progress, bool flag)
{
    if (flag) {
        return;
    }
    QString filePath;
    QString targetPath;
    QFileInfo fileInfo(m_printFilePath);
    char buf[1024];
    memset(buf, 0, sizeof(buf));
    QString baseName = fileInfo.completeBaseName().trimmed();
    if (baseName.contains(" ")) {
        baseName.replace(" ", " ");
    }
    targetPath = QString("/data/camera/jpeg") + QString("/") + baseName;
    if (!ffsdk::FileManager::exists(targetPath.toStdString())) {
        ffsdk::FileManager::mkdir(targetPath.toStdString());
        sync();
    }
    targetPath = QString("/data/camera/jpeg") + QString("/") + baseName + "/" + baseName + "_";
    sprintf(buf, "%s%03d%s", targetPath.toStdString().c_str(), progress, ".jpg");
    filePath = QString("/data/camera") + "/camera.jpg";
    int ret = 0;
    for (int i = 0; i < 5; i++) {
        ret = ffsdk::FileManager::copy(filePath.toStdString(), std::string(buf));
        if (ret == 0) {
            break;
        }
    }
    qDebug() << __func__ << " filePath : " << filePath;
    qDebug() << __func__ << " targetPath: " << QString(buf);
    if (ret != 0) {
        qWarning() << __func__ << 2300 << "collect frame failed after 5 retries, ret:" << ret << "src:" << filePath << "dst:" << QString(buf);
    }
}

// UNPROMOTED: FIRMWAREEXE 0x0013bbd4
// UNPROMOTED_SYMBOL: _ZN5Print17updateExcludeListE5QListI14EXCLUDE_OBJECTE
void Print::updateExcludeList(QList<EXCLUDE_OBJECT> list)
{
    m_excludeList.clear();
    m_excludeList = list;
    for (int i = 0; i < m_excludeList.size(); i++) {
        std::string name = m_excludeList.at(i).name;
        bool flag04 = m_excludeList.at(i).flag04;
        bool flag10 = m_excludeList.at(i).flag10;
        qDebug() << QString::fromStdString(name) << flag04 << flag10;
        if (flag04 && !flag10) {
            EXCLUDE_OBJECT newObj;
            newObj.name = name;
            newObj.flag04 = flag04;
            newObj.f08 = m_excludeList.at(i).f08;
            newObj.f0c = m_excludeList.at(i).f0c;
            newObj.flag10 = true;
            newObj.path = m_excludeList.at(i).path;
            m_excludeList.removeAt(i);
            m_excludeList.insert(i, newObj);
            QString cmd = "EXCLUDE_OBJECT NAME=" + QString::fromStdString(name);
            QString response = m_serial->sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
            qDebug() << "../source/UI/print.cpp" << __func__ << "cmd: " << cmd;
            qDebug() << "../source/UI/print.cpp" << __func__ << "response: " << response;
        }
    }
    saveExcludeObjectsToRecovery();
    ui->btn_d0->setStyleSheet("QToolButton{\nbackground-image: url(:/res/icon/dump/buildDump_c.png);\nborder:none;\n}");
    if (MainWindow::instMainWindow && MainWindow::instMainWindow->m_appClient) {
        MainWindow::instMainWindow->m_appClient->appFastUpdateStatus();
    }
}


