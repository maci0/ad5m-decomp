#include <stdint.h>
#include <unistd.h>
#include <memory>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QMovie>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

enum APIType {
    API_TYPE_0 = 0
};

enum Icon_Type {
    Icon_Type_1 = 1
};

enum ExtruderType {
    Extruder_None = 0,
    Extruder_Left = 1,
    Extruder_Right = 2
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

struct FanInfo {
    uint8_t pad00[3];
    bool isFanOpen;                 // +0x03
    bool isLedOpen;                 // +0x04
    bool isTvocFanOpen;             // +0x05
};

class FanRunInfo {
public:
    static ffsdk::Mutex m_mutex;
    static std::unique_ptr<FanRunInfo> m_instance;
    uint8_t pad00[0x24];
    FanRunInfo();
    ~FanRunInfo();
    static FanRunInfo *getInstance() {
        if (!m_instance) {
            ffsdk::MutexLocker locker(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new FanRunInfo());
            }
        }
        return m_instance.get();
    }
    FanInfo &getFanInfo();
};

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

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setPrintFilamentStatus(bool noFilament);
    void setOpenLed(bool open);
    float getTvocValue();
};

class SerialObject {
public:
    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_TYPE_0, bool b2 = false, bool b3 = false);
};

void deleteLevelPrintData();

namespace Ui {
class Print {
public:
    uint8_t pad00[0x108];
    QWidget *w108;                  // +0x108
    uint8_t pad10c[0x114 - 0x10c];
    QPushButton *btn_led;           // +0x114
    uint8_t pad118[0x11c - 0x118];
    QLabel *label_tvoc;             // +0x11c
    uint8_t pad120[0x128 - 0x120];
    QWidget *w128;                  // +0x128
};
} // namespace Ui

class Print : public QDialog {
    Q_OBJECT
public:
    uint8_t pad14[0x2c - 0x14];
    Ui::Print *ui;                  // +0x2c
    uint8_t pad30[0x60 - 0x30];
    SerialObject *m_serial;         // +0x60
    uint8_t pad64[0x9a - 0x64];
    bool m_isRecovery;              // +0x9a
    bool m_isLevelPrintRecovery;    // +0x9b
    uint8_t pad9c[0xb0 - 0x9c];
    QMovie *m_tvocMovie;            // +0xb0
    bool m_tvocGreenFlag;           // +0xb4
    bool m_tvocOrangeFlag;          // +0xb5
    uint8_t padb6[0x110 - 0xb6];
    int m_printState;               // +0x110
    uint8_t pad114[0x3d8 - 0x114];
    float m_fan3d8;                 // +0x3d8
    float m_fan3dc;                 // +0x3dc
    bool m_fan3e0;                  // +0x3e0
    bool m_fan3e1;                  // +0x3e1
    uint8_t pad3e2[0x3e4 - 0x3e2];
    float m_fan3e4;                 // +0x3e4
    bool m_fan3e8;                  // +0x3e8
    bool m_fan3e9;                  // +0x3e9

    void doNoFilament(ExtruderType type);
    void on_pause_clicked();
    void checkTvocFan();
    void initFanControl();
    void on_led_clicked();
    void clearLevelPrintData();
};

// ADDRESS: FIRMWAREEXE 0x0013995c
// SYMBOL: _ZN5Print12doNoFilamentE12ExtruderType
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=30
void Print::doNoFilament(ExtruderType type)
{
    if (m_printState == 3 || m_printState == 4) {
        return;
    }
    QString msg = "";
    if (type == Extruder_Left) {
        msg = tr("Left extruder");
    } else if (type == Extruder_Right) {
        msg = tr("Right extruder");
    }
    msg = tr("Not detected the filament.");
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, QString(msg), ConfirmDialog::tr("Ok"), 0);
    }
    ConfirmDialog::instConfirmDialog->setVisible(true);
    MainWindow::instMainWindow->setPrintFilamentStatus(true);
    on_pause_clicked();
}

