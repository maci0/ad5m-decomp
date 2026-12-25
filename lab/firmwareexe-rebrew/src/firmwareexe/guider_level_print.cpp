#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QFrame>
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

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    void setPrinterStatus(bool b1, bool b2);
};

class Ui_GuiderLevelPrint {
public:
    QPushButton *drop;
    QLabel *title;
    QWidget *warnWidget;
    QLabel *warnRed;
    QLabel *warn;
    QToolButton *zAutoStop;
    QToolButton *zAutoAgain;
    QToolButton *back;
    QWidget *calibrateWidget;
    QLabel *remain;
    QLabel *stepTip;
    QFrame *framePrePrint;
    QLabel *step2_tip;
    QToolButton *step1;
    QToolButton *step3;
    QLabel *step3_tip;
    QToolButton *step2;
    QLabel *step1_tip;
    QLabel *line;
    QToolButton *step4;
    QLabel *step4_tip;

    void setupUi(QDialog *GuiderLevelPrint);
    void retranslateUi(QDialog *GuiderLevelPrint);
};

// ADDRESS: FIRMWAREEXE 0x00195a38
// SYMBOL: _ZN19Ui_GuiderLevelPrint13retranslateUiEP7QDialog
void Ui_GuiderLevelPrint::retranslateUi(QDialog *GuiderLevelPrint) {
    GuiderLevelPrint->setWindowTitle(QApplication::translate("GuiderLevelPrint", "Dialog", 0, QApplication::UnicodeUTF8));
    drop->setText(QApplication::translate("GuiderLevelPrint", "Skip", 0, QApplication::UnicodeUTF8));
    title->setText(QApplication::translate("GuiderLevelPrint", "Calibration ", 0, QApplication::UnicodeUTF8));
    warnRed->setText(QApplication::translate("GuiderLevelPrint", "Abnormal leveling data. Please check:\n\n1. Whether there are residues left on the nozzle;\n2. Whether the platform is clean or not;\n3. Whether the flexible plate is properly installed;\n4. Whether it is clean between the flexible plate and magnetic sheet.", 0, QApplication::UnicodeUTF8));
    warn->setText(QApplication::translate("GuiderLevelPrint", "Please click [Recalibration]. If still fails, please contact after-sales team.", 0, QApplication::UnicodeUTF8));
    zAutoStop->setText(QApplication::translate("GuiderLevelPrint", "Cancel", 0, QApplication::UnicodeUTF8));
    zAutoAgain->setText(QApplication::translate("GuiderLevelPrint", "Recalibration", 0, QApplication::UnicodeUTF8));
    back->setText(QApplication::translate("GuiderLevelPrint", "Back", 0, QApplication::UnicodeUTF8));
    remain->setText(QApplication::translate("GuiderLevelPrint", "5:00", 0, QApplication::UnicodeUTF8));
    stepTip->setText(QApplication::translate("GuiderLevelPrint", "The printer is under self-detecting and it may take several minutes", 0, QApplication::UnicodeUTF8));
    step2_tip->setText(QApplication::translate("GuiderLevelPrint", "Leveling", 0, QApplication::UnicodeUTF8));
    step1->setText(QString());
    step3->setText(QString());
    step3_tip->setText(QApplication::translate("GuiderLevelPrint", "Completed", 0, QApplication::UnicodeUTF8));
    step2->setText(QString());
    step1_tip->setText(QApplication::translate("GuiderLevelPrint", "Homing", 0, QApplication::UnicodeUTF8));
    line->setText(QString());
    step4->setText(QString());
    step4_tip->setText(QApplication::translate("GuiderLevelPrint", "Completed", 0, QApplication::UnicodeUTF8));
}

