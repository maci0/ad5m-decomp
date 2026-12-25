#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QWidget>

#include <iostream>

static const char _rodata_anchor_gq[16] = "guiderQrencode";
extern "C" const char *_get_rodata_anchor_gq() { return _rodata_anchor_gq; }

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

class AppClient {
public:
    bool getAppConnection();
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_00[0x144];
    AppClient *m_appClient; // +0x144
    bool getNetworkConnectStatus();
    int getNetworkType();
    void mainStartAppClient();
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

class Ui_GuiderQrencode {
public:
    QWidget *w00;   // +0x00
    void *pad[4];
    QWidget *w14;   // +0x14
    void *pad1;
    QWidget *w1c;   // +0x1c
    void *pad2[2];
    QWidget *w28;   // +0x28
    void *pad3[3];
    void setupUi(QWidget *GuiderQrencode);
};

class GuiderQrencode : public QWidget {
public:
    static GuiderQrencode *instGuiderQrencode;
    explicit GuiderQrencode(QWidget *parent = 0);
    virtual ~GuiderQrencode();
    void showUserName(bool show);
    void showUserThum(bool show);
    void createQrencode();
private:
    Ui_GuiderQrencode *ui; // +0x14
};

GuiderQrencode *GuiderQrencode::instGuiderQrencode = 0;

// ADDRESS: FIRMWAREEXE 0x00242700
// SYMBOL: _ZN14GuiderQrencodeC2EP7QWidget
GuiderQrencode::GuiderQrencode(QWidget *parent) :
    QWidget(parent),
    ui(new Ui_GuiderQrencode)
{
    qCritical() << "../source/guider/guiderQrencode.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    instGuiderQrencode = this;
    move(0, 0);
    ui->w28->setVisible(false);
    if (MainWindow::instMainWindow->getNetworkConnectStatus() &&
        MainWindow::instMainWindow->getNetworkType() != 3) {
        if (getConfigFile()->configFile()->getUserName().size() != 0) {
            bool conn = MainWindow::instMainWindow->m_appClient->getAppConnection();
            showUserName(conn);
            showUserThum(conn);
        } else {
            MainWindow::instMainWindow->mainStartAppClient();
            createQrencode();
        }
    } else {
        ui->w14->setVisible(true);
        ui->w1c->setVisible(false);
        ui->w00->setVisible(false);
    }
}