void Print::checkTvocFan()
{
    int tvoc = (int)MainWindow::instMainWindow->getTvocValue();
    if (!FanRunInfo::getInstance()->getFanInfo().isTvocFanOpen) {
        m_tvocOrangeFlag = true;
        m_tvocGreenFlag = true;
        m_tvocMovie->stop();
        if (tvoc >= 30) {
            ui->label_tvoc->setStyleSheet("background-image: url(:/res/icon/home/tvoc_orange.png);background-color: #343434;border:none;border-bottom-left-radius:15px;border-bottom-right-radius:15px;border-top-left-radius:0px;border-top-right-radius:0px;");
        } else {
            ui->label_tvoc->setStyleSheet("background-image: url(:/res/icon/home/tvoc_green.png);background-color: #343434;border:none;border-bottom-left-radius:15px;border-bottom-right-radius:15px;border-top-left-radius:0px;border-top-right-radius:0px;");
        }
        return;
    }
    if (tvoc < 30) {
        if (!m_tvocGreenFlag) {
            return;
        }
        m_tvocMovie->stop();
        m_tvocMovie->setFileName(":/res/icon/home/tvoc_green.gif");
        if (m_tvocMovie->state() != QMovie::NotRunning) {
            return;
        }
        ui->label_tvoc->setMovie(m_tvocMovie);
        m_tvocMovie->start();
        ui->label_tvoc->setVisible(true);
        m_tvocGreenFlag = false;
        m_tvocOrangeFlag = true;
    } else {
        if (!m_tvocOrangeFlag) {
            return;
        }
        m_tvocMovie->stop();
        m_tvocMovie->setFileName(":/res/icon/home/tvoc_orange.gif");
        if (m_tvocMovie->state() != QMovie::NotRunning) {
            return;
        }
        ui->label_tvoc->setMovie(m_tvocMovie);
        m_tvocMovie->start();
        ui->label_tvoc->setVisible(true);
        m_tvocOrangeFlag = false;
        m_tvocGreenFlag = true;
    }
}

// ADDRESS: FIRMWAREEXE 0x0012f5e0
// SYMBOL: _ZN5Print14initFanControlEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=50
void Print::initFanControl()
{
    m_fan3d8 = 0.0f;
    m_fan3dc = 0.0f;
    m_fan3e0 = false;
    m_fan3e1 = false;
    m_fan3e4 = 0.0f;
    m_fan3e8 = false;
    m_fan3e9 = false;
    ui->w108->setVisible(true);
    ui->w128->setVisible(false);
    if (FanRunInfo::getInstance()->getFanInfo().isLedOpen) {
        ui->btn_led->setStyleSheet("border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:0px;border-bottom-right-radius:0px;background-image: url(:/res/icon/home/led_c.png);");
    } else {
        ui->btn_led->setStyleSheet("border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:0px;border-bottom-right-radius:0px;background-image: url(:/res/icon/home/led.png);");
    }
    if (FanRunInfo::getInstance()->getFanInfo().isFanOpen) {
        ui->label_tvoc->setStyleSheet("background-image: url(:/res/icon/home/fan_c.png);border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:15px;border-bottom-right-radius:15px;border-top-left-radius:0px;border-top-right-radius:0px;");
    } else {
        ui->label_tvoc->setStyleSheet("background-image: url(:/res/icon/home/fan.png);border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:15px;border-bottom-right-radius:15px;border-top-left-radius:0px;border-top-right-radius:0px;");
    }
}

// ADDRESS: FIRMWAREEXE 0x00131608
// SYMBOL: _ZN5Print14on_led_clickedEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=47
void Print::on_led_clicked()
{
    if (FanRunInfo::getInstance()->getFanInfo().isLedOpen) {
        ui->btn_led->setStyleSheet("border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:0px;border-bottom-right-radius:0px;background-image: url(:/res/icon/home/led.png);");
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=0", true, API_TYPE_0, false, false);
    } else {
        ui->btn_led->setStyleSheet("border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:0px;border-bottom-right-radius:0px;background-image: url(:/res/icon/home/led_c.png);");
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=1", true, API_TYPE_0, false, false);
    }
    FanRunInfo::getInstance()->getFanInfo().isLedOpen = !FanRunInfo::getInstance()->getFanInfo().isLedOpen;
    MainWindow::instMainWindow->setOpenLed(FanRunInfo::getInstance()->getFanInfo().isLedOpen);
}

void Print::clearLevelPrintData()
{
    m_serial->sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_TYPE_0, false, false);
    qDebug() << __FUNCTION__ << "m_isRecovery: " << m_isRecovery << "m_isLevelPrintRecovery:" << m_isLevelPrintRecovery;
    if (m_isRecovery && m_isLevelPrintRecovery) {
        deleteLevelPrintData();
    }
    QFile file("/opt/config/levelPrint.cfg");
    if (file.exists()) {
        file.remove();
        sync();
    }
}
