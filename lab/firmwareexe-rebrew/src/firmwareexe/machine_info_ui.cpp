#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QFrame>
#include <QtGui/QGridLayout>
#include <QtGui/QGroupBox>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QLineEdit>
#include <QtGui/QPalette>
#include <QtGui/QProgressBar>
#include <QtGui/QPushButton>
#include <QtGui/QTabWidget>
#include <QtGui/QTextEdit>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

class Ui_MachineInfo {
public:
    QWidget *widgetTwo; // +0x0
    QWidget *page2; // +0x4
    QWidget *soundWidget; // +0x8
    QPushButton *btnSound; // +0xc
    QToolButton *btnSoundSwitch; // +0x10
    QWidget *filamentWidget; // +0x14
    QPushButton *btnFilament; // +0x18
    QToolButton *btnFilamentSwitch; // +0x1c
    QWidget *powerWidget; // +0x20
    QPushButton *btnPower; // +0x24
    QToolButton *btnPowerSwitch; // +0x28
    QWidget *languageWidget; // +0x2c
    QPushButton *btnLanguage; // +0x30
    QPushButton *btnLanguageIcon; // +0x34
    QPushButton *btnLanguage2; // +0x38
    QWidget *lcdWidget; // +0x3c
    QPushButton *btnLcd; // +0x40
    QToolButton *btnLcdSwitch; // +0x44
    QWidget *AdmResetWidget; // +0x48
    QPushButton *btnAdmReset; // +0x4c
    QPushButton *btnAdmResetIcon; // +0x50
    QWidget *page1; // +0x54
    QWidget *nameWidget; // +0x58
    QPushButton *btnName; // +0x5c
    QPushButton *btnNameIcon; // +0x60
    QPushButton *btnName2; // +0x64
    QWidget *updateWidget; // +0x68
    QPushButton *btnUpdate; // +0x6c
    QPushButton *btnUpdateIcon; // +0x70
    QPushButton *btnUpdate2; // +0x74
    QWidget *accountWidget; // +0x78
    QPushButton *btnAccount; // +0x7c
    QPushButton *btnAccountIcon; // +0x80
    QWidget *localWidget; // +0x84
    QPushButton *btnLocal; // +0x88
    QPushButton *btnLocalIcon; // +0x8c
    QPushButton *btnLocal2; // +0x90
    QWidget *extruderTypeWidget; // +0x94
    QPushButton *btnExtruderType; // +0x98
    QPushButton *btnExtruderTypeIcon; // +0x9c
    QPushButton *btnExtruderType2; // +0xa0
    QPushButton *back; // +0xa4
    QLabel *title_2; // +0xa8
    QToolButton *left; // +0xac
    QToolButton *right; // +0xb0
    QToolButton *labelPage; // +0xb4
    QWidget *page3; // +0xb8
    QWidget *resetWidget; // +0xbc
    QPushButton *btnReset; // +0xc0
    QPushButton *btnResetIcon; // +0xc4
    QWidget *saletWidget; // +0xc8
    QPushButton *btnSale; // +0xcc
    QPushButton *btnSaletIcon; // +0xd0
    QWidget *maintainWidget; // +0xd4
    QPushButton *btnMaintain; // +0xd8
    QPushButton *btnMaintainIcon; // +0xdc
    QWidget *licenseWidget; // +0xe0
    QPushButton *btnLicense; // +0xe4
    QPushButton *btnLicenseIcon; // +0xe8
    QWidget *logWidget; // +0xec
    QPushButton *btnLogs; // +0xf0
    QPushButton *btnLogsIcon; // +0xf4
    QWidget *page4; // +0xf8
    QWidget *weightWidget; // +0xfc
    QPushButton *btnWeight; // +0x100
    QPushButton *btnWeightIcon; // +0x104
    QWidget *uploadWidget; // +0x108
    QPushButton *btnUpload; // +0x10c
    QPushButton *btnUploadIcon; // +0x110

    void setupUi(QDialog *MachineInfo);
    void retranslateUi(QDialog *MachineInfo);
};

