#include <pthread.h>
#include <stdint.h>
#include <unistd.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

static const char _rodata_anchor_print_w23[] = "x";
extern "C" const char *_get_rodata_anchor_print_w23() { return _rodata_anchor_print_w23; }

enum APIType {
    API_TYPE_0 = 0
};

enum Enum_Print_State {
    PRINT_STATE_0 = 0,
    PRINT_STATE_2 = 2,
    PRINT_STATE_4 = 4,
    PRINT_STATE_5 = 5,
    PRINT_STATE_6 = 6
};

class OneLableDialog : public QDialog {
public:
    static OneLableDialog *instOneLableDialog;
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

QString ParseXYZEFField(QString src, QString field);
void *pthreadBuildMeshCalibration(void *arg);
void *pthreadPreparation(void *arg);

namespace Ui {
class Print {
public:
    uint8_t pad00[0xb0];
    QPushButton *btn_pause;         // +0xb0
    QPushButton *btn_stop;          // +0xb4
    uint8_t padb8[0xbc - 0xb8];
    QPushButton *btn_resume;        // +0xbc
    uint8_t padc0[0xc4 - 0xc0];
    QLabel *label_state;            // +0xc4
    uint8_t padc8[0xf0 - 0xc8];
    QLabel *label_cal_1;            // +0xf0
    QLabel *label_cal_2;            // +0xf4
};
} // namespace Ui

class Print : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    uint8_t pad14[0x18 - 0x14];
    bool m_b18;                     // +0x18
    bool m_b19;                     // +0x19
    uint8_t pad1a[0x1c - 0x1a];
    float m_f1c;                    // +0x1c
    uint8_t pad20[0x2c - 0x20];
    Ui::Print *ui;                  // +0x2c
    bool m_isCancel;                // +0x30
    uint8_t pad31[0x60 - 0x31];
    SerialObject *m_serial;         // +0x60
    uint8_t pad64[0xa0 - 0x64];
    int m_a0;                       // +0xa0
    uint8_t pada4[0xa6 - 0xa4];
    bool m_calErr;                  // +0xa6
    bool m_calFail;                 // +0xa7
    uint8_t pada8[0x110 - 0xa8];
    Enum_Print_State m_printState;  // +0x110
    int m_printMode;                // +0x114
    uint8_t pad118[0x180 - 0x118];
    float m_mesh[25][3];            // +0x180 (index 0x60 words = 0x180 bytes)
    uint8_t pad2ac[0x3cc - 0x2ac];
    int m_meshRow;                  // +0x3cc
    int m_meshCol;                  // +0x3d0

    void getBedMeshMapValue();
    void sig_autoCalibrationComplete();
    void endM114(QString str);
    void setM114(QString str);

    void doAutoCalibration();
    void homePrintResume();
    void preStartPrint();
    void showBedMeshInfo(QString info);
    void startAutoCalibrationThread();
    void resetZcheck(bool check, bool hide, bool preheat);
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

// ADDRESS: FIRMWAREEXE 0x001389f8
// SYMBOL: _ZN5Print15homePrintResumeEv
void Print::homePrintResume()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    if (m_printState == PRINT_STATE_6 || m_isCancel) {
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << " has been cancel";
        return;
    }
    ui->label_state->setText(tr("- Pre-Heating -"));
}

// UNPROMOTED: 0x133830 size 668
// UNPROMOTED_SYMBOL: _ZN5Print13preStartPrintEv
void Print::preStartPrint()
{
    ui->btn_stop->setStyleSheet("background-image: url(:/res/icon/home/stop.png);border:0px;");
    ui->btn_pause->setStyleSheet("background-image: url(:/res/icon/home/paused.png);border:0px;");
    ui->btn_stop->setEnabled(true);
    ui->btn_pause->setEnabled(true);
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, pthreadPreparation, this) != 0) {
        qCritical() << "../source/UI/print.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// UNPROMOTED: 0x1353e4 size 652
// UNPROMOTED_SYMBOL: _ZN5Print15showBedMeshInfoE7QString
void Print::showBedMeshInfo(QString info)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "bedInfo: " << info;
    if (info.contains("z=")) {
        float z = info.section(QRegExp("[=/]"), 1, 1).simplified().toFloat();
        if (m_b19) {
            m_f1c = z;
            m_b18 = true;
        } else if (m_meshRow <= 24) {
            m_mesh[m_meshRow][m_meshCol] = z;
            m_meshCol++;
            if (m_meshCol > 2) {
                m_meshCol = 0;
                m_meshRow++;
            }
        } else {
            return;
        }
    }
    update();
}

// UNPROMOTED: 0x1335bc size 628
// UNPROMOTED_SYMBOL: _ZN5Print26startAutoCalibrationThreadEv
void Print::startAutoCalibrationThread()
{
    m_meshRow = 0;
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    ui->label_cal_1->setStyleSheet("font:18px;border:0px;color:#FFFFFF;");
    ui->label_cal_2->setStyleSheet("font:18px;border:0px;color:#FFFFFF;font-weight:bold;");
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, pthreadBuildMeshCalibration, this) != 0) {
        qCritical() << "../source/UI/print.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// UNPROMOTED: 0x1340c0 size 618
// UNPROMOTED_SYMBOL: _ZN5Print11resetZcheckEbbb
void Print::resetZcheck(bool check, bool hide, bool preheat)
{
    if (!check) {
        if (OneLableDialog::instOneLableDialog) {
            OneLableDialog::instOneLableDialog->close();
            OneLableDialog::instOneLableDialog = 0;
        }
        QTimer::singleShot(10, this, "1preHeatingPrint()");
        return;
    }
    sleep(1);
    getBedMeshMapValue();
    QString m114 = m_serial->sendGcodeCmd(QString("M114"), true, API_TYPE_0, false, false);
    emit endM114(m114);
    double z = ParseXYZEFField(m114, QString("Z:")).toDouble();
    m_serial->sendGcodeCmd("G92 Z" + QString().number(z + 0.25, 'f', 2), true, API_TYPE_0, false, false);
    QString m114_2 = m_serial->sendGcodeCmd(QString("M114"), true, API_TYPE_0, false, false);
    emit setM114(m114_2);
    m_a0 = 6;
    if (preheat) {
        if (OneLableDialog::instOneLableDialog) {
            OneLableDialog::instOneLableDialog->close();
            OneLableDialog::instOneLableDialog = 0;
        }
        QTimer::singleShot(10, this, "1preHeatingPrint()");
    }
    if (hide) {
        QTimer::singleShot(10, this, "1hideDataWidget()");
    }
}
