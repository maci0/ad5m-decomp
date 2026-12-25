#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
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
    bool getFlashCloudStatus();
    std::string getPrinterLanguage();
    std::string getFlashCloudAccount();
    std::string getFlashCloudRegCode();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    char pad14[0x2cc]; // +0x14..0x2df
    QObject *m_obj2e0; // +0x2e0
};

class Ui_FlashConfig {
public:
    void *pad00[2];       // +0x00..0x07
    QLabel *l08;          // +0x08
    QLabel *l0c;          // +0x0c
    void *pad10;          // +0x10
    QLabel *l14;          // +0x14
    QLabel *l18;          // +0x18
    QPushButton *b1c;     // +0x1c
    void *pad20[2];       // +0x20..0x27 (total 0x28 = 40)

    void setupUi(QWidget *parent);
};

class FlashConfig : public QWidget {
public:
    static FlashConfig *instFlashConfig;

    explicit FlashConfig(QWidget *parent = 0);
    virtual ~FlashConfig();

private:
    Ui_FlashConfig *ui; // +0x14
    int m_status;       // +0x18
    QObject *m_client;  // +0x1c
};

FlashConfig *FlashConfig::instFlashConfig = 0;

// ADDRESS: FIRMWAREEXE 0x00122a68
// SYMBOL: _ZN11FlashConfigC2EP7QWidget
FlashConfig::FlashConfig(QWidget *parent) :
    QWidget(parent),
    ui(new Ui_FlashConfig)
{
    qCritical() << "../source/UI/flashConfig.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    instFlashConfig = this;
    move(250, 2);
    ui->b1c->setVisible(true);

    if (getConfigFile()->configFile()->getFlashCloudStatus()) {
        m_status = 0;
        ui->b1c->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        m_status = 1;
        ui->b1c->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }

    if (getConfigFile()->configFile()->getPrinterLanguage() == "arabic") {
        ui->l0c->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        ui->l08->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    } else {
        ui->l0c->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        ui->l08->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    }

    m_client = MainWindow::instMainWindow->m_obj2e0;
    ui->l18->setText(QString::fromStdString(getConfigFile()->configFile()->getFlashCloudAccount()).trimmed());
    ui->l14->setText(QString::fromStdString(getConfigFile()->configFile()->getFlashCloudRegCode()).trimmed());

    connect(m_client, SIGNAL(sig_printernameorauthtokenchange()), this, SLOT(printerNameChange()));
    connect(m_client, SIGNAL(sig_cloudregister_code()), this, SLOT(setRegisterCode()));
}
