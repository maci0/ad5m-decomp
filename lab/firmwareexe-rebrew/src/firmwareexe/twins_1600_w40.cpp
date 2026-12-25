#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QAbstractButton>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QFontMetrics>
#include <QtGui/QLabel>
#include <QtGui/QMainWindow>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

enum APIType {
    API_TYPE_0 = 0
};

class SerialObject {
public:
    QString sendGcodeCmd(QString cmd, bool wait = true, APIType type = API_TYPE_0, bool a = false, bool b = false);
    void setNozzleHeat(int temp);
};

class Config {
public:
    std::string getUserName();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class Print {
public:
    static Print *instPrint;
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;

    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    void setPrinterStatus(bool a, bool b);
    void setOperationFilament(bool flag);
};

struct Ui_LoadFilament {
    char _pad0[0x08];
    QPushButton *okBtn;     // +0x08
    QLabel *tipLabel;       // +0x0c
    QPushButton *backBtn;   // +0x10
    QPushButton *cancelBtn; // +0x14
    char _pad18[0x10];      // +0x18..+0x27
    QPushButton *homeBtn;   // +0x28
};

class LoadFilament : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    Ui_LoadFilament *ui;  // +0x14
    QTimer *m_timer;      // +0x18
    SerialObject *m_serial; // +0x1c
    char _pad20[0x04];    // +0x20..+0x23
    int m_highTempCount;  // +0x24
    int m_totalTicks;     // +0x28
    bool m_closed;        // +0x2c
    char _pad2d[0x07];    // +0x2d..+0x33
    int m_state;          // +0x34
    int m_stateCountdown; // +0x38
    int m_extrudeAmount;  // +0x3c

    void doLoadProgress();
};

struct Ui_ChangeFilament {
    char _pad0[0x08];
    QPushButton *okBtn;     // +0x08
    QLabel *tipLabel;       // +0x0c
    QPushButton *backBtn;   // +0x10
    QPushButton *cancelBtn; // +0x14
    char _pad18[0x10];      // +0x18..+0x27
    QPushButton *homeBtn;   // +0x28
};

class ChangeFilament : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    Ui_ChangeFilament *ui;  // +0x14
    QTimer *m_timer;        // +0x18
    SerialObject *m_serial; // +0x1c
    char _pad20[0x04];      // +0x20..+0x23
    int m_highTempCount;    // +0x24
    int m_totalTicks;       // +0x28
    bool m_closed;          // +0x2c
    char _pad2d[0x0b];      // +0x2d..+0x37
    int m_state;            // +0x38
    int m_stateCountdown;   // +0x3c
    int m_extrudeAmount;    // +0x40

    void doLoadProgress();
};

struct Ui_GuiderQrencode {
    char _pad0[0x24];
    QLabel *userName; // +0x24
};

class GuiderQrencode : public QDialog {
public:
    Ui_GuiderQrencode *ui; // +0x14

    void showAccountPage();
    void showUserName(bool isBold);
};

struct Ui_QrencodeApp {
    char _pad0[0x04];
    QWidget *w04;     // +0x04
    char _pad08[0x10];
    QWidget *w18;     // +0x18
    char _pad1c[0x04];
    QWidget *w20;     // +0x20
    QLabel *userName; // +0x24
    QWidget *w28;     // +0x28
    char _pad2c[0x04];
    QWidget *w30;     // +0x30
};

class QrencodeApp : public QDialog {
public:
    Ui_QrencodeApp *ui; // +0x14

    void showUserName(bool isBold);
};

