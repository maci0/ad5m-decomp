#include <stdint.h>
#include <stddef.h>
#include <unistd.h>
#include <pthread.h>
#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QLineEdit>
#include <QtGui/QTextEdit>

enum APIType {
    APIType_0 = 0
};

class SerialObject : public QObject {
public:
    void setPlatformHeat(int temp);
    void setNozzleHeat(int temp);
    void homeManager(bool a, bool b, bool c);
    QString sendGcodeCmd(QString cmd, bool wait = true, APIType type = APIType_0, bool a = false, bool b = false);
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    bool getHomeCompleted();
};

void *pthreadShaperX(void *arg);
void *pthreadShaperY(void *arg);
void *pthreadPIDCalibrate(void *arg);

namespace Ui {

struct MoreInfo {
    char pad_00[0x08];
    QTextEdit *textEdit;         // 0x08
    char pad_0c[0xe8];
    QLabel *bed_count;           // 0xf4
    char pad_f8[0x0c];
    QLineEdit *bed_val;          // 0x104
    QLineEdit *bed_t;            // 0x108
    char pad_10c[0x14];
    QLabel *nozzle_count;        // 0x120
    char pad_124[0x0c];
    QLineEdit *nozzle_val;       // 0x130
    QLineEdit *nozzle_t;         // 0x134
    char pad_138[0xbc];
    QLineEdit *xLineEdit;        // 0x1f4
    QLineEdit *yLineEdit;        // 0x1f8
};

} // namespace Ui

class MoreInfo : public QDialog {
public:
    Ui::MoreInfo *ui;            // 0x14
    SerialObject *m_serial;      // 0x18
    char pad_1c[0x0c];
    int m_servoAngle;            // 0x28

    void on_servo_clicked();
    void slot_checkBedTemperature();
    void slot_checkNozzleTemperature();
    void doPidStart();
    void on_startX_clicked();
    void on_startY_clicked();
    void on_zOffset_clicked();
};

static const char *const _rodata_anchor = "moreinfo_w46";

// ADDRESS: FIRMWAREEXE 0x000902f0
// SYMBOL: _ZN8MoreInfo16on_servo_clickedEv
void MoreInfo::on_servo_clicked() {
    if (m_servoAngle > 270) {
        m_servoAngle = 10;
    }
    QString cmd = (QString(), "SET_SERVO SERVO=my_servo ANGLE=" + QString::number(m_servoAngle));
    QString str = m_serial->sendGcodeCmd(cmd);
    ui->textEdit->append("PCB Fan ->" + str);
    m_servoAngle += 10;
}

// UNPROMOTED: 0x00091978
// UNPROMOTED_SYMBOL: _ZN8MoreInfo24slot_checkBedTemperatureEv
void MoreInfo::slot_checkBedTemperature() {
    float realTemp = MainWindow::instMainWindow->getBedRealTemp();
    float targetTemp = MainWindow::instMainWindow->getBedTargetTemp();
    if (targetTemp < 1.0f) {
        if (realTemp <= ui->bed_val->text().toInt()) {
            m_serial->setPlatformHeat(ui->bed_t->text().toInt());
            sleep(1);
        }
    } else if (realTemp >= targetTemp) {
        m_serial->setPlatformHeat(0);
        sleep(5);
        int count = ui->bed_count->text().toInt() + 1;
        qWarning() << "../source/UI/moreInfo.cpp" << __FUNCTION__ << "count: " << count;
        ui->bed_count->setText(QString::number(count));
        update();
    }
    QTimer::singleShot(1000, this, SLOT(slot_checkBedTemperature()));
}

// UNPROMOTED: 0x00091bdc
// UNPROMOTED_SYMBOL: _ZN8MoreInfo27slot_checkNozzleTemperatureEv
void MoreInfo::slot_checkNozzleTemperature() {
    int realTemp = MainWindow::instMainWindow->getNozzleRightRealTemp();
    int targetTemp = MainWindow::instMainWindow->getNozzleRightTargetTemp();
    if (targetTemp < 1.0) {
        if (realTemp <= ui->nozzle_val->text().toInt()) {
            m_serial->setNozzleHeat(ui->nozzle_t->text().toInt());
            sleep(1);
        }
    } else if (realTemp >= targetTemp) {
        m_serial->setNozzleHeat(0);
        sleep(5);
        int count = ui->nozzle_count->text().toInt() + 1;
        qWarning() << "../source/UI/moreInfo.cpp" << __FUNCTION__ << "count: " << count;
        ui->nozzle_count->setText(QString::number(count));
        update();
    }
    QTimer::singleShot(1000, this, SLOT(slot_checkNozzleTemperature()));
}

// UNPROMOTED: 0x00092554
// UNPROMOTED_SYMBOL: _ZN8MoreInfo10doPidStartEv
void MoreInfo::doPidStart() {
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    if (pthread_create(&tid, &attr, pthreadPIDCalibrate, this) != 0) {
        qCritical() << "../source/UI/moreInfo.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/moreInfo.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// UNPROMOTED: 0x00092840
// UNPROMOTED_SYMBOL: _ZN8MoreInfo17on_startX_clickedEv
void MoreInfo::on_startX_clicked() {
    ui->xLineEdit->clear();
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    if (pthread_create(&tid, &attr, pthreadShaperX, this) != 0) {
        qCritical() << "../source/UI/moreInfo.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/moreInfo.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// UNPROMOTED: 0x00092b38
// UNPROMOTED_SYMBOL: _ZN8MoreInfo17on_startY_clickedEv
void MoreInfo::on_startY_clicked() {
    ui->yLineEdit->clear();
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    if (pthread_create(&tid, &attr, pthreadShaperY, this) != 0) {
        qCritical() << "../source/UI/moreInfo.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/moreInfo.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// UNPROMOTED: 0x000930e8
// UNPROMOTED_SYMBOL: _ZN8MoreInfo18on_zOffset_clickedEv
void MoreInfo::on_zOffset_clicked() {
    if (!MainWindow::instMainWindow->getHomeCompleted()) {
        m_serial->homeManager(true, true, true);
    }
    m_serial->sendGcodeCmd("G1 X0 Y0 F6000");
    m_serial->sendGcodeCmd("G1 Z10 F3000");
    QString str = m_serial->sendGcodeCmd("PROBE_CALIBRATE");
    qDebug() << __FUNCTION__ << str;
    ui->textEdit->append("PROBE_CALIBRATE ->" + str);
    m_serial->sendGcodeCmd("ABORT");
}
