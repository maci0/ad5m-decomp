#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QProcess>
#include <QtCore/QString>
#include <QtGui/QDialog>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

class Config {
public:
    void setNetworkManualStatus(bool status);
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class MainWindow : public QDialog {
public:
    static MainWindow *instMainWindow;
    int getNetworkType();
    void checkWifiSuccess(QString name);
    void connectEthSuccess();
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
private:
    uint8_t pad[0x28 - sizeof(QDialog)];
};

class Ui_NetworkStatic;

class NetworkStatic : public QDialog {
public:
    Ui_NetworkStatic *ui;   // +0x14
    bool m_isStatic;        // +0x18
    uint8_t pad_19[3];
    int m_editIndex;        // +0x1c

    void setConnectStatus(bool status);
    void doCloseStaticSetting();
};

// ADDRESS: FIRMWAREEXE 0x00112ff4
// SYMBOL: _ZN13NetworkStatic20doCloseStaticSettingEv
void NetworkStatic::doCloseStaticSetting()
{
    system("killall udhcpc");
    getConfigFile()->configFile()->setNetworkManualStatus(false);
    if (MainWindow::instMainWindow->getNetworkType() == 1) {
        qDebug() << "../source/UI/networkStatic.cpp" << __FUNCTION__ << "Network Wifi";
        system("ipaddr flush dev wlan0");
        sleep(1);
        QProcess::startDetached("udhcpc -i wlan0");
        setConnectStatus(false);
        MainWindow::instMainWindow->checkWifiSuccess("");
        sleep(3);
        if (WaitMovieDialog::instWaitMovieDialog != 0) {
            WaitMovieDialog::instWaitMovieDialog->close();
            WaitMovieDialog::instWaitMovieDialog = 0;
        }
    } else if (MainWindow::instMainWindow->getNetworkType() == 2) {
        qDebug() << "../source/UI/networkStatic.cpp" << __FUNCTION__ << "Network Eth";
        system("ipaddr flush dev eth0");
        sleep(1);
        QProcess::startDetached("udhcpc -i eth0 -p /var/run/udhcpc.pid");
        setConnectStatus(false);
        MainWindow::instMainWindow->connectEthSuccess();
        sleep(3);
        if (WaitMovieDialog::instWaitMovieDialog != 0) {
            WaitMovieDialog::instWaitMovieDialog->close();
            WaitMovieDialog::instWaitMovieDialog = 0;
        }
    } else {
        if (WaitMovieDialog::instWaitMovieDialog != 0) {
            WaitMovieDialog::instWaitMovieDialog->close();
            WaitMovieDialog::instWaitMovieDialog = 0;
        }
    }
}