// ADDRESS: FIRMWAREEXE 0x001a2778
// SYMBOL: _ZN14Ui_MachineInfo13retranslateUiEP7QDialog
void Ui_MachineInfo::retranslateUi(QDialog *MachineInfo) {
    MachineInfo->setWindowTitle(QApplication::translate("MachineInfo", "Dialog", 0, QApplication::UnicodeUTF8));
    btnSound->setText(QApplication::translate("MachineInfo", "Sound", 0, QApplication::UnicodeUTF8));
    btnSoundSwitch->setText(QString());
    btnFilament->setText(QApplication::translate("MachineInfo", "Filament detect", 0, QApplication::UnicodeUTF8));
    btnFilamentSwitch->setText(QString());
    btnPower->setText(QApplication::translate("MachineInfo", "Auto shut down", 0, QApplication::UnicodeUTF8));
    btnPowerSwitch->setText(QString());
    btnLanguage->setText(QApplication::translate("MachineInfo", "Language", 0, QApplication::UnicodeUTF8));
    btnLanguageIcon->setText(QString());
    btnLanguage2->setText(QApplication::translate("MachineInfo", "English", 0, QApplication::UnicodeUTF8));
    btnLcd->setText(QApplication::translate("MachineInfo", "LCD Protect", 0, QApplication::UnicodeUTF8));
    btnLcdSwitch->setText(QString());
    btnAdmReset->setText(QApplication::translate("MachineInfo", "Factory reset", 0, QApplication::UnicodeUTF8));
    btnAdmResetIcon->setText(QString());
    btnName->setText(QApplication::translate("MachineInfo", "Name", 0, QApplication::UnicodeUTF8));
    btnNameIcon->setText(QString());
    btnName2->setText(QApplication::translate("MachineInfo", "Adventurer5M", 0, QApplication::UnicodeUTF8));
    btnUpdate->setText(QApplication::translate("MachineInfo", "Firmware update", 0, QApplication::UnicodeUTF8));
    btnUpdateIcon->setText(QString());
    btnUpdate2->setText(QApplication::translate("MachineInfo", "V2.1.0", 0, QApplication::UnicodeUTF8));
    btnAccount->setText(QApplication::translate("MachineInfo", "My account", 0, QApplication::UnicodeUTF8));
    btnAccountIcon->setText(QString());
    btnLocal->setText(QApplication::translate("MachineInfo", "Printer position", 0, QApplication::UnicodeUTF8));
    btnLocalIcon->setText(QString());
    btnLocal2->setText(QApplication::translate("MachineInfo", "A-1-1", 0, QApplication::UnicodeUTF8));
    btnExtruderType->setText(QApplication::translate("MachineInfo", "Nozzle model", 0, QApplication::UnicodeUTF8));
    btnExtruderTypeIcon->setText(QString());
    btnExtruderType2->setText(QApplication::translate("MachineInfo", "0.4mm", 0, QApplication::UnicodeUTF8));
    back->setText(QApplication::translate("MachineInfo", "Machine Info", 0, QApplication::UnicodeUTF8));
    title_2->setText(QApplication::translate("MachineInfo", "Hotspot", 0, QApplication::UnicodeUTF8));
    left->setText(QString());
    right->setText(QString());
    labelPage->setText(QApplication::translate("MachineInfo", "1 / 2", 0, QApplication::UnicodeUTF8));
    btnReset->setText(QApplication::translate("MachineInfo", "Factory reset", 0, QApplication::UnicodeUTF8));
    btnResetIcon->setText(QString());
    btnSale->setText(QApplication::translate("MachineInfo", "After-sales support", 0, QApplication::UnicodeUTF8));
    btnSaletIcon->setText(QString());
    btnMaintain->setText(QApplication::translate("MachineInfo", "Maintenance guide", 0, QApplication::UnicodeUTF8));
    btnMaintainIcon->setText(QString());
    btnLicense->setText(QApplication::translate("MachineInfo", "License", 0, QApplication::UnicodeUTF8));
    btnLicenseIcon->setText(QString());
    btnLogs->setText(QApplication::translate("MachineInfo", "Copy logs", 0, QApplication::UnicodeUTF8));
    btnLogsIcon->setText(QString());
    btnWeight->setText(QApplication::translate("MachineInfo", "Level sensor", 0, QApplication::UnicodeUTF8));
    btnWeightIcon->setText(QString());
    btnUpload->setText(QApplication::translate("MachineInfo", "Upload logs", 0, QApplication::UnicodeUTF8));
    btnUploadIcon->setText(QString());
}

