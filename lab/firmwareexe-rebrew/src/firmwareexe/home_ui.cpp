#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QMovie>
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

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

enum SetTempType {
    TEMP_EXTRUDER_1 = 1,
    TEMP_EXTRUDER_L = 2,
    TEMP_PLATFORM = 3
};

class SerialObject {
public:
    void setLeftNozzleTemp(int temp);
    void setRightNozzleTemp(int temp);
    void setPlatformHeat(int temp);
};

class SetTempDialog : public QDialog {
public:
    static SetTempDialog *instSetTempDialog;
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    float getNozzleRightRealTemp();
    float getBedRealTemp();
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    explicit ConfirmDialog(Icon_Type icon, QString text, QString okText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString text);
private:
    uint8_t pad[0x18 - sizeof(QDialog)];
};

class Ui_Home {
public:
    QWidget *widgetOne;
    QWidget *widgetIdle;
    QToolButton *btnMachine;
    QLabel *btnMachineName;
    QPushButton *fileList;
    QPushButton *remove;
    QPushButton *ossInfo;
    QWidget *widgetADMPRO;
    QToolButton *platform;
    QToolButton *extruderL;
    QToolButton *led;
    QToolButton *info;
    QLabel *fan;
    QLabel *extruderT;
    QLabel *bedT;
    QWidget *widgetADM;
    QToolButton *platformAdm;
    QToolButton *extruderAdm;
    QToolButton *infoAdm;
    QLabel *extruderTAdm;
    QLabel *bedTAdm;
    QWidget *widgetTwo;
    QWidget *widget_9;
    QToolButton *back;
    QLabel *label_3;
    QLabel *ipAddress;
    QLabel *firmwareVersion;
    QLabel *label_15;
    QLabel *label_7;
    QLabel *label_5;
    QLabel *ram;
    QLabel *label_14;
    QLabel *volume;
    QLabel *label_9;
    QLabel *mac;
    QLabel *printerModel;
    QLabel *label_16;
    QLabel *serialNo;
    QLabel *label_17;
    QLabel *timeUsage;
    QLabel *label_18;
    QLabel *filamentUsage;
    QLabel *polar;
    QLabel *label_19;
    QLabel *flash;
    QLabel *label_20;

    void setupUi(QDialog *Home);
    void retranslateUi(QDialog *Home);
};

