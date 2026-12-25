#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QIcon>
#include <QtGui/QLineEdit>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

static QString ICON_PATH;

#include <iostream>
#include <string>

namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

class Config {
public:
    bool getNetworkManualStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class Ui_NetworkStatic {
public:
    void *pad0[3];        // +0x00..0x0b
    QLineEdit *e0c;       // +0x0c
    QLineEdit *e10;       // +0x10
    void *pad14;          // +0x14
    QLineEdit *e18;       // +0x18
    QLineEdit *e1c;       // +0x1c
    void *pad20;          // +0x20
    QWidget *w24;         // +0x24
    QPushButton *b28;     // +0x28
    void *pad2c[2];       // +0x2c..0x33 (total 0x34 = 52)

    void setupUi(QDialog *parent);
};

class NetworkStatic : public QDialog {
public:
    static NetworkStatic *instNetworkStatic;

    explicit NetworkStatic(QWidget *parent = 0);
    virtual ~NetworkStatic();
    void setDisableInput();
    void setEnableInput();

private:
    Ui_NetworkStatic *ui; // +0x14
    bool m_flag18;        // +0x18
    int m_field1c;        // +0x1c
    bool m_manualStatus;  // +0x20
};

NetworkStatic *NetworkStatic::instNetworkStatic = 0;

// ADDRESS: FIRMWAREEXE 0x00112c4c
// SYMBOL: _ZN13NetworkStaticC2EP7QWidget
NetworkStatic::NetworkStatic(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_NetworkStatic)
{
    qCritical() << "../source/UI/networkStatic.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(250, 2);
    m_flag18 = false;
    m_field1c = 0;
    instNetworkStatic = this;
    ui->e0c->installEventFilter(this);
    ui->e18->installEventFilter(this);
    ui->e1c->installEventFilter(this);
    ui->e10->installEventFilter(this);
    ui->w24->setVisible(false);
    m_manualStatus = getConfigFile()->configFile()->getNetworkManualStatus();
    if (m_manualStatus) {
        ui->b28->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        setDisableInput();
    } else {
        ui->b28->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        setEnableInput();
    }
}
