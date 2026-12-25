#include <stdint.h>
#include <unistd.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

static const char _rodata_anchor_print_w15[] = "x";
extern "C" const char *_get_rodata_anchor_print_w15() { return _rodata_anchor_print_w15; }

enum APIType {
    API_TYPE_0 = 0
};

enum Icon_Type {
    Icon_Type_1 = 1
};

enum Enum_Print_State {
    PRINT_STATE_0 = 0,
    PRINT_STATE_2 = 2,
    PRINT_STATE_4 = 4,
    PRINT_STATE_5 = 5,
    PRINT_STATE_6 = 6
};

enum Move_Mode {
    Move_Mode_2 = 2,
    Move_Mode_5 = 5
};

enum Machine_Status {
    Machine_Status_5 = 5,
    Machine_Status_6 = 6
};

namespace ffsdk {
class Mutex {
public:
    Mutex();
    ~Mutex();
    uint8_t pad00[0x18];
};

class MutexLocker {
public:
    explicit MutexLocker(Mutex *m);
    ~MutexLocker();
    Mutex *m_mutex;
};
} // namespace ffsdk

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    uint8_t pad14[0x18 - 0x14];
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
};

class ResumeDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ResumeDialog *instResumeDialog;
    uint8_t pad14[0x18 - 0x14];
    ResumeDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setPrintFilamentStatus(bool status);
    void setMoveMode(Move_Mode mode);
    void setMainMachineStatus(Machine_Status status);
};

class SerialObject {
public:
    float getBedRealTemp();
    void setPlatformHeat(int temp);
    void setRightNozzleTemp(int temp);
    bool checkLevelPinStatus();
    QString cmdBedCalibration();
    void homeManager(bool x, bool y, bool z);
    bool getE0Filament();
    void resumeBuild();
    QString getTemperatureStr();
    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_TYPE_0, bool b2 = false, bool b3 = false);
};

namespace Ui {
class Print {
public:
    uint8_t pad00[0xb0];
    QPushButton *btn_pause;         // +0xb0
    uint8_t padb4[0xbc - 0xb4];
    QPushButton *btn_resume;        // +0xbc
    uint8_t padc0[0xc4 - 0xc0];
    QLabel *label_state;            // +0xc4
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
    uint8_t pad50[0x60 - 0x50];
    SerialObject *m_serial;         // +0x60
    uint8_t pad64[0xa6 - 0x64];
    bool m_calErr;                  // +0xa6
    bool m_calFail;                 // +0xa7
    uint8_t pada8[0xab - 0xa8];
    bool m_ab;                      // +0xab
    bool m_ac;                      // +0xac
    uint8_t padad[0xe8 - 0xad];
    int m_nozzleTemp;               // +0xe8
    uint8_t padec[0xf0 - 0xec];
    int m_bedTemp;                  // +0xf0
    uint8_t padf4[0x110 - 0xf4];
    Enum_Print_State m_printState;  // +0x110
    int m_printMode;                // +0x114

    void showPrintState(Enum_Print_State state);
    void printBuildToMain();
    void sig_autoCalibrationComplete();

