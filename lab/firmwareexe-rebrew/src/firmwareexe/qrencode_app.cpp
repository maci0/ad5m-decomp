#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QPointer>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QFont>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPalette>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <string>

namespace mqtt {
static const std::string VERSION = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
}

class Ui_QrencodeApp {
public:
    QToolButton *back;
    QWidget *qrcodeWidget;
    QLabel *qrcodeTip;
    QWidget *widget;
    QLabel *labelQrencode;
    QToolButton *refresh;
    QWidget *noNetworkWidget;
    QLabel *noNetwork;
    QWidget *accountWidget;
    QLabel *accountName;
    QToolButton *out;
    QLabel *accountIcon;
    QWidget *lanWidget;
    QLabel *lantip;

    void setupUi(QWidget *QrencodeApp);

    void retranslateUi(QWidget *QrencodeApp) {
        QrencodeApp->setWindowTitle(QString());
        back->setText(QApplication::translate("QrencodeApp", "My account", 0, QApplication::UnicodeUTF8));
        qrcodeTip->setText(QApplication::translate("QrencodeApp", "Please open Flash Studio to scan this QR code\nfor binding the device and account.", 0, QApplication::UnicodeUTF8));
        labelQrencode->setText(QString());
        refresh->setText(QString());
        noNetwork->setText(QApplication::translate("QrencodeApp", "Currently not connected to any networks.Please\nconnect to the network to proceed.", 0, QApplication::UnicodeUTF8));
        accountName->setText(QString());
        out->setText(QString());
        accountIcon->setText(QString());
        lantip->setText(QApplication::translate("QrencodeApp", "Currently is LAN mode. \nFlash Studio is disabled.", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x001af598
// SYMBOL: _ZN14Ui_QrencodeApp7setupUiEP7QWidget
void Ui_QrencodeApp::setupUi(QWidget *QrencodeApp) {
    if (QrencodeApp->objectName().isEmpty())
        QrencodeApp->setObjectName(QString::fromUtf8("QrencodeApp"));
    QrencodeApp->resize(720, 430);
    QrencodeApp->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E"));
    back = new QToolButton(QrencodeApp);
    back->setObjectName(QString::fromUtf8("back"));
    back->setGeometry(QRect(11, 10, 691, 51));
    back->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:25px;\nborder-bottom:1px solid rgb(85, 87, 83);\nborder-left:0px;\nborder-right:0px;\nborder-top:0px;\nbackground-color: #3E3E3E;\nborder-radius:0px;\nmargin-left:-20px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/guider/back.png"), QSize(), QIcon::Normal, QIcon::Off);
    back->setIcon(icon);
    back->setIconSize(QSize(68, 68));
    back->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    qrcodeWidget = new QWidget(QrencodeApp);
    qrcodeWidget->setObjectName(QString::fromUtf8("qrcodeWidget"));
    qrcodeWidget->setGeometry(QRect(10, 70, 700, 350));
    qrcodeTip = new QLabel(qrcodeWidget);
    qrcodeTip->setObjectName(QString::fromUtf8("qrcodeTip"));
    qrcodeTip->setGeometry(QRect(0, 252, 694, 81));
    QFont font;
    font.setBold(false);
    font.setStyle(QFont::StyleNormal);
    font.setWeight(50);
    qrcodeTip->setFont(font);
    qrcodeTip->setStyleSheet(QString::fromUtf8("font:22px;\nborder:0px;\ncolor:#FFFFFF;\nborder:0px;"));
    qrcodeTip->setAlignment(Qt::AlignCenter);
    widget = new QWidget(qrcodeWidget);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(239, 16, 210, 210));
    widget->setStyleSheet(QString::fromUtf8("background-color: #FFFFFF;"));
    labelQrencode = new QLabel(widget);
    labelQrencode->setObjectName(QString::fromUtf8("labelQrencode"));
    labelQrencode->setGeometry(QRect(5, 5, 200, 200));
    QPalette palette;
    QBrush brush(QColor(255, 255, 255, 255));
    brush.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
    QBrush brush1(QColor(0, 0, 0, 0));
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
    labelQrencode->setPalette(palette);
    labelQrencode->setFont(font);
    labelQrencode->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\nfont: 24px;\ncolor:#FFFFFF;"));
    refresh = new QToolButton(widget);
    refresh->setObjectName(QString::fromUtf8("refresh"));
    refresh->setGeometry(QRect(5, 5, 200, 200));
    refresh->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nborder-radius:10px;\nborder:0px;\nbackground-image: url(:/res/icon/network/refresh.png);\n}"));
    refresh->setToolButtonStyle(Qt::ToolButtonIconOnly);
    noNetworkWidget = new QWidget(QrencodeApp);
    noNetworkWidget->setObjectName(QString::fromUtf8("noNetworkWidget"));
    noNetworkWidget->setGeometry(QRect(10, 70, 700, 350));
    noNetwork = new QLabel(noNetworkWidget);
    noNetwork->setObjectName(QString::fromUtf8("noNetwork"));
    noNetwork->setGeometry(QRect(0, 70, 694, 131));
    noNetwork->setFont(font);
    noNetwork->setStyleSheet(QString::fromUtf8("font:22px;\nborder:0px;\ncolor:#FFFFFF;\nborder:0px;"));
    noNetwork->setAlignment(Qt::AlignCenter);
    noNetwork->setWordWrap(true);
    accountWidget = new QWidget(QrencodeApp);
    accountWidget->setObjectName(QString::fromUtf8("accountWidget"));
    accountWidget->setGeometry(QRect(10, 70, 700, 350));
    accountName = new QLabel(accountWidget);
    accountName->setObjectName(QString::fromUtf8("accountName"));
    accountName->setGeometry(QRect(13, 200, 671, 61));
    accountName->setFont(font);
    accountName->setStyleSheet(QString::fromUtf8("font:22px;\nborder:0px;\ncolor:#FFFFFF;\nborder:0px;"));
    accountName->setAlignment(Qt::AlignCenter);
    out = new QToolButton(accountWidget);
    out->setObjectName(QString::fromUtf8("out"));
    out->setGeometry(QRect(630, 280, 60, 60));
    out->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/settings/out.png);\nborder:none;\n\n"));
    out->setIconSize(QSize(28, 28));
    out->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    accountIcon = new QLabel(accountWidget);
    accountIcon->setObjectName(QString::fromUtf8("accountIcon"));
    accountIcon->setGeometry(QRect(268, 20, 160, 160));
    QPalette palette1;
    palette1.setBrush(QPalette::Active, QPalette::WindowText, brush);
    QBrush brush2(QColor(62, 62, 62, 255));
    brush2.setStyle(Qt::SolidPattern);
    palette1.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Text, brush);
    palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    accountIcon->setPalette(palette1);
    accountIcon->setFont(font);
    accountIcon->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;\nborder:0px;\nfont: 24px;\nborder-radius:8px;"));
    lanWidget = new QWidget(QrencodeApp);
    lanWidget->setObjectName(QString::fromUtf8("lanWidget"));
    lanWidget->setGeometry(QRect(10, 70, 700, 350));
    lantip = new QLabel(lanWidget);
    lantip->setObjectName(QString::fromUtf8("lantip"));
    lantip->setGeometry(QRect(0, 70, 694, 131));
    lantip->setFont(font);
    lantip->setStyleSheet(QString::fromUtf8("font:22px;\nborder:0px;\ncolor:#FFFFFF;\nborder:0px;"));
    lantip->setAlignment(Qt::AlignCenter);
    back->raise();
    accountWidget->raise();
    noNetworkWidget->raise();
    lanWidget->raise();
    qrcodeWidget->raise();

    retranslateUi(QrencodeApp);

    QMetaObject::connectSlotsByName(QrencodeApp);
}

namespace Ui {
    class QrencodeApp : public Ui_QrencodeApp {};
}

class QrencodeApp : public QWidget {
public:
    static QrencodeApp *instQrencodeApp;
    ~QrencodeApp();
    void setDomainKeepAlive(bool keepAlive);
private:
    Ui::QrencodeApp *ui;        // +0x14
    int m_field18;              // +0x18
    QPointer<QTimer> m_timer;   // +0x1c
};

QrencodeApp *QrencodeApp::instQrencodeApp = 0;

// ADDRESS: FIRMWAREEXE 0x001aaed4
// SYMBOL: _ZN11QrencodeAppD1Ev
QrencodeApp::~QrencodeApp() {
    qCritical() << "../source/UI/qrencodeApp.cpp" << __func__;
    setDomainKeepAlive(false);
    if (instQrencodeApp != 0) {
        instQrencodeApp = 0;
        delete ui;
    }
}