// ADDRESS: FIRMWAREEXE 0x00064cd4
// SYMBOL: _ZN7Ui_Home13retranslateUiEP7QDialog
void Ui_Home::retranslateUi(QDialog *Home) {
    Home->setWindowTitle(QApplication::translate("Home", "Dialog", 0, QApplication::UnicodeUTF8));
    btnMachine->setText(QString());
    btnMachineName->setText(QApplication::translate("Home", "Adventurer 5M", 0, QApplication::UnicodeUTF8));
    fileList->setText(QApplication::translate("Home", "fileList", 0, QApplication::UnicodeUTF8));
    remove->setText(QApplication::translate("Home", "remove", 0, QApplication::UnicodeUTF8));
    ossInfo->setText(QApplication::translate("Home", "ossInfo", 0, QApplication::UnicodeUTF8));
    platform->setText(QString());
    extruderL->setText(QString());
    led->setText(QString());
    info->setText(QString());
    fan->setText(QString());
    extruderT->setText(QApplication::translate("Home", "0", 0, QApplication::UnicodeUTF8));
    bedT->setText(QApplication::translate("Home", "0", 0, QApplication::UnicodeUTF8));
    platformAdm->setText(QString());
    extruderAdm->setText(QString());
    infoAdm->setText(QString());
    extruderTAdm->setText(QApplication::translate("Home", "0", 0, QApplication::UnicodeUTF8));
    bedTAdm->setText(QApplication::translate("Home", "0", 0, QApplication::UnicodeUTF8));
    back->setText(QApplication::translate("Home", "Printer Info", 0, QApplication::UnicodeUTF8));
    label_3->setText(QApplication::translate("Home", "Printer Model:", 0, QApplication::UnicodeUTF8));
    ipAddress->setText(QApplication::translate("Home", "0", 0, QApplication::UnicodeUTF8));
    firmwareVersion->setText(QApplication::translate("Home", "V2.0.0-1.3", 0, QApplication::UnicodeUTF8));
    label_15->setText(QApplication::translate("Home", "Firmware Version:", 0, QApplication::UnicodeUTF8));
    label_7->setText(QApplication::translate("Home", "IP-Address:", 0, QApplication::UnicodeUTF8));
    label_5->setText(QApplication::translate("Home", "Build Volume:", 0, QApplication::UnicodeUTF8));
    ram->setText(QApplication::translate("Home", "5.36G", 0, QApplication::UnicodeUTF8));
    label_14->setText(QApplication::translate("Home", "Remaining RAM:", 0, QApplication::UnicodeUTF8));
    volume->setText(QApplication::translate("Home", "220 x 220 x 220mm", 0, QApplication::UnicodeUTF8));
    label_9->setText(QApplication::translate("Home", "MAC:", 0, QApplication::UnicodeUTF8));
    mac->setText(QApplication::translate("Home", "0", 0, QApplication::UnicodeUTF8));
    printerModel->setText(QApplication::translate("Home", "Creator M", 0, QApplication::UnicodeUTF8));
    label_16->setText(QApplication::translate("Home", "Serial No:", 0, QApplication::UnicodeUTF8));
    serialNo->setText(QApplication::translate("Home", "0", 0, QApplication::UnicodeUTF8));
    label_17->setText(QApplication::translate("Home", "Printing Time:", 0, QApplication::UnicodeUTF8));
    timeUsage->setText(QApplication::translate("Home", "0", 0, QApplication::UnicodeUTF8));
    label_18->setText(QApplication::translate("Home", "Filament Usage:", 0, QApplication::UnicodeUTF8));
    filamentUsage->setText(QApplication::translate("Home", "0", 0, QApplication::UnicodeUTF8));
    polar->setText(QString());
    label_19->setText(QApplication::translate("Home", "Polar Code:", 0, QApplication::UnicodeUTF8));
    flash->setText(QString());
    label_20->setText(QApplication::translate("Home", "Flash Code:", 0, QApplication::UnicodeUTF8));
}

