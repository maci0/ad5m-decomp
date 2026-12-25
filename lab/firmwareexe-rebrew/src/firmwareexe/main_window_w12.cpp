#include <stdint.h>
#include <stdlib.h>
#include <string>

#include <QtCore/QCoreApplication>
#include <QtCore/QMetaObject>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QAbstractButton>
#include <QtGui/QDialog>
#include <QtGui/QFontMetrics>
#include <QtGui/QLabel>
#include <QtGui/QMainWindow>
#include <QtGui/QWidget>

namespace Ui {
class MainWindow {
public:
    uint8_t pad_0[0x5c];
    QLabel *printerName;       // +0x5c
    uint8_t pad_60[0x78 - 0x60];
    QAbstractButton *paValue;  // +0x78
};
} // namespace Ui

class Config {
public:
    std::string getPrinterName();
    std::string getUserName();
    void setUserInfo(const std::string &user, const std::string &id);
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class ServerListener {
public:
    void changePrinterName(std::string name);
    void setBindStatus(unsigned char status);
};

class GlobalDomainManager {
public:
    void requestRefreshNow();
};

class AppClient {
public:
    uint8_t pad_0[0x2fc];
    GlobalDomainManager *m_domainManager; // +0x2fc
    void changePrinterName();
    std::string getJobId();
    void clearJobId();
    void appStartRegister();
};

class MachineInfo : public QDialog {
public:
    static MachineInfo *instMachineInfo;
    void updatePrinterName();
};

class QrencodeApp : public QDialog {
public:
    static QrencodeApp *instQrencodeApp;
    void changePrinterName();
    void showNoNetwork();
    void showExistOut();
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    uint8_t pad_14[0x144 - 0x14];
    AppClient *m_appClient;            // +0x144
    uint8_t pad_148[0x198 - 0x148];
    Ui::MainWindow *ui;                // +0x198
    uint8_t pad_19c[0x2d0 - 0x19c];
    ServerListener *m_serverListener;  // +0x2d0

    void setPaValue(QString pa, QString st);
    void setPrinterName();
};

// ADDRESS: FIRMWAREEXE 0x00044d1c
// SYMBOL: _ZN10MainWindow10setPaValueE7QStringS0_
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=20
void MainWindow::setPaValue(QString pa, QString st) {
    ui->paValue->setText("PA:" + pa + " ST:" + st);
    update();
}

// ADDRESS: FIRMWAREEXE 0x00044eb0
// SYMBOL: _ZN10MainWindow14setPrinterNameEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=20
void MainWindow::setPrinterName() {
    std::string name = getConfigFile()->configFile()->getPrinterName();
    QFontMetrics fm(ui->printerName->font());
    QString elided = fm.elidedText(QString().fromStdString(name), Qt::ElideRight, ui->printerName->width());
    ui->printerName->setText(elided);
    if (m_serverListener != NULL) {
        m_serverListener->changePrinterName(name);
    }
    if (m_appClient != NULL) {
        m_appClient->changePrinterName();
    }
    if (MachineInfo::instMachineInfo != NULL) {
        MachineInfo::instMachineInfo->updatePrinterName();
    }
    if (QrencodeApp::instQrencodeApp != NULL) {
        QrencodeApp::instQrencodeApp->changePrinterName();
    }
}