// ADDRESS: FIRMWAREEXE 0x0011ad54
// SYMBOL: _ZN12LoadFilament14doLoadProgressEv
void LoadFilament::doLoadProgress() {
    int curTemp = (int)MainWindow::instMainWindow->getNozzleRightRealTemp();
    float targetTemp = MainWindow::instMainWindow->getNozzleRightTargetTemp();
    m_totalTicks++;
    if (curTemp > 400) {
        m_highTempCount++;
        if (m_highTempCount > 2) {
            m_timer->stop();
            m_closed = true;
            QTimer::singleShot(3000, this, "1closeWidget()");
        }
        return;
    }
    m_highTempCount = 0;
    if (m_totalTicks > 600) {
        m_timer->stop();
        m_closed = true;
        QTimer::singleShot(3000, this, "1closeWidget()");
    }
    switch (m_state) {
    case 1: {
        ui->tipLabel->setStyleSheet("color: #FFFFFF;font: 18px;");
        ui->tipLabel->setText(tr("Preheating...   ") + QString::number(curTemp) + "/" + QString::number((int)targetTemp) + "\xe2\x84\x83");
        int target = (int)targetTemp;
        if (curTemp >= target - 2 && curTemp <= target + 19) {
            m_state = 2;
        }
        break;
    }
    case 2:
        ui->okBtn->setVisible(false);
        ui->cancelBtn->setVisible(false);
        ui->tipLabel->setStyleSheet("color: #FFFFFF;font: 18px;");
        ui->tipLabel->setText(tr("Heating completed. Loading..."));
        m_state = 3;
        break;
    case 3:
        m_serial->sendGcodeCmd("G92 E0", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 E200 F" + QString().number(m_extrudeAmount), true, API_TYPE_0, false, false);
        m_state = 4;
        break;
    case 4:
        m_stateCountdown--;
        if (m_stateCountdown <= 0) {
            m_stateCountdown = 0;
            m_state = 5;
        }
        break;
    case 5:
        ui->tipLabel->setStyleSheet("color: #FFFFFF;font: 18px;");
        ui->tipLabel->setText(tr("Loading finished."));
        m_timer->stop();
        ui->okBtn->setVisible(false);
        ui->cancelBtn->setVisible(false);
        ui->cancelBtn->setText(tr("Start"));
        m_serial->setNozzleHeat(0);
        ui->backBtn->setEnabled(true);
        ui->homeBtn->setVisible(true);
        if (!Print::instPrint) {
            MainWindow::instMainWindow->setPrinterStatus(false, false);
        }
        MainWindow::instMainWindow->setOperationFilament(false);
        break;
    default:
        break;
    }
    update();
}

// ADDRESS: FIRMWAREEXE 0x001a5ee4
// SYMBOL: _ZN14ChangeFilament14doLoadProgressEv
void ChangeFilament::doLoadProgress() {
    int curTemp = (int)MainWindow::instMainWindow->getNozzleRightRealTemp();
    float targetTemp = MainWindow::instMainWindow->getNozzleRightTargetTemp();
    m_totalTicks++;
    if (curTemp > 400) {
        m_highTempCount++;
        if (m_highTempCount > 2) {
            m_timer->stop();
            m_closed = true;
            QTimer::singleShot(3000, this, "1closeWidget()");
        }
        return;
    }
    m_highTempCount = 0;
    if (m_totalTicks > 600) {
        m_timer->stop();
        m_closed = true;
        QTimer::singleShot(3000, this, "1closeWidget()");
    }
    switch (m_state) {
    case 1: {
        ui->tipLabel->setStyleSheet("color: #FFFFFF;font: 18px;");
        ui->tipLabel->setText(tr("Preheating...   ") + QString::number(curTemp) + "/" + QString::number((int)targetTemp) + "\xe2\x84\x83");
        int target = (int)targetTemp;
        if (curTemp >= target - 2 && curTemp <= target + 19) {
            m_state = 2;
        }
        break;
    }
    case 2:
        ui->okBtn->setVisible(false);
        ui->cancelBtn->setVisible(false);
        ui->tipLabel->setStyleSheet("color: #FFFFFF;font: 18px;");
        ui->tipLabel->setText(tr("Heating completed. Loading..."));
        m_state = 3;
        break;
    case 3:
        m_serial->sendGcodeCmd("G92 E0", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 E300 F" + QString().number(m_extrudeAmount), true, API_TYPE_0, false, false);
        m_state = 4;
        break;
    case 4:
        m_stateCountdown--;
        if (m_stateCountdown <= 0) {
            m_stateCountdown = 0;
            m_state = 5;
        }
        break;
    case 5:
        ui->tipLabel->setStyleSheet("color: #FFFFFF;font: 18px;");
        ui->tipLabel->setText(tr("Loading finished."));
        m_timer->stop();
        ui->okBtn->setVisible(false);
        ui->cancelBtn->setVisible(false);
        ui->cancelBtn->setText(tr("Start"));
        m_serial->setNozzleHeat(0);
        ui->backBtn->setEnabled(true);
        ui->homeBtn->setVisible(true);
        if (!Print::instPrint) {
            MainWindow::instMainWindow->setPrinterStatus(false, false);
        }
        MainWindow::instMainWindow->setOperationFilament(false);
        break;
    default:
        break;
    }
    update();
}

// Ensure __func__ in GuiderQrencode::showUserName has a non-zero .rodata offset
// (matching guiderQrencode.cpp, where earlier methods also emit __func__ into .rodata).
static const char kRodataAnchor[] = "guiderQrencode";
const void *twins_1600_w40_rodata_anchor() { return kRodataAnchor; }

// ADDRESS: FIRMWAREEXE 0x00240068
// SYMBOL: _ZN14GuiderQrencode12showUserNameEb
void GuiderQrencode::showUserName(bool isBold) {
    showAccountPage();
    qDebug() << "../source/guider/guiderQrencode.cpp" << __func__;
    std::string name = getConfigFile()->configFile()->getUserName();
    qDebug() << "../source/guider/guiderQrencode.cpp" << __func__ << "name: " << QString().fromStdString(name);
    if (!name.empty()) {
        QFontMetrics fontWidth(ui->userName->font());
        QString elideNote = fontWidth.elidedText(QString().fromStdString(name), Qt::ElideRight, ui->userName->width());
        if (isBold) {
            ui->userName->setStyleSheet("font:22px;border:0px;color:#FFFFFF;font-weight: bold;");
        } else {
            ui->userName->setStyleSheet("font:22px;border:0px;color:#b4b4b4");
        }
        ui->userName->setText(elideNote);
    }
}

// ADDRESS: FIRMWAREEXE 0x001ab41c
// SYMBOL: _ZN11QrencodeApp12showUserNameEb
void QrencodeApp::showUserName(bool isBold) {
    ui->w28->setVisible(isBold);
    ui->w18->setVisible(false);
    ui->w20->setVisible(true);
    ui->w04->setVisible(false);
    ui->w30->setVisible(false);
    qDebug() << "../source/UI/qrencodeApp.cpp" << __func__;
    std::string name = getConfigFile()->configFile()->getUserName();
    qDebug() << "../source/UI/qrencodeApp.cpp" << __func__ << "name: " << QString().fromStdString(name);
    if (!name.empty()) {
        QFontMetrics fontWidth(ui->userName->font());
        QString elideNote = fontWidth.elidedText(QString().fromStdString(name), Qt::ElideRight, ui->userName->width());
        if (isBold) {
            ui->userName->setStyleSheet("font:22px;border:0px;color:#FFFFFF;font-weight: bold;");
        } else {
            ui->userName->setStyleSheet("font:22px;border:0px;color:#b4b4b4");
        }
        ui->userName->setText(elideNote);
    }
}