    void doAutoCalibration();
    void guiderPrintSaveValue();
    void homePrintResumeFinish(bool ok);
    void on_resume_clicked();
};

// UNPROMOTED: 0x12fab4 size 752
// UNPROMOTED_SYMBOL: _ZN5Print17doAutoCalibrationEv
void Print::doAutoCalibration()
{
    m_serial->setPlatformHeat((int)(m_serial->getBedRealTemp() - 2.0f));
    m_serial->sendGcodeCmd(QString("G1 X-100 Y-100 F12000"), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd(QString("G1 Z5 F3000"), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd(QString("M400"), true, API_TYPE_0, false, false);
    sleep(2);
    if (!m_serial->checkLevelPinStatus()) {
        m_calFail = true;
        m_serial->sendGcodeCmd(QString("G1 Z200 F3000"), true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd(QString("M400"), true, API_TYPE_0, false, false);
        m_serial->setPlatformHeat(0);
        emit sig_autoCalibrationComplete();
        return;
    }
    QString res = m_serial->cmdBedCalibration();
    if (res.contains("No trigger") || res.contains("!!")) {
        m_calErr = true;
    }
    m_serial->sendGcodeCmd(QString("M400"), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd(QString("BED_MESH_PROFILE LOAD=default"), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd(QString("G1 Z200 F3000"), true, API_TYPE_0, false, false);
    m_serial->homeManager(true, true, true);
    m_serial->sendGcodeCmd(QString("M400"), true, API_TYPE_0, false, false);
    m_serial->setPlatformHeat(0);
    emit sig_autoCalibrationComplete();
}

// UNPROMOTED: 0x13436c size 792
// UNPROMOTED_SYMBOL: _ZN5Print20guiderPrintSaveValueEv
void Print::guiderPrintSaveValue()
{
    m_serial->sendGcodeCmd(QString("BED_MESH_PROFILE SAVE=MESH_DATA"), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd(QString("BED_MESH_PROFILE REMOVE=default"), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd(QString("SAVE_CONFIG"), true, API_TYPE_0, false, false);
    sleep(5);
    int cnt = 0;
    while (true) {
        QString temp = m_serial->getTemperatureStr();
        cnt++;
        qDebug() << __FUNCTION__ << "temp: " << temp;
        bool ok = temp.contains("ok T:0", Qt::CaseInsensitive);
        if (!ok || cnt == 60) {
            break;
        }
        sleep(1);
    }
    sleep(1);
    sync();
    m_serial->sendGcodeCmd(QString("BED_MESH_PROFILE LOAD=MESH_DATA"), true, API_TYPE_0, false, false);
    sleep(1);
    sync();
    m_serial->homeManager(true, true, true);
    m_serial->sendGcodeCmd(QString("M400"), true, API_TYPE_0, false, false);
}

// ADDRESS: FIRMWAREEXE 0x00138ca0
// SYMBOL: _ZN5Print21homePrintResumeFinishEb
void Print::homePrintResumeFinish(bool ok)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    if (m_printState == PRINT_STATE_6 || m_isCancel) {
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << " has been cancel";
        return;
    }
    if (ok) {
        ui->label_state->setText(tr("- Printing -"));
    } else {
        ui->label_state->setText(tr("- Printing -"));
    }
    m_printState = PRINT_STATE_2;
    MainWindow::instMainWindow->setMoveMode(Move_Mode_2);
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_5);
    printBuildToMain();
    if (ResumeDialog::instResumeDialog) {
        ResumeDialog::instResumeDialog->close();
        ResumeDialog::instResumeDialog = 0;
    }
    update();
}

// UNPROMOTED: 0x139b24 size 756
// UNPROMOTED_SYMBOL: _ZN5Print17on_resume_clickedEv
void Print::on_resume_clicked()
{
    ffsdk::MutexLocker locker(&m_mutex);
    showPrintState(m_printState);
    if (m_printMode == 0 || m_printState != PRINT_STATE_4) {
        return;
    }
    bool filament = m_serial->getE0Filament();
    QString msg("");
    if (!filament) {
        msg = tr("Not detected the filament.");
        if (!ConfirmDialog::instConfirmDialog) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, QString(msg), ConfirmDialog::tr("Ok"), 0);
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
        }
        ConfirmDialog::instConfirmDialog->setVisible(true);
        return;
    }
    m_printState = PRINT_STATE_5;
    MainWindow::instMainWindow->setPrintFilamentStatus(false);
    QString waitMsg = tr("Resume print. \n Heating,please wait...");
    if (!ResumeDialog::instResumeDialog) {
        ResumeDialog::instResumeDialog = new ResumeDialog(Icon_Type_1, QString(waitMsg), ResumeDialog::tr("Ok"), 0);
    } else {
        ResumeDialog::instResumeDialog->setLabelText(Icon_Type_1, waitMsg);
    }
    ResumeDialog::instResumeDialog->setVisible(true);
    repaint();
    QCoreApplication::processEvents();
    printBuildToMain();
    m_ab = false;
    m_ac = false;
    MainWindow::instMainWindow->setMoveMode(Move_Mode_5);
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_6);
    ui->btn_pause->setVisible(true);
    ui->btn_resume->setVisible(false);
    QTimer::singleShot(500, this, "1delayResumeStatus()");
    if (m_printMode == 1) {
        m_serial->setRightNozzleTemp(m_nozzleTemp);
        m_serial->setPlatformHeat(m_bedTemp);
        ui->label_state->setText(tr("- Pre-Heating -"));
    } else {
        m_serial->resumeBuild();
    }
}
