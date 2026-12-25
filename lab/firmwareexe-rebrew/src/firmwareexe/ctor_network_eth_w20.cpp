#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QIcon>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

static QString ICON_PATH;
#include <iostream>
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

class Config {
public:
    bool getEthernetStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

int getNetworkIp(std::string eth, std::string &ip);

class MainWindow : public QDialog {
public:
    static MainWindow *instMainWindow;
    void setMainNetworkIp(std::string ip);
};

class Ui_NetworkEth {
public:
    void *pad00[5];       // +0x00..0x13
    QPushButton *b14;     // +0x14 (total 0x18 = 24)

    void setupUi(QDialog *parent);
};

class NetworkEth : public QDialog {
public:
    static NetworkEth *instNetworkEth;

    explicit NetworkEth(QWidget *parent = 0);
    virtual ~NetworkEth();
    void connectedStyle(QString ip);
    void notConnectedStyle();

private:
    Ui_NetworkEth *ui; // +0x14
    QTimer *m_timer;   // +0x18
};

NetworkEth *NetworkEth::instNetworkEth = 0;

// ADDRESS: FIRMWAREEXE 0x0010bfac
// SYMBOL: _ZN10NetworkEthC2EP7QWidget
NetworkEth::NetworkEth(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_NetworkEth)
{
    qCritical() << "../source/UI/networkEth.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(250, 2);
    instNetworkEth = this;

    m_timer = new QTimer();
    connect(m_timer, SIGNAL(timeout()), this, SLOT(changeConnectedStatus()));
    m_timer->setInterval(1000);

    if (getConfigFile()->configFile()->getEthernetStatus()) {
        std::string ip = "";
        getNetworkIp("eth0", ip);
        qDebug() << " getNetworkIp: " << QString().fromStdString(ip);
        if (ip.length() > 6) {
            connectedStyle(QString().fromStdString(ip));
        } else {
            MainWindow::instMainWindow->setMainNetworkIp("");
            notConnectedStyle();
        }
        if (!m_timer->isActive()) {
            m_timer->start();
        }
        ui->b14->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        notConnectedStyle();
        ui->b14->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
}

// UNPROMOTED-CTX: steers std::string::_Rep::_M_dispose.part.0 outlining
void _ctx_network_eth_str(const char *s) {
    std::string a(s);
    std::string b(s);
    (void)a;
    (void)b;
}
