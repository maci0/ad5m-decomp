#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <string>

namespace mqtt {
static const std::string VERSION = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
}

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

    void retranslateUi(QDialog *NetworkHot) {
        NetworkHot->setWindowTitle(QString());
        hidePasswd->setText(QString());
        name->setText(QString());
        labelIPAddress->setText(QApplication::translate("NetworkHot", "IP:", 0, QApplication::UnicodeUTF8));
        password->setText(QString());
        labelPassword->setText(QApplication::translate("NetworkHot", "Password:", 0, QApplication::UnicodeUTF8));
        IPAddress->setText(QApplication::translate("NetworkHot", "192.168.0.240", 0, QApplication::UnicodeUTF8));
        labelName->setText(QApplication::translate("NetworkHot", "SSID:", 0, QApplication::UnicodeUTF8));
        switchHot->setText(QString());
        label->setText(QString());
        title->setText(QApplication::translate("NetworkHot", "Hotspot", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x00110bec
// SYMBOL: _ZN13Ui_NetworkHot7setupUiEP7QDialog
void Ui_NetworkHot::setupUi(QDialog *NetworkHot) {
    if (NetworkHot->objectName().isEmpty())
        NetworkHot->setObjectName(QString::fromUtf8("NetworkHot"));
    NetworkHot->resize(443, 353);
    NetworkHot->setStyleSheet(QString::fromUtf8("background-color:#303030;"));
    widget = new QWidget(NetworkHot);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(3, 3, 435, 353));
    widget->setStyleSheet(QString::fromUtf8("background-color:#303030;\nborder:none;\nborder-radius:10px;"));
    hidePasswd = new QToolButton(widget);
    hidePasswd->setObjectName(QString::fromUtf8("hidePasswd"));
    hidePasswd->setGeometry(QRect(329, 211, 91, 51));
    hidePasswd->setStyleSheet(QString::fromUtf8("border:0px;\n"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/hide.png"), QSize(), QIcon::Normal, QIcon::Off);
    hidePasswd->setIcon(icon);
    hidePasswd->setIconSize(QSize(30, 20));
    name = new QLabel(widget);
    name->setObjectName(QString::fromUtf8("name"));
    name->setGeometry(QRect(70, 120, 251, 45));
    name->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-color: #000000;\ncolor: #FFFFFF;\nfont: 24px;\nborder-radius:5px;"));
    labelIPAddress = new QLabel(widget);
    labelIPAddress->setObjectName(QString::fromUtf8("labelIPAddress"));
    labelIPAddress->setGeometry(QRect(20, 260, 171, 40));
    labelIPAddress->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\nfont: 20px;\ncolor: #FFFFFF;"));
    password = new QLabel(widget);
    password->setObjectName(QString::fromUtf8("password"));
    password->setGeometry(QRect(70, 213, 251, 45));
    password->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-color: #000000;\ncolor: #FFFFFF;\nfont: 24px;\nborder-radius:5px;"));
    labelPassword = new QLabel(widget);
    labelPassword->setObjectName(QString::fromUtf8("labelPassword"));
    labelPassword->setGeometry(QRect(20, 170, 171, 40));
    labelPassword->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\nfont: 20px;\ncolor: #FFFFFF;"));
    IPAddress = new QLabel(widget);
    IPAddress->setObjectName(QString::fromUtf8("IPAddress"));
    IPAddress->setGeometry(QRect(70, 290, 300, 51));
    IPAddress->setStyleSheet(QString::fromUtf8("border:0px solid #FFFFFF;\nbackground-color: #303030;\ncolor: #FFFFFF;\nfont: 24px;\nborder-radius:5px;"));
    labelName = new QLabel(widget);
    labelName->setObjectName(QString::fromUtf8("labelName"));
    labelName->setGeometry(QRect(20, 77, 171, 40));
    labelName->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\nfont: 20px;\ncolor: #FFFFFF;"));
    switchHot = new QToolButton(widget);
    switchHot->setObjectName(QString::fromUtf8("switchHot"));
    switchHot->setGeometry(QRect(290, 0, 131, 64));
    switchHot->setStyleSheet(QString::fromUtf8("border:0px;\nborder-radius:0px;"));
    QIcon icon1;
    icon1.addFile(QString::fromUtf8(":/res/icon/settings/network/on.png"), QSize(), QIcon::Normal, QIcon::Off);
    switchHot->setIcon(icon1);
    switchHot->setIconSize(QSize(120, 64));
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(20, 70, 400, 2));
    label->setStyleSheet(QString::fromUtf8("background-color: #4B4B4B;"));
    title = new QPushButton(widget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(20, 10, 261, 51));
    title->setStyleSheet(QString::fromUtf8("QPushButton{color:#FFFFFF;\nfont:20px;\nborder:none;\nbackground-color:#303030;\ntext-align:left;\n}\nQPushButton:focus{outline:none;}"));
    title->setIconSize(QSize(28, 28));
    name->raise();
    labelIPAddress->raise();
    password->raise();
    labelPassword->raise();
    IPAddress->raise();
    labelName->raise();
    hidePasswd->raise();
    switchHot->raise();
    label->raise();
    title->raise();

    retranslateUi(NetworkHot);

    QMetaObject::connectSlotsByName(NetworkHot);
}

namespace Ui {
    class NetworkHot : public Ui_NetworkHot {};
}

class NetworkHot : public QDialog {
public:
    static NetworkHot *instNetworkHot;
    ~NetworkHot();
    void stopThread();
private:
    int m_field14;          // +0x14
    Ui::NetworkHot *ui;     // +0x18
    QString m_str1c;        // +0x1c
    QString m_str20;        // +0x20
    QString m_str24;        // +0x24
    QString m_str28;        // +0x28
};

NetworkHot *NetworkHot::instNetworkHot = 0;

// ADDRESS: FIRMWAREEXE 0x0010e690
// SYMBOL: _ZN10NetworkHotD1Ev
NetworkHot::~NetworkHot() {
    qCritical() << "../source/UI/networkHot.cpp" << __func__;
    stopThread();
    if (instNetworkHot != 0) {
        instNetworkHot = 0;
        delete ui;
    }
}