// ADDRESS: FIRMWAREEXE 0x00065780
// SYMBOL: _ZN7Ui_Home7setupUiEP7QDialog
void Ui_Home::setupUi(QDialog *Home) {
    if (Home->objectName().isEmpty())
        Home->setObjectName(QString::fromUtf8("Home"));
    Home->resize(714, 848);
    Home->setStyleSheet(QString::fromUtf8("background-color:#303030"));
    widgetOne = new QWidget(Home);
    widgetOne->setObjectName(QString::fromUtf8("widgetOne"));
    widgetOne->setGeometry(QRect(0, 0, 714, 431));
    widgetOne->setStyleSheet(QString::fromUtf8("background-color:#303030"));
    widgetIdle = new QWidget(widgetOne);
    widgetIdle->setObjectName(QString::fromUtf8("widgetIdle"));
    widgetIdle->setGeometry(QRect(8, 10, 575, 411));
    widgetIdle->setAutoFillBackground(false);
    widgetIdle->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;\nborder-radius:10px;"));
    btnMachine = new QToolButton(widgetIdle);
    btnMachine->setObjectName(QString::fromUtf8("btnMachine"));
    btnMachine->setGeometry(QRect(190, 20, 180, 248));
    btnMachine->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/main/ADM.png);\nborder:0px;\nbackground-repeat:no-repeat;\nbackground-position:center;"));
    btnMachineName = new QLabel(widgetIdle);
    btnMachineName->setObjectName(QString::fromUtf8("btnMachineName"));
    btnMachineName->setGeometry(QRect(80, 290, 411, 41));
    btnMachineName->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:22px;\nborder-radius:0px;"));
    btnMachineName->setAlignment(Qt::AlignCenter);
    fileList = new QPushButton(widgetIdle);
    fileList->setObjectName(QString::fromUtf8("fileList"));
    fileList->setGeometry(QRect(30, 80, 101, 51));
    fileList->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:15px;\nborder:none;\nbackground-color:#4B4B4B;\nfont-weight:bold;\nborder-radius:10px;\n"));
    remove = new QPushButton(widgetIdle);
    remove->setObjectName(QString::fromUtf8("remove"));
    remove->setGeometry(QRect(30, 150, 101, 51));
    remove->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:15px;\nborder:none;\nbackground-color:#4B4B4B;\nfont-weight:bold;\nborder-radius:10px;\n"));
    ossInfo = new QPushButton(widgetIdle);
    ossInfo->setObjectName(QString::fromUtf8("ossInfo"));
    ossInfo->setGeometry(QRect(30, 10, 101, 51));
    ossInfo->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:15px;\nborder:none;\nbackground-color:#4B4B4B;\nfont-weight:bold;\nborder-radius:10px;\n"));
    widgetADMPRO = new QWidget(widgetOne);
    widgetADMPRO->setObjectName(QString::fromUtf8("widgetADMPRO"));
    widgetADMPRO->setGeometry(QRect(589, 10, 120, 411));
    widgetADMPRO->setStyleSheet(QString::fromUtf8("background-color:#303030"));
    platform = new QToolButton(widgetADMPRO);
    platform->setObjectName(QString::fromUtf8("platform"));
    platform->setGeometry(QRect(0, 105, 120, 96));
    platform->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/home/bedPro.png);\ncolor:#FFFFFF;\nfont:20px;\nborder-radius:10px;\npadding-top:35px;"));
    extruderL = new QToolButton(widgetADMPRO);
    extruderL->setObjectName(QString::fromUtf8("extruderL"));
    extruderL->setGeometry(QRect(0, 0, 120, 96));
    extruderL->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/home/extruderPro.png);\ncolor:#FFFFFF;\nfont:20px;\nborder-radius:10px;\npadding-top:35px;"));
    led = new QToolButton(widgetADMPRO);
    led->setObjectName(QString::fromUtf8("led"));
    led->setGeometry(QRect(0, 277, 120, 66));
    led->setStyleSheet(QString::fromUtf8("border:none;\nbackground-color: #343434;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:0px;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:0px;\nbackground-image: url(:/res/icon/home/led.png);"));
    info = new QToolButton(widgetADMPRO);
    info->setObjectName(QString::fromUtf8("info"));
    info->setGeometry(QRect(0, 210, 120, 66));
    info->setStyleSheet(QString::fromUtf8("QToolButton\n{\nbackground-image: url(:/res/icon/home/homeInfo.png);\nborder:none;\nbackground-color: #343434;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:0px;\nborder-top-left-radius:10px;\nborder-top-right-radius:10px;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:0px;\n}\nQToolButton:pressed {\nbackground-image: url(:/res/icon/home/homeInfo_c.png);\nborder:none;\nbackground-color: #343434;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:0px;\nborder-top-left-radius:10px;\nborder-top-right-radius:10px;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:0px;\n}"));
    fan = new QLabel(widgetADMPRO);
    fan->setObjectName(QString::fromUtf8("fan"));
    fan->setGeometry(QRect(0, 344, 120, 66));
    fan->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/home/tvoc_green.png);\nbackground-color: #343434;\nborder:none;\nborder-bottom-left-radius:10px;\nborder-bottom-right-radius:10px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;"));
    extruderT = new QLabel(widgetADMPRO);
    extruderT->setObjectName(QString::fromUtf8("extruderT"));
    extruderT->setGeometry(QRect(50, 10, 60, 25));
    extruderT->setStyleSheet(QString::fromUtf8("color:#BBBBBB;background-color:303030;font:16px;"));
    extruderT->setAlignment(Qt::AlignRight | Qt::AlignTrailing | Qt::AlignVCenter);
    bedT = new QLabel(widgetADMPRO);
    bedT->setObjectName(QString::fromUtf8("bedT"));
    bedT->setGeometry(QRect(50, 116, 60, 25));
    bedT->setStyleSheet(QString::fromUtf8("color:#BBBBBB;background-color:303030;font:16px;"));
    bedT->setAlignment(Qt::AlignRight | Qt::AlignTrailing | Qt::AlignVCenter);
    widgetADM = new QWidget(widgetOne);
    widgetADM->setObjectName(QString::fromUtf8("widgetADM"));
    widgetADM->setGeometry(QRect(589, 10, 121, 411));
    widgetADM->setStyleSheet(QString::fromUtf8("background-color:#303030"));
    platformAdm = new QToolButton(widgetADM);
    platformAdm->setObjectName(QString::fromUtf8("platformAdm"));
    platformAdm->setGeometry(QRect(0, 140, 120, 130));
    platformAdm->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/home/bedADM.png);\ncolor:#FFFFFF;\nfont:22px;\nborder-radius:10px;\npadding-top:35px;"));
    extruderAdm = new QToolButton(widgetADM);
    extruderAdm->setObjectName(QString::fromUtf8("extruderAdm"));
    extruderAdm->setGeometry(QRect(0, 0, 120, 130));
    extruderAdm->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/home/extruderADM.png);\ncolor:#FFFFFF;\nfont:22px;\nborder-radius:10px;\npadding-top:35px;"));
    infoAdm = new QToolButton(widgetADM);
    infoAdm->setObjectName(QString::fromUtf8("infoAdm"));
    infoAdm->setGeometry(QRect(0, 280, 120, 130));
    infoAdm->setStyleSheet(QString::fromUtf8("QToolButton\n{\nbackground-image: url(:/res/icon/home/homeInfoPro.png);\nborder:none;\nbackground-color: #343434;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:0px;\nborder-top-left-radius:10px;\nborder-top-right-radius:10px;\nborder-bottom-left-radius:10px;\nborder-bottom-right-radius:10px;\n}\nQToolButton:pressed\n{\nbackground-image: url(:/res/icon/home/homeInfoPro_c.png);\nborder:none;\nbackground-color: #343434;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:0px;\nborder-top-left-radius:10px;\nborder-top-right-radius:10px;\nborder-bottom-left-radius:10px;\nborder-bottom-right-radius:10px;\n}"));
    extruderTAdm = new QLabel(widgetADM);
    extruderTAdm->setObjectName(QString::fromUtf8("extruderTAdm"));
    extruderTAdm->setGeometry(QRect(50, 10, 60, 25));
    extruderTAdm->setStyleSheet(QString::fromUtf8("color:#BBBBBB;background-color:303030;font:16px;"));
    extruderTAdm->setAlignment(Qt::AlignRight | Qt::AlignTrailing | Qt::AlignVCenter);
    bedTAdm = new QLabel(widgetADM);
    bedTAdm->setObjectName(QString::fromUtf8("bedTAdm"));
    bedTAdm->setGeometry(QRect(50, 150, 60, 25));
    bedTAdm->setStyleSheet(QString::fromUtf8("color:#BBBBBB;background-color:303030;font:16px;"));
    bedTAdm->setAlignment(Qt::AlignRight | Qt::AlignTrailing | Qt::AlignVCenter);
    widgetIdle->raise();
    widgetADM->raise();
    widgetADMPRO->raise();
    widgetTwo = new QWidget(Home);
    widgetTwo->setObjectName(QString::fromUtf8("widgetTwo"));
    widgetTwo->setGeometry(QRect(0, 430, 714, 424));
    widgetTwo->setStyleSheet(QString::fromUtf8("background-color:#303030"));
    widget_9 = new QWidget(widgetTwo);
    widget_9->setObjectName(QString::fromUtf8("widget_9"));
    widget_9->setGeometry(QRect(10, 10, 701, 411));
    widget_9->setStyleSheet(QString::fromUtf8("background-color:#303030;\nborder-radius:10px;"));
    back = new QToolButton(widget_9);
    back->setObjectName(QString::fromUtf8("back"));
    back->setGeometry(QRect(10, 8, 671, 51));
    back->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:25px;\nborder-bottom:2px solid rgb(85, 87, 83);\nborder-left:0px;\nborder-right:0px;\nborder-top:0px;\nbackground-color:#303030;\nborder-radius:0px;\nmargin-left:-20px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/guider/back.png"), QSize(), QIcon::Normal, QIcon::Off);
    back->setIcon(icon);
    back->setIconSize(QSize(68, 68));
    back->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    label_3 = new QLabel(widget_9);
    label_3->setObjectName(QString::fromUtf8("label_3"));
    label_3->setGeometry(QRect(20, 67, 335, 30));
    label_3->setStyleSheet(QString::fromUtf8("color:#888888;\nfont:22px;\nborder-radius:0px;"));
    ipAddress = new QLabel(widget_9);
    ipAddress->setObjectName(QString::fromUtf8("ipAddress"));
    ipAddress->setGeometry(QRect(370, 247, 240, 30));
    ipAddress->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:22px;\nborder-radius:0px;"));
    firmwareVersion = new QLabel(widget_9);
    firmwareVersion->setObjectName(QString::fromUtf8("firmwareVersion"));
    firmwareVersion->setGeometry(QRect(370, 127, 240, 30));
    firmwareVersion->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:22px;\nborder-radius:0px;"));
    label_15 = new QLabel(widget_9);
    label_15->setObjectName(QString::fromUtf8("label_15"));
    label_15->setGeometry(QRect(20, 127, 335, 30));
    label_15->setStyleSheet(QString::fromUtf8("color:#888888;\nfont:22px;\nborder-radius:0px;"));
    label_7 = new QLabel(widget_9);
    label_7->setObjectName(QString::fromUtf8("label_7"));
    label_7->setGeometry(QRect(20, 247, 335, 30));
    label_7->setStyleSheet(QString::fromUtf8("color:#888888;\nfont:22px;\nborder-radius:0px;"));
    label_5 = new QLabel(widget_9);
    label_5->setObjectName(QString::fromUtf8("label_5"));
    label_5->setGeometry(QRect(20, 97, 335, 30));
    label_5->setStyleSheet(QString::fromUtf8("color:#888888;\nfont:22px;\nborder-radius:0px;"));
    ram = new QLabel(widget_9);
    ram->setObjectName(QString::fromUtf8("ram"));
    ram->setGeometry(QRect(370, 307, 141, 30));
    ram->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:22px;\nborder-radius:0px;"));
    label_14 = new QLabel(widget_9);
    label_14->setObjectName(QString::fromUtf8("label_14"));
    label_14->setGeometry(QRect(20, 307, 335, 30));
    label_14->setStyleSheet(QString::fromUtf8("color:#888888;\nfont:22px;\nborder-radius:0px;"));
    volume = new QLabel(widget_9);
    volume->setObjectName(QString::fromUtf8("volume"));
    volume->setGeometry(QRect(370, 97, 240, 30));
    volume->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:22px;\nborder-radius:0px;"));
    label_9 = new QLabel(widget_9);
    label_9->setObjectName(QString::fromUtf8("label_9"));
    label_9->setGeometry(QRect(20, 277, 335, 30));
    label_9->setStyleSheet(QString::fromUtf8("color:#888888;\nfont:22px;\nborder-radius:0px;"));
    mac = new QLabel(widget_9);
    mac->setObjectName(QString::fromUtf8("mac"));
    mac->setGeometry(QRect(370, 277, 240, 30));
    mac->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:22px;\nborder-radius:0px;"));
    printerModel = new QLabel(widget_9);
    printerModel->setObjectName(QString::fromUtf8("printerModel"));
    printerModel->setGeometry(QRect(370, 67, 240, 30));
    printerModel->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:22px;\nborder-radius:0px;"));
    label_16 = new QLabel(widget_9);
    label_16->setObjectName(QString::fromUtf8("label_16"));
    label_16->setGeometry(QRect(20, 157, 335, 30));
    label_16->setStyleSheet(QString::fromUtf8("color:#888888;\nfont:22px;\nborder-radius:0px;"));
    serialNo = new QLabel(widget_9);
    serialNo->setObjectName(QString::fromUtf8("serialNo"));
    serialNo->setGeometry(QRect(370, 157, 240, 30));
    serialNo->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:22px;\nborder-radius:0px;"));
    label_17 = new QLabel(widget_9);
    label_17->setObjectName(QString::fromUtf8("label_17"));
    label_17->setGeometry(QRect(20, 187, 335, 30));
    label_17->setStyleSheet(QString::fromUtf8("color:#888888;\nfont:22px;\nborder-radius:0px;"));
    timeUsage = new QLabel(widget_9);
    timeUsage->setObjectName(QString::fromUtf8("timeUsage"));
    timeUsage->setGeometry(QRect(370, 187, 240, 30));
    timeUsage->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:22px;\nborder-radius:0px;"));
    label_18 = new QLabel(widget_9);
    label_18->setObjectName(QString::fromUtf8("label_18"));
    label_18->setGeometry(QRect(20, 217, 335, 30));
    label_18->setStyleSheet(QString::fromUtf8("color:#888888;\nfont:22px;\nborder-radius:0px;"));
    filamentUsage = new QLabel(widget_9);
    filamentUsage->setObjectName(QString::fromUtf8("filamentUsage"));
    filamentUsage->setGeometry(QRect(370, 217, 240, 30));
    filamentUsage->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:22px;\nborder-radius:0px;"));
    polar = new QLabel(widget_9);
    polar->setObjectName(QString::fromUtf8("polar"));
    polar->setGeometry(QRect(370, 337, 141, 30));
    polar->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:22px;\nborder-radius:0px;"));
    label_19 = new QLabel(widget_9);
    label_19->setObjectName(QString::fromUtf8("label_19"));
    label_19->setGeometry(QRect(20, 337, 335, 30));
    label_19->setStyleSheet(QString::fromUtf8("color:#888888;\nfont:22px;\nborder-radius:0px;"));
    flash = new QLabel(widget_9);
    flash->setObjectName(QString::fromUtf8("flash"));
    flash->setGeometry(QRect(370, 367, 141, 30));
    flash->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:22px;\nborder-radius:0px;"));
    label_20 = new QLabel(widget_9);
    label_20->setObjectName(QString::fromUtf8("label_20"));
    label_20->setGeometry(QRect(20, 367, 335, 30));
    label_20->setStyleSheet(QString::fromUtf8("color:#888888;\nfont:22px;\nborder-radius:0px;"));

    retranslateUi(Home);

    QMetaObject::connectSlotsByName(Home);
}

