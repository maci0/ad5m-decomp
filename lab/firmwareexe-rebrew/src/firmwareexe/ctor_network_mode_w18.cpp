#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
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
    bool getLanModeStatus();
    std::string getLanModeCode();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class Ui_NetworkMode {
public:
    void *pad0[4];        // +0x00..0x0f
    QPushButton *b10;     // +0x10
    void *pad14;          // +0x14
    QLabel *l18;          // +0x18
    QWidget *w1c;         // +0x1c

    void setupUi(QDialog *parent);
};

class NetworkMode : public QDialog {
public:
    static NetworkMode *instNetworkMode;

    explicit NetworkMode(QWidget *parent = 0);
    virtual ~NetworkMode();
    void createPrintId();

private:
    Ui_NetworkMode *ui;   // +0x14
};

NetworkMode *NetworkMode::instNetworkMode = 0;

// ADDRESS: FIRMWAREEXE 0x001e6a74
// SYMBOL: _ZN11NetworkModeC2EP7QWidget
NetworkMode::NetworkMode(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_NetworkMode)
{
    qCritical() << "../source/UI/networkMode.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(250, 2);
    instNetworkMode = this;
    if (getConfigFile()->configFile()->getLanModeStatus()) {
        ui->b10->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->b10->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
    ui->w1c->setEnabled(true);
    if (getConfigFile()->configFile()->getLanModeCode().empty()) {
        createPrintId();
    }
    ui->l18->setText(QString().fromStdString(getConfigFile()->configFile()->getLanModeCode()));
}

// UNPROMOTED-CTX: sibling for std::string::_Rep::_M_dispose.part.0 TU context
static void __attribute__((used)) _ctx_str(QLabel *l) {
    std::string s = getConfigFile()->configFile()->getLanModeCode();
    if (!s.empty()) {
        l->setText(QString::fromStdString(s));
    }
}
