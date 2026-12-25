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
#include <QtGui/QMainWindow>
#include <QtGui/QPalette>
#include <QtGui/QPlainTextEdit>
#include <QtGui/QProgressBar>
#include <QtGui/QPushButton>
#include <QtGui/QSizePolicy>
#include <QtGui/QTabWidget>
#include <QtGui/QTextEdit>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

class Ui_CancelDialog {
public:
    QWidget *widget; // +0x0
    QLabel *title; // +0x4
    QToolButton *close; // +0x8
    QLabel *label; // +0xc
    QLabel *icon; // +0x10

    void setupUi(QDialog *CancelDialog);
    inline void retranslateUi(QDialog *CancelDialog) {
        CancelDialog->setWindowTitle(QApplication::translate("CancelDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        title->setText(QString());
        close->setText(QApplication::translate("CancelDialog", "Ok", 0, QApplication::UnicodeUTF8));
        label->setText(QApplication::translate("CancelDialog", "tip", 0, QApplication::UnicodeUTF8));
        icon->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x00254470
// SYMBOL: _ZN15Ui_CancelDialog7setupUiEP7QDialog
void Ui_CancelDialog::setupUi(QDialog *CancelDialog) {
    if (CancelDialog->objectName().isEmpty())
        CancelDialog->setObjectName(QString::fromUtf8("CancelDialog"));
    CancelDialog->resize(800, 480);
    CancelDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(CancelDialog);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(150, 70, 500, 311));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    title = new QLabel(widget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(11, 2, 0, 0));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    title->setFont(font);
    title->setAutoFillBackground(false);
    title->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:rgb(0,0,0);font: 14px;"));
    title->setAlignment(Qt::AlignCenter);
    close = new QToolButton(widget);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(1, 230, 501, 79));
    close->setFont(font);
    close->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(8, 90, 481, 131));
    QPalette palette;
    QBrush brush(QColor(0, 0, 0, 255));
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
    label->setPalette(palette);
    label->setFont(font);
    label->setAutoFillBackground(false);
    label->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:#000000;\nfont: 20px;"));
    label->setAlignment(Qt::AlignCenter);
    label->setWordWrap(true);
    icon = new QLabel(widget);
    icon->setObjectName(QString::fromUtf8("icon"));
    icon->setGeometry(QRect(210, 20, 81, 61));
    QPalette palette1;
    QBrush brush2(QColor(255, 255, 255, 255));
    brush2.setStyle(Qt::SolidPattern);
    palette1.setBrush(QPalette::Active, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    icon->setPalette(palette1);
    icon->setFont(font);
    icon->setAutoFillBackground(false);
    icon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-repeat: no-repeat;\nbackground-position: center;"));
    icon->setAlignment(Qt::AlignCenter);
    retranslateUi(CancelDialog);
    QMetaObject::connectSlotsByName(CancelDialog);
}

class Ui_ChangeFilament {
public:
    QWidget *widget; // +0x0
    QWidget *heatWidget; // +0x4
    QToolButton *close; // +0x8
    QLabel *description; // +0xc
    QToolButton *showFilamentType; // +0x10
    QToolButton *start; // +0x14
    QLabel *labelImage; // +0x18
    QLabel *step1; // +0x1c
    QLabel *step2; // +0x20
    QLabel *step3; // +0x24
    QToolButton *again; // +0x28
    QLabel *step4; // +0x2c

    void setupUi(QWidget *ChangeFilament);
    inline void retranslateUi(QWidget *ChangeFilament) {
        ChangeFilament->setWindowTitle(QApplication::translate("ChangeFilament", "Form", 0, QApplication::UnicodeUTF8));
        close->setText(QApplication::translate("ChangeFilament", "Cancel", 0, QApplication::UnicodeUTF8));
        description->setText(QApplication::translate("ChangeFilament", "Select the filament and load it according to the \ninstructions below.  Click [Start]", 0, QApplication::UnicodeUTF8));
        showFilamentType->setText(QApplication::translate("ChangeFilament", "PLA", 0, QApplication::UnicodeUTF8));
        start->setText(QApplication::translate("ChangeFilament", "Start", 0, QApplication::UnicodeUTF8));
        labelImage->setText(QString());
        step1->setText(QApplication::translate("ChangeFilament", "1.Pull out the guide \ntube and cut off \nthe filament.\n", 0, QApplication::UnicodeUTF8));
        step2->setText(QApplication::translate("ChangeFilament", "2. Replace the filament \nin the guide tube \nwith the new one.\n", 0, QApplication::UnicodeUTF8));
        step3->setText(QApplication::translate("ChangeFilament", "3.Click [Start]. After the \nprevious filament is \nextruded, insert the \nnew filament to the \nfeeding roller.\n", 0, QApplication::UnicodeUTF8));
        again->setText(QApplication::translate("ChangeFilament", "Again", 0, QApplication::UnicodeUTF8));
        step4->setText(QApplication::translate("ChangeFilament", "4. Check if the new \nfilament is coming out.\n", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x001a6f34
// SYMBOL: _ZN17Ui_ChangeFilament7setupUiEP7QWidget
void Ui_ChangeFilament::setupUi(QWidget *ChangeFilament) {
    if (ChangeFilament->objectName().isEmpty())
        ChangeFilament->setObjectName(QString::fromUtf8("ChangeFilament"));
    ChangeFilament->resize(710, 360);
    ChangeFilament->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;"));
    widget = new QWidget(ChangeFilament);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(5, 0, 701, 360));
    widget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder-radius:15px;"));
    heatWidget = new QWidget(widget);
    heatWidget->setObjectName(QString::fromUtf8("heatWidget"));
    heatWidget->setGeometry(QRect(3, 0, 701, 360));
    heatWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:none;"));
    close = new QToolButton(heatWidget);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(490, 294, 180, 50));
    close->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#ED516D;\nborder-radius:10px;\nborder:0px;\n}\nQToolButton:pressed{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#DD2A4A;\nborder-radius:10px;\nborder:0px;\n}\nQToolButton:released{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#ED516D;\nborder-radius:10px;\nborder:0px;\n}"));
    close->setToolButtonStyle(Qt::ToolButtonIconOnly);
    description = new QLabel(heatWidget);
    description->setObjectName(QString::fromUtf8("description"));
    description->setGeometry(QRect(170, 10, 521, 50));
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
    description->setPalette(palette);
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    description->setFont(font);
    description->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;"));
    description->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    description->setWordWrap(true);
    showFilamentType = new QToolButton(heatWidget);
    showFilamentType->setObjectName(QString::fromUtf8("showFilamentType"));
    showFilamentType->setGeometry(QRect(10, 10, 150, 50));
    showFilamentType->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:20px;\nborder:none;\nbackground-color:#4B4B4B;\nfont-weight:bold;\nborder-radius:10px;\n\n"));
    showFilamentType->setIconSize(QSize(28, 28));
    showFilamentType->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    start = new QToolButton(heatWidget);
    start->setObjectName(QString::fromUtf8("start"));
    start->setGeometry(QRect(490, 294, 180, 50));
    start->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    start->setToolButtonStyle(Qt::ToolButtonIconOnly);
    labelImage = new QLabel(heatWidget);
    labelImage->setObjectName(QString::fromUtf8("labelImage"));
    labelImage->setGeometry(QRect(9, 70, 669, 123));
    labelImage->setFont(font);
    labelImage->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/filament/changeFilament.png);\ncolor:#FFFFFF;\nbackground-repeat: no-repeat;"));
    labelImage->setAlignment(Qt::AlignCenter);
    step1 = new QLabel(heatWidget);
    step1->setObjectName(QString::fromUtf8("step1"));
    step1->setGeometry(QRect(-10, 200, 160, 111));
    step1->setStyleSheet(QString::fromUtf8("color: #CCCCCC;\nfont: 13px;"));
    step1->setAlignment(Qt::AlignHCenter|Qt::AlignTop);
    step2 = new QLabel(heatWidget);
    step2->setObjectName(QString::fromUtf8("step2"));
    step2->setGeometry(QRect(150, 200, 181, 131));
    step2->setStyleSheet(QString::fromUtf8("color: #CCCCCC;\nfont: 13px;"));
    step2->setAlignment(Qt::AlignHCenter|Qt::AlignTop);
    step3 = new QLabel(heatWidget);
    step3->setObjectName(QString::fromUtf8("step3"));
    step3->setGeometry(QRect(340, 200, 191, 91));
    step3->setStyleSheet(QString::fromUtf8("color: #CCCCCC;\nfont: 13px;"));
    step3->setAlignment(Qt::AlignHCenter|Qt::AlignTop);
    step3->setWordWrap(true);
    again = new QToolButton(heatWidget);
    again->setObjectName(QString::fromUtf8("again"));
    again->setGeometry(QRect(490, 294, 180, 50));
    again->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    again->setToolButtonStyle(Qt::ToolButtonIconOnly);
    step4 = new QLabel(heatWidget);
    step4->setObjectName(QString::fromUtf8("step4"));
    step4->setGeometry(QRect(535, 200, 161, 81));
    step4->setStyleSheet(QString::fromUtf8("color: #CCCCCC;\nfont: 13px;"));
    step4->setAlignment(Qt::AlignHCenter|Qt::AlignTop);
    close->raise();
    description->raise();
    showFilamentType->raise();
    labelImage->raise();
    step1->raise();
    step2->raise();
    step3->raise();
    again->raise();
    step4->raise();
    start->raise();
    retranslateUi(ChangeFilament);
    QMetaObject::connectSlotsByName(ChangeFilament);
}

class Ui_CloudDownLoadProgress {
public:
    QWidget *widget; // +0x0
    QProgressBar *progressBar; // +0x4
    QLabel *label; // +0x8
    QLabel *title; // +0xc
    QLabel *progressNum; // +0x10

    void setupUi(QDialog *CloudDownLoadProgress);
    inline void retranslateUi(QDialog *CloudDownLoadProgress) {
        CloudDownLoadProgress->setWindowTitle(QString());
        label->setText(QString());
        title->setText(QString());
        progressNum->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x0012e5fc
// SYMBOL: _ZN24Ui_CloudDownLoadProgress7setupUiEP7QDialog
void Ui_CloudDownLoadProgress::setupUi(QDialog *CloudDownLoadProgress) {
    if (CloudDownLoadProgress->objectName().isEmpty())
        CloudDownLoadProgress->setObjectName(QString::fromUtf8("CloudDownLoadProgress"));
    CloudDownLoadProgress->resize(800, 480);
    CloudDownLoadProgress->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(CloudDownLoadProgress);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(150, 70, 500, 271));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    progressBar = new QProgressBar(widget);
    progressBar->setObjectName(QString::fromUtf8("progressBar"));
    progressBar->setGeometry(QRect(30, 110, 401, 16));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    progressBar->setFont(font);
    progressBar->setStyleSheet(QString::fromUtf8("QProgressBar{\nborder:none;\nbackground:#e0e0e0;\nborder-radius:5px;\nfont: 14px;\ntext-align:center;\n} \nQProgressBar::chunk{\nbackground-color: #47D0C3 ;\nborder-radius:5px;\n}"));
    progressBar->setValue(24);
    progressBar->setTextVisible(false);
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(30, 150, 440, 81));
    QPalette palette;
    QBrush brush(QColor(0, 0, 0, 255));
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
    label->setPalette(palette);
    label->setFont(font);
    label->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:#000000;font: 24px;"));
    label->setAlignment(Qt::AlignCenter);
    title = new QLabel(widget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(30, 30, 440, 51));
    title->setStyleSheet(QString::fromUtf8("border:0px;color:#000000;font: 24px;"));
    title->setAlignment(Qt::AlignCenter);
    progressNum = new QLabel(widget);
    progressNum->setObjectName(QString::fromUtf8("progressNum"));
    progressNum->setGeometry(QRect(440, 105, 51, 24));
    progressNum->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:#000000;font: 24px;"));
    retranslateUi(CloudDownLoadProgress);
    QMetaObject::connectSlotsByName(CloudDownLoadProgress);
}

class Ui_CloudSliceProgressDialog {
public:
    QWidget *widget; // +0x0
    QLabel *label_title; // +0x4
    QLabel *label_progress; // +0x8
    QProgressBar *progressBar; // +0xc
    QToolButton *btn_cancel; // +0x10

    void setupUi(QDialog *CloudSliceProgressDialog);
    inline void retranslateUi(QDialog *CloudSliceProgressDialog) {
        CloudSliceProgressDialog->setWindowTitle(QApplication::translate("CloudSliceProgressDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        label_title->setText(QString());
        label_progress->setText(QString());
        btn_cancel->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x00264f48
// SYMBOL: _ZN27Ui_CloudSliceProgressDialog7setupUiEP7QDialog
void Ui_CloudSliceProgressDialog::setupUi(QDialog *CloudSliceProgressDialog) {
    if (CloudSliceProgressDialog->objectName().isEmpty())
        CloudSliceProgressDialog->setObjectName(QString::fromUtf8("CloudSliceProgressDialog"));
    CloudSliceProgressDialog->resize(800, 480);
    CloudSliceProgressDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(CloudSliceProgressDialog);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(210, 120, 380, 240));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    label_title = new QLabel(widget);
    label_title->setObjectName(QString::fromUtf8("label_title"));
    label_title->setGeometry(QRect(10, 15, 360, 50));
    label_title->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:#000000;font: 22px;font-weight: bold;"));
    label_title->setAlignment(Qt::AlignCenter);
    label_title->setWordWrap(true);
    label_progress = new QLabel(widget);
    label_progress->setObjectName(QString::fromUtf8("label_progress"));
    label_progress->setGeometry(QRect(10, 60, 360, 60));
    label_progress->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:#47D0C3;font: 32px;font-weight: bold;"));
    label_progress->setAlignment(Qt::AlignCenter);
    progressBar = new QProgressBar(widget);
    progressBar->setObjectName(QString::fromUtf8("progressBar"));
    progressBar->setGeometry(QRect(30, 130, 320, 4));
    progressBar->setStyleSheet(QString::fromUtf8("QProgressBar{\nborder:none;\nbackground:#e0e0e0;\nborder-radius:8px;\nfont: 14px;\ntext-align:center;\n}\nQProgressBar::chunk{\nbackground-color: #47D0C3;\nborder-radius:8px;\n}"));
    progressBar->setValue(0);
    progressBar->setTextVisible(false);
    btn_cancel = new QToolButton(widget);
    btn_cancel->setObjectName(QString::fromUtf8("btn_cancel"));
    btn_cancel->setGeometry(QRect(0, 180, 380, 60));
    btn_cancel->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor: #FF3B30;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    retranslateUi(CloudSliceProgressDialog);
    QMetaObject::connectSlotsByName(CloudSliceProgressDialog);
}

class Ui_CloudSliceQueueDialog {
public:
    QWidget *widget; // +0x0
    QLabel *label_title; // +0x4
    QLabel *label_queue; // +0x8
    QLabel *label_queue_num; // +0xc
    QLabel *label_hint; // +0x10
    QToolButton *btn_cancel; // +0x14

    void setupUi(QDialog *CloudSliceQueueDialog);
    inline void retranslateUi(QDialog *CloudSliceQueueDialog) {
        CloudSliceQueueDialog->setWindowTitle(QApplication::translate("CloudSliceQueueDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        label_title->setText(QString());
        label_queue->setText(QString());
        label_queue_num->setText(QString());
        label_hint->setText(QString());
        btn_cancel->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x00264250
// SYMBOL: _ZN24Ui_CloudSliceQueueDialog7setupUiEP7QDialog
void Ui_CloudSliceQueueDialog::setupUi(QDialog *CloudSliceQueueDialog) {
    if (CloudSliceQueueDialog->objectName().isEmpty())
        CloudSliceQueueDialog->setObjectName(QString::fromUtf8("CloudSliceQueueDialog"));
    CloudSliceQueueDialog->resize(800, 480);
    CloudSliceQueueDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(CloudSliceQueueDialog);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(210, 120, 380, 240));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    label_title = new QLabel(widget);
    label_title->setObjectName(QString::fromUtf8("label_title"));
    label_title->setGeometry(QRect(0, 12, 380, 50));
    label_title->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:#000000;font: 22px;font-weight: bold;"));
    label_title->setAlignment(Qt::AlignCenter);
    label_title->setWordWrap(true);
    label_queue = new QLabel(widget);
    label_queue->setObjectName(QString::fromUtf8("label_queue"));
    label_queue->setGeometry(QRect(10, 65, 220, 45));
    label_queue->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:#000000;font: 22px;"));
    label_queue->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
    label_queue_num = new QLabel(widget);
    label_queue_num->setObjectName(QString::fromUtf8("label_queue_num"));
    label_queue_num->setGeometry(QRect(240, 65, 140, 45));
    label_queue_num->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:rgb(115, 210, 22);font: 32px;font-weight: bold;"));
    label_queue_num->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    label_hint = new QLabel(widget);
    label_hint->setObjectName(QString::fromUtf8("label_hint"));
    label_hint->setGeometry(QRect(0, 120, 380, 61));
    label_hint->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:#000000;font: 20px;"));
    label_hint->setAlignment(Qt::AlignHCenter|Qt::AlignTop);
    label_hint->setWordWrap(true);
    btn_cancel = new QToolButton(widget);
    btn_cancel->setObjectName(QString::fromUtf8("btn_cancel"));
    btn_cancel->setGeometry(QRect(0, 180, 380, 60));
    btn_cancel->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor: #FF3B30;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    retranslateUi(CloudSliceQueueDialog);
    QMetaObject::connectSlotsByName(CloudSliceQueueDialog);
}

class Ui_CompletePrintDialog {
public:
    QWidget *widget; // +0x0
    QLabel *title; // +0x4
    QLabel *label; // +0x8
    QLabel *icon; // +0xc
    QToolButton *close; // +0x10
    QToolButton *next; // +0x14

    void setupUi(QDialog *CompletePrintDialog);
    inline void retranslateUi(QDialog *CompletePrintDialog) {
        CompletePrintDialog->setWindowTitle(QApplication::translate("CompletePrintDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        title->setText(QString());
        label->setText(QApplication::translate("CompletePrintDialog", "tip", 0, QApplication::UnicodeUTF8));
        icon->setText(QString());
        close->setText(QApplication::translate("CompletePrintDialog", "Ok", 0, QApplication::UnicodeUTF8));
        next->setText(QApplication::translate("CompletePrintDialog", "Continue", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x00235b58
// SYMBOL: _ZN22Ui_CompletePrintDialog7setupUiEP7QDialog
void Ui_CompletePrintDialog::setupUi(QDialog *CompletePrintDialog) {
    if (CompletePrintDialog->objectName().isEmpty())
        CompletePrintDialog->setObjectName(QString::fromUtf8("CompletePrintDialog"));
    CompletePrintDialog->resize(800, 480);
    CompletePrintDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(CompletePrintDialog);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(150, 70, 500, 311));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    title = new QLabel(widget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(11, 2, 0, 0));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    title->setFont(font);
    title->setAutoFillBackground(false);
    title->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:rgb(0,0,0);font: 14px;"));
    title->setAlignment(Qt::AlignCenter);
    title->setWordWrap(true);
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(8, 90, 481, 131));
    QPalette palette;
    QBrush brush(QColor(0, 0, 0, 255));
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
    label->setPalette(palette);
    label->setFont(font);
    label->setAutoFillBackground(false);
    label->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:#000000;\nfont: 20px;"));
    label->setAlignment(Qt::AlignCenter);
    label->setWordWrap(true);
    icon = new QLabel(widget);
    icon->setObjectName(QString::fromUtf8("icon"));
    icon->setGeometry(QRect(210, 20, 81, 61));
    QPalette palette1;
    QBrush brush2(QColor(255, 255, 255, 255));
    brush2.setStyle(Qt::SolidPattern);
    palette1.setBrush(QPalette::Active, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    icon->setPalette(palette1);
    icon->setFont(font);
    icon->setAutoFillBackground(false);
    icon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-repeat: no-repeat;\nbackground-position: center;"));
    icon->setAlignment(Qt::AlignCenter);
    icon->setWordWrap(true);
    close = new QToolButton(widget);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(1, 230, 249, 79));
    close->setFont(font);
    close->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    next = new QToolButton(widget);
    next->setObjectName(QString::fromUtf8("next"));
    next->setGeometry(QRect(250, 230, 249, 79));
    next->setFont(font);
    next->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DF8;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton::pressed{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    retranslateUi(CompletePrintDialog);
    QMetaObject::connectSlotsByName(CompletePrintDialog);
}

class Ui_ConfirmDialog {
public:
    QWidget *widget; // +0x0
    QLabel *title; // +0x4
    QToolButton *close; // +0x8
    QLabel *label; // +0xc
    QLabel *icon; // +0x10

    void setupUi(QDialog *ConfirmDialog);
    inline void retranslateUi(QDialog *ConfirmDialog) {
        ConfirmDialog->setWindowTitle(QApplication::translate("ConfirmDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        title->setText(QString());
        close->setText(QApplication::translate("ConfirmDialog", "Ok", 0, QApplication::UnicodeUTF8));
        label->setText(QApplication::translate("ConfirmDialog", "tip", 0, QApplication::UnicodeUTF8));
        icon->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x000d0bd4
// SYMBOL: _ZN16Ui_ConfirmDialog7setupUiEP7QDialog
void Ui_ConfirmDialog::setupUi(QDialog *ConfirmDialog) {
    if (ConfirmDialog->objectName().isEmpty())
        ConfirmDialog->setObjectName(QString::fromUtf8("ConfirmDialog"));
    ConfirmDialog->resize(800, 480);
    ConfirmDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(ConfirmDialog);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(150, 70, 500, 311));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    title = new QLabel(widget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(11, 2, 0, 0));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    title->setFont(font);
    title->setAutoFillBackground(false);
    title->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:rgb(0,0,0);font: 14px;"));
    title->setAlignment(Qt::AlignCenter);
    close = new QToolButton(widget);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(1, 230, 501, 79));
    close->setFont(font);
    close->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(8, 90, 481, 131));
    QPalette palette;
    QBrush brush(QColor(0, 0, 0, 255));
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
    label->setPalette(palette);
    label->setFont(font);
    label->setAutoFillBackground(false);
    label->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:#000000;\nfont: 20px;"));
    label->setAlignment(Qt::AlignCenter);
    label->setWordWrap(true);
    icon = new QLabel(widget);
    icon->setObjectName(QString::fromUtf8("icon"));
    icon->setGeometry(QRect(210, 20, 81, 61));
    QPalette palette1;
    QBrush brush2(QColor(255, 255, 255, 255));
    brush2.setStyle(Qt::SolidPattern);
    palette1.setBrush(QPalette::Active, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    icon->setPalette(palette1);
    icon->setFont(font);
    icon->setAutoFillBackground(false);
    icon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-repeat: no-repeat;\nbackground-position: center;"));
    icon->setAlignment(Qt::AlignCenter);
    retranslateUi(ConfirmDialog);
    QMetaObject::connectSlotsByName(ConfirmDialog);
}

class Ui_CustomTemp {
public:
    QWidget *widget; // +0x0
    QLabel *title; // +0x4
    QToolButton *ok; // +0x8
    QLabel *label; // +0xc
    QToolButton *decrease; // +0x10
    QToolButton *increase; // +0x14
    QLabel *temp; // +0x18
    QToolButton *cancel; // +0x1c
    QWidget *widgetNumber; // +0x20
    QToolButton *number1; // +0x24
    QToolButton *number2; // +0x28
    QToolButton *number3; // +0x2c
    QToolButton *number6; // +0x30
    QToolButton *number4; // +0x34
    QToolButton *number5; // +0x38
    QToolButton *number9; // +0x3c
    QToolButton *number7; // +0x40
    QToolButton *number8; // +0x44
    QToolButton *number0; // +0x48
    QToolButton *numberDelete; // +0x4c
    QToolButton *numberClear; // +0x50

    void setupUi(QDialog *CustomTemp);
    void retranslateUi(QDialog *CustomTemp);
};

// ADDRESS: FIRMWAREEXE 0x0017ddd8
// SYMBOL: _ZN13Ui_CustomTemp13retranslateUiEP7QDialog
void Ui_CustomTemp::retranslateUi(QDialog *CustomTemp) {
    CustomTemp->setWindowTitle(QApplication::translate("CustomTemp", "Dialog", 0, QApplication::UnicodeUTF8));
    title->setText(QString());
    ok->setText(QApplication::translate("CustomTemp", "Confirm", 0, QApplication::UnicodeUTF8));
    label->setText(QApplication::translate("CustomTemp", "Set temperature", 0, QApplication::UnicodeUTF8));
    decrease->setText(QString());
    increase->setText(QString());
    temp->setText(QApplication::translate("CustomTemp", "100", 0, QApplication::UnicodeUTF8));
    cancel->setText(QApplication::translate("CustomTemp", "Cancel", 0, QApplication::UnicodeUTF8));
    number1->setText(QApplication::translate("CustomTemp", "1", 0, QApplication::UnicodeUTF8));
    number2->setText(QApplication::translate("CustomTemp", "2", 0, QApplication::UnicodeUTF8));
    number3->setText(QApplication::translate("CustomTemp", "3", 0, QApplication::UnicodeUTF8));
    number6->setText(QApplication::translate("CustomTemp", "6", 0, QApplication::UnicodeUTF8));
    number4->setText(QApplication::translate("CustomTemp", "4", 0, QApplication::UnicodeUTF8));
    number5->setText(QApplication::translate("CustomTemp", "5", 0, QApplication::UnicodeUTF8));
    number9->setText(QApplication::translate("CustomTemp", "9", 0, QApplication::UnicodeUTF8));
    number7->setText(QApplication::translate("CustomTemp", "7", 0, QApplication::UnicodeUTF8));
    number8->setText(QApplication::translate("CustomTemp", "8", 0, QApplication::UnicodeUTF8));
    number0->setText(QApplication::translate("CustomTemp", "0", 0, QApplication::UnicodeUTF8));
    numberDelete->setText(QString());
    numberClear->setText(QString());
}

// ADDRESS: FIRMWAREEXE 0x0017e310
// SYMBOL: _ZN13Ui_CustomTemp7setupUiEP7QDialog
void Ui_CustomTemp::setupUi(QDialog *CustomTemp) {
    if (CustomTemp->objectName().isEmpty())
        CustomTemp->setObjectName(QString::fromUtf8("CustomTemp"));
    CustomTemp->resize(800, 480);
    CustomTemp->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(CustomTemp);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(105, 20, 590, 420));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    title = new QLabel(widget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(11, 2, 0, 0));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    title->setFont(font);
    title->setAutoFillBackground(false);
    title->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:rgb(0,0,0);font: 14px;"));
    title->setAlignment(Qt::AlignCenter);
    ok = new QToolButton(widget);
    ok->setObjectName(QString::fromUtf8("ok"));
    ok->setGeometry(QRect(0, 340, 301, 79));
    ok->setFont(font);
    ok->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:1px solid #EEEEEE;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:1px solid #EEEEEE;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\n"));
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(51, 0, 481, 61));
    QPalette palette;
    QBrush brush(QColor(0, 0, 0, 255));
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
    label->setPalette(palette);
    label->setFont(font);
    label->setAutoFillBackground(false);
    label->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:#000000;\nfont: 22px;"));
    label->setAlignment(Qt::AlignCenter);
    decrease = new QToolButton(widget);
    decrease->setObjectName(QString::fromUtf8("decrease"));
    decrease->setGeometry(QRect(138, 60, 60, 60));
    decrease->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/dialog/reduce.png);\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/dialog/reduce_c.png);\n}"));
    increase = new QToolButton(widget);
    increase->setObjectName(QString::fromUtf8("increase"));
    increase->setGeometry(QRect(398, 60, 60, 60));
    increase->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/dialog/add.png);\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/dialog/add_c.png);\n}"));
    temp = new QLabel(widget);
    temp->setObjectName(QString::fromUtf8("temp"));
    temp->setGeometry(QRect(213, 67, 150, 50));
    temp->setStyleSheet(QString::fromUtf8("font:30px;\ncolor:#000000;"));
    temp->setAlignment(Qt::AlignCenter);
    cancel = new QToolButton(widget);
    cancel->setObjectName(QString::fromUtf8("cancel"));
    cancel->setGeometry(QRect(300, 340, 290, 79));
    cancel->setFont(font);
    cancel->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\n\n"));
    widgetNumber = new QWidget(widget);
    widgetNumber->setObjectName(QString::fromUtf8("widgetNumber"));
    widgetNumber->setGeometry(QRect(38, 120, 481, 201));
    widgetNumber->setStyleSheet(QString::fromUtf8("background-color: #FFFFFF;border:0px;"));
    number1 = new QToolButton(widgetNumber);
    number1->setObjectName(QString::fromUtf8("number1"));
    number1->setGeometry(QRect(50, 6, 100, 60));
    number1->setMinimumSize(QSize(0, 0));
    number1->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    number2 = new QToolButton(widgetNumber);
    number2->setObjectName(QString::fromUtf8("number2"));
    number2->setGeometry(QRect(155, 6, 100, 60));
    number2->setMinimumSize(QSize(0, 0));
    number2->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    number3 = new QToolButton(widgetNumber);
    number3->setObjectName(QString::fromUtf8("number3"));
    number3->setGeometry(QRect(261, 6, 100, 60));
    number3->setMinimumSize(QSize(0, 0));
    number3->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    number6 = new QToolButton(widgetNumber);
    number6->setObjectName(QString::fromUtf8("number6"));
    number6->setGeometry(QRect(155, 70, 100, 60));
    number6->setMinimumSize(QSize(0, 0));
    number6->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    number4 = new QToolButton(widgetNumber);
    number4->setObjectName(QString::fromUtf8("number4"));
    number4->setGeometry(QRect(368, 7, 100, 60));
    number4->setMinimumSize(QSize(0, 0));
    number4->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    number5 = new QToolButton(widgetNumber);
    number5->setObjectName(QString::fromUtf8("number5"));
    number5->setGeometry(QRect(50, 70, 100, 60));
    number5->setMinimumSize(QSize(0, 0));
    number5->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    number9 = new QToolButton(widgetNumber);
    number9->setObjectName(QString::fromUtf8("number9"));
    number9->setGeometry(QRect(260, 134, 100, 60));
    number9->setMinimumSize(QSize(0, 0));
    number9->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    number7 = new QToolButton(widgetNumber);
    number7->setObjectName(QString::fromUtf8("number7"));
    number7->setGeometry(QRect(261, 70, 100, 60));
    number7->setMinimumSize(QSize(0, 0));
    number7->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    number8 = new QToolButton(widgetNumber);
    number8->setObjectName(QString::fromUtf8("number8"));
    number8->setGeometry(QRect(367, 70, 100, 60));
    number8->setMinimumSize(QSize(0, 0));
    number8->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    number0 = new QToolButton(widgetNumber);
    number0->setObjectName(QString::fromUtf8("number0"));
    number0->setGeometry(QRect(154, 134, 100, 60));
    number0->setMinimumSize(QSize(0, 0));
    number0->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    numberDelete = new QToolButton(widgetNumber);
    numberDelete->setObjectName(QString::fromUtf8("numberDelete"));
    numberDelete->setGeometry(QRect(366, 135, 100, 60));
    numberDelete->setMinimumSize(QSize(0, 0));
    numberDelete->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/keyboard/kb_delete.png"), QSize(), QIcon::Normal, QIcon::Off);
    numberDelete->setIcon(icon);
    numberDelete->setIconSize(QSize(64, 64));
    numberClear = new QToolButton(widgetNumber);
    numberClear->setObjectName(QString::fromUtf8("numberClear"));
    numberClear->setGeometry(QRect(50, 134, 100, 60));
    numberClear->setMinimumSize(QSize(0, 0));
    numberClear->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    QIcon icon1;
    icon1.addFile(QString::fromUtf8(":/res/icon/main/clear.png"), QSize(), QIcon::Normal, QIcon::Off);
    numberClear->setIcon(icon1);
    numberClear->setIconSize(QSize(64, 64));
    title->raise();
    label->raise();
    decrease->raise();
    temp->raise();
    increase->raise();
    cancel->raise();
    ok->raise();
    widgetNumber->raise();
    retranslateUi(CustomTemp);
    QMetaObject::connectSlotsByName(CustomTemp);
}

class Ui_DelayDialog {
public:
    QWidget *widget; // +0x0
    QToolButton *close; // +0x4
    QToolButton *confirm; // +0x8
    QLabel *label; // +0xc

    void setupUi(QDialog *DelayDialog);
    inline void retranslateUi(QDialog *DelayDialog) {
        DelayDialog->setWindowTitle(QApplication::translate("DelayDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        close->setText(QApplication::translate("DelayDialog", "Cancel", 0, QApplication::UnicodeUTF8));
        confirm->setText(QApplication::translate("DelayDialog", "Continue (5)", 0, QApplication::UnicodeUTF8));
        label->setText(QApplication::translate("DelayDialog", "Calibration before print\nPlease clear the extruder and platform\nDo you want to continue ?", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x0018bf3c
// SYMBOL: _ZN14Ui_DelayDialog7setupUiEP7QDialog
void Ui_DelayDialog::setupUi(QDialog *DelayDialog) {
    if (DelayDialog->objectName().isEmpty())
        DelayDialog->setObjectName(QString::fromUtf8("DelayDialog"));
    DelayDialog->resize(800, 480);
    DelayDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(DelayDialog);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(150, 70, 500, 300));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    close = new QToolButton(widget);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(250, 220, 249, 79));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    close->setFont(font);
    close->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\n\nQToolButton::pressed{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    confirm = new QToolButton(widget);
    confirm->setObjectName(QString::fromUtf8("confirm"));
    confirm->setGeometry(QRect(1, 220, 249, 79));
    confirm->setFont(font);
    confirm->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton::pressed{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(8, 20, 481, 191));
    QPalette palette;
    QBrush brush(QColor(0, 0, 0, 255));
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
    label->setPalette(palette);
    label->setFont(font);
    label->setAutoFillBackground(false);
    label->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:#000000;\nfont: 22px;"));
    label->setAlignment(Qt::AlignCenter);
    retranslateUi(DelayDialog);
    QMetaObject::connectSlotsByName(DelayDialog);
}

class Ui_ErrorDialog {
public:
    QWidget *widget; // +0x0
    QLabel *title; // +0x4
    QToolButton *close; // +0x8
    QLabel *label; // +0xc
    QLabel *icon; // +0x10

    void setupUi(QDialog *ErrorDialog);
    inline void retranslateUi(QDialog *ErrorDialog) {
        ErrorDialog->setWindowTitle(QApplication::translate("ErrorDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        title->setText(QString());
        close->setText(QApplication::translate("ErrorDialog", "Ok", 0, QApplication::UnicodeUTF8));
        label->setText(QApplication::translate("ErrorDialog", "tip", 0, QApplication::UnicodeUTF8));
        icon->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x00236d60
// SYMBOL: _ZN14Ui_ErrorDialog7setupUiEP7QDialog
void Ui_ErrorDialog::setupUi(QDialog *ErrorDialog) {
    if (ErrorDialog->objectName().isEmpty())
        ErrorDialog->setObjectName(QString::fromUtf8("ErrorDialog"));
    ErrorDialog->resize(800, 480);
    ErrorDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(ErrorDialog);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(150, 70, 500, 311));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    title = new QLabel(widget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(11, 2, 0, 0));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    title->setFont(font);
    title->setAutoFillBackground(false);
    title->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:rgb(0,0,0);font: 14px;"));
    title->setAlignment(Qt::AlignCenter);
    close = new QToolButton(widget);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(1, 230, 501, 79));
    close->setFont(font);
    close->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(8, 90, 481, 131));
    QPalette palette;
    QBrush brush(QColor(0, 0, 0, 255));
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
    label->setPalette(palette);
    label->setFont(font);
    label->setAutoFillBackground(false);
    label->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:#000000;\nfont: 20px;"));
    label->setAlignment(Qt::AlignCenter);
    label->setWordWrap(true);
    icon = new QLabel(widget);
    icon->setObjectName(QString::fromUtf8("icon"));
    icon->setGeometry(QRect(210, 20, 81, 61));
    QPalette palette1;
    QBrush brush2(QColor(255, 255, 255, 255));
    brush2.setStyle(Qt::SolidPattern);
    palette1.setBrush(QPalette::Active, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    icon->setPalette(palette1);
    icon->setFont(font);
    icon->setAutoFillBackground(false);
    icon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-repeat: no-repeat;\nbackground-position: center;"));
    icon->setAlignment(Qt::AlignCenter);
    retranslateUi(ErrorDialog);
    QMetaObject::connectSlotsByName(ErrorDialog);
}

class Ui_ExtruderTypeInfo {
public:
    QWidget *onePagewidget; // +0x0
    QToolButton *btnType1; // +0x4
    QToolButton *btnType2; // +0x8
    QToolButton *btnType4; // +0xc
    QToolButton *btnType3; // +0x10
    QToolButton *toolButton; // +0x14

    void setupUi(QDialog *ExtruderTypeInfo);
    inline void retranslateUi(QDialog *ExtruderTypeInfo) {
        ExtruderTypeInfo->setWindowTitle(QApplication::translate("ExtruderTypeInfo", "Dialog", 0, QApplication::UnicodeUTF8));
        btnType1->setText(QApplication::translate("ExtruderTypeInfo", "0.25mm", 0, QApplication::UnicodeUTF8));
        btnType2->setText(QApplication::translate("ExtruderTypeInfo", "0.4mm", 0, QApplication::UnicodeUTF8));
        btnType4->setText(QApplication::translate("ExtruderTypeInfo", "0.8mm", 0, QApplication::UnicodeUTF8));
        btnType3->setText(QApplication::translate("ExtruderTypeInfo", "0.6mm", 0, QApplication::UnicodeUTF8));
        toolButton->setText(QApplication::translate("ExtruderTypeInfo", "...", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x001e5d4c
// SYMBOL: _ZN19Ui_ExtruderTypeInfo7setupUiEP7QDialog
void Ui_ExtruderTypeInfo::setupUi(QDialog *ExtruderTypeInfo) {
    if (ExtruderTypeInfo->objectName().isEmpty())
        ExtruderTypeInfo->setObjectName(QString::fromUtf8("ExtruderTypeInfo"));
    ExtruderTypeInfo->resize(800, 480);
    ExtruderTypeInfo->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    onePagewidget = new QWidget(ExtruderTypeInfo);
    onePagewidget->setObjectName(QString::fromUtf8("onePagewidget"));
    onePagewidget->setGeometry(QRect(160, 90, 471, 251));
    onePagewidget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    btnType1 = new QToolButton(onePagewidget);
    btnType1->setObjectName(QString::fromUtf8("btnType1"));
    btnType1->setGeometry(QRect(60, 44, 160, 60));
    btnType1->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnType1->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnType2 = new QToolButton(onePagewidget);
    btnType2->setObjectName(QString::fromUtf8("btnType2"));
    btnType2->setGeometry(QRect(250, 44, 160, 60));
    btnType2->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnType2->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnType4 = new QToolButton(onePagewidget);
    btnType4->setObjectName(QString::fromUtf8("btnType4"));
    btnType4->setGeometry(QRect(250, 134, 160, 60));
    btnType4->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnType4->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnType3 = new QToolButton(onePagewidget);
    btnType3->setObjectName(QString::fromUtf8("btnType3"));
    btnType3->setGeometry(QRect(60, 134, 160, 60));
    btnType3->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnType3->setToolButtonStyle(Qt::ToolButtonTextOnly);
    toolButton = new QToolButton(ExtruderTypeInfo);
    toolButton->setObjectName(QString::fromUtf8("toolButton"));
    toolButton->setGeometry(QRect(0, 0, 800, 480));
    toolButton->setStyleSheet(QString::fromUtf8("background:transparent;\nborder-style: flat;\nbackground-color: rgba(0, 0, 0,10);"));
    toolButton->raise();
    onePagewidget->raise();
    retranslateUi(ExtruderTypeInfo);
    QMetaObject::connectSlotsByName(ExtruderTypeInfo);
}

class Ui_Filament {
public:
    QWidget *widget; // +0x0
    QWidget *extruderWidget; // +0x4
    QWidget *gridLayoutWidget; // +0x8
    QGridLayout *gridLayout; // +0xc
    QWidget *widget_2; // +0x10
    QToolButton *clear; // +0x14
    QToolButton *load; // +0x18
    QToolButton *unload; // +0x1c

    void setupUi(QDialog *Filament);
    inline void retranslateUi(QDialog *Filament) {
        Filament->setWindowTitle(QApplication::translate("Filament", "Dialog", 0, QApplication::UnicodeUTF8));
        clear->setText(QString());
        load->setText(QString());
        unload->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x0008c3bc
// SYMBOL: _ZN11Ui_Filament7setupUiEP7QDialog
void Ui_Filament::setupUi(QDialog *Filament) {
    if (Filament->objectName().isEmpty())
        Filament->setObjectName(QString::fromUtf8("Filament"));
    Filament->resize(720, 430);
    Filament->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;"));
    widget = new QWidget(Filament);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(1, 65, 711, 381));
    widget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:15px;"));
    extruderWidget = new QWidget(widget);
    extruderWidget->setObjectName(QString::fromUtf8("extruderWidget"));
    extruderWidget->setGeometry(QRect(10, 10, 831, 51));
    extruderWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E"));
    gridLayoutWidget = new QWidget(widget);
    gridLayoutWidget->setObjectName(QString::fromUtf8("gridLayoutWidget"));
    gridLayoutWidget->setGeometry(QRect(9, 0, 701, 371));
    gridLayout = new QGridLayout(gridLayoutWidget);
    gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
    gridLayout->setContentsMargins(0, 0, 0, 0);
    widget_2 = new QWidget(Filament);
    widget_2->setObjectName(QString::fromUtf8("widget_2"));
    widget_2->setGeometry(QRect(10, 0, 695, 60));
    widget_2->setStyleSheet(QString::fromUtf8("border-bottom:2px solid rgb(85, 87, 83);"));
    clear = new QToolButton(widget_2);
    clear->setObjectName(QString::fromUtf8("clear"));
    clear->setGeometry(QRect(260, 0, 115, 60));
    clear->setStyleSheet(QString::fromUtf8("QToolButton\n{\nbackground-image: url(:/res/icon/filament/clearFilament.png);\nbackground-color: #3E3E3E;\nborder:0px;\nborder-bottom:2px solid rgb(85, 87, 83);\n}\nQToolButton:pressed\n{\nbackground-image: url(:/res/icon/filament/clearFilament_c.png);\nbackground-color: #3E3E3E;\nborder:0px;\nborder-bottom:2px solid #328DF8;\n}"));
    load = new QToolButton(widget_2);
    load->setObjectName(QString::fromUtf8("load"));
    load->setGeometry(QRect(0, 0, 115, 60));
    load->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/filament/loadFilament.png);\nbackground-color: #3E3E3E;\nborder:0px;\nborder-bottom:2px solid rgb(85, 87, 83);\n"));
    unload = new QToolButton(widget_2);
    unload->setObjectName(QString::fromUtf8("unload"));
    unload->setGeometry(QRect(130, 0, 115, 60));
    unload->setStyleSheet(QString::fromUtf8("QToolButton\n{\nbackground-image: url(:/res/icon/filament/unloadFilament.png);\nbackground-color: #3E3E3E;\nborder:0px;\nborder-bottom:2px solid rgb(85, 87, 83);\n}\nQToolButton:pressed\n{\nbackground-image: url(:/res/icon/filament/unloadFilament_c.png);\nbackground-color: #3E3E3E;\nborder:0px;\nborder-bottom:2px solid #328DF8;\n}"));
    clear->raise();
    unload->raise();
    load->raise();
    retranslateUi(Filament);
    QMetaObject::connectSlotsByName(Filament);
}

class Ui_FlashConfig {
public:
    QWidget *heatWidget; // +0x0
    QLabel *label; // +0x4
    QLabel *labelPassword; // +0x8
    QLabel *labelName; // +0xc
    QPushButton *title; // +0x10
    QLabel *password; // +0x14
    QLabel *name; // +0x18
    QToolButton *switchStatus; // +0x1c
    QLabel *labelWebside; // +0x20
    QLabel *labelPassword_2; // +0x24

    void setupUi(QWidget *FlashConfig);
    inline void retranslateUi(QWidget *FlashConfig) {
        FlashConfig->setWindowTitle(QString());
        label->setText(QString());
        labelPassword->setText(QApplication::translate("FlashConfig", "Registration Code:", 0, QApplication::UnicodeUTF8));
        labelName->setText(QApplication::translate("FlashConfig", "Printer Name:", 0, QApplication::UnicodeUTF8));
        title->setText(QApplication::translate("FlashConfig", "FlashCloud", 0, QApplication::UnicodeUTF8));
        password->setText(QApplication::translate("FlashConfig", "DWE345F", 0, QApplication::UnicodeUTF8));
        name->setText(QApplication::translate("FlashConfig", "My Printer", 0, QApplication::UnicodeUTF8));
        switchStatus->setText(QString());
        labelWebside->setText(QApplication::translate("FlashConfig", "https://cloud.sz3dp.com", 0, QApplication::UnicodeUTF8));
        labelPassword_2->setText(QApplication::translate("FlashConfig", "Website:", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x0012308c
// SYMBOL: _ZN14Ui_FlashConfig7setupUiEP7QWidget
void Ui_FlashConfig::setupUi(QWidget *FlashConfig) {
    if (FlashConfig->objectName().isEmpty())
        FlashConfig->setObjectName(QString::fromUtf8("FlashConfig"));
    FlashConfig->resize(443, 353);
    FlashConfig->setStyleSheet(QString::fromUtf8("background-color: #303030"));
    heatWidget = new QWidget(FlashConfig);
    heatWidget->setObjectName(QString::fromUtf8("heatWidget"));
    heatWidget->setGeometry(QRect(2, 1, 440, 353));
    heatWidget->setStyleSheet(QString::fromUtf8("background-color:#303030;\nborder:none;\nborder-radius:0px;"));
    label = new QLabel(heatWidget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(20, 70, 400, 2));
    label->setStyleSheet(QString::fromUtf8("background-color: #4B4B4B;"));
    labelPassword = new QLabel(heatWidget);
    labelPassword->setObjectName(QString::fromUtf8("labelPassword"));
    labelPassword->setGeometry(QRect(22, 167, 401, 40));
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
    labelPassword->setPalette(palette);
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    labelPassword->setFont(font);
    labelPassword->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\nfont: 22px;\ncolor:#FFFFFF;"));
    labelPassword->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    labelName = new QLabel(heatWidget);
    labelName->setObjectName(QString::fromUtf8("labelName"));
    labelName->setGeometry(QRect(22, 83, 391, 40));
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
    labelName->setPalette(palette1);
    labelName->setFont(font);
    labelName->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\nfont: 22px;\ncolor:#FFFFFF;"));
    title = new QPushButton(heatWidget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(22, 12, 281, 51));
    title->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-color:#343434;\nborder:0px;\ncolor:#FFFFFF;\nfont:22px;\ntext-align:left;\nborder-radius:5px;\n}\nQPushButton:focus{outline:none;}"));
    password = new QLabel(heatWidget);
    password->setObjectName(QString::fromUtf8("password"));
    password->setGeometry(QRect(90, 203, 291, 40));
    password->setFont(font);
    password->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\nfont: 22px;\ncolor:#FFFFFF;"));
    name = new QLabel(heatWidget);
    name->setObjectName(QString::fromUtf8("name"));
    name->setGeometry(QRect(90, 119, 321, 40));
    name->setFont(font);
    name->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\nfont: 22px;\ncolor:#FFFFFF;"));
    switchStatus = new QToolButton(heatWidget);
    switchStatus->setObjectName(QString::fromUtf8("switchStatus"));
    switchStatus->setGeometry(QRect(300, 4, 120, 64));
    switchStatus->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nborder-radius:0px;\n}"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/ON.png"), QSize(), QIcon::Normal, QIcon::Off);
    switchStatus->setIcon(icon);
    switchStatus->setIconSize(QSize(120, 64));
    labelWebside = new QLabel(heatWidget);
    labelWebside->setObjectName(QString::fromUtf8("labelWebside"));
    labelWebside->setGeometry(QRect(80, 270, 451, 52));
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
    labelWebside->setPalette(palette2);
    labelWebside->setFont(font);
    labelWebside->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\nfont: 24px;\ncolor:#FFFFFF;"));
    labelPassword_2 = new QLabel(heatWidget);
    labelPassword_2->setObjectName(QString::fromUtf8("labelPassword_2"));
    labelPassword_2->setGeometry(QRect(20, 240, 401, 40));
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
    labelPassword_2->setPalette(palette3);
    labelPassword_2->setFont(font);
    labelPassword_2->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\nfont: 22px;\ncolor:#FFFFFF;"));
    labelPassword_2->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    retranslateUi(FlashConfig);
    QMetaObject::connectSlotsByName(FlashConfig);
}

class Ui_GuiderComplete {
public:
    QWidget *successWidget; // +0x0
    QToolButton *home; // +0x4
    QLabel *title_2; // +0x8
    QLabel *label; // +0xc
    QLabel *showMessage; // +0x10

    void setupUi(QDialog *GuiderComplete);
    inline void retranslateUi(QDialog *GuiderComplete) {
        GuiderComplete->setWindowTitle(QApplication::translate("GuiderComplete", "Dialog", 0, QApplication::UnicodeUTF8));
        home->setText(QApplication::translate("GuiderComplete", "Print", 0, QApplication::UnicodeUTF8));
        title_2->setText(QApplication::translate("GuiderComplete", "Complete the boot", 0, QApplication::UnicodeUTF8));
        label->setText(QString());
        showMessage->setText(QApplication::translate("GuiderComplete", "The printer is ready to start printing.", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x001984b8
// SYMBOL: _ZN17Ui_GuiderComplete7setupUiEP7QDialog
void Ui_GuiderComplete::setupUi(QDialog *GuiderComplete) {
    if (GuiderComplete->objectName().isEmpty())
        GuiderComplete->setObjectName(QString::fromUtf8("GuiderComplete"));
    GuiderComplete->resize(800, 480);
    GuiderComplete->setStyleSheet(QString::fromUtf8("background-color: #000000;"));
    successWidget = new QWidget(GuiderComplete);
    successWidget->setObjectName(QString::fromUtf8("successWidget"));
    successWidget->setGeometry(QRect(0, 0, 800, 480));
    home = new QToolButton(successWidget);
    home->setObjectName(QString::fromUtf8("home"));
    home->setGeometry(QRect(580, 410, 180, 50));
    home->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    home->setToolButtonStyle(Qt::ToolButtonIconOnly);
    title_2 = new QLabel(successWidget);
    title_2->setObjectName(QString::fromUtf8("title_2"));
    title_2->setGeometry(QRect(20, 10, 560, 50));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    title_2->setFont(font);
    title_2->setStyleSheet(QString::fromUtf8("font:25px;\nborder:0px;\ncolor:#FFFFFF;"));
    label = new QLabel(successWidget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(360, 170, 60, 60));
    label->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/guider/complete.png);"));
    showMessage = new QLabel(successWidget);
    showMessage->setObjectName(QString::fromUtf8("showMessage"));
    showMessage->setGeometry(QRect(70, 230, 641, 91));
    showMessage->setStyleSheet(QString::fromUtf8("border:0px;\nfont:24px;\ncolor:#FFFFFF;"));
    showMessage->setAlignment(Qt::AlignCenter);
    retranslateUi(GuiderComplete);
    QMetaObject::connectSlotsByName(GuiderComplete);
}

class Ui_GuiderFilament {
public:
    QLabel *title; // +0x0
    QPushButton *drop; // +0x4
    QWidget *heatWidget; // +0x8
    QToolButton *cancel; // +0xc
    QLabel *stepMsg; // +0x10
    QToolButton *filamentType; // +0x14
    QToolButton *load; // +0x18
    QLabel *labelImage; // +0x1c
    QLabel *step1; // +0x20
    QLabel *step2; // +0x24
    QLabel *step3; // +0x28
    QToolButton *back; // +0x2c
    QWidget *completeWidget; // +0x30
    QLabel *completeMsg; // +0x34
    QToolButton *filamentType2; // +0x38
    QToolButton *print; // +0x3c
    QToolButton *back2; // +0x40
    QLabel *completeTip; // +0x44

    void setupUi(QDialog *GuiderFilament);
    void retranslateUi(QDialog *GuiderFilament);
};

// ADDRESS: FIRMWAREEXE 0x0018ea88
// SYMBOL: _ZN17Ui_GuiderFilament13retranslateUiEP7QDialog
void Ui_GuiderFilament::retranslateUi(QDialog *GuiderFilament) {
    GuiderFilament->setWindowTitle(QApplication::translate("GuiderFilament", "Dialog", 0, QApplication::UnicodeUTF8));
    title->setText(QApplication::translate("GuiderFilament", "Load the filament", 0, QApplication::UnicodeUTF8));
    drop->setText(QApplication::translate("GuiderFilament", "Skip", 0, QApplication::UnicodeUTF8));
    cancel->setText(QApplication::translate("GuiderFilament", "Cancel", 0, QApplication::UnicodeUTF8));
    stepMsg->setText(QApplication::translate("GuiderFilament", "Please load the filament according to the instructions below. \nClick [Load]", 0, QApplication::UnicodeUTF8));
    filamentType->setText(QApplication::translate("GuiderFilament", "PLA", 0, QApplication::UnicodeUTF8));
    load->setText(QApplication::translate("GuiderFilament", "Load", 0, QApplication::UnicodeUTF8));
    labelImage->setText(QString());
    step1->setText(QApplication::translate("GuiderFilament", "1. Cut off the bent \npart  of the filament.\n", 0, QApplication::UnicodeUTF8));
    step2->setText(QApplication::translate("GuiderFilament", "2. Pass it through the\nfilament sensor until it\nis seen from the other\nend of the filament guide\ntube.", 0, QApplication::UnicodeUTF8));
    step3->setText(QApplication::translate("GuiderFilament", "3. Insert the filament to \nthe  feeding roller.", 0, QApplication::UnicodeUTF8));
    back->setText(QApplication::translate("GuiderFilament", "Back", 0, QApplication::UnicodeUTF8));
    completeMsg->setText(QString());
    filamentType2->setText(QApplication::translate("GuiderFilament", "PLA", 0, QApplication::UnicodeUTF8));
    print->setText(QApplication::translate("GuiderFilament", "Print", 0, QApplication::UnicodeUTF8));
    back2->setText(QApplication::translate("GuiderFilament", "Back", 0, QApplication::UnicodeUTF8));
    completeTip->setText(QApplication::translate("GuiderFilament", "Loading completed!\nPlease clean the filament on the nozzle and platform.\nClick [Print]", 0, QApplication::UnicodeUTF8));
}

// ADDRESS: FIRMWAREEXE 0x0018ef14
// SYMBOL: _ZN17Ui_GuiderFilament7setupUiEP7QDialog
void Ui_GuiderFilament::setupUi(QDialog *GuiderFilament) {
    if (GuiderFilament->objectName().isEmpty())
        GuiderFilament->setObjectName(QString::fromUtf8("GuiderFilament"));
    GuiderFilament->resize(800, 480);
    GuiderFilament->setStyleSheet(QString::fromUtf8("background-color: #000000;"));
    title = new QLabel(GuiderFilament);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(20, 10, 491, 50));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    title->setFont(font);
    title->setStyleSheet(QString::fromUtf8("font:25px;\nborder:0px;\ncolor:#FFFFFF;"));
    drop = new QPushButton(GuiderFilament);
    drop->setObjectName(QString::fromUtf8("drop"));
    drop->setGeometry(QRect(570, 10, 200, 50));
    drop->setStyleSheet(QString::fromUtf8("QPushButton{color:#3993FA;\nfont:25px;\nbackground-color:#000000;\nborder-radius:0px;\nborder:0px;\ntext-align:right;\n}\nQPushButton:focus{outline:none;}\n"));
    heatWidget = new QWidget(GuiderFilament);
    heatWidget->setObjectName(QString::fromUtf8("heatWidget"));
    heatWidget->setGeometry(QRect(0, 70, 800, 401));
    heatWidget->setStyleSheet(QString::fromUtf8("background-color:#000000;\nborder:none;"));
    cancel = new QToolButton(heatWidget);
    cancel->setObjectName(QString::fromUtf8("cancel"));
    cancel->setGeometry(QRect(580, 340, 180, 50));
    cancel->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:15px;\nborder:0px;\n}\nQToolButton:pressed{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#DD2A4A;\nborder-radius:15px;\nborder:0px;\n}\nQToolButton:released{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    cancel->setToolButtonStyle(Qt::ToolButtonIconOnly);
    stepMsg = new QLabel(heatWidget);
    stepMsg->setObjectName(QString::fromUtf8("stepMsg"));
    stepMsg->setGeometry(QRect(190, 16, 601, 61));
    QPalette palette;
    QBrush brush(QColor(255, 255, 255, 255));
    brush.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
    QBrush brush1(QColor(0, 0, 0, 255));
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
    stepMsg->setPalette(palette);
    stepMsg->setFont(font);
    stepMsg->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 19px;"));
    stepMsg->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    stepMsg->setWordWrap(true);
    filamentType = new QToolButton(heatWidget);
    filamentType->setObjectName(QString::fromUtf8("filamentType"));
    filamentType->setGeometry(QRect(20, 20, 150, 50));
    filamentType->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:20px;\nborder:none;\nbackground-color:#3993FA;\nfont-weight:bold;\nborder-radius:10px;\n"));
    filamentType->setIconSize(QSize(28, 28));
    filamentType->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    load = new QToolButton(heatWidget);
    load->setObjectName(QString::fromUtf8("load"));
    load->setGeometry(QRect(580, 340, 180, 50));
    load->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    load->setToolButtonStyle(Qt::ToolButtonIconOnly);
    labelImage = new QLabel(heatWidget);
    labelImage->setObjectName(QString::fromUtf8("labelImage"));
    labelImage->setGeometry(QRect(110, 100, 515, 140));
    labelImage->setFont(font);
    labelImage->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/filament/loadStep.png);\nbackground-repeat: no-repeat;\ncolor:#FFFFFF"));
    labelImage->setAlignment(Qt::AlignCenter);
    step1 = new QLabel(heatWidget);
    step1->setObjectName(QString::fromUtf8("step1"));
    step1->setGeometry(QRect(83, 230, 181, 81));
    step1->setStyleSheet(QString::fromUtf8("color: #CCCCCC;\nfont: 14px;"));
    step1->setAlignment(Qt::AlignHCenter|Qt::AlignTop);
    step1->setWordWrap(true);
    step2 = new QLabel(heatWidget);
    step2->setObjectName(QString::fromUtf8("step2"));
    step2->setGeometry(QRect(283, 230, 191, 111));
    step2->setStyleSheet(QString::fromUtf8("color: #CCCCCC;\nfont: 14px;"));
    step2->setAlignment(Qt::AlignHCenter|Qt::AlignTop);
    step2->setWordWrap(true);
    step3 = new QLabel(heatWidget);
    step3->setObjectName(QString::fromUtf8("step3"));
    step3->setGeometry(QRect(493, 230, 191, 91));
    step3->setStyleSheet(QString::fromUtf8("color: #CCCCCC;\nfont: 14px;"));
    step3->setAlignment(Qt::AlignHCenter|Qt::AlignTop);
    step3->setWordWrap(true);
    back = new QToolButton(heatWidget);
    back->setObjectName(QString::fromUtf8("back"));
    back->setGeometry(QRect(0, 330, 221, 68));
    back->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:25px;\nborder:none;\nbackground-color:#000000;\nborder-radius:10px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/guider/back.png"), QSize(), QIcon::Normal, QIcon::Off);
    back->setIcon(icon);
    back->setIconSize(QSize(68, 68));
    back->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    stepMsg->raise();
    filamentType->raise();
    labelImage->raise();
    step1->raise();
    step2->raise();
    step3->raise();
    back->raise();
    cancel->raise();
    load->raise();
    completeWidget = new QWidget(GuiderFilament);
    completeWidget->setObjectName(QString::fromUtf8("completeWidget"));
    completeWidget->setGeometry(QRect(0, 70, 800, 401));
    completeWidget->setStyleSheet(QString::fromUtf8("background-color:#000000;\nborder:none;"));
    completeMsg = new QLabel(completeWidget);
    completeMsg->setObjectName(QString::fromUtf8("completeMsg"));
    completeMsg->setGeometry(QRect(330, 30, 120, 120));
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
    completeMsg->setPalette(palette1);
    completeMsg->setFont(font);
    completeMsg->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/guider/Load_OK.png);\ncolor: #FFFFFF;\nfont: 22px;"));
    completeMsg->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    completeMsg->setWordWrap(true);
    filamentType2 = new QToolButton(completeWidget);
    filamentType2->setObjectName(QString::fromUtf8("filamentType2"));
    filamentType2->setGeometry(QRect(-190, 20, 150, 50));
    filamentType2->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:20px;\nborder:none;\nbackground-color:#000000;\nfont-weight:bold;\nborder-radius:10px;\n"));
    filamentType2->setIconSize(QSize(28, 28));
    filamentType2->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    print = new QToolButton(completeWidget);
    print->setObjectName(QString::fromUtf8("print"));
    print->setGeometry(QRect(580, 335, 180, 50));
    print->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    print->setToolButtonStyle(Qt::ToolButtonIconOnly);
    back2 = new QToolButton(completeWidget);
    back2->setObjectName(QString::fromUtf8("back2"));
    back2->setGeometry(QRect(0, 327, 221, 68));
    back2->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:25px;\nborder:none;\nbackground-color:#000000;\nborder-radius:10px;"));
    back2->setIcon(icon);
    back2->setIconSize(QSize(68, 68));
    back2->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    completeTip = new QLabel(completeWidget);
    completeTip->setObjectName(QString::fromUtf8("completeTip"));
    completeTip->setGeometry(QRect(20, 170, 751, 141));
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
    completeTip->setPalette(palette2);
    completeTip->setFont(font);
    completeTip->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 22px;"));
    completeTip->setAlignment(Qt::AlignHCenter|Qt::AlignTop);
    completeTip->setWordWrap(true);
    title->raise();
    drop->raise();
    completeWidget->raise();
    heatWidget->raise();
    retranslateUi(GuiderFilament);
    QMetaObject::connectSlotsByName(GuiderFilament);
}

class Ui_GuiderPrintState {
public:
    QWidget *errorWidget; // +0x0
    QLabel *msg; // +0x4
    QToolButton *again; // +0x8
    QLabel *title; // +0xc
    QWidget *successWidget; // +0x10
    QToolButton *home; // +0x14
    QLabel *title_2; // +0x18
    QLabel *label; // +0x1c
    QLabel *showMessage; // +0x20

    void setupUi(QDialog *GuiderPrintState);
    inline void retranslateUi(QDialog *GuiderPrintState) {
        GuiderPrintState->setWindowTitle(QApplication::translate("GuiderPrintState", "Dialog", 0, QApplication::UnicodeUTF8));
        msg->setText(QApplication::translate("GuiderPrintState", "1.\n2.", 0, QApplication::UnicodeUTF8));
        again->setText(QApplication::translate("GuiderPrintState", "Try again", 0, QApplication::UnicodeUTF8));
        title->setText(QApplication::translate("GuiderPrintState", "Print complete", 0, QApplication::UnicodeUTF8));
        home->setText(QApplication::translate("GuiderPrintState", "Home", 0, QApplication::UnicodeUTF8));
        title_2->setText(QApplication::translate("GuiderPrintState", "Print complete", 0, QApplication::UnicodeUTF8));
        label->setText(QString());
        showMessage->setText(QApplication::translate("GuiderPrintState", "Model have been print completed", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x001977a8
// SYMBOL: _ZN19Ui_GuiderPrintState7setupUiEP7QDialog
void Ui_GuiderPrintState::setupUi(QDialog *GuiderPrintState) {
    if (GuiderPrintState->objectName().isEmpty())
        GuiderPrintState->setObjectName(QString::fromUtf8("GuiderPrintState"));
    GuiderPrintState->resize(800, 480);
    GuiderPrintState->setStyleSheet(QString::fromUtf8("background-color: #000000;"));
    errorWidget = new QWidget(GuiderPrintState);
    errorWidget->setObjectName(QString::fromUtf8("errorWidget"));
    errorWidget->setGeometry(QRect(10, 10, 781, 461));
    msg = new QLabel(errorWidget);
    msg->setObjectName(QString::fromUtf8("msg"));
    msg->setGeometry(QRect(50, 100, 401, 351));
    QFont font;
    font.setWeight(75);
    font.setItalic(false);
    font.setWeight(75);
    msg->setFont(font);
    msg->setStyleSheet(QString::fromUtf8("font:25px;\nborder:0px;\ncolor:#FFFFFF;\nfont-weight:bold;"));
    msg->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
    again = new QToolButton(errorWidget);
    again->setObjectName(QString::fromUtf8("again"));
    again->setGeometry(QRect(566, 400, 200, 48));
    again->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    again->setToolButtonStyle(Qt::ToolButtonIconOnly);
    title = new QLabel(errorWidget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(50, 10, 401, 51));
    title->setFont(font);
    title->setStyleSheet(QString::fromUtf8("font:25px;\nborder:0px;\ncolor:#FFFFFF;\nfont-weight:bold;"));
    successWidget = new QWidget(GuiderPrintState);
    successWidget->setObjectName(QString::fromUtf8("successWidget"));
    successWidget->setGeometry(QRect(0, 0, 791, 471));
    home = new QToolButton(successWidget);
    home->setObjectName(QString::fromUtf8("home"));
    home->setGeometry(QRect(580, 410, 180, 50));
    home->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    home->setToolButtonStyle(Qt::ToolButtonIconOnly);
    title_2 = new QLabel(successWidget);
    title_2->setObjectName(QString::fromUtf8("title_2"));
    title_2->setGeometry(QRect(20, 10, 400, 51));
    title_2->setFont(font);
    title_2->setStyleSheet(QString::fromUtf8("font:25px;\nborder:0px;\ncolor:#FFFFFF;\nfont-weight:bold;"));
    label = new QLabel(successWidget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(360, 170, 39, 39));
    label->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/dialog/success.png);"));
    showMessage = new QLabel(successWidget);
    showMessage->setObjectName(QString::fromUtf8("showMessage"));
    showMessage->setGeometry(QRect(60, 230, 641, 91));
    showMessage->setStyleSheet(QString::fromUtf8("border:0px;\nfont:24px;\ncolor:#FFFFFF;"));
    showMessage->setAlignment(Qt::AlignCenter);
    retranslateUi(GuiderPrintState);
    QMetaObject::connectSlotsByName(GuiderPrintState);
}

class Ui_GuiderStart {
public:
    QToolButton *Next; // +0x0
    QLabel *title; // +0x4
    QLabel *msg; // +0x8
    QLabel *pic; // +0xc
    QToolButton *back; // +0x10
    QPushButton *drop; // +0x14

    void setupUi(QDialog *GuiderStart);
    inline void retranslateUi(QDialog *GuiderStart) {
        GuiderStart->setWindowTitle(QApplication::translate("GuiderStart", "Dialog", 0, QApplication::UnicodeUTF8));
        Next->setText(QApplication::translate("GuiderStart", "Next", 0, QApplication::UnicodeUTF8));
        title->setText(QApplication::translate("GuiderStart", "Printing preparation", 0, QApplication::UnicodeUTF8));
        msg->setText(QApplication::translate("GuiderStart", "1. Please confirm all packing materials were taken out.\n2. The printer needs to calibrated for the current environment.\nPlease ensure the heated bed is unlocked before starting calibration\n3. Click[Next]\n", 0, QApplication::UnicodeUTF8));
        pic->setText(QString());
        back->setText(QApplication::translate("GuiderStart", "Back", 0, QApplication::UnicodeUTF8));
        drop->setText(QApplication::translate("GuiderStart", "Skip Guide", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x0018ca10
// SYMBOL: _ZN14Ui_GuiderStart7setupUiEP7QDialog
void Ui_GuiderStart::setupUi(QDialog *GuiderStart) {
    if (GuiderStart->objectName().isEmpty())
        GuiderStart->setObjectName(QString::fromUtf8("GuiderStart"));
    GuiderStart->resize(800, 480);
    GuiderStart->setStyleSheet(QString::fromUtf8("background-color: #000000;"));
    Next = new QToolButton(GuiderStart);
    Next->setObjectName(QString::fromUtf8("Next"));
    Next->setGeometry(QRect(580, 410, 180, 50));
    Next->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    Next->setToolButtonStyle(Qt::ToolButtonIconOnly);
    title = new QLabel(GuiderStart);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(20, 10, 561, 51));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    title->setFont(font);
    title->setStyleSheet(QString::fromUtf8("font:25px;\nborder:0px;\ncolor:#FFFFFF;"));
    msg = new QLabel(GuiderStart);
    msg->setObjectName(QString::fromUtf8("msg"));
    msg->setGeometry(QRect(20, 100, 761, 281));
    msg->setFont(font);
    msg->setStyleSheet(QString::fromUtf8("font:20px;\nborder:0px;\ncolor:#FFFFFF;"));
    msg->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
    pic = new QLabel(GuiderStart);
    pic->setObjectName(QString::fromUtf8("pic"));
    pic->setGeometry(QRect(580, 110, 240, 240));
    QFont font1;
    font1.setWeight(75);
    font1.setItalic(false);
    font1.setWeight(75);
    pic->setFont(font1);
    pic->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/guider/ad5m.png);\nfont:25px;\nborder:0px;\ncolor:#FFFFFF;\nfont-weight:bold;\nbackground-repeat: no-repeat;\nbackground-position: center;"));
    pic->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
    back = new QToolButton(GuiderStart);
    back->setObjectName(QString::fromUtf8("back"));
    back->setGeometry(QRect(10, 400, 221, 68));
    back->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:25px;\nborder:none;\nbackground-color:#000000;\nborder-radius:10px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/guider/back.png"), QSize(), QIcon::Normal, QIcon::Off);
    back->setIcon(icon);
    back->setIconSize(QSize(68, 68));
    back->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    drop = new QPushButton(GuiderStart);
    drop->setObjectName(QString::fromUtf8("drop"));
    drop->setGeometry(QRect(580, 10, 200, 50));
    drop->setStyleSheet(QString::fromUtf8("QPushButton{color:#3993FA;\nfont:25px;\nbackground-color:#000000;\nborder-radius:0px;\nborder:0px;\ntext-align:right;\n}\nQPushButton:focus{outline:none;}\n"));
    Next->raise();
    title->raise();
    pic->raise();
    back->raise();
    drop->raise();
    msg->raise();
    retranslateUi(GuiderStart);
    QMetaObject::connectSlotsByName(GuiderStart);
}

class Ui_Language {
public:
    QWidget *btnPo; // +0x0
    QToolButton *btnChinese; // +0x4
    QToolButton *btnEnglish; // +0x8
    QToolButton *btnJapanese; // +0xc
    QToolButton *btnGerman; // +0x10
    QToolButton *btnFrence; // +0x14
    QToolButton *btnSpanish; // +0x18
    QToolButton *btnKorean; // +0x1c
    QToolButton *btnItaliano; // +0x20
    QToolButton *btnPortuguese; // +0x24
    QToolButton *btnTurkish; // +0x28
    QToolButton *btnRussian; // +0x2c
    QToolButton *btnChineseTra; // +0x30
    QToolButton *btnPolish; // +0x34
    QToolButton *toolButton; // +0x38

    void setupUi(QDialog *Language);
    inline void retranslateUi(QDialog *Language) {
        Language->setWindowTitle(QApplication::translate("Language", "Dialog", 0, QApplication::UnicodeUTF8));
        btnChinese->setText(QApplication::translate("Language", "\344\270\255\346\226\207", 0, QApplication::UnicodeUTF8));
        btnEnglish->setText(QApplication::translate("Language", "English", 0, QApplication::UnicodeUTF8));
        btnJapanese->setText(QApplication::translate("Language", "\346\227\245\346\234\254\350\252\236", 0, QApplication::UnicodeUTF8));
        btnGerman->setText(QApplication::translate("Language", "Deutsch", 0, QApplication::UnicodeUTF8));
        btnFrence->setText(QApplication::translate("Language", "Fran\303\247ais", 0, QApplication::UnicodeUTF8));
        btnSpanish->setText(QApplication::translate("Language", "Espa\303\261ol", 0, QApplication::UnicodeUTF8));
        btnKorean->setText(QApplication::translate("Language", "\355\225\234\352\265\255\354\235\270", 0, QApplication::UnicodeUTF8));
        btnItaliano->setText(QApplication::translate("Language", "Italiano", 0, QApplication::UnicodeUTF8));
        btnPortuguese->setText(QApplication::translate("Language", "Portuguese", 0, QApplication::UnicodeUTF8));
        btnTurkish->setText(QApplication::translate("Language", "Turkish", 0, QApplication::UnicodeUTF8));
        btnRussian->setText(QApplication::translate("Language", "Russian", 0, QApplication::UnicodeUTF8));
        btnChineseTra->setText(QApplication::translate("Language", "\347\271\201\344\275\223\344\270\255\346\226\207", 0, QApplication::UnicodeUTF8));
        btnPolish->setText(QApplication::translate("Language", "Polski", 0, QApplication::UnicodeUTF8));
        toolButton->setText(QApplication::translate("Language", "...", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x00127384
// SYMBOL: _ZN11Ui_Language7setupUiEP7QDialog
void Ui_Language::setupUi(QDialog *Language) {
    if (Language->objectName().isEmpty())
        Language->setObjectName(QString::fromUtf8("Language"));
    Language->resize(800, 480);
    Language->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    btnPo = new QWidget(Language);
    btnPo->setObjectName(QString::fromUtf8("btnPo"));
    btnPo->setGeometry(QRect(100, 70, 600, 391));
    btnPo->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    btnChinese = new QToolButton(btnPo);
    btnChinese->setObjectName(QString::fromUtf8("btnChinese"));
    btnChinese->setGeometry(QRect(30, 30, 160, 60));
    btnChinese->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnChinese->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnEnglish = new QToolButton(btnPo);
    btnEnglish->setObjectName(QString::fromUtf8("btnEnglish"));
    btnEnglish->setGeometry(QRect(220, 30, 160, 60));
    btnEnglish->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnEnglish->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnJapanese = new QToolButton(btnPo);
    btnJapanese->setObjectName(QString::fromUtf8("btnJapanese"));
    btnJapanese->setGeometry(QRect(410, 30, 160, 60));
    btnJapanese->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnJapanese->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnGerman = new QToolButton(btnPo);
    btnGerman->setObjectName(QString::fromUtf8("btnGerman"));
    btnGerman->setGeometry(QRect(30, 106, 160, 60));
    btnGerman->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnGerman->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnFrence = new QToolButton(btnPo);
    btnFrence->setObjectName(QString::fromUtf8("btnFrence"));
    btnFrence->setGeometry(QRect(220, 106, 160, 60));
    btnFrence->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnFrence->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnSpanish = new QToolButton(btnPo);
    btnSpanish->setObjectName(QString::fromUtf8("btnSpanish"));
    btnSpanish->setGeometry(QRect(410, 106, 160, 60));
    btnSpanish->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnSpanish->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnKorean = new QToolButton(btnPo);
    btnKorean->setObjectName(QString::fromUtf8("btnKorean"));
    btnKorean->setGeometry(QRect(30, 180, 160, 60));
    btnKorean->setLayoutDirection(Qt::LeftToRight);
    btnKorean->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnKorean->setIconSize(QSize(60, 52));
    btnKorean->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnItaliano = new QToolButton(btnPo);
    btnItaliano->setObjectName(QString::fromUtf8("btnItaliano"));
    btnItaliano->setGeometry(QRect(220, 180, 160, 60));
    btnItaliano->setLayoutDirection(Qt::LeftToRight);
    btnItaliano->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnItaliano->setIconSize(QSize(60, 52));
    btnItaliano->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnPortuguese = new QToolButton(btnPo);
    btnPortuguese->setObjectName(QString::fromUtf8("btnPortuguese"));
    btnPortuguese->setGeometry(QRect(410, 180, 160, 60));
    btnPortuguese->setLayoutDirection(Qt::LeftToRight);
    btnPortuguese->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnPortuguese->setIconSize(QSize(60, 52));
    btnPortuguese->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnTurkish = new QToolButton(btnPo);
    btnTurkish->setObjectName(QString::fromUtf8("btnTurkish"));
    btnTurkish->setGeometry(QRect(30, 255, 160, 60));
    btnTurkish->setLayoutDirection(Qt::LeftToRight);
    btnTurkish->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnTurkish->setIconSize(QSize(60, 52));
    btnTurkish->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnRussian = new QToolButton(btnPo);
    btnRussian->setObjectName(QString::fromUtf8("btnRussian"));
    btnRussian->setGeometry(QRect(220, 255, 160, 60));
    btnRussian->setLayoutDirection(Qt::LeftToRight);
    btnRussian->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnRussian->setIconSize(QSize(60, 52));
    btnRussian->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnChineseTra = new QToolButton(btnPo);
    btnChineseTra->setObjectName(QString::fromUtf8("btnChineseTra"));
    btnChineseTra->setGeometry(QRect(410, 255, 160, 60));
    btnChineseTra->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnChineseTra->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnPolish = new QToolButton(btnPo);
    btnPolish->setObjectName(QString::fromUtf8("btnPolish"));
    btnPolish->setGeometry(QRect(30, 320, 160, 60));
    btnPolish->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnPolish->setToolButtonStyle(Qt::ToolButtonTextOnly);
    toolButton = new QToolButton(Language);
    toolButton->setObjectName(QString::fromUtf8("toolButton"));
    toolButton->setGeometry(QRect(0, 0, 800, 480));
    toolButton->setStyleSheet(QString::fromUtf8("background:transparent;\nborder-style: flat;\nbackground-color: rgba(0, 0, 0,10);"));
    toolButton->raise();
    btnPo->raise();
    retranslateUi(Language);
    QMetaObject::connectSlotsByName(Language);
}

class Ui_License {
public:
    QWidget *onePagewidget; // +0x0
    QPlainTextEdit *plainTextEdit; // +0x4
    QWidget *pageWidget; // +0x8
    QToolButton *up; // +0xc
    QToolButton *down; // +0x10
    QToolButton *close; // +0x14

    void setupUi(QDialog *License);
    inline void retranslateUi(QDialog *License) {
        License->setWindowTitle(QApplication::translate("License", "Dialog", 0, QApplication::UnicodeUTF8));
        plainTextEdit->setPlainText(QString());
        up->setText(QString());
        down->setText(QString());
        close->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x00199bf0
// SYMBOL: _ZN10Ui_License7setupUiEP7QDialog
void Ui_License::setupUi(QDialog *License) {
    if (License->objectName().isEmpty())
        License->setObjectName(QString::fromUtf8("License"));
    License->resize(800, 480);
    License->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,10);"));
    onePagewidget = new QWidget(License);
    onePagewidget->setObjectName(QString::fromUtf8("onePagewidget"));
    onePagewidget->setGeometry(QRect(26, 20, 751, 431));
    onePagewidget->setStyleSheet(QString::fromUtf8("background-color:#6C6C6C;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    plainTextEdit = new QPlainTextEdit(onePagewidget);
    plainTextEdit->setObjectName(QString::fromUtf8("plainTextEdit"));
    plainTextEdit->setGeometry(QRect(30, 40, 501, 361));
    QPalette palette;
    QBrush brush(QColor(255, 255, 255, 255));
    brush.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
    QBrush brush1(QColor(108, 108, 108, 255));
    brush1.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette.setBrush(QPalette::Active, QPalette::Text, brush);
    palette.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    QBrush brush2(QColor(159, 158, 158, 255));
    brush2.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Disabled, QPalette::WindowText, brush2);
    palette.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::Text, brush2);
    palette.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    plainTextEdit->setPalette(palette);
    QFont font;
    font.setPointSize(10);
    plainTextEdit->setFont(font);
    plainTextEdit->setFocusPolicy(Qt::NoFocus);
    plainTextEdit->setStyleSheet(QString::fromUtf8("QScrollBar::vertical {\n              background:rgba(255,255,255,51);\n              border:0px solid grey;\n              width: 20px;\n              margin:0px 0px 0px 0px;\n           }\n           QScrollBar::handle:vertical {\n              background: rgb(136, 138, 133);\n              border:0px solid grey;\n              border-radius:15px;\n              min-height: 90px;\n              width:30px;\n          }\n          QScrollBar::add-line:vertical {  \n              height: 0px;  \n              subcontrol-origin:margin;  \n          }  \n          QScrollBar::sub-line:vertical {  \n              height: 0px; \n              subcontrol-origin:margin;  \n          } \n          QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {\n             background: none;\n             border:0,0,0,0;\n          }\n          QScrollArea {\n             border:0,0,0,0;\n             background:rgb(0,0,255);          }"));
    plainTextEdit->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    plainTextEdit->setReadOnly(true);
    pageWidget = new QWidget(onePagewidget);
    pageWidget->setObjectName(QString::fromUtf8("pageWidget"));
    pageWidget->setGeometry(QRect(570, 70, 101, 341));
    pageWidget->setStyleSheet(QString::fromUtf8("background-color:#6C6C6C;"));
    up = new QToolButton(pageWidget);
    up->setObjectName(QString::fromUtf8("up"));
    up->setGeometry(QRect(10, 30, 80, 120));
    up->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color:#6C6C6C;\n\tbackground-image: url(:/res/icon/build/previous.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color:#6C6C6C;\nbackground-image: url(:/res/icon/build/previous_c.png);\n}\nQToolButton:released{\nborder:0px;\nbackground-color:#6C6C6C;\nbackground-image: url(:/res/icon/build/previous.png);\n}\nQToolButton:disabled{\nborder:0px;\nbackground-color:#6C6C6C;\nbackground-image: url(:/res/icon/build/previous_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nbackground-color:#6C6C6C;\nbackground-image: url(:/res/icon/build/previous.png);\n}"));
    up->setIconSize(QSize(60, 60));
    up->setToolButtonStyle(Qt::ToolButtonIconOnly);
    down = new QToolButton(pageWidget);
    down->setObjectName(QString::fromUtf8("down"));
    down->setGeometry(QRect(11, 180, 80, 120));
    down->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color:#6C6C6C;\n\tbackground-image: url(:/res/icon/build/next.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color:#6C6C6C;\nbackground-image: url(:/res/icon/build/next_c.png);\n}\nQToolButton:released{\nborder:0px;\nbackground-color:#6C6C6C;\nbackground-image: url(:/res/icon/build/next.png);\n}\nQToolButton:disabled{\nborder:0px;\nbackground-color:#6C6C6C;\nbackground-image: url(:/res/icon/build/next_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nbackground-color:#6C6C6C;\nbackground-image: url(:/res/icon/build/next.png);\n}\n"));
    down->setIconSize(QSize(60, 60));
    down->setToolButtonStyle(Qt::ToolButtonIconOnly);
    close = new QToolButton(onePagewidget);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(670, 10, 76, 76));
    close->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/build/close.png);\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/build/close_p.png);\n}"));
    retranslateUi(License);
    QMetaObject::connectSlotsByName(License);
}

class Ui_LoadFilament {
public:
    QWidget *widget; // +0x0
    QWidget *heatWidget; // +0x4
    QToolButton *close; // +0x8
    QLabel *description; // +0xc
    QToolButton *showFilamentType; // +0x10
    QToolButton *start; // +0x14
    QLabel *labelImage; // +0x18
    QLabel *step1; // +0x1c
    QLabel *step2; // +0x20
    QLabel *step3; // +0x24
    QToolButton *again; // +0x28

    void setupUi(QWidget *LoadFilament);
    inline void retranslateUi(QWidget *LoadFilament) {
        LoadFilament->setWindowTitle(QApplication::translate("LoadFilament", "Form", 0, QApplication::UnicodeUTF8));
        close->setText(QApplication::translate("LoadFilament", "Cancel", 0, QApplication::UnicodeUTF8));
        description->setText(QApplication::translate("LoadFilament", "Please load the filament according to the instructions \nbelow.  Click [Load]", 0, QApplication::UnicodeUTF8));
        showFilamentType->setText(QApplication::translate("LoadFilament", "PLA", 0, QApplication::UnicodeUTF8));
        start->setText(QApplication::translate("LoadFilament", "Load", 0, QApplication::UnicodeUTF8));
        labelImage->setText(QString());
        step1->setText(QApplication::translate("LoadFilament", "1. Cut off the bent \npart  of the filament.\n", 0, QApplication::UnicodeUTF8));
        step2->setText(QApplication::translate("LoadFilament", "2. Pass it through the\nfilament sensor until it\nis seen from the other\nend of the filament guide\ntube.", 0, QApplication::UnicodeUTF8));
        step3->setText(QApplication::translate("LoadFilament", "3. Insert the filament to \nthe  feeding roller.", 0, QApplication::UnicodeUTF8));
        again->setText(QApplication::translate("LoadFilament", "Again", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x0011bdf0
// SYMBOL: _ZN15Ui_LoadFilament7setupUiEP7QWidget
void Ui_LoadFilament::setupUi(QWidget *LoadFilament) {
    if (LoadFilament->objectName().isEmpty())
        LoadFilament->setObjectName(QString::fromUtf8("LoadFilament"));
    LoadFilament->resize(710, 360);
    LoadFilament->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;"));
    widget = new QWidget(LoadFilament);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(5, 0, 701, 360));
    widget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder-radius:15px;"));
    heatWidget = new QWidget(widget);
    heatWidget->setObjectName(QString::fromUtf8("heatWidget"));
    heatWidget->setGeometry(QRect(3, 0, 701, 360));
    heatWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:none;"));
    close = new QToolButton(heatWidget);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(490, 290, 180, 50));
    close->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#ED516D;\nborder-radius:10px;\nborder:0px;\n}\nQToolButton:pressed{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#DD2A4A;\nborder-radius:10px;\nborder:0px;\n}\nQToolButton:released{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#ED516D;\nborder-radius:10px;\nborder:0px;\n}"));
    close->setToolButtonStyle(Qt::ToolButtonIconOnly);
    description = new QLabel(heatWidget);
    description->setObjectName(QString::fromUtf8("description"));
    description->setGeometry(QRect(170, 10, 531, 50));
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
    description->setPalette(palette);
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    description->setFont(font);
    description->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;"));
    description->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    description->setWordWrap(true);
    showFilamentType = new QToolButton(heatWidget);
    showFilamentType->setObjectName(QString::fromUtf8("showFilamentType"));
    showFilamentType->setGeometry(QRect(10, 10, 150, 50));
    showFilamentType->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:20px;\nborder:none;\nbackground-color:#4B4B4B;\nfont-weight:bold;\nborder-radius:10px;\n\n"));
    showFilamentType->setIconSize(QSize(28, 28));
    showFilamentType->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    start = new QToolButton(heatWidget);
    start->setObjectName(QString::fromUtf8("start"));
    start->setGeometry(QRect(490, 290, 180, 50));
    start->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    start->setToolButtonStyle(Qt::ToolButtonIconOnly);
    labelImage = new QLabel(heatWidget);
    labelImage->setObjectName(QString::fromUtf8("labelImage"));
    labelImage->setGeometry(QRect(60, 70, 516, 123));
    labelImage->setFont(font);
    labelImage->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/filament/loadStep.png);\ncolor:#FFFFFF"));
    labelImage->setAlignment(Qt::AlignCenter);
    step1 = new QLabel(heatWidget);
    step1->setObjectName(QString::fromUtf8("step1"));
    step1->setGeometry(QRect(40, 200, 161, 111));
    step1->setStyleSheet(QString::fromUtf8("color: #CCCCCC;\nfont: 14px;"));
    step1->setAlignment(Qt::AlignHCenter|Qt::AlignTop);
    step2 = new QLabel(heatWidget);
    step2->setObjectName(QString::fromUtf8("step2"));
    step2->setGeometry(QRect(220, 200, 181, 131));
    step2->setStyleSheet(QString::fromUtf8("color: #CCCCCC;\nfont: 14px;"));
    step2->setAlignment(Qt::AlignHCenter|Qt::AlignTop);
    step2->setWordWrap(true);
    step3 = new QLabel(heatWidget);
    step3->setObjectName(QString::fromUtf8("step3"));
    step3->setGeometry(QRect(420, 210, 221, 71));
    step3->setStyleSheet(QString::fromUtf8("color: #CCCCCC;\nfont: 14px;"));
    step3->setAlignment(Qt::AlignHCenter|Qt::AlignTop);
    again = new QToolButton(heatWidget);
    again->setObjectName(QString::fromUtf8("again"));
    again->setGeometry(QRect(490, 290, 180, 50));
    again->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    again->setToolButtonStyle(Qt::ToolButtonIconOnly);
    close->raise();
    description->raise();
    showFilamentType->raise();
    labelImage->raise();
    step1->raise();
    step2->raise();
    step3->raise();
    start->raise();
    again->raise();
    retranslateUi(LoadFilament);
    QMetaObject::connectSlotsByName(LoadFilament);
}

class Ui_MaintenanceDialog {
public:
    QWidget *widget; // +0x0
    QLabel *label; // +0x4
    QToolButton *previous; // +0x8
    QToolButton *next; // +0xc
    QToolButton *close; // +0x10

    void setupUi(QDialog *MaintenanceDialog);
    inline void retranslateUi(QDialog *MaintenanceDialog) {
        MaintenanceDialog->setWindowTitle(QApplication::translate("MaintenanceDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        label->setText(QApplication::translate("MaintenanceDialog", "Vibration compensation is required when...\n\na) When there is visible ringing/ghosting on prints;\nb) After adjusting the tension of the synchronous belt;\nc) When the device has been unused for a long time.", 0, QApplication::UnicodeUTF8));
        previous->setText(QApplication::translate("MaintenanceDialog", "Previous ", 0, QApplication::UnicodeUTF8));
        next->setText(QApplication::translate("MaintenanceDialog", "Next", 0, QApplication::UnicodeUTF8));
        close->setText(QApplication::translate("MaintenanceDialog", "Close", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x001a8304
// SYMBOL: _ZN20Ui_MaintenanceDialog7setupUiEP7QDialog
void Ui_MaintenanceDialog::setupUi(QDialog *MaintenanceDialog) {
    if (MaintenanceDialog->objectName().isEmpty())
        MaintenanceDialog->setObjectName(QString::fromUtf8("MaintenanceDialog"));
    MaintenanceDialog->resize(800, 480);
    MaintenanceDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(MaintenanceDialog);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(59, 50, 690, 371));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(21, 20, 651, 271));
    label->setStyleSheet(QString::fromUtf8("font:20px;\ncolor:#000000"));
    label->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
    label->setWordWrap(true);
    previous = new QToolButton(widget);
    previous->setObjectName(QString::fromUtf8("previous"));
    previous->setGeometry(QRect(1, 300, 230, 70));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    previous->setFont(font);
    previous->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:disabled{\ncolor:#8EA2BF;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:enabled{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    next = new QToolButton(widget);
    next->setObjectName(QString::fromUtf8("next"));
    next->setGeometry(QRect(460, 300, 230, 70));
    next->setFont(font);
    next->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DF8;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton::pressed{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:disabled{\ncolor:#8EA2BF;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:enabled{\ncolor: #328DF8;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    close = new QToolButton(widget);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(230, 300, 230, 70));
    close->setFont(font);
    close->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:0px solid #EEEEEE;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:1px solid #EEEEEE;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    retranslateUi(MaintenanceDialog);
    QMetaObject::connectSlotsByName(MaintenanceDialog);
}

class Ui_NetworkEth {
public:
    QWidget *heatWidget; // +0x0
    QLabel *description; // +0x4
    QPushButton *title; // +0x8
    QLabel *label; // +0xc
    QToolButton *connectStatus; // +0x10
    QToolButton *switchEth; // +0x14

    void setupUi(QDialog *NetworkEth);
    inline void retranslateUi(QDialog *NetworkEth) {
        NetworkEth->setWindowTitle(QApplication::translate("NetworkEth", "Dialog", 0, QApplication::UnicodeUTF8));
        description->setText(QApplication::translate("NetworkEth", "Please plug the network cable into the \nethernet socket on the back of the printer.", 0, QApplication::UnicodeUTF8));
        title->setText(QApplication::translate("NetworkEth", "Ethernet", 0, QApplication::UnicodeUTF8));
        label->setText(QString());
        connectStatus->setText(QApplication::translate("NetworkEth", "  No connection", 0, QApplication::UnicodeUTF8));
        switchEth->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x0010c7a4
// SYMBOL: _ZN13Ui_NetworkEth7setupUiEP7QDialog
void Ui_NetworkEth::setupUi(QDialog *NetworkEth) {
    if (NetworkEth->objectName().isEmpty())
        NetworkEth->setObjectName(QString::fromUtf8("NetworkEth"));
    NetworkEth->resize(443, 353);
    NetworkEth->setStyleSheet(QString::fromUtf8("background-color:#303030;"));
    heatWidget = new QWidget(NetworkEth);
    heatWidget->setObjectName(QString::fromUtf8("heatWidget"));
    heatWidget->setGeometry(QRect(3, 3, 435, 353));
    heatWidget->setStyleSheet(QString::fromUtf8("background-color:#303030;\nborder:none;\nborder-radius:10px;"));
    description = new QLabel(heatWidget);
    description->setObjectName(QString::fromUtf8("description"));
    description->setGeometry(QRect(15, 150, 411, 211));
    QPalette palette;
    QBrush brush(QColor(142, 162, 191, 255));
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
    description->setPalette(palette);
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    description->setFont(font);
    description->setStyleSheet(QString::fromUtf8("color: #8EA2BF;\nfont: 18px;"));
    description->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
    description->setWordWrap(true);
    title = new QPushButton(heatWidget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(20, 10, 261, 51));
    title->setStyleSheet(QString::fromUtf8("QPushButton{color:#FFFFFF;\nfont:20px;\nborder:none;\nbackground-color:#303030;\ntext-align:left;\n}\nQPushButton:focus{outline:none;}"));
    title->setIconSize(QSize(28, 28));
    label = new QLabel(heatWidget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(20, 70, 400, 2));
    label->setStyleSheet(QString::fromUtf8("background-color: #4B4B4B;"));
    connectStatus = new QToolButton(heatWidget);
    connectStatus->setObjectName(QString::fromUtf8("connectStatus"));
    connectStatus->setGeometry(QRect(14, 80, 290, 51));
    connectStatus->setStyleSheet(QString::fromUtf8("border:0px;\ncolor:#BBBBBB;\nfont:20px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/settings/network/cicrle.png"), QSize(), QIcon::Normal, QIcon::Off);
    connectStatus->setIcon(icon);
    connectStatus->setIconSize(QSize(28, 28));
    connectStatus->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    switchEth = new QToolButton(heatWidget);
    switchEth->setObjectName(QString::fromUtf8("switchEth"));
    switchEth->setGeometry(QRect(290, 0, 131, 64));
    switchEth->setStyleSheet(QString::fromUtf8("border:0px;\nborder-radius:0px;"));
    QIcon icon1;
    icon1.addFile(QString::fromUtf8(":/res/icon/settings/network/on.png"), QSize(), QIcon::Normal, QIcon::Off);
    switchEth->setIcon(icon1);
    switchEth->setIconSize(QSize(120, 64));
    retranslateUi(NetworkEth);
    QMetaObject::connectSlotsByName(NetworkEth);
}

class Ui_NetworkMode {
public:
    QWidget *heatWidget; // +0x0
    QLabel *description; // +0x4
    QPushButton *title; // +0x8
    QLabel *label; // +0xc
    QToolButton *switchMode; // +0x10
    QPushButton *title_2; // +0x14
    QPushButton *code; // +0x18
    QPushButton *reflash; // +0x1c

    void setupUi(QDialog *NetworkMode);
    inline void retranslateUi(QDialog *NetworkMode) {
        NetworkMode->setWindowTitle(QApplication::translate("NetworkMode", "Dialog", 0, QApplication::UnicodeUTF8));
        description->setText(QApplication::translate("NetworkMode", "Note: If LAN Only mode is enabled,\nexternal network connection and\ncloud-related serivices are\nunavailable", 0, QApplication::UnicodeUTF8));
        title->setText(QApplication::translate("NetworkMode", "LAN Only", 0, QApplication::UnicodeUTF8));
        label->setText(QString());
        switchMode->setText(QString());
        title_2->setText(QApplication::translate("NetworkMode", "Printer ID:", 0, QApplication::UnicodeUTF8));
        code->setText(QApplication::translate("NetworkMode", "7865ZD", 0, QApplication::UnicodeUTF8));
        reflash->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x001e6f34
// SYMBOL: _ZN14Ui_NetworkMode7setupUiEP7QDialog
void Ui_NetworkMode::setupUi(QDialog *NetworkMode) {
    if (NetworkMode->objectName().isEmpty())
        NetworkMode->setObjectName(QString::fromUtf8("NetworkMode"));
    NetworkMode->resize(443, 353);
    NetworkMode->setStyleSheet(QString::fromUtf8("background-color:#303030;"));
    heatWidget = new QWidget(NetworkMode);
    heatWidget->setObjectName(QString::fromUtf8("heatWidget"));
    heatWidget->setGeometry(QRect(3, 3, 435, 353));
    heatWidget->setStyleSheet(QString::fromUtf8("background-color:#303030;\nborder:none;\nborder-radius:10px;"));
    description = new QLabel(heatWidget);
    description->setObjectName(QString::fromUtf8("description"));
    description->setGeometry(QRect(15, 90, 411, 91));
    QPalette palette;
    QBrush brush(QColor(142, 162, 191, 255));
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
    description->setPalette(palette);
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    description->setFont(font);
    description->setStyleSheet(QString::fromUtf8("color: #8EA2BF;\nfont: 18px;"));
    description->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
    title = new QPushButton(heatWidget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(20, 10, 261, 51));
    title->setStyleSheet(QString::fromUtf8("QPushButton{color:#FFFFFF;\nfont:20px;\nborder:none;\nbackground-color:#303030;\ntext-align:left;\n}\nQPushButton:focus{outline:none;}"));
    title->setIconSize(QSize(28, 28));
    label = new QLabel(heatWidget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(20, 70, 400, 2));
    label->setStyleSheet(QString::fromUtf8("background-color: #4B4B4B;"));
    switchMode = new QToolButton(heatWidget);
    switchMode->setObjectName(QString::fromUtf8("switchMode"));
    switchMode->setGeometry(QRect(290, 0, 131, 64));
    switchMode->setStyleSheet(QString::fromUtf8("border:0px;\nborder-radius:0px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/settings/network/on.png"), QSize(), QIcon::Normal, QIcon::Off);
    switchMode->setIcon(icon);
    switchMode->setIconSize(QSize(120, 64));
    title_2 = new QPushButton(heatWidget);
    title_2->setObjectName(QString::fromUtf8("title_2"));
    title_2->setGeometry(QRect(15, 210, 331, 51));
    title_2->setStyleSheet(QString::fromUtf8("QPushButton{color:#FFFFFF;\nfont:20px;\nborder:none;\nbackground-color:#303030;\ntext-align:left;\n}\nQPushButton:focus{outline:none;}"));
    title_2->setIconSize(QSize(28, 28));
    code = new QPushButton(heatWidget);
    code->setObjectName(QString::fromUtf8("code"));
    code->setGeometry(QRect(15, 254, 131, 51));
    code->setStyleSheet(QString::fromUtf8("QPushButton{color:#FFFFFF;\nfont:25px;\nborder:none;\nbackground-color:#303030;\ntext-align:left;\n}\nQPushButton:focus{outline:none;}"));
    code->setIconSize(QSize(28, 28));
    reflash = new QPushButton(heatWidget);
    reflash->setObjectName(QString::fromUtf8("reflash"));
    reflash->setGeometry(QRect(150, 250, 60, 60));
    reflash->setStyleSheet(QString::fromUtf8("QPushButton{\nborder:none;\nbackground-image: url(:/res/icon/settings/network/refresh.png);\n}\nQPushButton:pressed{\nborder:none;\nbackground-image: url(:/res/icon/settings/network/refresh_c.png);\n}\nQPushButton:released{\nborder:none;\nbackground-image: url(:/res/icon/settings/network/refresh.png);\n}\nQPushButton:enabled{\nborder:none;\nbackground-image: url(:/res/icon/settings/network/refresh.png);\n}\nQPushButton:disabled{\nborder:none;\nbackground-image: url(:/res/icon/settings/network/refresh_d.png);\n}\nQPushButton:focus{outline:none;}"));
    reflash->setIconSize(QSize(28, 28));
    retranslateUi(NetworkMode);
    QMetaObject::connectSlotsByName(NetworkMode);
}

class Ui_ProgressDialog {
public:
    QWidget *widget; // +0x0
    QProgressBar *progressBar; // +0x4
    QLabel *label; // +0x8
    QToolButton *ok; // +0xc

    void setupUi(QDialog *ProgressDialog);
    inline void retranslateUi(QDialog *ProgressDialog) {
        ProgressDialog->setWindowTitle(QString());
        label->setText(QString());
        ok->setText(QApplication::translate("ProgressDialog", "Cancel", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x000d3128
// SYMBOL: _ZN17Ui_ProgressDialog7setupUiEP7QDialog
void Ui_ProgressDialog::setupUi(QDialog *ProgressDialog) {
    if (ProgressDialog->objectName().isEmpty())
        ProgressDialog->setObjectName(QString::fromUtf8("ProgressDialog"));
    ProgressDialog->resize(800, 480);
    ProgressDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(ProgressDialog);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(150, 70, 500, 300));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    progressBar = new QProgressBar(widget);
    progressBar->setObjectName(QString::fromUtf8("progressBar"));
    progressBar->setGeometry(QRect(20, 60, 451, 16));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    progressBar->setFont(font);
    progressBar->setStyleSheet(QString::fromUtf8("QProgressBar{\nborder:none;\nbackground:#e0e0e0;\nborder-radius:5px;\nfont: 14px;\ntext-align:center;\n} \nQProgressBar::chunk{\nbackground-color: #47D0C3 ;\nborder-radius:5px;\n}"));
    progressBar->setValue(24);
    progressBar->setTextVisible(false);
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(10, 100, 481, 61));
    QPalette palette;
    QBrush brush(QColor(0, 0, 0, 255));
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
    label->setPalette(palette);
    label->setFont(font);
    label->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:#000000;font: 24px;"));
    label->setAlignment(Qt::AlignCenter);
    ok = new QToolButton(widget);
    ok->setObjectName(QString::fromUtf8("ok"));
    ok->setGeometry(QRect(0, 209, 501, 91));
    ok->setFont(font);
    ok->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-radius:0px;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-radius:0px;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    retranslateUi(ProgressDialog);
    QMetaObject::connectSlotsByName(ProgressDialog);
}

class Ui_RecoveryProgressDialog {
public:
    QWidget *widget; // +0x0
    QProgressBar *progressBar; // +0x4
    QLabel *label; // +0x8

    void setupUi(QDialog *RecoveryProgressDialog);
    inline void retranslateUi(QDialog *RecoveryProgressDialog) {
        RecoveryProgressDialog->setWindowTitle(QString());
        label->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x00253708
// SYMBOL: _ZN25Ui_RecoveryProgressDialog7setupUiEP7QDialog
void Ui_RecoveryProgressDialog::setupUi(QDialog *RecoveryProgressDialog) {
    if (RecoveryProgressDialog->objectName().isEmpty())
        RecoveryProgressDialog->setObjectName(QString::fromUtf8("RecoveryProgressDialog"));
    RecoveryProgressDialog->resize(800, 480);
    RecoveryProgressDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(RecoveryProgressDialog);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(150, 90, 500, 231));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    progressBar = new QProgressBar(widget);
    progressBar->setObjectName(QString::fromUtf8("progressBar"));
    progressBar->setGeometry(QRect(20, 60, 451, 16));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    progressBar->setFont(font);
    progressBar->setStyleSheet(QString::fromUtf8("QProgressBar{\nborder:none;\nbackground:#e0e0e0;\nborder-radius:5px;\nfont: 14px;\ntext-align:center;\n} \nQProgressBar::chunk{\nbackground-color: #47D0C3 ;\nborder-radius:5px;\n}"));
    progressBar->setValue(24);
    progressBar->setTextVisible(false);
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(10, 100, 481, 101));
    QPalette palette;
    QBrush brush(QColor(0, 0, 0, 255));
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
    label->setPalette(palette);
    label->setFont(font);
    label->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:#000000;font: 24px;"));
    label->setAlignment(Qt::AlignCenter);
    retranslateUi(RecoveryProgressDialog);
    QMetaObject::connectSlotsByName(RecoveryProgressDialog);
}

class Ui_ResumeDialog {
public:
    QWidget *widget; // +0x0
    QLabel *title; // +0x4
    QToolButton *close; // +0x8
    QLabel *label; // +0xc
    QLabel *icon; // +0x10

    void setupUi(QDialog *ResumeDialog);
    inline void retranslateUi(QDialog *ResumeDialog) {
        ResumeDialog->setWindowTitle(QApplication::translate("ResumeDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        title->setText(QString());
        close->setText(QApplication::translate("ResumeDialog", "Ok", 0, QApplication::UnicodeUTF8));
        label->setText(QApplication::translate("ResumeDialog", "tip", 0, QApplication::UnicodeUTF8));
        icon->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x00247ff8
// SYMBOL: _ZN15Ui_ResumeDialog7setupUiEP7QDialog
void Ui_ResumeDialog::setupUi(QDialog *ResumeDialog) {
    if (ResumeDialog->objectName().isEmpty())
        ResumeDialog->setObjectName(QString::fromUtf8("ResumeDialog"));
    ResumeDialog->resize(800, 480);
    ResumeDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(ResumeDialog);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(150, 70, 500, 311));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    title = new QLabel(widget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(11, 2, 0, 0));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    title->setFont(font);
    title->setAutoFillBackground(false);
    title->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:rgb(0,0,0);font: 14px;"));
    title->setAlignment(Qt::AlignCenter);
    title->setWordWrap(true);
    close = new QToolButton(widget);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(1, 230, 501, 79));
    close->setFont(font);
    close->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(8, 90, 481, 131));
    QPalette palette;
    QBrush brush(QColor(0, 0, 0, 255));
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
    label->setPalette(palette);
    label->setFont(font);
    label->setAutoFillBackground(false);
    label->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:#000000;\nfont: 20px;"));
    label->setAlignment(Qt::AlignCenter);
    label->setWordWrap(true);
    icon = new QLabel(widget);
    icon->setObjectName(QString::fromUtf8("icon"));
    icon->setGeometry(QRect(210, 20, 81, 61));
    QPalette palette1;
    QBrush brush2(QColor(255, 255, 255, 255));
    brush2.setStyle(Qt::SolidPattern);
    palette1.setBrush(QPalette::Active, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    icon->setPalette(palette1);
    icon->setFont(font);
    icon->setAutoFillBackground(false);
    icon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-repeat: no-repeat;\nbackground-position: center;"));
    icon->setAlignment(Qt::AlignCenter);
    icon->setWordWrap(true);
    retranslateUi(ResumeDialog);
    QMetaObject::connectSlotsByName(ResumeDialog);
}

class Ui_Scanner {
public:
    QWidget *widget; // +0x0
    QLabel *label; // +0x4
    QLabel *tip; // +0x8
    QToolButton *clear; // +0xc
    QToolButton *ok; // +0x10
    QToolButton *lineEdit; // +0x14
    QToolButton *showMACAddress; // +0x18

    void setupUi(QDialog *Scanner);
    inline void retranslateUi(QDialog *Scanner) {
        Scanner->setWindowTitle(QString());
        label->setText(QApplication::translate("Scanner", "Serial No", 0, QApplication::UnicodeUTF8));
        tip->setText(QApplication::translate("Scanner", "Successful", 0, QApplication::UnicodeUTF8));
        clear->setText(QApplication::translate("Scanner", "X", 0, QApplication::UnicodeUTF8));
        ok->setText(QApplication::translate("Scanner", "OK", 0, QApplication::UnicodeUTF8));
        lineEdit->setText(QString());
        showMACAddress->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x00188b00
// SYMBOL: _ZN10Ui_Scanner7setupUiEP7QDialog
void Ui_Scanner::setupUi(QDialog *Scanner) {
    if (Scanner->objectName().isEmpty())
        Scanner->setObjectName(QString::fromUtf8("Scanner"));
    Scanner->resize(800, 480);
    Scanner->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,10);"));
    widget = new QWidget(Scanner);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(110, 40, 581, 371));
    widget->setStyleSheet(QString::fromUtf8("background-color:#303030;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(171, 86, 206, 61));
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
    label->setPalette(palette);
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    label->setFont(font);
    label->setStyleSheet(QString::fromUtf8("font:24px;\nborder:0px ;\nborder-radius:0px;\ncolor:#FFFFFF;"));
    label->setAlignment(Qt::AlignCenter);
    tip = new QLabel(widget);
    tip->setObjectName(QString::fromUtf8("tip"));
    tip->setGeometry(QRect(116, 220, 331, 41));
    QPalette palette1;
    QBrush brush2(QColor(0, 0, 255, 255));
    brush2.setStyle(Qt::SolidPattern);
    palette1.setBrush(QPalette::Active, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Active, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    tip->setPalette(palette1);
    tip->setFont(font);
    tip->setStyleSheet(QString::fromUtf8("font:24px;\nborder:0px ;\nborder-radius:0px;\ncolor:blue;"));
    tip->setAlignment(Qt::AlignCenter);
    clear = new QToolButton(widget);
    clear->setObjectName(QString::fromUtf8("clear"));
    clear->setGeometry(QRect(422, 85, 61, 61));
    clear->setFont(font);
    clear->setStyleSheet(QString::fromUtf8("font:48px;\nborder:0px ;\nborder-radius:0px;\ncolor:#FFFFFF;"));
    ok = new QToolButton(widget);
    ok->setObjectName(QString::fromUtf8("ok"));
    ok->setGeometry(QRect(190, 280, 180, 60));
    ok->setFont(font);
    ok->setAutoFillBackground(false);
    ok->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-color:#FFFFFF;\nfont: 24px;\ncolor: #333333;\nborder: 0px;\nborder-radius:30px;\n}\n\nQToolButton::pressed{\nbackground-color:#3993FA;\nfont: 24px;\ncolor: #333333;\nborder: 0px;\nborder-radius:30px;\n}"));
    lineEdit = new QToolButton(widget);
    lineEdit->setObjectName(QString::fromUtf8("lineEdit"));
    lineEdit->setGeometry(QRect(66, 153, 430, 60));
    lineEdit->setStyleSheet(QString::fromUtf8("border:4px solid #FFFFFF;\nbackground-color: #000000;\ncolor: #FFFFFF;\nfont: 24px;\nborder:1px solid #bfbfbf;\nborder-radius:5px;"));
    lineEdit->setCheckable(true);
    showMACAddress = new QToolButton(widget);
    showMACAddress->setObjectName(QString::fromUtf8("showMACAddress"));
    showMACAddress->setGeometry(QRect(66, 20, 430, 60));
    showMACAddress->setStyleSheet(QString::fromUtf8("border:4px solid #FFFFFF;\nbackground-color: #000000;\ncolor: #FFFFFF;\nfont: 24px;\nborder:1px solid #bfbfbf;\nborder-radius:5px;"));
    retranslateUi(Scanner);
    QMetaObject::connectSlotsByName(Scanner);
}

class Ui_SelectDialog {
public:
    QWidget *widget; // +0x0
    QToolButton *close; // +0x4
    QToolButton *confirm; // +0x8
    QLabel *label; // +0xc
    QLabel *icon; // +0x10

    void setupUi(QDialog *SelectDialog);
    inline void retranslateUi(QDialog *SelectDialog) {
        SelectDialog->setWindowTitle(QApplication::translate("SelectDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        close->setText(QApplication::translate("SelectDialog", "Cancel", 0, QApplication::UnicodeUTF8));
        confirm->setText(QApplication::translate("SelectDialog", "Ok", 0, QApplication::UnicodeUTF8));
        label->setText(QString());
        icon->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x000cfa14
// SYMBOL: _ZN15Ui_SelectDialog7setupUiEP7QDialog
void Ui_SelectDialog::setupUi(QDialog *SelectDialog) {
    if (SelectDialog->objectName().isEmpty())
        SelectDialog->setObjectName(QString::fromUtf8("SelectDialog"));
    SelectDialog->resize(800, 480);
    SelectDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(SelectDialog);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(210, 120, 380, 240));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    close = new QToolButton(widget);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(191, 180, 190, 60));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    close->setFont(font);
    close->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DF8;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton::pressed{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    confirm = new QToolButton(widget);
    confirm->setObjectName(QString::fromUtf8("confirm"));
    confirm->setGeometry(QRect(1, 180, 190, 60));
    confirm->setFont(font);
    confirm->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(9, 60, 361, 111));
    QPalette palette;
    QBrush brush(QColor(0, 0, 0, 255));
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
    label->setPalette(palette);
    label->setFont(font);
    label->setAutoFillBackground(false);
    label->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:#000000;\nfont: 22px;"));
    label->setAlignment(Qt::AlignCenter);
    label->setWordWrap(true);
    icon = new QLabel(widget);
    icon->setObjectName(QString::fromUtf8("icon"));
    icon->setGeometry(QRect(150, 10, 81, 51));
    QPalette palette1;
    QBrush brush2(QColor(255, 255, 255, 255));
    brush2.setStyle(Qt::SolidPattern);
    palette1.setBrush(QPalette::Active, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    icon->setPalette(palette1);
    icon->setFont(font);
    icon->setAutoFillBackground(false);
    icon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-repeat: no-repeat;\nbackground-position: center;"));
    icon->setAlignment(Qt::AlignCenter);
    icon->setWordWrap(true);
    retranslateUi(SelectDialog);
    QMetaObject::connectSlotsByName(SelectDialog);
}

class Ui_SelectFilament {
public:
    QWidget *onePagewidget; // +0x0
    QToolButton *btnPLA; // +0x4
    QToolButton *btnABS; // +0x8
    QToolButton *btnPETG; // +0xc
    QToolButton *btnTPU; // +0x10
    QToolButton *btnPETG_CF; // +0x14
    QToolButton *btnPLA_CF; // +0x18
    QToolButton *defineType; // +0x1c
    QToolButton *btnPC; // +0x20
    QToolButton *btnPA; // +0x24
    QToolButton *toolButton; // +0x28

    void setupUi(QDialog *SelectFilament);
    inline void retranslateUi(QDialog *SelectFilament) {
        SelectFilament->setWindowTitle(QApplication::translate("SelectFilament", "Dialog", 0, QApplication::UnicodeUTF8));
        btnPLA->setText(QApplication::translate("SelectFilament", "PLA", 0, QApplication::UnicodeUTF8));
        btnABS->setText(QApplication::translate("SelectFilament", "ABS", 0, QApplication::UnicodeUTF8));
        btnPETG->setText(QApplication::translate("SelectFilament", "PETG", 0, QApplication::UnicodeUTF8));
        btnTPU->setText(QApplication::translate("SelectFilament", "TPU", 0, QApplication::UnicodeUTF8));
        btnPETG_CF->setText(QApplication::translate("SelectFilament", "PETG-CF", 0, QApplication::UnicodeUTF8));
        btnPLA_CF->setText(QApplication::translate("SelectFilament", "PLA-CF", 0, QApplication::UnicodeUTF8));
        defineType->setText(QApplication::translate("SelectFilament", "Custom", 0, QApplication::UnicodeUTF8));
        btnPC->setText(QApplication::translate("SelectFilament", "PC", 0, QApplication::UnicodeUTF8));
        btnPA->setText(QApplication::translate("SelectFilament", "PA", 0, QApplication::UnicodeUTF8));
        toolButton->setText(QApplication::translate("SelectFilament", "...", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x00119af8
// SYMBOL: _ZN17Ui_SelectFilament7setupUiEP7QDialog
void Ui_SelectFilament::setupUi(QDialog *SelectFilament) {
    if (SelectFilament->objectName().isEmpty())
        SelectFilament->setObjectName(QString::fromUtf8("SelectFilament"));
    SelectFilament->resize(800, 480);
    SelectFilament->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    onePagewidget = new QWidget(SelectFilament);
    onePagewidget->setObjectName(QString::fromUtf8("onePagewidget"));
    onePagewidget->setGeometry(QRect(100, 100, 600, 241));
    onePagewidget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    btnPLA = new QToolButton(onePagewidget);
    btnPLA->setObjectName(QString::fromUtf8("btnPLA"));
    btnPLA->setGeometry(QRect(30, 20, 160, 60));
    btnPLA->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#343434;\nborder: 0px;\n}"));
    btnPLA->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnABS = new QToolButton(onePagewidget);
    btnABS->setObjectName(QString::fromUtf8("btnABS"));
    btnABS->setGeometry(QRect(410, 20, 160, 60));
    btnABS->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#343434;\nborder: 0px;\n}"));
    btnABS->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnPETG = new QToolButton(onePagewidget);
    btnPETG->setObjectName(QString::fromUtf8("btnPETG"));
    btnPETG->setGeometry(QRect(30, 90, 160, 60));
    btnPETG->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#343434;\nborder: 0px;\n}"));
    btnPETG->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnTPU = new QToolButton(onePagewidget);
    btnTPU->setObjectName(QString::fromUtf8("btnTPU"));
    btnTPU->setGeometry(QRect(410, 90, 160, 60));
    btnTPU->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#343434;\nborder: 0px;\n}"));
    btnTPU->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnPETG_CF = new QToolButton(onePagewidget);
    btnPETG_CF->setObjectName(QString::fromUtf8("btnPETG_CF"));
    btnPETG_CF->setGeometry(QRect(220, 90, 160, 60));
    btnPETG_CF->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#343434;\nborder: 0px;\n}"));
    btnPETG_CF->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnPLA_CF = new QToolButton(onePagewidget);
    btnPLA_CF->setObjectName(QString::fromUtf8("btnPLA_CF"));
    btnPLA_CF->setGeometry(QRect(220, 20, 160, 60));
    btnPLA_CF->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#343434;\nborder: 0px;\n}"));
    btnPLA_CF->setToolButtonStyle(Qt::ToolButtonTextOnly);
    defineType = new QToolButton(onePagewidget);
    defineType->setObjectName(QString::fromUtf8("defineType"));
    defineType->setGeometry(QRect(410, 160, 160, 60));
    defineType->setLayoutDirection(Qt::LeftToRight);
    defineType->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#343434;\nborder: 0px;\n}"));
    defineType->setIconSize(QSize(60, 52));
    defineType->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnPC = new QToolButton(onePagewidget);
    btnPC->setObjectName(QString::fromUtf8("btnPC"));
    btnPC->setGeometry(QRect(30, 160, 160, 60));
    btnPC->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#343434;\nborder: 0px;\n}"));
    btnPC->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnPA = new QToolButton(onePagewidget);
    btnPA->setObjectName(QString::fromUtf8("btnPA"));
    btnPA->setGeometry(QRect(220, 160, 160, 60));
    btnPA->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#343434;\nborder: 0px;\n}"));
    btnPA->setToolButtonStyle(Qt::ToolButtonTextOnly);
    toolButton = new QToolButton(SelectFilament);
    toolButton->setObjectName(QString::fromUtf8("toolButton"));
    toolButton->setGeometry(QRect(0, 0, 800, 480));
    toolButton->setStyleSheet(QString::fromUtf8("background:transparent;\nborder-style: flat;\nbackground-color: rgba(0, 0, 0,10);"));
    toolButton->raise();
    onePagewidget->raise();
    retranslateUi(SelectFilament);
    QMetaObject::connectSlotsByName(SelectFilament);
}

class Ui_SetFanDialog {
public:
    QWidget *onePagewidget; // +0x0
    QLabel *labelChamberFan; // +0x4
    QLabel *chamberFan; // +0x8
    QToolButton *chamberInc; // +0xc
    QLabel *clearFan; // +0x10
    QToolButton *clearFanSwitch; // +0x14
    QToolButton *chamberDec; // +0x18
    QToolButton *toolButton; // +0x1c

    void setupUi(QDialog *SetFanDialog);
    inline void retranslateUi(QDialog *SetFanDialog) {
        SetFanDialog->setWindowTitle(QApplication::translate("SetFanDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        labelChamberFan->setText(QApplication::translate("SetFanDialog", "0%", 0, QApplication::UnicodeUTF8));
        chamberFan->setText(QString());
        chamberInc->setText(QString());
        clearFan->setText(QString());
        clearFanSwitch->setText(QApplication::translate("SetFanDialog", "OFF", 0, QApplication::UnicodeUTF8));
        chamberDec->setText(QString());
        toolButton->setText(QApplication::translate("SetFanDialog", "...", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x0019ac20
// SYMBOL: _ZN15Ui_SetFanDialog7setupUiEP7QDialog
void Ui_SetFanDialog::setupUi(QDialog *SetFanDialog) {
    if (SetFanDialog->objectName().isEmpty())
        SetFanDialog->setObjectName(QString::fromUtf8("SetFanDialog"));
    SetFanDialog->resize(800, 480);
    SetFanDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    onePagewidget = new QWidget(SetFanDialog);
    onePagewidget->setObjectName(QString::fromUtf8("onePagewidget"));
    onePagewidget->setGeometry(QRect(70, 40, 651, 361));
    onePagewidget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    labelChamberFan = new QLabel(onePagewidget);
    labelChamberFan->setObjectName(QString::fromUtf8("labelChamberFan"));
    labelChamberFan->setGeometry(QRect(250, 50, 150, 60));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    labelChamberFan->setFont(font);
    labelChamberFan->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 22px;\nborder:0px;"));
    labelChamberFan->setAlignment(Qt::AlignCenter);
    chamberFan = new QLabel(onePagewidget);
    chamberFan->setObjectName(QString::fromUtf8("chamberFan"));
    chamberFan->setGeometry(QRect(116, 50, 80, 60));
    chamberFan->setFont(font);
    chamberFan->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/build/chamberFan.png);\nborder:0px;"));
    chamberInc = new QToolButton(onePagewidget);
    chamberInc->setObjectName(QString::fromUtf8("chamberInc"));
    chamberInc->setGeometry(QRect(390, 50, 60, 60));
    chamberInc->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/dialog/add.png);\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/dialog/add_c.png);\n}"));
    clearFan = new QLabel(onePagewidget);
    clearFan->setObjectName(QString::fromUtf8("clearFan"));
    clearFan->setGeometry(QRect(116, 130, 80, 60));
    clearFan->setFont(font);
    clearFan->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/build/clearFan.png);\nborder:0px;"));
    clearFanSwitch = new QToolButton(onePagewidget);
    clearFanSwitch->setObjectName(QString::fromUtf8("clearFanSwitch"));
    clearFanSwitch->setGeometry(QRect(166, 130, 141, 60));
    clearFanSwitch->setStyleSheet(QString::fromUtf8("QPushButton{\nborder:0px;\nborder-radius:0px;\nfont:24px;\ntext-align:left;\ncolor:#FFFFFF;\n}\nQPushButton:focus{\n\toutline:none;\n}"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/settings/network/off.png"), QSize(), QIcon::Normal, QIcon::Off);
    clearFanSwitch->setIcon(icon);
    clearFanSwitch->setIconSize(QSize(120, 64));
    chamberDec = new QToolButton(onePagewidget);
    chamberDec->setObjectName(QString::fromUtf8("chamberDec"));
    chamberDec->setGeometry(QRect(190, 50, 60, 60));
    chamberDec->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/dialog/reduce.png);\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/dialog/reduce_c.png);\n}"));
    toolButton = new QToolButton(SetFanDialog);
    toolButton->setObjectName(QString::fromUtf8("toolButton"));
    toolButton->setGeometry(QRect(0, 0, 800, 480));
    toolButton->setStyleSheet(QString::fromUtf8("background:transparent;\nborder-style: flat;\nbackground-color: rgba(0, 0, 0,10);"));
    toolButton->raise();
    onePagewidget->raise();
    retranslateUi(SetFanDialog);
    QMetaObject::connectSlotsByName(SetFanDialog);
}

class Ui_SetParameter {
public:
    QWidget *widget; // +0x0
    QLabel *title; // +0x4
    QToolButton *cancel; // +0x8
    QToolButton *ok; // +0xc
    QLabel *label; // +0x10
    QToolButton *decrease; // +0x14
    QToolButton *increase; // +0x18
    QLabel *value; // +0x1c

    void setupUi(QDialog *SetParameter);
    inline void retranslateUi(QDialog *SetParameter) {
        SetParameter->setWindowTitle(QApplication::translate("SetParameter", "Dialog", 0, QApplication::UnicodeUTF8));
        title->setText(QString());
        cancel->setText(QApplication::translate("SetParameter", "Cancel", 0, QApplication::UnicodeUTF8));
        ok->setText(QApplication::translate("SetParameter", "Start", 0, QApplication::UnicodeUTF8));
        label->setText(QApplication::translate("SetParameter", "Print speed", 0, QApplication::UnicodeUTF8));
        decrease->setText(QString());
        increase->setText(QString());
        value->setText(QApplication::translate("SetParameter", "100", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x001288b0
// SYMBOL: _ZN15Ui_SetParameter7setupUiEP7QDialog
void Ui_SetParameter::setupUi(QDialog *SetParameter) {
    if (SetParameter->objectName().isEmpty())
        SetParameter->setObjectName(QString::fromUtf8("SetParameter"));
    SetParameter->resize(800, 480);
    SetParameter->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(SetParameter);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(150, 70, 500, 300));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    title = new QLabel(widget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(11, 2, 0, 0));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    title->setFont(font);
    title->setAutoFillBackground(false);
    title->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:rgb(0,0,0);font: 14px;"));
    title->setAlignment(Qt::AlignCenter);
    cancel = new QToolButton(widget);
    cancel->setObjectName(QString::fromUtf8("cancel"));
    cancel->setGeometry(QRect(250, 220, 250, 79));
    cancel->setFont(font);
    cancel->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\n"));
    ok = new QToolButton(widget);
    ok->setObjectName(QString::fromUtf8("ok"));
    ok->setGeometry(QRect(0, 220, 250, 79));
    ok->setFont(font);
    ok->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:1px solid #EEEEEE;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:1px solid #EEEEEE;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\n\n"));
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(8, 20, 481, 61));
    QPalette palette;
    QBrush brush(QColor(0, 0, 0, 255));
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
    label->setPalette(palette);
    label->setFont(font);
    label->setAutoFillBackground(false);
    label->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:#000000;\nfont: 22px;"));
    label->setAlignment(Qt::AlignCenter);
    decrease = new QToolButton(widget);
    decrease->setObjectName(QString::fromUtf8("decrease"));
    decrease->setGeometry(QRect(95, 110, 60, 60));
    decrease->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/dialog/reduce.png);\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/dialog/reduce_c.png);\n}"));
    increase = new QToolButton(widget);
    increase->setObjectName(QString::fromUtf8("increase"));
    increase->setGeometry(QRect(355, 110, 60, 60));
    increase->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/dialog/add.png);\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/dialog/add_c.png);\n}"));
    value = new QLabel(widget);
    value->setObjectName(QString::fromUtf8("value"));
    value->setGeometry(QRect(170, 117, 150, 50));
    value->setStyleSheet(QString::fromUtf8("font:30px;\ncolor:#000000;"));
    value->setAlignment(Qt::AlignCenter);
    ok->raise();
    title->raise();
    cancel->raise();
    label->raise();
    decrease->raise();
    value->raise();
    increase->raise();
    retranslateUi(SetParameter);
    QMetaObject::connectSlotsByName(SetParameter);
}

class Ui_SetTempDialog {
public:
    QWidget *widget; // +0x0
    QLabel *title; // +0x4
    QToolButton *cancel; // +0x8
    QToolButton *ok; // +0xc
    QLabel *label; // +0x10
    QToolButton *decrease; // +0x14
    QToolButton *increase; // +0x18
    QLabel *temp; // +0x1c
    QToolButton *stop; // +0x20
    QWidget *widgetNumber; // +0x24
    QToolButton *number1; // +0x28
    QToolButton *number2; // +0x2c
    QToolButton *number3; // +0x30
    QToolButton *number6; // +0x34
    QToolButton *number4; // +0x38
    QToolButton *number5; // +0x3c
    QToolButton *number9; // +0x40
    QToolButton *number7; // +0x44
    QToolButton *number8; // +0x48
    QToolButton *number0; // +0x4c
    QToolButton *numberDelete; // +0x50
    QToolButton *numberClear; // +0x54

    void setupUi(QDialog *SetTempDialog);
    void retranslateUi(QDialog *SetTempDialog);
};

// ADDRESS: FIRMWAREEXE 0x00117d34
// SYMBOL: _ZN16Ui_SetTempDialog13retranslateUiEP7QDialog
void Ui_SetTempDialog::retranslateUi(QDialog *SetTempDialog) {
    SetTempDialog->setWindowTitle(QApplication::translate("SetTempDialog", "Dialog", 0, QApplication::UnicodeUTF8));
    title->setText(QString());
    cancel->setText(QApplication::translate("SetTempDialog", "Cancel", 0, QApplication::UnicodeUTF8));
    ok->setText(QApplication::translate("SetTempDialog", "Ok", 0, QApplication::UnicodeUTF8));
    label->setText(QApplication::translate("SetTempDialog", "Extruder L temperature", 0, QApplication::UnicodeUTF8));
    decrease->setText(QString());
    increase->setText(QString());
    temp->setText(QApplication::translate("SetTempDialog", "220", 0, QApplication::UnicodeUTF8));
    stop->setText(QApplication::translate("SetTempDialog", "Stop", 0, QApplication::UnicodeUTF8));
    number1->setText(QApplication::translate("SetTempDialog", "1", 0, QApplication::UnicodeUTF8));
    number2->setText(QApplication::translate("SetTempDialog", "2", 0, QApplication::UnicodeUTF8));
    number3->setText(QApplication::translate("SetTempDialog", "3", 0, QApplication::UnicodeUTF8));
    number6->setText(QApplication::translate("SetTempDialog", "6", 0, QApplication::UnicodeUTF8));
    number4->setText(QApplication::translate("SetTempDialog", "4", 0, QApplication::UnicodeUTF8));
    number5->setText(QApplication::translate("SetTempDialog", "5", 0, QApplication::UnicodeUTF8));
    number9->setText(QApplication::translate("SetTempDialog", "9", 0, QApplication::UnicodeUTF8));
    number7->setText(QApplication::translate("SetTempDialog", "7", 0, QApplication::UnicodeUTF8));
    number8->setText(QApplication::translate("SetTempDialog", "8", 0, QApplication::UnicodeUTF8));
    number0->setText(QApplication::translate("SetTempDialog", "0", 0, QApplication::UnicodeUTF8));
    numberDelete->setText(QString());
    numberClear->setText(QString());
}

// ADDRESS: FIRMWAREEXE 0x001182b0
// SYMBOL: _ZN16Ui_SetTempDialog7setupUiEP7QDialog
void Ui_SetTempDialog::setupUi(QDialog *SetTempDialog) {
    if (SetTempDialog->objectName().isEmpty())
        SetTempDialog->setObjectName(QString::fromUtf8("SetTempDialog"));
    SetTempDialog->resize(800, 480);
    SetTempDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(SetTempDialog);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(105, 20, 590, 420));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    title = new QLabel(widget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(11, 2, 0, 0));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    title->setFont(font);
    title->setAutoFillBackground(false);
    title->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:rgb(0,0,0);font: 14px;"));
    title->setAlignment(Qt::AlignCenter);
    cancel = new QToolButton(widget);
    cancel->setObjectName(QString::fromUtf8("cancel"));
    cancel->setGeometry(QRect(295, 340, 295, 79));
    cancel->setFont(font);
    cancel->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\n"));
    ok = new QToolButton(widget);
    ok->setObjectName(QString::fromUtf8("ok"));
    ok->setGeometry(QRect(0, 340, 295, 79));
    ok->setFont(font);
    ok->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:1px solid #EEEEEE;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\n"));
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(38, 10, 501, 51));
    QPalette palette;
    QBrush brush(QColor(0, 0, 0, 255));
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
    label->setPalette(palette);
    label->setFont(font);
    label->setAutoFillBackground(false);
    label->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:#000000;\nfont: 22px;"));
    label->setAlignment(Qt::AlignCenter);
    decrease = new QToolButton(widget);
    decrease->setObjectName(QString::fromUtf8("decrease"));
    decrease->setGeometry(QRect(138, 63, 60, 60));
    decrease->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/dialog/reduce.png);\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/dialog/reduce_c.png);\n}"));
    increase = new QToolButton(widget);
    increase->setObjectName(QString::fromUtf8("increase"));
    increase->setGeometry(QRect(398, 63, 60, 60));
    increase->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/dialog/add.png);\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/dialog/add_c.png);\n}"));
    temp = new QLabel(widget);
    temp->setObjectName(QString::fromUtf8("temp"));
    temp->setGeometry(QRect(213, 70, 150, 50));
    temp->setStyleSheet(QString::fromUtf8("font:30px;\ncolor:#000000;"));
    temp->setAlignment(Qt::AlignCenter);
    stop = new QToolButton(widget);
    stop->setObjectName(QString::fromUtf8("stop"));
    stop->setGeometry(QRect(190, 430, 211, 79));
    stop->setFont(font);
    stop->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:1px solid #EEEEEE;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:1px solid #EEEEEE;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    widgetNumber = new QWidget(widget);
    widgetNumber->setObjectName(QString::fromUtf8("widgetNumber"));
    widgetNumber->setGeometry(QRect(38, 132, 481, 201));
    widgetNumber->setStyleSheet(QString::fromUtf8("background-color: #FFFFFF;border:0px;"));
    number1 = new QToolButton(widgetNumber);
    number1->setObjectName(QString::fromUtf8("number1"));
    number1->setGeometry(QRect(50, 1, 100, 60));
    number1->setMinimumSize(QSize(0, 0));
    number1->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    number2 = new QToolButton(widgetNumber);
    number2->setObjectName(QString::fromUtf8("number2"));
    number2->setGeometry(QRect(155, 1, 100, 60));
    number2->setMinimumSize(QSize(0, 0));
    number2->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    number3 = new QToolButton(widgetNumber);
    number3->setObjectName(QString::fromUtf8("number3"));
    number3->setGeometry(QRect(261, 1, 100, 60));
    number3->setMinimumSize(QSize(0, 0));
    number3->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    number6 = new QToolButton(widgetNumber);
    number6->setObjectName(QString::fromUtf8("number6"));
    number6->setGeometry(QRect(155, 65, 100, 60));
    number6->setMinimumSize(QSize(0, 0));
    number6->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    number4 = new QToolButton(widgetNumber);
    number4->setObjectName(QString::fromUtf8("number4"));
    number4->setGeometry(QRect(368, 2, 100, 60));
    number4->setMinimumSize(QSize(0, 0));
    number4->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    number5 = new QToolButton(widgetNumber);
    number5->setObjectName(QString::fromUtf8("number5"));
    number5->setGeometry(QRect(50, 65, 100, 60));
    number5->setMinimumSize(QSize(0, 0));
    number5->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    number9 = new QToolButton(widgetNumber);
    number9->setObjectName(QString::fromUtf8("number9"));
    number9->setGeometry(QRect(260, 129, 100, 60));
    number9->setMinimumSize(QSize(0, 0));
    number9->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    number7 = new QToolButton(widgetNumber);
    number7->setObjectName(QString::fromUtf8("number7"));
    number7->setGeometry(QRect(261, 65, 100, 60));
    number7->setMinimumSize(QSize(0, 0));
    number7->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    number8 = new QToolButton(widgetNumber);
    number8->setObjectName(QString::fromUtf8("number8"));
    number8->setGeometry(QRect(367, 65, 100, 60));
    number8->setMinimumSize(QSize(0, 0));
    number8->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    number0 = new QToolButton(widgetNumber);
    number0->setObjectName(QString::fromUtf8("number0"));
    number0->setGeometry(QRect(154, 129, 100, 60));
    number0->setMinimumSize(QSize(0, 0));
    number0->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    numberDelete = new QToolButton(widgetNumber);
    numberDelete->setObjectName(QString::fromUtf8("numberDelete"));
    numberDelete->setGeometry(QRect(366, 130, 100, 60));
    numberDelete->setMinimumSize(QSize(0, 0));
    numberDelete->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/keyboard/kb_delete.png"), QSize(), QIcon::Normal, QIcon::Off);
    numberDelete->setIcon(icon);
    numberDelete->setIconSize(QSize(64, 64));
    numberClear = new QToolButton(widgetNumber);
    numberClear->setObjectName(QString::fromUtf8("numberClear"));
    numberClear->setGeometry(QRect(50, 129, 100, 60));
    numberClear->setMinimumSize(QSize(0, 0));
    numberClear->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}"));
    QIcon icon1;
    icon1.addFile(QString::fromUtf8(":/res/icon/main/clear.png"), QSize(), QIcon::Normal, QIcon::Off);
    numberClear->setIcon(icon1);
    numberClear->setIconSize(QSize(64, 64));
    ok->raise();
    title->raise();
    cancel->raise();
    label->raise();
    decrease->raise();
    temp->raise();
    increase->raise();
    stop->raise();
    widgetNumber->raise();
    retranslateUi(SetTempDialog);
    QMetaObject::connectSlotsByName(SetTempDialog);
}

class Ui_ShowBigPicture {
public:
    QWidget *dataWidget; // +0x0
    QToolButton *back; // +0x4
    QToolButton *exportBtn; // +0x8
    QToolButton *delectBtn; // +0xc
    QLabel *thumbNails; // +0x10
    QLabel *fileName; // +0x14

    void setupUi(QDialog *ShowBigPicture);
    inline void retranslateUi(QDialog *ShowBigPicture) {
        ShowBigPicture->setWindowTitle(QApplication::translate("ShowBigPicture", "Dialog", 0, QApplication::UnicodeUTF8));
        back->setText(QApplication::translate("ShowBigPicture", "X", 0, QApplication::UnicodeUTF8));
        exportBtn->setText(QString());
        delectBtn->setText(QString());
        thumbNails->setText(QString());
        fileName->setText(QApplication::translate("ShowBigPicture", "fileName", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x00177e14
// SYMBOL: _ZN17Ui_ShowBigPicture7setupUiEP7QDialog
void Ui_ShowBigPicture::setupUi(QDialog *ShowBigPicture) {
    if (ShowBigPicture->objectName().isEmpty())
        ShowBigPicture->setObjectName(QString::fromUtf8("ShowBigPicture"));
    ShowBigPicture->resize(800, 480);
    ShowBigPicture->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    dataWidget = new QWidget(ShowBigPicture);
    dataWidget->setObjectName(QString::fromUtf8("dataWidget"));
    dataWidget->setGeometry(QRect(100, 50, 600, 350));
    dataWidget->setStyleSheet(QString::fromUtf8("background-color:#6C6C6C;\nborder:0px;\nborder-radius:15px;"));
    back = new QToolButton(dataWidget);
    back->setObjectName(QString::fromUtf8("back"));
    back->setGeometry(QRect(510, 3, 81, 61));
    back->setStyleSheet(QString::fromUtf8("font:40px;\ncolor:#FFFFFF\n"));
    exportBtn = new QToolButton(dataWidget);
    exportBtn->setObjectName(QString::fromUtf8("exportBtn"));
    exportBtn->setGeometry(QRect(390, 265, 61, 71));
    exportBtn->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/copy.png);\n}\nQToolButton:pressed{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/copy_c.png);\n}\nQToolButton:released{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/copy.png);\n}"));
    delectBtn = new QToolButton(dataWidget);
    delectBtn->setObjectName(QString::fromUtf8("delectBtn"));
    delectBtn->setGeometry(QRect(480, 265, 71, 71));
    delectBtn->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/delete.png);\n}\nQToolButton:pressed{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/delete_c.png);\n}\nQToolButton:released{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/delete.png);\n}"));
    thumbNails = new QLabel(dataWidget);
    thumbNails->setObjectName(QString::fromUtf8("thumbNails"));
    thumbNails->setGeometry(QRect(20, 64, 360, 270));
    thumbNails->setStyleSheet(QString::fromUtf8("background-color:#6C6C6C;\n"));
    fileName = new QLabel(dataWidget);
    fileName->setObjectName(QString::fromUtf8("fileName"));
    fileName->setGeometry(QRect(20, 11, 361, 41));
    QPalette palette;
    QBrush brush(QColor(255, 255, 255, 255));
    brush.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
    QBrush brush1(QColor(108, 108, 108, 255));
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
    fileName->setPalette(palette);
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    fileName->setFont(font);
    fileName->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 22px;"));
    retranslateUi(ShowBigPicture);
    QMetaObject::connectSlotsByName(ShowBigPicture);
}

class Ui_ShowFirmwareLogs {
public:
    QWidget *widget; // +0x0
    QLabel *title; // +0x4
    QToolButton *back; // +0x8
    QLabel *label; // +0xc
    QLabel *records; // +0x10
    QTextEdit *description; // +0x14
    QLabel *title_3; // +0x18

    void setupUi(QDialog *ShowFirmwareLogs);
    inline void retranslateUi(QDialog *ShowFirmwareLogs) {
        ShowFirmwareLogs->setWindowTitle(QApplication::translate("ShowFirmwareLogs", "Dialog", 0, QApplication::UnicodeUTF8));
        title->setText(QString());
        back->setText(QApplication::translate("ShowFirmwareLogs", "Close", 0, QApplication::UnicodeUTF8));
        label->setText(QString());
        records->setText(QApplication::translate("ShowFirmwareLogs", "Update records:", 0, QApplication::UnicodeUTF8));
        description->setHtml(QApplication::translate("ShowFirmwareLogs", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\np, li { white-space: pre-wrap; }\n</style></head><body style=\" font-family:'Ubuntu'; font-size:20px; font-weight:400; font-style:normal;\">\n<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px; font-size:11pt;\"><br /></p></body></html>", 0, QApplication::UnicodeUTF8));
        title_3->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x001851c0
// SYMBOL: _ZN19Ui_ShowFirmwareLogs7setupUiEP7QDialog
void Ui_ShowFirmwareLogs::setupUi(QDialog *ShowFirmwareLogs) {
    if (ShowFirmwareLogs->objectName().isEmpty())
        ShowFirmwareLogs->setObjectName(QString::fromUtf8("ShowFirmwareLogs"));
    ShowFirmwareLogs->resize(800, 480);
    ShowFirmwareLogs->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(ShowFirmwareLogs);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(105, 30, 580, 380));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    title = new QLabel(widget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(11, 2, 0, 0));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    title->setFont(font);
    title->setAutoFillBackground(false);
    title->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:rgb(0,0,0);font: 14px;"));
    title->setAlignment(Qt::AlignCenter);
    back = new QToolButton(widget);
    back->setObjectName(QString::fromUtf8("back"));
    back->setGeometry(QRect(-1, 309, 581, 71));
    back->setFont(font);
    back->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DF8;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:10px;\nborder-bottom-right-radius:10px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\n\nQToolButton::pressed{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:10px;\nborder-bottom-right-radius:10px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(470, 10, 71, 51));
    QPalette palette;
    QBrush brush(QColor(0, 0, 0, 255));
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
    label->setPalette(palette);
    label->setFont(font);
    label->setAutoFillBackground(false);
    label->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:rgb(0,0,0);\nfont: 24px;"));
    label->setAlignment(Qt::AlignCenter);
    records = new QLabel(widget);
    records->setObjectName(QString::fromUtf8("records"));
    records->setGeometry(QRect(10, 10, 561, 41));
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
    records->setPalette(palette1);
    records->setFont(font);
    records->setAutoFillBackground(false);
    records->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:#000000;\nfont: 24px;"));
    records->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    description = new QTextEdit(widget);
    description->setObjectName(QString::fromUtf8("description"));
    description->setGeometry(QRect(10, 80, 551, 211));
    description->setStyleSheet(QString::fromUtf8("QTextEdit{font:20px;}\nQScrollBar:vertical { width: 35px; }"));
    title_3 = new QLabel(widget);
    title_3->setObjectName(QString::fromUtf8("title_3"));
    title_3->setGeometry(QRect(0, 60, 780, 2));
    QPalette palette2;
    QBrush brush2(QColor(255, 255, 255, 255));
    brush2.setStyle(Qt::SolidPattern);
    palette2.setBrush(QPalette::Active, QPalette::WindowText, brush2);
    palette2.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette2.setBrush(QPalette::Active, QPalette::Text, brush2);
    palette2.setBrush(QPalette::Active, QPalette::ButtonText, brush2);
    palette2.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette2.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::WindowText, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::Text, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::ButtonText, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::WindowText, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::Text, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::ButtonText, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    title_3->setPalette(palette2);
    title_3->setFont(font);
    title_3->setStyleSheet(QString::fromUtf8("border: 1px solid #D6D6D6;"));
    retranslateUi(ShowFirmwareLogs);
    QMetaObject::connectSlotsByName(ShowFirmwareLogs);
}

class Ui_TestQrencode {
public:
    QWidget *widget; // +0x0
    QLabel *labelQrencode; // +0x4

    void setupUi(QDialog *TestQrencode);
    inline void retranslateUi(QDialog *TestQrencode) {
        TestQrencode->setWindowTitle(QApplication::translate("TestQrencode", "Dialog", 0, QApplication::UnicodeUTF8));
        labelQrencode->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x00234ea0
// SYMBOL: _ZN15Ui_TestQrencode7setupUiEP7QDialog
void Ui_TestQrencode::setupUi(QDialog *TestQrencode) {
    if (TestQrencode->objectName().isEmpty())
        TestQrencode->setObjectName(QString::fromUtf8("TestQrencode"));
    TestQrencode->resize(800, 480);
    TestQrencode->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(TestQrencode);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(150, 50, 500, 381));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    labelQrencode = new QLabel(widget);
    labelQrencode->setObjectName(QString::fromUtf8("labelQrencode"));
    labelQrencode->setGeometry(QRect(120, 50, 250, 250));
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
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    labelQrencode->setFont(font);
    labelQrencode->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\nfont: 24px;\ncolor:#FFFFFF;"));
    retranslateUi(TestQrencode);
    QMetaObject::connectSlotsByName(TestQrencode);
}

class Ui_UpdateFirmwareDialog {
public:
    QWidget *widget; // +0x0
    QLabel *title; // +0x4
    QToolButton *cancel; // +0x8
    QToolButton *ok; // +0xc
    QLabel *label; // +0x10
    QLabel *records; // +0x14
    QTextEdit *description; // +0x18
    QLabel *title_3; // +0x1c
    QToolButton *forceUpgrade; // +0x20

    void setupUi(QDialog *UpdateFirmwareDialog);
    inline void retranslateUi(QDialog *UpdateFirmwareDialog) {
        UpdateFirmwareDialog->setWindowTitle(QApplication::translate("UpdateFirmwareDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        title->setText(QString());
        cancel->setText(QApplication::translate("UpdateFirmwareDialog", "No", 0, QApplication::UnicodeUTF8));
        ok->setText(QApplication::translate("UpdateFirmwareDialog", "Yes", 0, QApplication::UnicodeUTF8));
        label->setText(QString());
        records->setText(QApplication::translate("UpdateFirmwareDialog", "Update records:", 0, QApplication::UnicodeUTF8));
        description->setHtml(QApplication::translate("UpdateFirmwareDialog", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\np, li { white-space: pre-wrap; }\n</style></head><body style=\" font-family:'Sans Serif'; font-size:20px; font-weight:400; font-style:normal;\">\n<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px; font-family:'Ubuntu'; font-size:11pt;\"><br /></p></body></html>", 0, QApplication::UnicodeUTF8));
        title_3->setText(QString());
        forceUpgrade->setText(QApplication::translate("UpdateFirmwareDialog", "Yes", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x00180b0c
// SYMBOL: _ZN23Ui_UpdateFirmwareDialog7setupUiEP7QDialog
void Ui_UpdateFirmwareDialog::setupUi(QDialog *UpdateFirmwareDialog) {
    if (UpdateFirmwareDialog->objectName().isEmpty())
        UpdateFirmwareDialog->setObjectName(QString::fromUtf8("UpdateFirmwareDialog"));
    UpdateFirmwareDialog->resize(800, 480);
    UpdateFirmwareDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(UpdateFirmwareDialog);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(105, 30, 580, 380));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    title = new QLabel(widget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(11, 2, 0, 0));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    title->setFont(font);
    title->setAutoFillBackground(false);
    title->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:rgb(0,0,0);font: 14px;"));
    title->setAlignment(Qt::AlignCenter);
    cancel = new QToolButton(widget);
    cancel->setObjectName(QString::fromUtf8("cancel"));
    cancel->setGeometry(QRect(290, 316, 290, 61));
    cancel->setFont(font);
    cancel->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DF8;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:10px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\n\nQToolButton::pressed{\ncolor: #328DF8;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:10px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    ok = new QToolButton(widget);
    ok->setObjectName(QString::fromUtf8("ok"));
    ok->setGeometry(QRect(0, 316, 290, 61));
    ok->setFont(font);
    ok->setStyleSheet(QString::fromUtf8("QToolButton{color: #328DF8;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:10px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\n\nQToolButton::pressed{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:10px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(568, 10, 71, 51));
    QPalette palette;
    QBrush brush(QColor(0, 0, 0, 255));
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
    label->setPalette(palette);
    label->setFont(font);
    label->setAutoFillBackground(false);
    label->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:rgb(0,0,0);\nfont: 24px;"));
    label->setAlignment(Qt::AlignCenter);
    records = new QLabel(widget);
    records->setObjectName(QString::fromUtf8("records"));
    records->setGeometry(QRect(10, 10, 511, 41));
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
    records->setPalette(palette1);
    records->setFont(font);
    records->setAutoFillBackground(false);
    records->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:#000000;\nfont: 24px;"));
    records->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    description = new QTextEdit(widget);
    description->setObjectName(QString::fromUtf8("description"));
    description->setGeometry(QRect(10, 80, 561, 221));
    description->setStyleSheet(QString::fromUtf8("QTextEdit{font:20px;color:#000000}\nQScrollBar:vertical { width: 35px; }"));
    title_3 = new QLabel(widget);
    title_3->setObjectName(QString::fromUtf8("title_3"));
    title_3->setGeometry(QRect(0, 60, 780, 2));
    QPalette palette2;
    QBrush brush2(QColor(255, 255, 255, 255));
    brush2.setStyle(Qt::SolidPattern);
    palette2.setBrush(QPalette::Active, QPalette::WindowText, brush2);
    palette2.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette2.setBrush(QPalette::Active, QPalette::Text, brush2);
    palette2.setBrush(QPalette::Active, QPalette::ButtonText, brush2);
    palette2.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette2.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::WindowText, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::Text, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::ButtonText, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::WindowText, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::Text, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::ButtonText, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    title_3->setPalette(palette2);
    title_3->setFont(font);
    title_3->setStyleSheet(QString::fromUtf8("border: 1px solid #D6D6D6;"));
    forceUpgrade = new QToolButton(widget);
    forceUpgrade->setObjectName(QString::fromUtf8("forceUpgrade"));
    forceUpgrade->setGeometry(QRect(0, 316, 580, 61));
    forceUpgrade->setFont(font);
    forceUpgrade->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor: #328DFB;\nfont: 24px;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nbackground-color:#E5E5E5;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    title->raise();
    label->raise();
    records->raise();
    description->raise();
    title_3->raise();
    forceUpgrade->raise();
    ok->raise();
    cancel->raise();
    retranslateUi(UpdateFirmwareDialog);
    QMetaObject::connectSlotsByName(UpdateFirmwareDialog);
}

class Ui_WaitTempArrive {
public:
    QWidget *widget; // +0x0
    QLabel *title; // +0x4
    QToolButton *close; // +0x8
    QLabel *label; // +0xc

    void setupUi(QDialog *WaitTempArrive);
    inline void retranslateUi(QDialog *WaitTempArrive) {
        WaitTempArrive->setWindowTitle(QApplication::translate("WaitTempArrive", "Dialog", 0, QApplication::UnicodeUTF8));
        title->setText(QString());
        close->setText(QApplication::translate("WaitTempArrive", "Cancel", 0, QApplication::UnicodeUTF8));
        label->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x0017fe68
// SYMBOL: _ZN17Ui_WaitTempArrive7setupUiEP7QDialog
void Ui_WaitTempArrive::setupUi(QDialog *WaitTempArrive) {
    if (WaitTempArrive->objectName().isEmpty())
        WaitTempArrive->setObjectName(QString::fromUtf8("WaitTempArrive"));
    WaitTempArrive->resize(800, 480);
    WaitTempArrive->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(WaitTempArrive);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(150, 70, 500, 300));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    title = new QLabel(widget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(11, 2, 0, 0));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    title->setFont(font);
    title->setAutoFillBackground(false);
    title->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:rgb(0,0,0);font: 14px;"));
    title->setAlignment(Qt::AlignCenter);
    title->setWordWrap(true);
    close = new QToolButton(widget);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(1, 210, 501, 91));
    close->setFont(font);
    close->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(8, 30, 481, 161));
    QPalette palette;
    QBrush brush(QColor(0, 0, 0, 255));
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
    label->setPalette(palette);
    label->setFont(font);
    label->setAutoFillBackground(false);
    label->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:#000000;\nfont: 22px;"));
    label->setAlignment(Qt::AlignCenter);
    label->setWordWrap(true);
    retranslateUi(WaitTempArrive);
    QMetaObject::connectSlotsByName(WaitTempArrive);
}

class Ui_WeightAdjust {
public:
    QWidget *widget; // +0x0
    QToolButton *close; // +0x4
    QLabel *label; // +0x8
    QToolButton *H1; // +0xc
    QToolButton *H2S500; // +0x10
    QToolButton *H3S200; // +0x14
    QToolButton *moveUp; // +0x18
    QToolButton *moveDown; // +0x1c
    QToolButton *Point; // +0x20
    QLabel *labelM114; // +0x24

    void setupUi(QDialog *WeightAdjust);
    inline void retranslateUi(QDialog *WeightAdjust) {
        WeightAdjust->setWindowTitle(QApplication::translate("WeightAdjust", "Dialog", 0, QApplication::UnicodeUTF8));
        close->setText(QApplication::translate("WeightAdjust", "Close", 0, QApplication::UnicodeUTF8));
        label->setText(QString());
        H1->setText(QApplication::translate("WeightAdjust", "H1", 0, QApplication::UnicodeUTF8));
        H2S500->setText(QApplication::translate("WeightAdjust", "H2-S500", 0, QApplication::UnicodeUTF8));
        H3S200->setText(QApplication::translate("WeightAdjust", "H3-S200", 0, QApplication::UnicodeUTF8));
        moveUp->setText(QApplication::translate("WeightAdjust", "move ++", 0, QApplication::UnicodeUTF8));
        moveDown->setText(QApplication::translate("WeightAdjust", "Move --", 0, QApplication::UnicodeUTF8));
        Point->setText(QApplication::translate("WeightAdjust", "H1 Point", 0, QApplication::UnicodeUTF8));
        labelM114->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x0018ab4c
// SYMBOL: _ZN15Ui_WeightAdjust7setupUiEP7QDialog
void Ui_WeightAdjust::setupUi(QDialog *WeightAdjust) {
    if (WeightAdjust->objectName().isEmpty())
        WeightAdjust->setObjectName(QString::fromUtf8("WeightAdjust"));
    WeightAdjust->resize(800, 480);
    WeightAdjust->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(WeightAdjust);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(100, 49, 611, 351));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    close = new QToolButton(widget);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(-2, 270, 611, 79));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    close->setFont(font);
    close->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\n\nQToolButton::pressed{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(38, 100, 401, 71));
    QPalette palette;
    QBrush brush(QColor(0, 0, 0, 255));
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
    label->setPalette(palette);
    label->setFont(font);
    label->setAutoFillBackground(false);
    label->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:#000000;\nfont: 22px;"));
    label->setAlignment(Qt::AlignCenter);
    H1 = new QToolButton(widget);
    H1->setObjectName(QString::fromUtf8("H1"));
    H1->setGeometry(QRect(10, 200, 140, 60));
    H1->setFont(font);
    H1->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}\nQToolButton:pressed{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#DD2A4A;\nborder-radius:10px;\nborder:0px;\n}\nQToolButton:released{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    H2S500 = new QToolButton(widget);
    H2S500->setObjectName(QString::fromUtf8("H2S500"));
    H2S500->setGeometry(QRect(160, 200, 140, 60));
    H2S500->setFont(font);
    H2S500->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}\nQToolButton:pressed{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#DD2A4A;\nborder-radius:10px;\nborder:0px;\n}\nQToolButton:released{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    H3S200 = new QToolButton(widget);
    H3S200->setObjectName(QString::fromUtf8("H3S200"));
    H3S200->setGeometry(QRect(310, 200, 140, 60));
    H3S200->setFont(font);
    H3S200->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}\nQToolButton:pressed{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#DD2A4A;\nborder-radius:10px;\nborder:0px;\n}\nQToolButton:released{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    moveUp = new QToolButton(widget);
    moveUp->setObjectName(QString::fromUtf8("moveUp"));
    moveUp->setGeometry(QRect(460, 40, 140, 61));
    moveUp->setFont(font);
    moveUp->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}\nQToolButton:pressed{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#DD2A4A;\nborder-radius:10px;\nborder:0px;\n}\nQToolButton:released{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    moveDown = new QToolButton(widget);
    moveDown->setObjectName(QString::fromUtf8("moveDown"));
    moveDown->setGeometry(QRect(460, 117, 140, 61));
    moveDown->setFont(font);
    moveDown->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}\nQToolButton:pressed{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#DD2A4A;\nborder-radius:10px;\nborder:0px;\n}\nQToolButton:released{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    Point = new QToolButton(widget);
    Point->setObjectName(QString::fromUtf8("Point"));
    Point->setGeometry(QRect(460, 200, 140, 61));
    Point->setFont(font);
    Point->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}\nQToolButton:pressed{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#DD2A4A;\nborder-radius:10px;\nborder:0px;\n}\nQToolButton:released{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    labelM114 = new QLabel(widget);
    labelM114->setObjectName(QString::fromUtf8("labelM114"));
    labelM114->setGeometry(QRect(40, 30, 401, 71));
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
    labelM114->setPalette(palette1);
    labelM114->setFont(font);
    labelM114->setAutoFillBackground(false);
    labelM114->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:#000000;\nfont: 22px;"));
    labelM114->setAlignment(Qt::AlignCenter);
    retranslateUi(WeightAdjust);
    QMetaObject::connectSlotsByName(WeightAdjust);
}