// ADDRESS: FIRMWAREEXE 0x001a2f70
// SYMBOL: _ZN14Ui_MachineInfo7setupUiEP7QDialog
void Ui_MachineInfo::setupUi(QDialog *MachineInfo) {
    if (MachineInfo->objectName().isEmpty())
        MachineInfo->setObjectName(QString::fromUtf8("MachineInfo"));
    MachineInfo->resize(720, 430);
    MachineInfo->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E"));
    widgetTwo = new QWidget(MachineInfo);
    widgetTwo->setObjectName(QString::fromUtf8("widgetTwo"));
    widgetTwo->setGeometry(QRect(0, 0, 791, 424));
    widgetTwo->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E"));
    page2 = new QWidget(widgetTwo);
    page2->setObjectName(QString::fromUtf8("page2"));
    page2->setGeometry(QRect(370, 65, 330, 360));
    page2->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    soundWidget = new QWidget(page2);
    soundWidget->setObjectName(QString::fromUtf8("soundWidget"));
    soundWidget->setGeometry(QRect(10, 10, 320, 68));
    soundWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnSound = new QPushButton(soundWidget);
    btnSound->setObjectName(QString::fromUtf8("btnSound"));
    btnSound->setGeometry(QRect(2, 0, 310, 66));
    btnSound->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnSoundSwitch = new QToolButton(soundWidget);
    btnSoundSwitch->setObjectName(QString::fromUtf8("btnSoundSwitch"));
    btnSoundSwitch->setGeometry(QRect(230, 7, 100, 50));
    btnSoundSwitch->setStyleSheet(QString::fromUtf8("border:0px;\nborder-radius:0px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/settings/network/on.png"), QSize(), QIcon::Normal, QIcon::Off);
    btnSoundSwitch->setIcon(icon);
    btnSoundSwitch->setIconSize(QSize(100, 50));
    filamentWidget = new QWidget(page2);
    filamentWidget->setObjectName(QString::fromUtf8("filamentWidget"));
    filamentWidget->setGeometry(QRect(10, 80, 320, 68));
    filamentWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnFilament = new QPushButton(filamentWidget);
    btnFilament->setObjectName(QString::fromUtf8("btnFilament"));
    btnFilament->setGeometry(QRect(2, 0, 310, 66));
    btnFilament->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnFilamentSwitch = new QToolButton(filamentWidget);
    btnFilamentSwitch->setObjectName(QString::fromUtf8("btnFilamentSwitch"));
    btnFilamentSwitch->setGeometry(QRect(230, 7, 100, 50));
    btnFilamentSwitch->setStyleSheet(QString::fromUtf8("border:0px;\nborder-radius:0px;"));
    btnFilamentSwitch->setIcon(icon);
    btnFilamentSwitch->setIconSize(QSize(100, 50));
    powerWidget = new QWidget(page2);
    powerWidget->setObjectName(QString::fromUtf8("powerWidget"));
    powerWidget->setGeometry(QRect(10, 220, 320, 68));
    powerWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnPower = new QPushButton(powerWidget);
    btnPower->setObjectName(QString::fromUtf8("btnPower"));
    btnPower->setGeometry(QRect(2, 0, 310, 66));
    btnPower->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnPowerSwitch = new QToolButton(powerWidget);
    btnPowerSwitch->setObjectName(QString::fromUtf8("btnPowerSwitch"));
    btnPowerSwitch->setGeometry(QRect(231, 7, 100, 50));
    btnPowerSwitch->setStyleSheet(QString::fromUtf8("border:0px;\nborder-radius:0px;"));
    btnPowerSwitch->setIcon(icon);
    btnPowerSwitch->setIconSize(QSize(100, 50));
    languageWidget = new QWidget(page2);
    languageWidget->setObjectName(QString::fromUtf8("languageWidget"));
    languageWidget->setGeometry(QRect(10, 290, 320, 68));
    languageWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnLanguage = new QPushButton(languageWidget);
    btnLanguage->setObjectName(QString::fromUtf8("btnLanguage"));
    btnLanguage->setGeometry(QRect(2, 0, 310, 66));
    btnLanguage->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnLanguageIcon = new QPushButton(languageWidget);
    btnLanguageIcon->setObjectName(QString::fromUtf8("btnLanguageIcon"));
    btnLanguageIcon->setGeometry(QRect(300, 27, 9, 16));
    btnLanguageIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    btnLanguage2 = new QPushButton(languageWidget);
    btnLanguage2->setObjectName(QString::fromUtf8("btnLanguage2"));
    btnLanguage2->setGeometry(QRect(148, 1, 141, 66));
    btnLanguage2->setLayoutDirection(Qt::RightToLeft);
    btnLanguage2->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-color:#3E3E3E;\nborder:0px;\ncolor:#8EA2AF;\nfont:18px;\ntext-align:right;\nborder-radius:5px;\n}\n"));
    btnLanguage2->setIconSize(QSize(30, 30));
    lcdWidget = new QWidget(page2);
    lcdWidget->setObjectName(QString::fromUtf8("lcdWidget"));
    lcdWidget->setGeometry(QRect(10, 150, 320, 68));
    lcdWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnLcd = new QPushButton(lcdWidget);
    btnLcd->setObjectName(QString::fromUtf8("btnLcd"));
    btnLcd->setGeometry(QRect(2, 0, 310, 66));
    btnLcd->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnLcdSwitch = new QToolButton(lcdWidget);
    btnLcdSwitch->setObjectName(QString::fromUtf8("btnLcdSwitch"));
    btnLcdSwitch->setGeometry(QRect(231, 7, 100, 50));
    btnLcdSwitch->setStyleSheet(QString::fromUtf8("border:0px;\nborder-radius:0px;"));
    btnLcdSwitch->setIcon(icon);
    btnLcdSwitch->setIconSize(QSize(100, 50));
    AdmResetWidget = new QWidget(page2);
    AdmResetWidget->setObjectName(QString::fromUtf8("AdmResetWidget"));
    AdmResetWidget->setGeometry(QRect(10, 220, 320, 68));
    AdmResetWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnAdmReset = new QPushButton(AdmResetWidget);
    btnAdmReset->setObjectName(QString::fromUtf8("btnAdmReset"));
    btnAdmReset->setGeometry(QRect(2, 0, 310, 66));
    btnAdmReset->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnAdmResetIcon = new QPushButton(AdmResetWidget);
    btnAdmResetIcon->setObjectName(QString::fromUtf8("btnAdmResetIcon"));
    btnAdmResetIcon->setGeometry(QRect(300, 25, 9, 16));
    btnAdmResetIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    page1 = new QWidget(widgetTwo);
    page1->setObjectName(QString::fromUtf8("page1"));
    page1->setGeometry(QRect(20, 65, 330, 360));
    page1->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder-radius:0px;"));
    nameWidget = new QWidget(page1);
    nameWidget->setObjectName(QString::fromUtf8("nameWidget"));
    nameWidget->setGeometry(QRect(10, 10, 320, 68));
    nameWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnName = new QPushButton(nameWidget);
    btnName->setObjectName(QString::fromUtf8("btnName"));
    btnName->setGeometry(QRect(2, 0, 310, 66));
    btnName->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\nbackground-color:#3E3E3E;\nborder-radius:5px;\n}\nQPushButton:focus{outline:none;}"));
    btnNameIcon = new QPushButton(nameWidget);
    btnNameIcon->setObjectName(QString::fromUtf8("btnNameIcon"));
    btnNameIcon->setGeometry(QRect(300, 26, 9, 16));
    btnNameIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    btnName2 = new QPushButton(nameWidget);
    btnName2->setObjectName(QString::fromUtf8("btnName2"));
    btnName2->setGeometry(QRect(147, 1, 141, 66));
    btnName2->setLayoutDirection(Qt::RightToLeft);
    btnName2->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-color:#3E3E3E;\nborder:0px;\ncolor:#8EA2AF;\nfont:18px;\ntext-align:right;\nborder-radius:5px;\n}\n"));
    btnName2->setIconSize(QSize(30, 30));
    updateWidget = new QWidget(page1);
    updateWidget->setObjectName(QString::fromUtf8("updateWidget"));
    updateWidget->setGeometry(QRect(10, 290, 320, 68));
    updateWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnUpdate = new QPushButton(updateWidget);
    btnUpdate->setObjectName(QString::fromUtf8("btnUpdate"));
    btnUpdate->setGeometry(QRect(0, 0, 245, 66));
    btnUpdate->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:17px;\ncolor:#FFFFFF;\nborder:none;\nborder-radius:5px;\nbackground-color:#3E3E3E;\n}\nQPushButton:focus{outline:none;}"));
    btnUpdateIcon = new QPushButton(updateWidget);
    btnUpdateIcon->setObjectName(QString::fromUtf8("btnUpdateIcon"));
    btnUpdateIcon->setGeometry(QRect(310, 26, 9, 16));
    btnUpdateIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    btnUpdate2 = new QPushButton(updateWidget);
    btnUpdate2->setObjectName(QString::fromUtf8("btnUpdate2"));
    btnUpdate2->setGeometry(QRect(240, 1, 61, 66));
    btnUpdate2->setLayoutDirection(Qt::RightToLeft);
    btnUpdate2->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-color:#3E3E3E;\nborder:0px;\ncolor:#8EA2AF;\nfont:18px;\ntext-align:right;\nborder-radius:5px;\n}\n"));
    btnUpdate2->setIconSize(QSize(30, 30));
    btnUpdate2->raise();
    btnUpdateIcon->raise();
    btnUpdate->raise();
    accountWidget = new QWidget(page1);
    accountWidget->setObjectName(QString::fromUtf8("accountWidget"));
    accountWidget->setGeometry(QRect(10, 80, 320, 68));
    accountWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnAccount = new QPushButton(accountWidget);
    btnAccount->setObjectName(QString::fromUtf8("btnAccount"));
    btnAccount->setGeometry(QRect(2, 0, 310, 66));
    btnAccount->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\nborder-radius:5px;\nbackground-color:#3E3E3E;\n}\nQPushButton:focus{outline:none;}"));
    btnAccountIcon = new QPushButton(accountWidget);
    btnAccountIcon->setObjectName(QString::fromUtf8("btnAccountIcon"));
    btnAccountIcon->setGeometry(QRect(300, 28, 9, 16));
    btnAccountIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    localWidget = new QWidget(page1);
    localWidget->setObjectName(QString::fromUtf8("localWidget"));
    localWidget->setGeometry(QRect(10, 150, 320, 68));
    localWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnLocal = new QPushButton(localWidget);
    btnLocal->setObjectName(QString::fromUtf8("btnLocal"));
    btnLocal->setGeometry(QRect(2, 0, 310, 66));
    btnLocal->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\nborder-radius:5px;\nbackground-color:#3E3E3E;\n}\nQPushButton:focus{outline:none;}"));
    btnLocalIcon = new QPushButton(localWidget);
    btnLocalIcon->setObjectName(QString::fromUtf8("btnLocalIcon"));
    btnLocalIcon->setGeometry(QRect(300, 26, 9, 16));
    btnLocalIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    btnLocal2 = new QPushButton(localWidget);
    btnLocal2->setObjectName(QString::fromUtf8("btnLocal2"));
    btnLocal2->setGeometry(QRect(218, 1, 71, 66));
    btnLocal2->setLayoutDirection(Qt::RightToLeft);
    btnLocal2->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-color:#3E3E3E;\nborder:0px;\ncolor:#8EA2AF;\nfont:18px;\ntext-align:right;\nborder-radius:5px;\n}\n"));
    btnLocal2->setIconSize(QSize(30, 30));
    extruderTypeWidget = new QWidget(page1);
    extruderTypeWidget->setObjectName(QString::fromUtf8("extruderTypeWidget"));
    extruderTypeWidget->setGeometry(QRect(10, 220, 320, 68));
    extruderTypeWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnExtruderType = new QPushButton(extruderTypeWidget);
    btnExtruderType->setObjectName(QString::fromUtf8("btnExtruderType"));
    btnExtruderType->setGeometry(QRect(2, 0, 310, 66));
    btnExtruderType->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\nborder-radius:5px;\nbackground-color:#3E3E3E;\n}\nQPushButton:focus{outline:none;}"));
    btnExtruderTypeIcon = new QPushButton(extruderTypeWidget);
    btnExtruderTypeIcon->setObjectName(QString::fromUtf8("btnExtruderTypeIcon"));
    btnExtruderTypeIcon->setGeometry(QRect(300, 26, 9, 16));
    btnExtruderTypeIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    btnExtruderType2 = new QPushButton(extruderTypeWidget);
    btnExtruderType2->setObjectName(QString::fromUtf8("btnExtruderType2"));
    btnExtruderType2->setGeometry(QRect(208, 1, 81, 66));
    btnExtruderType2->setLayoutDirection(Qt::RightToLeft);
    btnExtruderType2->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-color:#3E3E3E;\nborder:0px;\ncolor:#8EA2AF;\nfont:18px;\ntext-align:right;\nborder-radius:5px;\n}\n"));
    btnExtruderType2->setIconSize(QSize(30, 30));
    updateWidget->raise();
    nameWidget->raise();
    accountWidget->raise();
    localWidget->raise();
    extruderTypeWidget->raise();
    back = new QPushButton(widgetTwo);
    back->setObjectName(QString::fromUtf8("back"));
    back->setGeometry(QRect(10, 10, 692, 51));
    back->setStyleSheet(QString::fromUtf8("QPushButton{color:#FFFFFF;\nfont:25px;\nborder:0px;\nborder-bottom:1px solid rgb(85, 87, 83);\nbackground-color:#3E3E3E;\ntext-align:left;\npadding-left:15px;\n}\nQPushButton:focus{outline:none;}"));
    back->setIconSize(QSize(68, 68));
    title_2 = new QLabel(widgetTwo);
    title_2->setObjectName(QString::fromUtf8("title_2"));
    title_2->setGeometry(QRect(360, 60, 1, 360));
    QPalette palette;
    QBrush brush(QColor(255, 255, 255, 255));
    brush.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
    QBrush brush1(QColor(62, 62, 62, 255));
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
    title_2->setPalette(palette);
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    title_2->setFont(font);
    title_2->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/settings/line.png);"));
    left = new QToolButton(widgetTwo);
    left->setObjectName(QString::fromUtf8("left"));
    left->setGeometry(QRect(460, 0, 120, 60));
    left->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/settings/left_d.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/settings/left_e.png);\n}\nQToolButton:released{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/settings/left_e.png);\n}\nQToolButton:disabled{\nborder:0px;\nbackground-color:#3E3E3E;\nbackground-image: url(:/res/icon/settings/left_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/settings/left_e.png);\n}"));
    left->setIconSize(QSize(60, 60));
    left->setToolButtonStyle(Qt::ToolButtonIconOnly);
    right = new QToolButton(widgetTwo);
    right->setObjectName(QString::fromUtf8("right"));
    right->setGeometry(QRect(600, 0, 120, 60));
    right->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/settings/right_d.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/settings/right_e.png);\n}\nQToolButton:released{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/settings/right_e.png);\n}\nQToolButton:disabled{\nborder:0px;\nbackground-color:#3E3E3E;\nbackground-image: url(:/res/icon/settings/right_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/settings/right_e.png);\n}"));
    right->setIconSize(QSize(60, 60));
    right->setToolButtonStyle(Qt::ToolButtonIconOnly);
    labelPage = new QToolButton(widgetTwo);
    labelPage->setObjectName(QString::fromUtf8("labelPage"));
    labelPage->setGeometry(QRect(551, 5, 71, 51));
    labelPage->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-color: #3E3E3E;\nborder: 0px;\ncolor:#FFFFFF;\nfont:20px;\n}\n"));
    labelPage->setIconSize(QSize(60, 60));
    labelPage->setToolButtonStyle(Qt::ToolButtonTextOnly);
    page3 = new QWidget(widgetTwo);
    page3->setObjectName(QString::fromUtf8("page3"));
    page3->setGeometry(QRect(20, 65, 330, 360));
    page3->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder-radius:0px;"));
    resetWidget = new QWidget(page3);
    resetWidget->setObjectName(QString::fromUtf8("resetWidget"));
    resetWidget->setGeometry(QRect(10, 80, 320, 68));
    resetWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnReset = new QPushButton(resetWidget);
    btnReset->setObjectName(QString::fromUtf8("btnReset"));
    btnReset->setGeometry(QRect(2, 0, 310, 66));
    btnReset->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnResetIcon = new QPushButton(resetWidget);
    btnResetIcon->setObjectName(QString::fromUtf8("btnResetIcon"));
    btnResetIcon->setGeometry(QRect(300, 25, 9, 16));
    btnResetIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    saletWidget = new QWidget(page3);
    saletWidget->setObjectName(QString::fromUtf8("saletWidget"));
    saletWidget->setGeometry(QRect(10, 150, 320, 68));
    saletWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnSale = new QPushButton(saletWidget);
    btnSale->setObjectName(QString::fromUtf8("btnSale"));
    btnSale->setGeometry(QRect(2, 0, 310, 66));
    btnSale->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnSaletIcon = new QPushButton(saletWidget);
    btnSaletIcon->setObjectName(QString::fromUtf8("btnSaletIcon"));
    btnSaletIcon->setGeometry(QRect(300, 26, 9, 16));
    btnSaletIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    maintainWidget = new QWidget(page3);
    maintainWidget->setObjectName(QString::fromUtf8("maintainWidget"));
    maintainWidget->setGeometry(QRect(10, 220, 320, 68));
    maintainWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnMaintain = new QPushButton(maintainWidget);
    btnMaintain->setObjectName(QString::fromUtf8("btnMaintain"));
    btnMaintain->setGeometry(QRect(0, 0, 310, 66));
    btnMaintain->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnMaintainIcon = new QPushButton(maintainWidget);
    btnMaintainIcon->setObjectName(QString::fromUtf8("btnMaintainIcon"));
    btnMaintainIcon->setGeometry(QRect(300, 28, 9, 16));
    btnMaintainIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    licenseWidget = new QWidget(page3);
    licenseWidget->setObjectName(QString::fromUtf8("licenseWidget"));
    licenseWidget->setGeometry(QRect(10, 290, 320, 68));
    licenseWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnLicense = new QPushButton(licenseWidget);
    btnLicense->setObjectName(QString::fromUtf8("btnLicense"));
    btnLicense->setGeometry(QRect(2, 0, 310, 66));
    btnLicense->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnLicenseIcon = new QPushButton(licenseWidget);
    btnLicenseIcon->setObjectName(QString::fromUtf8("btnLicenseIcon"));
    btnLicenseIcon->setGeometry(QRect(300, 26, 9, 16));
    btnLicenseIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    logWidget = new QWidget(page3);
    logWidget->setObjectName(QString::fromUtf8("logWidget"));
    logWidget->setGeometry(QRect(10, 10, 320, 68));
    logWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnLogs = new QPushButton(logWidget);
    btnLogs->setObjectName(QString::fromUtf8("btnLogs"));
    btnLogs->setGeometry(QRect(2, 0, 310, 66));
    btnLogs->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnLogsIcon = new QPushButton(logWidget);
    btnLogsIcon->setObjectName(QString::fromUtf8("btnLogsIcon"));
    btnLogsIcon->setGeometry(QRect(300, 28, 9, 16));
    btnLogsIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    page4 = new QWidget(widgetTwo);
    page4->setObjectName(QString::fromUtf8("page4"));
    page4->setGeometry(QRect(370, 65, 330, 360));
    page4->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder-radius:0px;"));
    weightWidget = new QWidget(page4);
    weightWidget->setObjectName(QString::fromUtf8("weightWidget"));
    weightWidget->setGeometry(QRect(10, 80, 320, 68));
    weightWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnWeight = new QPushButton(weightWidget);
    btnWeight->setObjectName(QString::fromUtf8("btnWeight"));
    btnWeight->setGeometry(QRect(2, 0, 310, 66));
    btnWeight->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnWeightIcon = new QPushButton(weightWidget);
    btnWeightIcon->setObjectName(QString::fromUtf8("btnWeightIcon"));
    btnWeightIcon->setGeometry(QRect(300, 25, 9, 16));
    btnWeightIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    uploadWidget = new QWidget(page4);
    uploadWidget->setObjectName(QString::fromUtf8("uploadWidget"));
    uploadWidget->setGeometry(QRect(10, 10, 320, 68));
    uploadWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnUpload = new QPushButton(uploadWidget);
    btnUpload->setObjectName(QString::fromUtf8("btnUpload"));
    btnUpload->setGeometry(QRect(2, 0, 310, 66));
    btnUpload->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnUploadIcon = new QPushButton(uploadWidget);
    btnUploadIcon->setObjectName(QString::fromUtf8("btnUploadIcon"));
    btnUploadIcon->setGeometry(QRect(300, 28, 9, 16));
    btnUploadIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    back->raise();
    title_2->raise();
    left->raise();
    right->raise();
    labelPage->raise();
    page4->raise();
    page2->raise();
    page1->raise();
    page3->raise();
    retranslateUi(MachineInfo);
    QMetaObject::connectSlotsByName(MachineInfo);
}
