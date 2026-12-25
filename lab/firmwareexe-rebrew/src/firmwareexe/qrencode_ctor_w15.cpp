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

namespace Ui {
class QrencodeApp {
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

// 16 B .bss preamble so QrencodeApp::instQrencodeApp sits at .bss+16
static char _bss_pad_qr[16];
QrencodeApp *QrencodeApp::instQrencodeApp = 0;

// UNPROMOTED: FIRMWAREEXE 0x001aea58
// UNPROMOTED_SYMBOL: _ZN11QrencodeAppC2EP7QWidget
QrencodeApp::QrencodeApp(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::QrencodeApp) {
    qDebug() << "../source/UI/qrencodeApp.cpp" << __func__;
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
        MainWindow::instMainWindow->getNetworkType() == 0) {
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

// ADDRESS: FIRMWAREEXE 0x001af030
// SYMBOL: _ZN11QrencodeApp15onQrAutoRefreshEv
void QrencodeApp::onQrAutoRefresh() {
    if (!ui->qrcodeWidget->isVisible()) {
#line 177
        qDebug() << __func__ << __LINE__ << "qrcodeWidget not visible, skip auto refresh";
        return;
    }
#line 180
    qDebug() << __func__ << __LINE__ << "auto refresh qrcode";
    createQrencode();
}
