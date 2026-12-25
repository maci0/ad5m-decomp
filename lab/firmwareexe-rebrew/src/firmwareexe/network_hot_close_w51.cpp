#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QFontMetrics>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>
#include <pthread.h>
#include <stdint.h>

static QString ICON_PATH;

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

#include <iostream>
#include <string>

namespace mqtt {
static const std::string VERSION_STR = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
}

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

class Config {
public:
    bool getWifiHotspotStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    static const QMetaObject staticMetaObject;
    ConfirmDialog(Icon_Type type, QString msg, QString okText, QWidget *parent = 0);
    uint8_t pad_14[0x18 - 0x14];
};

namespace WIFINAMESPACE {
class Wifi;
}

class MainWindow : public QDialog {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_14[0x1b0 - 0x14];
    WIFINAMESPACE::Wifi *m_wifi;
};

class Ui_NetworkHot {
public:
    QWidget *widget;
    QToolButton *hidePasswd;
    QLabel *name;
    QLabel *labelIPAddress;
    QLabel *password;
    QLabel *labelPassword;
    QLabel *IPAddress;
    QLabel *labelName;
    QToolButton *switchHot;
    QLabel *label;
    QPushButton *title;

    void setupUi(QDialog *NetworkHot);
};

namespace Ui {
class NetworkHot : public Ui_NetworkHot {};
}

class NetworkHot : public QDialog {
public:
    static NetworkHot *instNetworkHot;
    static const QMetaObject staticMetaObject;

    WIFINAMESPACE::Wifi *m_wifi;
    Ui::NetworkHot *ui;
    QString m_ssid;
    QString m_password;
    QString m_ssidEdit;
    QString m_passwordEdit;
    bool m_passwordVisible;
    bool m_hotspotOn;
    uint8_t pad_2e[0x02];
    pthread_t m_thread;
    int m_editTarget;

    NetworkHot(QWidget *parent = 0);
    void initShowMsgPage();
    void enableInputStatus(bool enable);
    void receiveData(QString data);
    QString getSSIDName();
    QString getPassword();
};

NetworkHot *NetworkHot::instNetworkHot = 0;

// UNPROMOTED: FIRMWAREEXE 0x0010dbc8
// UNPROMOTED_SYMBOL: _ZN10NetworkHot11receiveDataE7QString
void NetworkHot::receiveData(QString data) {
    qCritical() << "../source/UI/networkHot.cpp" << __func__ << data;
    if (m_editTarget == 4) {
        if (data.trimmed().length() <= 32) {
            m_ssidEdit = data.trimmed();
            QFont font;
            QFontMetrics fm(font);
            QString elided = fm.elidedText(m_ssidEdit, Qt::ElideRight, ui->name->width());
            ui->name->setText(elided);
        } else {
            m_ssidEdit = data.trimmed().left(32);
            QFont font;
            QFontMetrics fm(font);
            QString elided = fm.elidedText(m_ssidEdit, Qt::ElideRight, ui->name->width());
            ui->name->setText(elided);
        }
    } else if (m_editTarget == 5) {
        QString trimmed = data.trimmed();
        if (trimmed.isNull() || trimmed.isEmpty()) {
            m_passwordEdit = "";
            ui->password->setText("");
        } else if (trimmed.length() < 8) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                Icon_Type_1,
                tr("Password is less than 8 characters"),
                ConfirmDialog::tr("Ok"),
                0);
            ConfirmDialog::instConfirmDialog->show();
        } else if (trimmed.length() <= 32) {
            m_passwordEdit = trimmed;
            QFont font;
            QFontMetrics fm(font);
            QString elided = fm.elidedText(m_passwordEdit, Qt::ElideRight, ui->password->width());
            if (!m_passwordVisible) {
                QString str;
                str.fill(QChar('*'), m_passwordEdit.length());
                ui->password->setText(str);
            } else {
                ui->password->setText(elided);
            }
        } else {
            m_passwordEdit = trimmed.left(32);
            QFont font;
            QFontMetrics fm(font);
            QString elided = fm.elidedText(m_passwordEdit, Qt::ElideRight, ui->password->width());
            if (!m_passwordVisible) {
                QString str;
                str.fill(QChar('*'), m_passwordEdit.length());
                ui->password->setText(str);
            } else {
                ui->password->setText(elided);
            }
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x00110478
// SYMBOL: _ZN10NetworkHotC2EP7QWidget
NetworkHot::NetworkHot(QWidget *parent)
    : QDialog(parent),
      ui(new Ui::NetworkHot) {
    qCritical() << "../source/UI/networkHot.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(250, 2);
    m_thread = 0;
    instNetworkHot = this;
    initShowMsgPage();
    m_wifi = MainWindow::instMainWindow->m_wifi;
    m_ssid = getSSIDName();
    m_password = getPassword();
    if (m_password.isNull() || m_password.isEmpty()) {
        m_password = "";
    }
    if (m_password.length() > 0 && m_password.length() < 8) {
        m_password = "";
    }
    m_ssidEdit = m_ssid;
    m_passwordEdit = m_password;
    m_hotspotOn = getConfigFile()->configFile()->getWifiHotspotStatus();
    if (m_hotspotOn) {
        ui->switchHot->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        enableInputStatus(false);
    } else {
        ui->switchHot->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        enableInputStatus(true);
    }
    QFont font;
    QFontMetrics fm(font);
    QString elided = fm.elidedText(m_ssid, Qt::ElideRight, ui->name->width());
    ui->name->setText(elided);
    m_passwordVisible = false;
    ui->hidePasswd->setIcon(QIcon(":/res/icon/hide.png"));
    QString stars;
    stars.fill(QChar('*'), m_password.length());
    QFont font2;
    QFontMetrics fm2(font2);
    elided = fm2.elidedText(stars, Qt::ElideRight, ui->password->width());
    ui->password->setText(elided);
    QObject::connect(this, "2apThreadEnd()", this, "1doApThreadEnd()");
}
