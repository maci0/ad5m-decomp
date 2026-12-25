#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPalette>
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

class Config {
public:
    bool getNetworkManualStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    explicit WaitMovieDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
private:
    uint8_t pad[0x28 - sizeof(QDialog)];
};

class Ui_NetworkStatic {
public:
    QWidget *network_static_widget;
    QLabel *labelIp;
    QLabel *labelDns;
    QLabel *editIp;
    QLabel *editDns;
    QLabel *labelNetmask;
    QLabel *editGateway;
    QLabel *editNetmask;
    QLabel *labelGateway;
    QPushButton *help;
    QToolButton *switchStatic;
    QLabel *label;
    QPushButton *title;

    void setupUi(QDialog *NetworkStatic);

    void retranslateUi(QDialog *NetworkStatic) {
        NetworkStatic->setWindowTitle(QString());
        labelIp->setText(QApplication::translate("NetworkStatic", "IP Address:", 0, QApplication::UnicodeUTF8));
        labelDns->setText(QApplication::translate("NetworkStatic", "Dns server:", 0, QApplication::UnicodeUTF8));
        editIp->setText(QString());
        editDns->setText(QString());
        labelNetmask->setText(QApplication::translate("NetworkStatic", "Netmask:", 0, QApplication::UnicodeUTF8));
        editGateway->setText(QString());
        editNetmask->setText(QString());
        labelGateway->setText(QApplication::translate("NetworkStatic", "Gateway:", 0, QApplication::UnicodeUTF8));
        help->setText(QApplication::translate("NetworkStatic", "?", 0, QApplication::UnicodeUTF8));
        switchStatic->setText(QString());
        label->setText(QString());
        title->setText(QApplication::translate("NetworkStatic", "Configure IPV4", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x00115400
// SYMBOL: _ZN16Ui_NetworkStatic7setupUiEP7QDialog
void Ui_NetworkStatic::setupUi(QDialog *NetworkStatic) {
    if (NetworkStatic->objectName().isEmpty())
        NetworkStatic->setObjectName(QString::fromUtf8("NetworkStatic"));
    NetworkStatic->resize(443, 353);
    NetworkStatic->setStyleSheet(QString::fromUtf8("background-color:#303030"));
    network_static_widget = new QWidget(NetworkStatic);
    network_static_widget->setObjectName(QString::fromUtf8("network_static_widget"));
    network_static_widget->setGeometry(QRect(3, 3, 435, 353));
    network_static_widget->setStyleSheet(QString::fromUtf8("background-color:#303030;\nborder:none;\nborder-radius:10px;"));
    labelIp = new QLabel(network_static_widget);
    labelIp->setObjectName(QString::fromUtf8("labelIp"));
    labelIp->setGeometry(QRect(17, 80, 200, 48));
    QPalette palette;
    QBrush brush(QColor(255, 255, 255, 255));
    brush.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
    QBrush brush1(QColor(48, 48, 48, 255));
    brush1.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette.setBrush(QPalette::Active, QPalette::Text, brush);
    palette.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    labelIp->setPalette(palette);
    QFont font;
    font.setBold(false);
    font.setStyle(QFont::StyleNormal);
    font.setWeight(50);
    labelIp->setFont(font);
    labelIp->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;"));
    labelDns = new QLabel(network_static_widget);
    labelDns->setObjectName(QString::fromUtf8("labelDns"));
    labelDns->setGeometry(QRect(17, 260, 200, 48));
    QPalette palette1;
    palette1.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette1.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Active, QPalette::Text, brush);
    palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    labelDns->setPalette(palette1);
    labelDns->setFont(font);
    labelDns->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;"));
    editIp = new QLabel(network_static_widget);
    editIp->setObjectName(QString::fromUtf8("editIp"));
    editIp->setGeometry(QRect(217, 80, 200, 48));
    editIp->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-color: #000000;\ncolor: #FFFFFF;\nfont: 24px;\nborder-radius:5px;"));
    editDns = new QLabel(network_static_widget);
    editDns->setObjectName(QString::fromUtf8("editDns"));
    editDns->setGeometry(QRect(217, 260, 200, 48));
    editDns->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-color: #000000;\ncolor: #FFFFFF;\nfont: 24px;\nborder-radius:5px;"));
    labelNetmask = new QLabel(network_static_widget);
    labelNetmask->setObjectName(QString::fromUtf8("labelNetmask"));
    labelNetmask->setGeometry(QRect(16, 140, 200, 48));
    QPalette palette2;
    palette2.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette2.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette2.setBrush(QPalette::Active, QPalette::Text, brush);
    palette2.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette2.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette2.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette2.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette2.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette2.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette2.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette2.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette2.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette2.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette2.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette2.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette2.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette2.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette2.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    labelNetmask->setPalette(palette2);
    labelNetmask->setFont(font);
    labelNetmask->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;"));
    editGateway = new QLabel(network_static_widget);
    editGateway->setObjectName(QString::fromUtf8("editGateway"));
    editGateway->setGeometry(QRect(217, 200, 200, 48));
    editGateway->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-color: #000000;\ncolor: #FFFFFF;\nfont: 24px;\nborder-radius:5px;"));
    editNetmask = new QLabel(network_static_widget);
    editNetmask->setObjectName(QString::fromUtf8("editNetmask"));
    editNetmask->setGeometry(QRect(217, 140, 200, 48));
    editNetmask->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-color: #000000;\ncolor: #FFFFFF;\nfont: 24px;\nborder-radius:5px;"));
    labelGateway = new QLabel(network_static_widget);
    labelGateway->setObjectName(QString::fromUtf8("labelGateway"));
    labelGateway->setGeometry(QRect(16, 200, 200, 48));
    QPalette palette3;
    palette3.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette3.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette3.setBrush(QPalette::Active, QPalette::Text, brush);
    palette3.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette3.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette3.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette3.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette3.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette3.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette3.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette3.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette3.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette3.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette3.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette3.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette3.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette3.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette3.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    labelGateway->setPalette(palette3);
    labelGateway->setFont(font);
    labelGateway->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;"));
    help = new QPushButton(network_static_widget);
    help->setObjectName(QString::fromUtf8("help"));
    help->setGeometry(QRect(500, 410, 41, 41));
    help->setStyleSheet(QString::fromUtf8("font:20px;color:#FFFFFF"));
    switchStatic = new QToolButton(network_static_widget);
    switchStatic->setObjectName(QString::fromUtf8("switchStatic"));
    switchStatic->setGeometry(QRect(290, 0, 131, 64));
    switchStatic->setStyleSheet(QString::fromUtf8("border:0px;\nborder-radius:0px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/settings/network/on.png"), QSize(), QIcon::Normal, QIcon::Off);
    switchStatic->setIcon(icon);
    switchStatic->setIconSize(QSize(120, 64));
    label = new QLabel(network_static_widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(20, 70, 400, 2));
    label->setStyleSheet(QString::fromUtf8("background-color: #4B4B4B;"));
    title = new QPushButton(network_static_widget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(20, 10, 261, 51));
    title->setStyleSheet(QString::fromUtf8("QPushButton{color:#FFFFFF;\nfont:20px;\nborder:none;\nbackground-color:#303030;\ntext-align:left;\n}\nQPushButton:focus{outline:none;}"));
    title->setIconSize(QSize(28, 28));

    retranslateUi(NetworkStatic);

    QMetaObject::connectSlotsByName(NetworkStatic);
}

namespace Ui {
    class NetworkStatic : public Ui_NetworkStatic {};
}

class NetworkStatic : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static NetworkStatic *instNetworkStatic;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    explicit NetworkStatic(QWidget *parent = 0);
    ~NetworkStatic();

    void closeStaticSetting();
    void setDisableInput();
    void setEnableInput();

private:
    Ui::NetworkStatic *ui; // +0x14
    bool m_field18;        // +0x18
    int m_editType;        // +0x1c
    bool m_manualStatus;   // +0x20
};

// Verified RELOC: Ui_NetworkStatic::setupUi(QDialog*) @ 0x00115400 (4,652 B)
