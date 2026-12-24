#include <stdint.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

static QString ICON_PATH;

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

enum Icon_Type {
    ICON_NONE = 0,
    ICON_WARN = 1,
    ICON_OK = 2
};

class Config {
public:
    void setFlashCloudStatus(bool status);
    void setPolarCloudStatus(bool status);
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class PolarClient : public QObject {
public:
    uint8_t pad_08[0x24 - sizeof(QObject)];
    bool m_flag24; // +0x24

    void mustStopConnect();
    void polarCloudStop();
};

class FlashClient : public QObject {
public:
    void start();
    void clouldStop();
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_14[0x130 - sizeof(QWidget)];
    int m_field130; // +0x130
    uint8_t pad_134[0x2d8 - 0x134];
    PolarClient *m_polarClient; // +0x2d8

    int getNetworkConnectStatus();
    int getNetworkType();
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    explicit ConfirmDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    uint8_t pad[0x18 - sizeof(QDialog)];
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
};

class FlashConfig : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    Ui_FlashConfig *ui;   // +0x14
    int m_status;         // +0x18
    FlashClient *m_client;// +0x1c

    void on_switchStatus_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00122598
// SYMBOL: _ZN11FlashConfig23on_switchStatus_clickedEv
void FlashConfig::on_switchStatus_clicked() {
    qCritical() << "../source/UI/flashConfig.cpp" << __FUNCTION__;
    switch (m_status) {
    case 0:
        m_status = 1;
        break;
    case 1:
        if (MainWindow::instMainWindow->getNetworkConnectStatus() &&
            MainWindow::instMainWindow->getNetworkType() != 3) {
            m_status = 0;
        } else {
            if (ConfirmDialog::instConfirmDialog != 0) {
                ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, tr("Please connect to the network"));
            } else {
                ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                    ICON_WARN,
                    tr("Please connect to the network"),
                    ConfirmDialog::tr("Ok"),
                    0);
            }
            ConfirmDialog::instConfirmDialog->show();
            return;
        }
        break;
    default:
        break;
    }
    switch (m_status) {
    case 0:
        getConfigFile()->configFile()->setPolarCloudStatus(false);
        if (MainWindow::instMainWindow->m_polarClient->m_flag24) {
            MainWindow::instMainWindow->m_polarClient->mustStopConnect();
            MainWindow::instMainWindow->m_polarClient->polarCloudStop();
        }
        ui->b1c->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        QCoreApplication::processEvents();
        update();
        repaint();
        getConfigFile()->configFile()->setFlashCloudStatus(true);
        MainWindow::instMainWindow->m_field130 = 1;
        m_client->start();
        break;
    case 1:
        MainWindow::instMainWindow->m_field130 = 0;
        ui->b1c->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        QCoreApplication::processEvents();
        update();
        repaint();
        getConfigFile()->configFile()->setFlashCloudStatus(false);
        m_client->clouldStop();
        break;
    default:
        break;
    }
}
