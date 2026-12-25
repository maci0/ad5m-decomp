#include <string>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QPoint>
#include <QtCore/QPointer>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QWidget>

static const char _rodata_anchor_qr[] = "x";
extern "C" const char *_get_rodata_anchor_qr() { return _rodata_anchor_qr; }

class Ui_QrencodeApp {
public:
    char pad0[0x04];
    QWidget *qrcodeWidget;   // +0x04
    char pad1[0x18 - 0x08];
    QWidget *w24;            // +0x18
    char pad2[0x20 - 0x1c];
    QWidget *w32;            // +0x20
    char pad3[0x30 - 0x24];
    QWidget *w48;            // +0x30
    char pad4[0x04];

    void setupUi(QWidget *parent);
};

namespace Ui {
class QrencodeApp : public Ui_QrencodeApp {};
}

class Config {
public:
    bool getLanModeStatus();
    std::string getUserName();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class AppClient : public QObject {
public:
    bool getAppConnection();
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    char pad[0x144];
    AppClient *m_appClient;  // +0x144

    bool getNetworkConnectStatus();
    int getNetworkType();
    void mainStartAppClient();
};

class QrencodeApp : public QWidget {
public:
    static QrencodeApp *instQrencodeApp;
    Ui::QrencodeApp *ui;     // +0x14
    QTimer *m_qrTimer;       // +0x18
    QPointer<QObject> m_domainManager;   // +0x1c

    explicit QrencodeApp(QWidget *parent = 0);
    void setDomainKeepAlive(bool keepAlive);
    void createQrencode();
    void showUserName(bool show);
    void showUserThum(bool show);
    void onQrAutoRefresh();
};

// Stock .bss order before QrencodeApp::instQrencodeApp (.bss+16)
static QString ICON_PATH;
#include <iostream>
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}
QrencodeApp *QrencodeApp::instQrencodeApp = 0;

// ADDRESS: FIRMWAREEXE 0x001aea58
// SYMBOL: _ZN11QrencodeAppC2EP7QWidget
QrencodeApp::QrencodeApp(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::QrencodeApp) {
    qCritical() << "../source/UI/qrencodeApp.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    instQrencodeApp = this;
    move(0, 0);
    setDomainKeepAlive(true);
    connect(MainWindow::instMainWindow->m_appClient, SIGNAL(sigGetUserInfoResult(int)),
            this, SLOT(onGetUserInfoResult(int)));

    m_qrTimer = new QTimer(this);
    m_qrTimer->setInterval(180000);
    connect(m_qrTimer, SIGNAL(timeout()), this, SLOT(onQrAutoRefresh()));
    m_qrTimer->start();

    if (!MainWindow::instMainWindow->getNetworkConnectStatus() ||
        MainWindow::instMainWindow->getNetworkType() == 3) {
        ui->w24->setVisible(true);
        ui->w32->setVisible(false);
        ui->qrcodeWidget->setVisible(false);
        ui->w48->setVisible(false);
        return;
    }

    if (getConfigFile()->configFile()->getLanModeStatus()) {
        ui->w24->setVisible(false);
        ui->w32->setVisible(false);
        ui->qrcodeWidget->setVisible(false);
        ui->w48->setVisible(true);
        return;
    }

    if (!getConfigFile()->configFile()->getUserName().empty()) {
        ui->w24->setVisible(false);
        ui->w32->setVisible(true);
        ui->qrcodeWidget->setVisible(false);
        ui->w48->setVisible(false);
        bool conn = MainWindow::instMainWindow->m_appClient->getAppConnection();
        showUserName(conn);
        showUserThum(conn);
        QTimer::singleShot(10, this, SLOT(updateUserInfo()));
        return;
    }

    MainWindow::instMainWindow->mainStartAppClient();
    createQrencode();
}

#include <QtGui/QLabel>

enum APIType {
    API_TYPE_0 = 0
};

extern QString ParseXYZEFField(QString line, QString field);

class SerialObject {
public:
    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_TYPE_0, bool b2 = false, bool b3 = false);
};

namespace Ui {
class WeightAdjust {
public:
    char pad00[0x24];
    QLabel *label_pos; // +0x24
};
}

class WeightAdjust : public QWidget {
public:
    Ui::WeightAdjust *ui;  // +0x14
    SerialObject *m_serial; // +0x18
    float m_z;             // +0x1c

    void on_moveUp_clicked();
    void on_moveDown_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00189d70
// SYMBOL: _ZN12WeightAdjust17on_moveUp_clickedEv
void WeightAdjust::on_moveUp_clicked() {
    m_z -= 20.0f;
    if (m_z <= 0.0f) {
        m_z = 0.0f;
    }
    m_serial->sendGcodeCmd("G1 Z" + QString().number(m_z, 'g', 6) + " F2000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd(QString("M400"), true, API_TYPE_0, false, false);
    QString resp = m_serial->sendGcodeCmd(QString("M114"), true, API_TYPE_0, false, false);
    ui->label_pos->setText(resp);
    m_z = ParseXYZEFField(QString(resp), "Z:").toFloat();
}

// ADDRESS: FIRMWAREEXE 0x0018a298
// SYMBOL: _ZN12WeightAdjust19on_moveDown_clickedEv
void WeightAdjust::on_moveDown_clicked() {
    m_z += 20.0f;
    if (m_z >= 220.0f) {
        m_z = 220.0f;
    }
    m_serial->sendGcodeCmd("G1 Z" + QString().number(m_z, 'g', 6) + " F2000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd(QString("M400"), true, API_TYPE_0, false, false);
    QString resp = m_serial->sendGcodeCmd(QString("M114"), true, API_TYPE_0, false, false);
    ui->label_pos->setText(resp);
    m_z = ParseXYZEFField(QString(resp), "Z:").toFloat();
}
