#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdint.h>
#include <string>

#include <QtCore/QChar>
#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

enum Icon_Type {
    ICON_NONE = 0,
    ICON_WARN = 1,
    ICON_OK = 2
};

class Config {
public:
    void setNetworkIp(const std::string &ip);
    void setNetworkGateway(const std::string &gateway);
    void setNetworkNetmask(const std::string &netmask);
    void setNetworkDns(const std::string &dns);
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    explicit ConfirmDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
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

    void receiveData(QString data);
};

// ADDRESS: FIRMWAREEXE 0x00113578
// SYMBOL: _ZN13NetworkStatic11receiveDataE7QString
void NetworkStatic::receiveData(QString data)
{
    qCritical() << "../source/UI/networkStatic.cpp" << __func__ << "ip: " << data;
    struct in_addr addr;
    if (m_editIndex != 8) {
        if (!inet_aton(data.toStdString().c_str(), &addr) || data.split('.').size() != 4) {
            qDebug() << " ip not ok";
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                ICON_WARN,
                tr("Invalid address."),
                ConfirmDialog::tr("Ok"),
                0);
            ConfirmDialog::instConfirmDialog->show();
            repaint();
            QCoreApplication::processEvents();
            return;
        }
    }
    if (m_editIndex == 6) {
        ui->ipLabel->setText(data.trimmed());
        getConfigFile()->configFile()->setNetworkIp(data.trimmed().toStdString());
    } else if (m_editIndex == 7) {
        ui->gatewayLabel->setText(data.trimmed());
        getConfigFile()->configFile()->setNetworkGateway(data.trimmed().toStdString());
    } else if (m_editIndex == 9) {
        ui->netmaskLabel->setText(data.trimmed());
        getConfigFile()->configFile()->setNetworkNetmask(data.trimmed().toStdString());
    } else if (m_editIndex == 8) {
        ui->dnsLabel->setText(data.trimmed());
        getConfigFile()->configFile()->setNetworkDns(data.trimmed().toStdString());
    }
}
