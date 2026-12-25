#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QFont>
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

class Ui_GuiderQrencode {
public:
    QWidget *qrcodeWidget;
    QLabel *qrcodeTip;
    QWidget *widget;
    QLabel *labelQrencode;
    QToolButton *refresh;
    QWidget *noNetworkWidget;
    QLabel *noNetwork;
    QWidget *accountWidget;
    QLabel *accountIcon;
    QLabel *accountName;
    QToolButton *out;
    QToolButton *Next;
    QLabel *title;
    QPushButton *drop;

    void setupUi(QWidget *GuiderQrencode);

    void retranslateUi(QWidget *GuiderQrencode) {
        GuiderQrencode->setWindowTitle(QString());
        qrcodeTip->setText(QApplication::translate("GuiderQrencode", "Please open Flash Studio to scan this QR code\nfor binding the device and account.", 0, QApplication::UnicodeUTF8));
        labelQrencode->setText(QString());
        refresh->setText(QString());
        noNetwork->setText(QApplication::translate("GuiderQrencode", "Currently not connected to any networks.Please\nconnect to the network to proceed.", 0, QApplication::UnicodeUTF8));
        accountIcon->setText(QString());
        accountName->setText(QString());
        out->setText(QString());
        Next->setText(QApplication::translate("GuiderQrencode", "Next", 0, QApplication::UnicodeUTF8));
        title->setText(QApplication::translate("GuiderQrencode", "Bind Account", 0, QApplication::UnicodeUTF8));
        drop->setText(QApplication::translate("GuiderQrencode", "Skip", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x00242b90
// SYMBOL: _ZN17Ui_GuiderQrencode7setupUiEP7QWidget
void Ui_GuiderQrencode::setupUi(QWidget *GuiderQrencode) {
    if (GuiderQrencode->objectName().isEmpty())
        GuiderQrencode->setObjectName(QString::fromUtf8("GuiderQrencode"));
    GuiderQrencode->resize(800, 480);
    GuiderQrencode->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E"));
    qrcodeWidget = new QWidget(GuiderQrencode);
    qrcodeWidget->setObjectName(QString::fromUtf8("qrcodeWidget"));
    qrcodeWidget->setGeometry(QRect(60, 70, 700, 331));
    qrcodeTip = new QLabel(qrcodeWidget);
    qrcodeTip->setObjectName(QString::fromUtf8("qrcodeTip"));
    qrcodeTip->setGeometry(QRect(0, 242, 694, 81));
    QFont font;
    font.setBold(false);
    font.setStyle(QFont::StyleNormal);
    font.setWeight(50);
    qrcodeTip->setFont(font);
    qrcodeTip->setStyleSheet(QString::fromUtf8("font:22px;\nborder:0px;\ncolor:#FFFFFF;\nborder:0px;"));
    qrcodeTip->setAlignment(Qt::AlignCenter);
    widget = new QWidget(qrcodeWidget);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(230, 20, 210, 210));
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
    noNetworkWidget = new QWidget(GuiderQrencode);
    noNetworkWidget->setObjectName(QString::fromUtf8("noNetworkWidget"));
    noNetworkWidget->setGeometry(QRect(60, 70, 700, 331));
    noNetwork = new QLabel(noNetworkWidget);
    noNetwork->setObjectName(QString::fromUtf8("noNetwork"));
    noNetwork->setGeometry(QRect(0, 70, 694, 131));
    noNetwork->setFont(font);
    noNetwork->setStyleSheet(QString::fromUtf8("font:22px;\nborder:0px;\ncolor:#FFFFFF;\nborder:0px;"));
    noNetwork->setAlignment(Qt::AlignCenter);
    noNetwork->setWordWrap(true);
    accountWidget = new QWidget(GuiderQrencode);
    accountWidget->setObjectName(QString::fromUtf8("accountWidget"));
    accountWidget->setGeometry(QRect(60, 70, 700, 331));
    accountIcon = new QLabel(accountWidget);
    accountIcon->setObjectName(QString::fromUtf8("accountIcon"));
    accountIcon->setGeometry(QRect(265, 50, 160, 160));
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
    accountIcon->setPalette(palette1);
    accountIcon->setFont(font);
    accountIcon->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\nfont: 24px;\ncolor:#FFFFFF;\nborder-radius:20px;"));
    accountName = new QLabel(accountWidget);
    accountName->setObjectName(QString::fromUtf8("accountName"));
    accountName->setGeometry(QRect(10, 230, 671, 61));
    accountName->setFont(font);
    accountName->setStyleSheet(QString::fromUtf8("font:22px;\nborder:0px;\ncolor:#FFFFFF;\nborder:0px;"));
    accountName->setAlignment(Qt::AlignCenter);
    out = new QToolButton(accountWidget);
    out->setObjectName(QString::fromUtf8("out"));
    out->setGeometry(QRect(630, 280, 60, 60));
    out->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/settings/out.png);\nborder:none;\n\n"));
    out->setIconSize(QSize(28, 28));
    out->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    Next = new QToolButton(GuiderQrencode);
    Next->setObjectName(QString::fromUtf8("Next"));
    Next->setGeometry(QRect(580, 410, 180, 50));
    Next->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    Next->setToolButtonStyle(Qt::ToolButtonIconOnly);
    title = new QLabel(GuiderQrencode);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(20, 10, 561, 51));
    title->setFont(font);
    title->setStyleSheet(QString::fromUtf8("font:25px;\nborder:0px;\ncolor:#FFFFFF;"));
    drop = new QPushButton(GuiderQrencode);
    drop->setObjectName(QString::fromUtf8("drop"));
    drop->setGeometry(QRect(580, 10, 200, 50));
    drop->setStyleSheet(QString::fromUtf8("QPushButton{\ncolor:#3993FA;\nfont:25px;\nbackground-color:#3E3E3E;\nborder-radius:0px;\nborder:0px;\ntext-align:right;\n}\nQPushButton:focus{outline:none;}\n"));
    noNetworkWidget->raise();
    Next->raise();
    title->raise();
    drop->raise();
    accountWidget->raise();
    qrcodeWidget->raise();

    retranslateUi(GuiderQrencode);

    QMetaObject::connectSlotsByName(GuiderQrencode);
}

namespace Ui {
    class GuiderQrencode : public Ui_GuiderQrencode {};
}

class GuiderQrencode : public QWidget {
public:
    static GuiderQrencode *instGuiderQrencode;
    ~GuiderQrencode();
private:
    Ui::GuiderQrencode *ui;
};

GuiderQrencode *GuiderQrencode::instGuiderQrencode = 0;

// ADDRESS: FIRMWAREEXE 0x0023f508
// SYMBOL: _ZN14GuiderQrencodeD2Ev
GuiderQrencode::~GuiderQrencode() {
    qCritical() << "../source/guider/guiderQrencode.cpp" << __func__;
    instGuiderQrencode = 0;
    delete ui;
}