// ADDRESS: FIRMWAREEXE 0x00195f2c
// SYMBOL: _ZN19Ui_GuiderLevelPrint7setupUiEP7QDialog
void Ui_GuiderLevelPrint::setupUi(QDialog *GuiderLevelPrint) {
    if (GuiderLevelPrint->objectName().isEmpty())
        GuiderLevelPrint->setObjectName(QString::fromUtf8("GuiderLevelPrint"));
    GuiderLevelPrint->resize(800, 480);
    GuiderLevelPrint->setStyleSheet(QString::fromUtf8("background-color: #000000;"));
    drop = new QPushButton(GuiderLevelPrint);
    drop->setObjectName(QString::fromUtf8("drop"));
    drop->setGeometry(QRect(580, 10, 200, 50));
    drop->setStyleSheet(QString::fromUtf8("QPushButton{color:#3993FA;\nfont:25px;\nbackground-color:#000000;\nborder-radius:0px;\nborder:0px;\ntext-align:right;\n}\nQPushButton:focus{outline:none;}\n"));
    title = new QLabel(GuiderLevelPrint);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(20, 10, 501, 50));
    QFont font;
    font.setBold(false);
    font.setStyle(QFont::StyleNormal);
    font.setWeight(50);
    title->setFont(font);
    title->setStyleSheet(QString::fromUtf8("font:25px;\nborder:0px;\ncolor:#FFFFFF;"));
    warnWidget = new QWidget(GuiderLevelPrint);
    warnWidget->setObjectName(QString::fromUtf8("warnWidget"));
    warnWidget->setGeometry(QRect(10, 80, 761, 391));
    warnRed = new QLabel(warnWidget);
    warnRed->setObjectName(QString::fromUtf8("warnRed"));
    warnRed->setGeometry(QRect(20, 0, 741, 201));
    QPalette palette;
    QBrush brush(QColor(237, 81, 109, 255));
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
    warnRed->setPalette(palette);
    warnRed->setFont(font);
    warnRed->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\n"));
    warnRed->setAlignment(Qt::AlignLeading | Qt::AlignLeft | Qt::AlignTop);
    warn = new QLabel(warnWidget);
    warn->setObjectName(QString::fromUtf8("warn"));
    warn->setGeometry(QRect(20, 214, 741, 81));
    QPalette palette1;
    QBrush brush2(QColor(255, 255, 255, 255));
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
    warn->setPalette(palette1);
    warn->setFont(font);
    warn->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\n"));
    warn->setAlignment(Qt::AlignLeading | Qt::AlignLeft | Qt::AlignVCenter);
    zAutoStop = new QToolButton(warnWidget);
    zAutoStop->setObjectName(QString::fromUtf8("zAutoStop"));
    zAutoStop->setGeometry(QRect(425, 330, 160, 48));
    zAutoStop->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:20px;\nbackground-color:#ED516D;\nborder-radius:10px;\nborder:0px;\n}"));
    zAutoStop->setToolButtonStyle(Qt::ToolButtonIconOnly);
    zAutoAgain = new QToolButton(warnWidget);
    zAutoAgain->setObjectName(QString::fromUtf8("zAutoAgain"));
    zAutoAgain->setGeometry(QRect(590, 330, 160, 48));
    zAutoAgain->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:20px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    zAutoAgain->setToolButtonStyle(Qt::ToolButtonIconOnly);
    back = new QToolButton(warnWidget);
    back->setObjectName(QString::fromUtf8("back"));
    back->setGeometry(QRect(10, 323, 221, 68));
    back->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:25px;\nborder:none;\nbackground-color:#000000;\nborder-radius:10px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/guider/back.png"), QSize(), QIcon::Normal, QIcon::Off);
    back->setIcon(icon);
    back->setIconSize(QSize(68, 68));
    back->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    warn->raise();
    zAutoStop->raise();
    zAutoAgain->raise();
    back->raise();
    warnRed->raise();
    calibrateWidget = new QWidget(GuiderLevelPrint);
    calibrateWidget->setObjectName(QString::fromUtf8("calibrateWidget"));
    calibrateWidget->setGeometry(QRect(20, 70, 761, 321));
    remain = new QLabel(calibrateWidget);
    remain->setObjectName(QString::fromUtf8("remain"));
    remain->setGeometry(QRect(153, 80, 440, 71));
    QPalette palette2;
    palette2.setBrush(QPalette::Active, QPalette::WindowText, brush2);
    palette2.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette2.setBrush(QPalette::Active, QPalette::Text, brush2);
    palette2.setBrush(QPalette::Active, QPalette::ButtonText, brush2);
    palette2.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette2.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette2.setBrush(QPalette::Inactive, QPalette::WindowText, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette2.setBrush(QPalette::Inactive, QPalette::Text, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::ButtonText, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette2.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette2.setBrush(QPalette::Disabled, QPalette::WindowText, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette2.setBrush(QPalette::Disabled, QPalette::Text, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::ButtonText, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette2.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    remain->setPalette(palette2);
    QFont font1;
    font1.setBold(true);
    font1.setStyle(QFont::StyleNormal);
    font1.setWeight(75);
    remain->setFont(font1);
    remain->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 23px;\nfont-weight:bold;"));
    remain->setAlignment(Qt::AlignCenter);
    stepTip = new QLabel(calibrateWidget);
    stepTip->setObjectName(QString::fromUtf8("stepTip"));
    stepTip->setGeometry(QRect(0, 27, 761, 50));
    stepTip->setFont(font);
    stepTip->setStyleSheet(QString::fromUtf8("font:20px;\nborder:0px;\ncolor:#FFFFFF;\nborder:0px;"));
    stepTip->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    framePrePrint = new QFrame(calibrateWidget);
    framePrePrint->setObjectName(QString::fromUtf8("framePrePrint"));
    framePrePrint->setGeometry(QRect(0, 170, 771, 161));
    framePrePrint->setStyleSheet(QString::fromUtf8("background-color:#000000;\nborder:0px;"));
    framePrePrint->setFrameShape(QFrame::StyledPanel);
    framePrePrint->setFrameShadow(QFrame::Raised);
    step2_tip = new QLabel(framePrePrint);
    step2_tip->setObjectName(QString::fromUtf8("step2_tip"));
    step2_tip->setGeometry(QRect(204, 60, 161, 90));
    step2_tip->setFont(font);
    step2_tip->setStyleSheet(QString::fromUtf8("font:20px;\nborder:0px;\ncolor:rgba(255,255,255,95);"));
    step2_tip->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    step1 = new QToolButton(framePrePrint);
    step1->setObjectName(QString::fromUtf8("step1"));
    step1->setGeometry(QRect(90, 7, 28, 28));
    step1->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/home/step1.png);\n}"));
    step3 = new QToolButton(framePrePrint);
    step3->setObjectName(QString::fromUtf8("step3"));
    step3->setGeometry(QRect(450, 8, 28, 28));
    step3->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/home/step3.png);\n}"));
    step3_tip = new QLabel(framePrePrint);
    step3_tip->setObjectName(QString::fromUtf8("step3_tip"));
    step3_tip->setGeometry(QRect(374, 60, 181, 90));
    step3_tip->setFont(font);
    step3_tip->setStyleSheet(QString::fromUtf8("font:20px;\nborder:0px;\ncolor:rgba(255,255,255,95);"));
    step3_tip->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    step2 = new QToolButton(framePrePrint);
    step2->setObjectName(QString::fromUtf8("step2"));
    step2->setGeometry(QRect(270, 7, 28, 28));
    step2->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/home/step2.png);\ncolor:rgba(255,255,255,95);\n}"));
    step1_tip = new QLabel(framePrePrint);
    step1_tip->setObjectName(QString::fromUtf8("step1_tip"));
    step1_tip->setGeometry(QRect(14, 60, 181, 90));
    step1_tip->setFont(font);
    step1_tip->setStyleSheet(QString::fromUtf8("font:20px;\nborder:0px;\ncolor:#FFFFFF;"));
    step1_tip->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    line = new QLabel(framePrePrint);
    line->setObjectName(QString::fromUtf8("line"));
    line->setGeometry(QRect(105, 20, 540, 1));
    line->setStyleSheet(QString::fromUtf8("background-color:#008245;"));
    step4 = new QToolButton(framePrePrint);
    step4->setObjectName(QString::fromUtf8("step4"));
    step4->setGeometry(QRect(628, 8, 28, 28));
    step4->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/home/step4.png);\n}"));
    step4_tip = new QLabel(framePrePrint);
    step4_tip->setObjectName(QString::fromUtf8("step4_tip"));
    step4_tip->setGeometry(QRect(560, 60, 181, 90));
    step4_tip->setFont(font);
    step4_tip->setStyleSheet(QString::fromUtf8("font:20px;\nborder:0px;\ncolor:rgba(255,255,255,95);"));
    step4_tip->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    step3_tip->raise();
    step1_tip->raise();
    line->raise();
    step2->raise();
    step3->raise();
    step1->raise();
    step4->raise();
    step4_tip->raise();
    step2_tip->raise();
    stepTip->raise();
    remain->raise();
    framePrePrint->raise();

    retranslateUi(GuiderLevelPrint);

    QMetaObject::connectSlotsByName(GuiderLevelPrint);
}

namespace Ui {
    class GuiderLevelPrint : public Ui_GuiderLevelPrint {};
}

class GuiderLevelPrint : public QDialog {
public:
    static GuiderLevelPrint *instGuiderLevelPrint;
    ~GuiderLevelPrint();
private:
    Ui::GuiderLevelPrint *ui;       // +0x14
    uint8_t pad[0x150 - 0x18];
    QTimer *m_timer;                // +0x150
};

GuiderLevelPrint *GuiderLevelPrint::instGuiderLevelPrint = 0;

// ADDRESS: FIRMWAREEXE 0x00191c6c
// SYMBOL: _ZN16GuiderLevelPrintD1Ev
GuiderLevelPrint::~GuiderLevelPrint() {
    qCritical() << "../source/guider/guiderLevelPrint.cpp" << "~GuiderLevelPrint";
    MainWindow::instMainWindow->setPrinterStatus(false, false);
    if (m_timer != 0) {
        delete m_timer;
        m_timer = 0;
    }
    instGuiderLevelPrint = 0;
    delete ui;
}
