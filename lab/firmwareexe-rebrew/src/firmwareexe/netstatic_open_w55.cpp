#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string>
#include <sys/wait.h>
#include <unistd.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

extern QString ICON_PATH;

enum Icon_Type {
    ICON_NONE = 0,
    ICON_WARN = 1,
    ICON_OK = 2
};

class Config {
public:
    void setNetworkManualStatus(bool status);
    std::string getNetworkIp();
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
    void setMainNetworkIp(std::string ip);
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
private:
    uint8_t pad[0x28 - sizeof(QDialog)];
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

class Ui_NetworkStatic {
public:
    uint8_t pad_00[0x0c];
    QLabel *ipLabel;         // +0x0c
    QLabel *dnsLabel;        // +0x10
    uint8_t pad_14[0x04];
    QLabel *gatewayLabel;    // +0x18
    QLabel *netmaskLabel;    // +0x1c
    uint8_t pad_20[0x08];
    QPushButton *connectBtn; // +0x28
};

class NetworkStatic : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    Ui_NetworkStatic *ui;   // +0x14
    bool m_isStatic;        // +0x18
    uint8_t pad_19[3];
    int m_editIndex;        // +0x1c

    void setConnectStatus(bool status);
    void setEnableInput();
    void setDisableInput();
    void doOpenStaticSetting();
};

// ADDRESS: FIRMWAREEXE 0x00113f38
// SYMBOL: _ZN13NetworkStatic19doOpenStaticSettingEv
void NetworkStatic::doOpenStaticSetting()
{
    if (MainWindow::instMainWindow->getNetworkType() != 1 &&
        MainWindow::instMainWindow->getNetworkType() != 2) {
        if (WaitMovieDialog::instWaitMovieDialog != 0) {
            WaitMovieDialog::instWaitMovieDialog->close();
            WaitMovieDialog::instWaitMovieDialog = 0;
        }
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            ICON_WARN,
            tr("Please connect the network first."),
            ConfirmDialog::tr("Ok"),
            0);
        ConfirmDialog::instConfirmDialog->show();
        repaint();
        QCoreApplication::processEvents();
        ui->connectBtn->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setNetworkManualStatus(false);
        setEnableInput();
        return;
    }

    if (ui->gatewayLabel->text().isEmpty()) {
        if (WaitMovieDialog::instWaitMovieDialog != 0) {
            WaitMovieDialog::instWaitMovieDialog->close();
            WaitMovieDialog::instWaitMovieDialog = 0;
        }
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            ICON_WARN,
            tr("Gateway is null."),
            ConfirmDialog::tr("Ok"),
            0);
        ConfirmDialog::instConfirmDialog->show();
        repaint();
        QCoreApplication::processEvents();
        return;
    }

    if (ui->ipLabel->text().isEmpty()) {
        if (WaitMovieDialog::instWaitMovieDialog != 0) {
            WaitMovieDialog::instWaitMovieDialog->close();
            WaitMovieDialog::instWaitMovieDialog = 0;
        }
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            ICON_WARN,
            tr("Ip Address is null."),
            ConfirmDialog::tr("Ok"),
            0);
        ConfirmDialog::instConfirmDialog->show();
        repaint();
        QCoreApplication::processEvents();
        return;
    }

    if (ui->netmaskLabel->text().isEmpty()) {
        if (WaitMovieDialog::instWaitMovieDialog != 0) {
            WaitMovieDialog::instWaitMovieDialog->close();
            WaitMovieDialog::instWaitMovieDialog = 0;
        }
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            ICON_WARN,
            tr("Netmask is null."),
            ConfirmDialog::tr("Ok"),
            0);
        ConfirmDialog::instConfirmDialog->show();
        repaint();
        QCoreApplication::processEvents();
        return;
    }

    QString cmd;
    if (MainWindow::instMainWindow->getNetworkType() == 1) {
        system("ipaddr flush dev wlan0");
        cmd = "ifconfig wlan0 " + ui->ipLabel->text() + " netmask " + ui->netmaskLabel->text();
    } else if (MainWindow::instMainWindow->getNetworkType() == 2) {
        system("ipaddr flush dev eth0");
        cmd = "ifconfig eth0 " + ui->ipLabel->text() + " netmask " + ui->netmaskLabel->text();
    }

    int ret = system(cmd.toStdString().c_str());
    qDebug() << __FUNCTION__ << " cmd: " << cmd;
    if (WIFSIGNALED(ret) && (WTERMSIG(ret) == SIGINT || WTERMSIG(ret) == SIGQUIT)) {
        if (WaitMovieDialog::instWaitMovieDialog != 0) {
            WaitMovieDialog::instWaitMovieDialog->close();
            WaitMovieDialog::instWaitMovieDialog = 0;
        }
        qCritical() << "../source/UI/networkStatic.cpp" << __FUNCTION__ << " set network error";
        if (ConfirmDialog::instConfirmDialog == 0) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                ICON_WARN,
                tr("Set ip or netmask error."),
                ConfirmDialog::tr("Ok"),
                0);
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(
                ICON_WARN,
                tr("Set ip or netmask error."));
        }
        ConfirmDialog::instConfirmDialog->show();
        repaint();
        QCoreApplication::processEvents();
        return;
    }

    sleep(1);
    cmd = "route add default gw " + ui->gatewayLabel->text();
    ret = system(cmd.toStdString().c_str());
    qDebug() << __FUNCTION__ << " cmd: " << cmd;
    if (WIFSIGNALED(ret) && (WTERMSIG(ret) == SIGINT || WTERMSIG(ret) == SIGQUIT)) {
        if (WaitMovieDialog::instWaitMovieDialog != 0) {
            WaitMovieDialog::instWaitMovieDialog->close();
            WaitMovieDialog::instWaitMovieDialog = 0;
        }
        qCritical() << "../source/UI/networkStatic.cpp" << __FUNCTION__ << " set network error";
        if (ConfirmDialog::instConfirmDialog == 0) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                ICON_WARN,
                tr("Set gateway error."),
                ConfirmDialog::tr("Ok"),
                0);
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(
                ICON_WARN,
                tr("Set gateway error."));
        }
        ConfirmDialog::instConfirmDialog->show();
        repaint();
        QCoreApplication::processEvents();
        return;
    }

    if (!ui->dnsLabel->text().isEmpty()) {
        QString strDns = "nameserver " + ui->dnsLabel->text();
        QFile file("/etc/resolv.conf");
        if (!file.open(QIODevice::ReadWrite)) {
            qCritical() << "../source/UI/networkStatic.cpp" << __FUNCTION__ << "file open error";
        } else {
            bool found = false;
            QString line;
            while (!file.atEnd()) {
                line = file.readLine().trimmed();
                qDebug() << "  line after = " << line;
                if (line == strDns) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                file.write(strDns.toStdString().c_str());
            }
        }
        file.close();
    }

    getConfigFile()->configFile()->setNetworkManualStatus(true);
    setConnectStatus(true);
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    ConfirmDialog::instConfirmDialog = new ConfirmDialog(
        ICON_OK,
        tr("Set successful."),
        ConfirmDialog::tr("Ok"),
        0);
    ConfirmDialog::instConfirmDialog->show();
    repaint();
    QCoreApplication::processEvents();
    MainWindow::instMainWindow->setMainNetworkIp(getConfigFile()->configFile()->getNetworkIp());
    ui->connectBtn->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    setDisableInput();
}