namespace Ui {
    class Home : public Ui_Home {};
}

class Home : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static Home *instHome;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    ~Home();

    bool checkNozzleTemperature();
    bool checkBedTemperature();
    void getTempValue(int value);

private:
    Ui::Home *ui;           // +0x14
    SerialObject *m_serial; // +0x18
    SetTempType m_tempType; // +0x1c
    QMovie *m_movie;        // +0x20
    bool m_tvocOrangeShown; // +0x24
    bool m_tvocGreenShown;  // +0x25
};

Home *Home::instHome = 0;

// ADDRESS: FIRMWAREEXE 0x000622cc
// SYMBOL: _ZN4HomeD2Ev
Home::~Home() {
    qCritical() << "../source/UI/home.cpp" << "~Home";
    if (m_movie != 0) {
        m_movie->stop();
        delete m_movie;
        m_movie = 0;
    }
    instHome = 0;
    delete ui;
}

// ADDRESS: FIRMWAREEXE 0x0006275c
// SYMBOL: _ZN4Home12getTempValueEi
void Home::getTempValue(int value) {
    qDebug() << "../source/UI/home.cpp" << __FUNCTION__ << "value: " << value;
    switch (m_tempType) {
    case TEMP_EXTRUDER_1:
        m_serial->setLeftNozzleTemp(value);
        break;
    case TEMP_EXTRUDER_L:
        m_serial->setRightNozzleTemp(value);
        break;
    case TEMP_PLATFORM:
        m_serial->setPlatformHeat(value);
        break;
    default:
        break;
    }
    disconnect(SetTempDialog::instSetTempDialog, SIGNAL(sig_sendValue(int)), this, SLOT(getTempValue(int)));
}
