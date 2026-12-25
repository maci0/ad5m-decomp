#include <pthread.h>
#include <stdint.h>
#include <string>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QProgressBar>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

static const char _rodata_anchor_print_w25[] = "x";
extern "C" const char *_get_rodata_anchor_print_w25() { return _rodata_anchor_print_w25; }

namespace ffsdk {
class Mutex {};
class MutexLocker {
public:
    MutexLocker(Mutex *m);
    ~MutexLocker();
private:
    Mutex *m_mutex;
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

enum Machine_Status {
    Machine_Status_0 = 0,
    Machine_Status_1 = 1,
    Machine_Status_2 = 2,
    Machine_Status_3 = 3
};

enum Move_Mode {
    Move_Mode_0 = 0,
    Move_Mode_1 = 1
};

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setMainMachineStatus(Machine_Status status);
    void setMoveMode(Move_Mode mode);
    void setPrintProgressValue(float value);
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
    static void showDialog();
};

class Config {
public:
    int getCameraVideoStatus();
    int getCameraStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

struct PrintSetInfo {
    std::string m_s0;        // +0x00
    float m_progress;        // +0x04
    int m_f08;               // +0x08
    int m_layer;             // +0x0c
    int m_f10;               // +0x10
    int m_f14;               // +0x14
    int m_f18;               // +0x18
    int m_f1c;               // +0x1c
    int m_f20;               // +0x20
    int m_chamberFan;        // +0x24
    int m_f28;               // +0x28
    int m_f2c;               // +0x2c
    std::string m_s1;        // +0x30
    std::string m_s2;        // +0x34
};

class SerialObject {
public:
    void pauseBuild();
    float getNozzleRightTargetTemp();
    float getBedTargetTemp();
    void setRightNozzleTemp(int temp);
    void setPlatformHeat(int temp);
};

void *pthreadUncompressPrint(void *arg);

namespace Ui {
class Print {
public:
    uint8_t pad00[0xb0];
    QPushButton *btn_pause;         // +0xb0
    uint8_t padb4[0xbc - 0xb4];
    QPushButton *btn_resume;        // +0xbc
    QProgressBar *progressBar;      // +0xc0
    QLabel *label_state;            // +0xc4
    QLabel *label_progress;         // +0xc8
    uint8_t padcc[0x1ac - 0xcc];
    QLabel *label_chamberFan;       // +0x1ac
};
} // namespace Ui

class Print : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    uint8_t pad14[0x2c - 0x14];
    Ui::Print *ui;                  // +0x2c
    bool m_isCancel;                // +0x30
    uint8_t pad31[0x38 - 0x31];
    ffsdk::Mutex m_mutex;           // +0x38
    uint8_t pad39[0x60 - 0x39];
    SerialObject *m_serial;         // +0x60
    uint8_t pad64[0x65 - 0x64];
    bool m_prepared;                // +0x65
    uint8_t pad66[0xac - 0x66];
    bool m_ac;                      // +0xac
    uint8_t padad[0xe8 - 0xad];
    int m_pauseNozzleTemp;          // +0xe8
    int m_ec;                       // +0xec
    int m_pauseBedTemp;             // +0xf0
    uint8_t padf4[0x100 - 0xf4];
    float m_progress;               // +0x100
    bool m_isLocal;                 // +0x104
    uint8_t pad105[0x110 - 0x105];
    Enum_Print_State m_printState;  // +0x110
    int m_printMode;                // +0x114
    uint8_t pad118[0x3e4 - 0x118];
    float m_chamberFan;             // +0x3e4

    void showPrintState(Enum_Print_State state);
    void printPauseToMain();
    void getPrintSetInfo(PrintSetInfo &info);
    void setPrintSetInfo(PrintSetInfo &info);
    void collectPrintImage(int progress, bool flag);

    void homePrintPause();
    void on_pause_clicked();
    void doChamberFanValue(float value);
    void doEndUncompress(int ret);
    void showPrintProgress(float progress, bool flag);
    void startPthreadUncompress();
};

// ADDRESS: FIRMWAREEXE 0x001384cc
// SYMBOL: _ZN5Print14homePrintPauseEv
void Print::homePrintPause()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    if (m_printState == Print_State_Stop || m_isCancel) {
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << " has been cancel";
        return;
    }
    m_printState = Print_State_Pause;
    QString msg = tr("Pause...");
    if (OneLableDialog::instOneLableDialog) {
        OneLableDialog::instOneLableDialog->setLabelText(msg);
    } else {
        OneLableDialog::instOneLableDialog = new OneLableDialog(msg);
        OneLableDialog::instOneLableDialog->setVisible(true);
    }
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_3);
    QTimer::singleShot(500, this, "1delayPauseStatus()");
}

// UNPROMOTED: FIRMWAREEXE 0x00139620
// UNPROMOTED_SYMBOL: _ZN5Print16on_pause_clickedEv
void Print::on_pause_clicked()
{
    ffsdk::MutexLocker locker(&m_mutex);
    showPrintState(m_printState);
    if (m_prepared) {
        if (m_printMode != 0) {
            if (m_printState != Print_State_Stop && m_printState != Print_State_Complete
                && m_printState != Print_State_Pause && m_printState != Print_State_Paused
                && !(m_printMode == 2 && m_printState == Print_State_Resuming)
                && ui->btn_pause->isEnabled()) {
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
            }
        }
    } else {
        QString msg = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->setVisible(true);
    }
}

// UNPROMOTED: FIRMWAREEXE 0x00137d74
// UNPROMOTED_SYMBOL: _ZN5Print17doChamberFanValueEf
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

// UNPROMOTED: FIRMWAREEXE 0x00136930
// UNPROMOTED_SYMBOL: _ZN5Print15doEndUncompressEi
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

// UNPROMOTED: FIRMWAREEXE 0x001379bc
// UNPROMOTED_SYMBOL: _ZN5Print17showPrintProgressEfb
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

// UNPROMOTED: FIRMWAREEXE 0x00135b60
// UNPROMOTED_SYMBOL: _ZN5Print22startPthreadUncompressEv
void Print::startPthreadUncompress()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    if (!m_isLocal) {
        CloudDecompressingDialog::showDialog();
    } else {
        QString msg = tr("Extracting file,please wait...");
        if (UncompressPrint::instUncompressPrint) {
            UncompressPrint::instUncompressPrint->setLabelText(msg);
        } else {
            UncompressPrint::instUncompressPrint = new UncompressPrint(msg, 0);
        }
        UncompressPrint::instUncompressPrint->setVisible(true);
        repaint();
        QCoreApplication::processEvents();
    }
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x400000);
    if (pthread_create(&tid, &attr, pthreadUncompressPrint, this) != 0) {
        qCritical() << "../source/UI/print.cpp" << __FUNCTION__ << "create pthread error";
        UncompressPrint::instUncompressPrint->setVisible(false);
        UncompressPrint::instUncompressPrint->close();
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}
