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
#include <QtGui/QSizePolicy>
#include <QtGui/QTabWidget>
#include <QtGui/QTextEdit>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

class Ui_MoreInfo {
public:
    QTabWidget *tabWidget; // +0x0
    QWidget *debug; // +0x4
    QTextEdit *textEdit; // +0x8
    QPushButton *restart; // +0xc
    QPushButton *M112; // +0x10
    QPushButton *restart2; // +0x14
    QPushButton *chamberFan; // +0x18
    QPushButton *clearScreen; // +0x1c
    QPushButton *extruderHeaterFan; // +0x20
    QPushButton *saveconfig; // +0x24
    QPushButton *filter0Fan; // +0x28
    QPushButton *filter1Fan; // +0x2c
    QPushButton *filament; // +0x30
    QPushButton *pcbFan; // +0x34
    QPushButton *servo; // +0x38
    QPushButton *pid; // +0x3c
    QPushButton *switchEnv; // +0x40
    QPushButton *envLock; // +0x44
    QPushButton *zOffset; // +0x48
    QPushButton *setOffset; // +0x4c
    QPushButton *offset1; // +0x50
    QPushButton *offset2; // +0x54
    QPushButton *offset3; // +0x58
    QGroupBox *box_extruderTest_2; // +0x5c
    QToolButton *h_nozzle_start; // +0x60
    QLineEdit *h_nozzle_value; // +0x64
    QToolButton *h_nozzle_dec_t; // +0x68
    QToolButton *h_nozzle_inc_t; // +0x6c
    QToolButton *h_nozzle_stop; // +0x70
    QWidget *manual; // +0x74
    QPushButton *btn0; // +0x78
    QPushButton *btn1; // +0x7c
    QPushButton *btn3; // +0x80
    QPushButton *btn2; // +0x84
    QPushButton *btn5; // +0x88
    QPushButton *btn4; // +0x8c
    QPushButton *btnPoint; // +0x90
    QPushButton *btn8; // +0x94
    QPushButton *btn7; // +0x98
    QPushButton *btn6; // +0x9c
    QPushButton *btn9; // +0xa0
    QLineEdit *cmdlineEdit; // +0xa4
    QLabel *cmdLabel; // +0xa8
    QTextEdit *textEditManual; // +0xac
    QPushButton *remove; // +0xb0
    QPushButton *negative; // +0xb4
    QPushButton *send; // +0xb8
    QPushButton *btnSpace; // +0xbc
    QPushButton *btnE; // +0xc0
    QPushButton *btnF; // +0xc4
    QPushButton *btnM; // +0xc8
    QPushButton *btnG; // +0xcc
    QPushButton *btnS; // +0xd0
    QPushButton *btnT; // +0xd4
    QPushButton *btnY; // +0xd8
    QPushButton *btnX; // +0xdc
    QPushButton *btnZ; // +0xe0
    QWidget *test; // +0xe4
    QGroupBox *box_platformTest; // +0xe8
    QLabel *bed_tip; // +0xec
    QToolButton *bed_start; // +0xf0
    QLabel *bed_count; // +0xf4
    QToolButton *bed_stop; // +0xf8
    QToolButton *bed_dec; // +0xfc
    QToolButton *bed_inc; // +0x100
    QLineEdit *bed_value; // +0x104
    QLineEdit *bed_value_t; // +0x108
    QToolButton *bed_dec_t; // +0x10c
    QToolButton *bed_inc_t; // +0x110
    QGroupBox *box_extruderTest; // +0x114
    QLabel *nozzle_tip; // +0x118
    QToolButton *nozzle_start; // +0x11c
    QLabel *nozzle_count; // +0x120
    QToolButton *nozzle_stop; // +0x124
    QToolButton *nozzle_dec; // +0x128
    QToolButton *nozzle_inc; // +0x12c
    QLineEdit *nozzle_value; // +0x130
    QLineEdit *nozzle_value_t; // +0x134
    QToolButton *nozzle_dec_t; // +0x138
    QToolButton *nozzle_inc_t; // +0x13c
    QLabel *temperature; // +0x140
    QGroupBox *box_changeCfg; // +0x144
    QPushButton *getCfg; // +0x148
    QPushButton *putCfg; // +0x14c
    QGroupBox *box_XYTest; // +0x150
    QPushButton *xyStart; // +0x154
    QLabel *xyTip; // +0x158
    QLabel *xyCount; // +0x15c
    QLineEdit *xyValue; // +0x160
    QToolButton *xyDec; // +0x164
    QToolButton *xyInc; // +0x168
    QPushButton *xyStop; // +0x16c
    QGroupBox *box_ZTest; // +0x170
    QPushButton *zStart; // +0x174
    QLabel *zTip; // +0x178
    QLabel *zCount; // +0x17c
    QLineEdit *zValue; // +0x180
    QToolButton *zDec; // +0x184
    QToolButton *zInc; // +0x188
    QPushButton *zStop; // +0x18c
    QGroupBox *box_filterFan; // +0x190
    QPushButton *internelFan; // +0x194
    QPushButton *external; // +0x198
    QLineEdit *filter_value; // +0x19c
    QToolButton *filter_inc; // +0x1a0
    QToolButton *filter_dec; // +0x1a4
    QGroupBox *box_PID; // +0x1a8
    QPushButton *pidStart; // +0x1ac
    QPushButton *pidSave; // +0x1b0
    QLineEdit *pid_value; // +0x1b4
    QToolButton *pid_inc; // +0x1b8
    QToolButton *pid_dec; // +0x1bc
    QGroupBox *tempTest; // +0x1c0
    QPushButton *tempStart; // +0x1c4
    QLineEdit *tempValue; // +0x1c8
    QToolButton *tempDec; // +0x1cc
    QToolButton *tempInc; // +0x1d0
    QPushButton *tempStop; // +0x1d4
    QToolButton *home; // +0x1d8
    QWidget *Shaper; // +0x1dc
    QToolButton *startX; // +0x1e0
    QTextEdit *textEditShaper; // +0x1e4
    QToolButton *startY; // +0x1e8
    QToolButton *setX; // +0x1ec
    QToolButton *setY; // +0x1f0
    QLineEdit *lineEditX; // +0x1f4
    QLineEdit *lineEditY; // +0x1f8
    QToolButton *Home; // +0x1fc
    QToolButton *startXY; // +0x200
    QToolButton *close; // +0x204

    void setupUi(QDialog *MoreInfo);
    void retranslateUi(QDialog *MoreInfo);
};

// ADDRESS: FIRMWAREEXE 0x0009337c
// SYMBOL: _ZN11Ui_MoreInfo13retranslateUiEP7QDialog
void Ui_MoreInfo::retranslateUi(QDialog *MoreInfo) {
    MoreInfo->setWindowTitle(QApplication::translate("MoreInfo", "Dialog", 0, QApplication::UnicodeUTF8));
    restart->setText(QApplication::translate("MoreInfo", "FIRMWARE_RESTART", 0, QApplication::UnicodeUTF8));
    M112->setText(QApplication::translate("MoreInfo", "M112", 0, QApplication::UnicodeUTF8));
    restart2->setText(QApplication::translate("MoreInfo", "RESTART", 0, QApplication::UnicodeUTF8));
    chamberFan->setText(QApplication::translate("MoreInfo", "chamberFan", 0, QApplication::UnicodeUTF8));
    clearScreen->setText(QApplication::translate("MoreInfo", "clear Screen", 0, QApplication::UnicodeUTF8));
    extruderHeaterFan->setText(QApplication::translate("MoreInfo", "heaterFan", 0, QApplication::UnicodeUTF8));
    saveconfig->setText(QApplication::translate("MoreInfo", "Save Config", 0, QApplication::UnicodeUTF8));
    filter0Fan->setText(QApplication::translate("MoreInfo", "filter Fan 0", 0, QApplication::UnicodeUTF8));
    filter1Fan->setText(QApplication::translate("MoreInfo", "filter Fan 1", 0, QApplication::UnicodeUTF8));
    filament->setText(QApplication::translate("MoreInfo", "filament detect", 0, QApplication::UnicodeUTF8));
    pcbFan->setText(QApplication::translate("MoreInfo", "Pcb Fan", 0, QApplication::UnicodeUTF8));
    servo->setText(QApplication::translate("MoreInfo", "Servo", 0, QApplication::UnicodeUTF8));
    pid->setText(QApplication::translate("MoreInfo", "PID", 0, QApplication::UnicodeUTF8));
    switchEnv->setText(QApplication::translate("MoreInfo", "ENV", 0, QApplication::UnicodeUTF8));
    envLock->setText(QApplication::translate("MoreInfo", "ENV LOCK", 0, QApplication::UnicodeUTF8));
    zOffset->setText(QApplication::translate("MoreInfo", "probe_calibration", 0, QApplication::UnicodeUTF8));
    setOffset->setText(QApplication::translate("MoreInfo", "set z offset", 0, QApplication::UnicodeUTF8));
    offset1->setText(QApplication::translate("MoreInfo", "Offset 1", 0, QApplication::UnicodeUTF8));
    offset2->setText(QApplication::translate("MoreInfo", "Offset 2", 0, QApplication::UnicodeUTF8));
    offset3->setText(QApplication::translate("MoreInfo", "Offset 3", 0, QApplication::UnicodeUTF8));
    box_extruderTest_2->setTitle(QApplication::translate("MoreInfo", "Extruder Temperature Test", 0, QApplication::UnicodeUTF8));
    h_nozzle_start->setText(QApplication::translate("MoreInfo", "Start", 0, QApplication::UnicodeUTF8));
    h_nozzle_value->setStyleSheet(QApplication::translate("MoreInfo", "color:#ED516D", 0, QApplication::UnicodeUTF8));
    h_nozzle_value->setText(QApplication::translate("MoreInfo", "250", 0, QApplication::UnicodeUTF8));
    h_nozzle_dec_t->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    h_nozzle_inc_t->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    h_nozzle_stop->setText(QApplication::translate("MoreInfo", "Stop", 0, QApplication::UnicodeUTF8));
    tabWidget->setTabText(tabWidget->indexOf(debug), QApplication::translate("MoreInfo", "Debug", 0, QApplication::UnicodeUTF8));
    btn0->setText(QApplication::translate("MoreInfo", "0", 0, QApplication::UnicodeUTF8));
    btn1->setText(QApplication::translate("MoreInfo", "1", 0, QApplication::UnicodeUTF8));
    btn3->setText(QApplication::translate("MoreInfo", "3", 0, QApplication::UnicodeUTF8));
    btn2->setText(QApplication::translate("MoreInfo", "2", 0, QApplication::UnicodeUTF8));
    btn5->setText(QApplication::translate("MoreInfo", "5", 0, QApplication::UnicodeUTF8));
    btn4->setText(QApplication::translate("MoreInfo", "4", 0, QApplication::UnicodeUTF8));
    btnPoint->setText(QApplication::translate("MoreInfo", ".", 0, QApplication::UnicodeUTF8));
    btn8->setText(QApplication::translate("MoreInfo", "8", 0, QApplication::UnicodeUTF8));
    btn7->setText(QApplication::translate("MoreInfo", "7", 0, QApplication::UnicodeUTF8));
    btn6->setText(QApplication::translate("MoreInfo", "6", 0, QApplication::UnicodeUTF8));
    btn9->setText(QApplication::translate("MoreInfo", "9", 0, QApplication::UnicodeUTF8));
    cmdLabel->setText(QApplication::translate("MoreInfo", "Cmd:", 0, QApplication::UnicodeUTF8));
    remove->setText(QApplication::translate("MoreInfo", "Remove", 0, QApplication::UnicodeUTF8));
    negative->setText(QApplication::translate("MoreInfo", "-", 0, QApplication::UnicodeUTF8));
    send->setText(QApplication::translate("MoreInfo", "Send", 0, QApplication::UnicodeUTF8));
    btnSpace->setText(QApplication::translate("MoreInfo", "Space", 0, QApplication::UnicodeUTF8));
    btnE->setText(QApplication::translate("MoreInfo", "E", 0, QApplication::UnicodeUTF8));
    btnF->setText(QApplication::translate("MoreInfo", "F", 0, QApplication::UnicodeUTF8));
    btnM->setText(QApplication::translate("MoreInfo", "M", 0, QApplication::UnicodeUTF8));
    btnG->setText(QApplication::translate("MoreInfo", "G", 0, QApplication::UnicodeUTF8));
    btnS->setText(QApplication::translate("MoreInfo", "S", 0, QApplication::UnicodeUTF8));
    btnT->setText(QApplication::translate("MoreInfo", "T", 0, QApplication::UnicodeUTF8));
    btnY->setText(QApplication::translate("MoreInfo", "Y", 0, QApplication::UnicodeUTF8));
    btnX->setText(QApplication::translate("MoreInfo", "X", 0, QApplication::UnicodeUTF8));
    btnZ->setText(QApplication::translate("MoreInfo", "Z", 0, QApplication::UnicodeUTF8));
    tabWidget->setTabText(tabWidget->indexOf(manual), QApplication::translate("MoreInfo", "Manual", 0, QApplication::UnicodeUTF8));
    box_platformTest->setTitle(QApplication::translate("MoreInfo", "Bed Temperature Test", 0, QApplication::UnicodeUTF8));
    bed_tip->setText(QApplication::translate("MoreInfo", "Count:", 0, QApplication::UnicodeUTF8));
    bed_start->setText(QApplication::translate("MoreInfo", "Start", 0, QApplication::UnicodeUTF8));
    bed_count->setText(QApplication::translate("MoreInfo", "0", 0, QApplication::UnicodeUTF8));
    bed_stop->setText(QApplication::translate("MoreInfo", "Stop", 0, QApplication::UnicodeUTF8));
    bed_dec->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    bed_inc->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    bed_value->setText(QApplication::translate("MoreInfo", "50", 0, QApplication::UnicodeUTF8));
    bed_value_t->setStyleSheet(QApplication::translate("MoreInfo", "color:#ED516D", 0, QApplication::UnicodeUTF8));
    bed_value_t->setText(QApplication::translate("MoreInfo", "50", 0, QApplication::UnicodeUTF8));
    bed_dec_t->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    bed_inc_t->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    box_extruderTest->setTitle(QApplication::translate("MoreInfo", "Extruder Temperature Test", 0, QApplication::UnicodeUTF8));
    nozzle_tip->setText(QApplication::translate("MoreInfo", "Count:", 0, QApplication::UnicodeUTF8));
    nozzle_start->setText(QApplication::translate("MoreInfo", "Start", 0, QApplication::UnicodeUTF8));
    nozzle_count->setText(QApplication::translate("MoreInfo", "0", 0, QApplication::UnicodeUTF8));
    nozzle_stop->setText(QApplication::translate("MoreInfo", "Stop", 0, QApplication::UnicodeUTF8));
    nozzle_dec->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    nozzle_inc->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    nozzle_value->setText(QApplication::translate("MoreInfo", "50", 0, QApplication::UnicodeUTF8));
    nozzle_value_t->setStyleSheet(QApplication::translate("MoreInfo", "color:#ED516D", 0, QApplication::UnicodeUTF8));
    nozzle_value_t->setText(QApplication::translate("MoreInfo", "50", 0, QApplication::UnicodeUTF8));
    nozzle_dec_t->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    nozzle_inc_t->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    temperature->setText(QApplication::translate("MoreInfo", "0", 0, QApplication::UnicodeUTF8));
    box_changeCfg->setTitle(QApplication::translate("MoreInfo", "Change printer.base.cfg", 0, QApplication::UnicodeUTF8));
    getCfg->setText(QApplication::translate("MoreInfo", "get", 0, QApplication::UnicodeUTF8));
    putCfg->setText(QApplication::translate("MoreInfo", "put", 0, QApplication::UnicodeUTF8));
    box_XYTest->setTitle(QApplication::translate("MoreInfo", "XY-Axis Test", 0, QApplication::UnicodeUTF8));
    xyStart->setText(QApplication::translate("MoreInfo", "Start", 0, QApplication::UnicodeUTF8));
    xyTip->setText(QApplication::translate("MoreInfo", "Count:", 0, QApplication::UnicodeUTF8));
    xyCount->setText(QApplication::translate("MoreInfo", "0", 0, QApplication::UnicodeUTF8));
    xyValue->setStyleSheet(QApplication::translate("MoreInfo", "color:#ED516D", 0, QApplication::UnicodeUTF8));
    xyValue->setText(QApplication::translate("MoreInfo", "20000", 0, QApplication::UnicodeUTF8));
    xyDec->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    xyInc->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    xyStop->setText(QApplication::translate("MoreInfo", "Stop", 0, QApplication::UnicodeUTF8));
    box_ZTest->setTitle(QApplication::translate("MoreInfo", "Z-Axis Test", 0, QApplication::UnicodeUTF8));
    zStart->setText(QApplication::translate("MoreInfo", "Start", 0, QApplication::UnicodeUTF8));
    zTip->setText(QApplication::translate("MoreInfo", "Count:", 0, QApplication::UnicodeUTF8));
    zCount->setText(QApplication::translate("MoreInfo", "0", 0, QApplication::UnicodeUTF8));
    zValue->setStyleSheet(QApplication::translate("MoreInfo", "color:#ED516D", 0, QApplication::UnicodeUTF8));
    zValue->setText(QApplication::translate("MoreInfo", "2000", 0, QApplication::UnicodeUTF8));
    zDec->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    zInc->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    zStop->setText(QApplication::translate("MoreInfo", "Stop", 0, QApplication::UnicodeUTF8));
    box_filterFan->setTitle(QApplication::translate("MoreInfo", "Filter fan", 0, QApplication::UnicodeUTF8));
    internelFan->setText(QApplication::translate("MoreInfo", "Internel", 0, QApplication::UnicodeUTF8));
    external->setText(QApplication::translate("MoreInfo", "External", 0, QApplication::UnicodeUTF8));
    filter_value->setStyleSheet(QApplication::translate("MoreInfo", "color:#ED516D", 0, QApplication::UnicodeUTF8));
    filter_value->setText(QApplication::translate("MoreInfo", "50", 0, QApplication::UnicodeUTF8));
    filter_inc->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    filter_dec->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    box_PID->setTitle(QApplication::translate("MoreInfo", "PID", 0, QApplication::UnicodeUTF8));
    pidStart->setText(QApplication::translate("MoreInfo", "start", 0, QApplication::UnicodeUTF8));
    pidSave->setText(QApplication::translate("MoreInfo", "save", 0, QApplication::UnicodeUTF8));
    pid_value->setStyleSheet(QApplication::translate("MoreInfo", "color:#ED516D", 0, QApplication::UnicodeUTF8));
    pid_value->setText(QApplication::translate("MoreInfo", "50", 0, QApplication::UnicodeUTF8));
    pid_inc->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    pid_dec->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    tempTest->setTitle(QApplication::translate("MoreInfo", "Z-Axis Test", 0, QApplication::UnicodeUTF8));
    tempStart->setText(QApplication::translate("MoreInfo", "Start", 0, QApplication::UnicodeUTF8));
    tempValue->setStyleSheet(QApplication::translate("MoreInfo", "color:#ED516D", 0, QApplication::UnicodeUTF8));
    tempValue->setText(QApplication::translate("MoreInfo", "200", 0, QApplication::UnicodeUTF8));
    tempDec->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    tempInc->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    tempStop->setText(QApplication::translate("MoreInfo", "Stop", 0, QApplication::UnicodeUTF8));
    home->setText(QApplication::translate("MoreInfo", "Home", 0, QApplication::UnicodeUTF8));
    tabWidget->setTabText(tabWidget->indexOf(test), QApplication::translate("MoreInfo", "Test", 0, QApplication::UnicodeUTF8));
    startX->setText(QApplication::translate("MoreInfo", "Shaper-X", 0, QApplication::UnicodeUTF8));
    textEditShaper->setHtml(QApplication::translate("MoreInfo", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\np, li { white-space: pre-wrap; }\n</style></head><body style=\" font-family:'Ubuntu'; font-size:11pt; font-weight:400; font-style:normal;\">\n<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p></body></html>", 0, QApplication::UnicodeUTF8));
    startY->setText(QApplication::translate("MoreInfo", "Shaper-Y", 0, QApplication::UnicodeUTF8));
    setX->setText(QApplication::translate("MoreInfo", "Set-X", 0, QApplication::UnicodeUTF8));
    setY->setText(QApplication::translate("MoreInfo", "Set-Y", 0, QApplication::UnicodeUTF8));
    lineEditX->setText(QString());
    lineEditY->setText(QString());
    Home->setText(QApplication::translate("MoreInfo", "Home", 0, QApplication::UnicodeUTF8));
    startXY->setText(QApplication::translate("MoreInfo", "Shaper-XY", 0, QApplication::UnicodeUTF8));
    tabWidget->setTabText(tabWidget->indexOf(Shaper), QApplication::translate("MoreInfo", "Shaper", 0, QApplication::UnicodeUTF8));
    close->setText(QString());
}

// ADDRESS: FIRMWAREEXE 0x000950e8
// SYMBOL: _ZN11Ui_MoreInfo7setupUiEP7QDialog
void Ui_MoreInfo::setupUi(QDialog *MoreInfo) {
    if (MoreInfo->objectName().isEmpty())
        MoreInfo->setObjectName(QString::fromUtf8("MoreInfo"));
    MoreInfo->resize(800, 480);
    MoreInfo->setStyleSheet(QString::fromUtf8("background-color: #303030"));
    tabWidget = new QTabWidget(MoreInfo);
    tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
    tabWidget->setGeometry(QRect(1, 1, 801, 471));
    tabWidget->setStyleSheet(QString::fromUtf8("QTabBar::tab{width:100px;height:40px;background-color: #303030;border-top-left-radius:5px;border-top-right-radius:5px;padding-left:55px;color:#FFFFFF}\nQTabWidget::pane{ border:none; }\nQTabBar::tab:selected{background-color:#3E3E3E;border-top-left-radius:5px;border-top-right-radius:5px}\nQWidget#tabInfo,#debug,#manual,#test{\n\tbackground-color: #3E3E3E;\n}"));
    tabWidget->setIconSize(QSize(64, 64));
    debug = new QWidget();
    debug->setObjectName(QString::fromUtf8("debug"));
    textEdit = new QTextEdit(debug);
    textEdit->setObjectName(QString::fromUtf8("textEdit"));
    textEdit->setGeometry(QRect(400, 10, 321, 341));
    textEdit->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    restart = new QPushButton(debug);
    restart->setObjectName(QString::fromUtf8("restart"));
    restart->setGeometry(QRect(12, 50, 120, 35));
    restart->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    M112 = new QPushButton(debug);
    M112->setObjectName(QString::fromUtf8("M112"));
    M112->setGeometry(QRect(12, 10, 120, 35));
    M112->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    restart2 = new QPushButton(debug);
    restart2->setObjectName(QString::fromUtf8("restart2"));
    restart2->setGeometry(QRect(12, 90, 120, 35));
    restart2->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    chamberFan = new QPushButton(debug);
    chamberFan->setObjectName(QString::fromUtf8("chamberFan"));
    chamberFan->setGeometry(QRect(140, 10, 120, 35));
    chamberFan->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    clearScreen = new QPushButton(debug);
    clearScreen->setObjectName(QString::fromUtf8("clearScreen"));
    clearScreen->setGeometry(QRect(560, 380, 120, 35));
    clearScreen->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    extruderHeaterFan = new QPushButton(debug);
    extruderHeaterFan->setObjectName(QString::fromUtf8("extruderHeaterFan"));
    extruderHeaterFan->setGeometry(QRect(140, 50, 120, 35));
    extruderHeaterFan->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    saveconfig = new QPushButton(debug);
    saveconfig->setObjectName(QString::fromUtf8("saveconfig"));
    saveconfig->setGeometry(QRect(10, 130, 120, 35));
    saveconfig->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    filter0Fan = new QPushButton(debug);
    filter0Fan->setObjectName(QString::fromUtf8("filter0Fan"));
    filter0Fan->setGeometry(QRect(140, 90, 120, 35));
    filter0Fan->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    filter1Fan = new QPushButton(debug);
    filter1Fan->setObjectName(QString::fromUtf8("filter1Fan"));
    filter1Fan->setGeometry(QRect(140, 130, 120, 35));
    filter1Fan->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    filament = new QPushButton(debug);
    filament->setObjectName(QString::fromUtf8("filament"));
    filament->setGeometry(QRect(10, 170, 120, 35));
    filament->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    pcbFan = new QPushButton(debug);
    pcbFan->setObjectName(QString::fromUtf8("pcbFan"));
    pcbFan->setGeometry(QRect(140, 170, 120, 35));
    pcbFan->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    servo = new QPushButton(debug);
    servo->setObjectName(QString::fromUtf8("servo"));
    servo->setGeometry(QRect(10, 220, 120, 35));
    servo->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    pid = new QPushButton(debug);
    pid->setObjectName(QString::fromUtf8("pid"));
    pid->setGeometry(QRect(270, 130, 120, 35));
    pid->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    switchEnv = new QPushButton(debug);
    switchEnv->setObjectName(QString::fromUtf8("switchEnv"));
    switchEnv->setGeometry(QRect(270, 170, 120, 35));
    switchEnv->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    envLock = new QPushButton(debug);
    envLock->setObjectName(QString::fromUtf8("envLock"));
    envLock->setGeometry(QRect(400, 360, 120, 35));
    envLock->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    zOffset = new QPushButton(debug);
    zOffset->setObjectName(QString::fromUtf8("zOffset"));
    zOffset->setGeometry(QRect(10, 280, 120, 35));
    zOffset->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    setOffset = new QPushButton(debug);
    setOffset->setObjectName(QString::fromUtf8("setOffset"));
    setOffset->setGeometry(QRect(10, 330, 120, 35));
    setOffset->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    offset1 = new QPushButton(debug);
    offset1->setObjectName(QString::fromUtf8("offset1"));
    offset1->setGeometry(QRect(270, 10, 120, 35));
    offset1->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    offset2 = new QPushButton(debug);
    offset2->setObjectName(QString::fromUtf8("offset2"));
    offset2->setGeometry(QRect(270, 50, 120, 35));
    offset2->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    offset3 = new QPushButton(debug);
    offset3->setObjectName(QString::fromUtf8("offset3"));
    offset3->setGeometry(QRect(270, 90, 120, 35));
    offset3->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    box_extruderTest_2 = new QGroupBox(debug);
    box_extruderTest_2->setObjectName(QString::fromUtf8("box_extruderTest_2"));
    box_extruderTest_2->setGeometry(QRect(136, 220, 261, 161));
    box_extruderTest_2->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    h_nozzle_start = new QToolButton(box_extruderTest_2);
    h_nozzle_start->setObjectName(QString::fromUtf8("h_nozzle_start"));
    h_nozzle_start->setGeometry(QRect(20, 100, 101, 51));
    h_nozzle_start->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    h_nozzle_value = new QLineEdit(box_extruderTest_2);
    h_nozzle_value->setObjectName(QString::fromUtf8("h_nozzle_value"));
    h_nozzle_value->setGeometry(QRect(90, 30, 61, 61));
    h_nozzle_value->setAlignment(Qt::AlignCenter);
    h_nozzle_dec_t = new QToolButton(box_extruderTest_2);
    h_nozzle_dec_t->setObjectName(QString::fromUtf8("h_nozzle_dec_t"));
    h_nozzle_dec_t->setGeometry(QRect(160, 30, 81, 61));
    h_nozzle_dec_t->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    h_nozzle_inc_t = new QToolButton(box_extruderTest_2);
    h_nozzle_inc_t->setObjectName(QString::fromUtf8("h_nozzle_inc_t"));
    h_nozzle_inc_t->setGeometry(QRect(10, 30, 71, 61));
    h_nozzle_inc_t->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    h_nozzle_stop = new QToolButton(box_extruderTest_2);
    h_nozzle_stop->setObjectName(QString::fromUtf8("h_nozzle_stop"));
    h_nozzle_stop->setGeometry(QRect(130, 100, 101, 51));
    h_nozzle_stop->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    tabWidget->addTab(debug, QString());
    manual = new QWidget();
    manual->setObjectName(QString::fromUtf8("manual"));
    btn0 = new QPushButton(manual);
    btn0->setObjectName(QString::fromUtf8("btn0"));
    btn0->setGeometry(QRect(20, 180, 40, 40));
    btn0->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btn1 = new QPushButton(manual);
    btn1->setObjectName(QString::fromUtf8("btn1"));
    btn1->setGeometry(QRect(70, 180, 40, 40));
    btn1->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btn3 = new QPushButton(manual);
    btn3->setObjectName(QString::fromUtf8("btn3"));
    btn3->setGeometry(QRect(20, 240, 40, 40));
    btn3->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btn2 = new QPushButton(manual);
    btn2->setObjectName(QString::fromUtf8("btn2"));
    btn2->setGeometry(QRect(120, 180, 40, 40));
    btn2->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btn5 = new QPushButton(manual);
    btn5->setObjectName(QString::fromUtf8("btn5"));
    btn5->setGeometry(QRect(120, 240, 40, 40));
    btn5->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btn4 = new QPushButton(manual);
    btn4->setObjectName(QString::fromUtf8("btn4"));
    btn4->setGeometry(QRect(70, 240, 40, 40));
    btn4->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnPoint = new QPushButton(manual);
    btnPoint->setObjectName(QString::fromUtf8("btnPoint"));
    btnPoint->setGeometry(QRect(170, 180, 40, 40));
    btnPoint->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btn8 = new QPushButton(manual);
    btn8->setObjectName(QString::fromUtf8("btn8"));
    btn8->setGeometry(QRect(120, 300, 40, 40));
    btn8->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btn7 = new QPushButton(manual);
    btn7->setObjectName(QString::fromUtf8("btn7"));
    btn7->setGeometry(QRect(70, 300, 40, 40));
    btn7->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btn6 = new QPushButton(manual);
    btn6->setObjectName(QString::fromUtf8("btn6"));
    btn6->setGeometry(QRect(20, 300, 40, 40));
    btn6->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btn9 = new QPushButton(manual);
    btn9->setObjectName(QString::fromUtf8("btn9"));
    btn9->setGeometry(QRect(170, 300, 40, 40));
    btn9->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    cmdlineEdit = new QLineEdit(manual);
    cmdlineEdit->setObjectName(QString::fromUtf8("cmdlineEdit"));
    cmdlineEdit->setGeometry(QRect(90, 11, 221, 41));
    cmdlineEdit->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    cmdLabel = new QLabel(manual);
    cmdLabel->setObjectName(QString::fromUtf8("cmdLabel"));
    cmdLabel->setGeometry(QRect(16, 10, 61, 41));
    cmdLabel->setStyleSheet(QString::fromUtf8("font:20px;color:#FFFFFF"));
    textEditManual = new QTextEdit(manual);
    textEditManual->setObjectName(QString::fromUtf8("textEditManual"));
    textEditManual->setGeometry(QRect(330, 10, 291, 361));
    textEditManual->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    remove = new QPushButton(manual);
    remove->setObjectName(QString::fromUtf8("remove"));
    remove->setGeometry(QRect(50, 69, 80, 40));
    remove->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    negative = new QPushButton(manual);
    negative->setObjectName(QString::fromUtf8("negative"));
    negative->setGeometry(QRect(170, 240, 40, 40));
    negative->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    send = new QPushButton(manual);
    send->setObjectName(QString::fromUtf8("send"));
    send->setGeometry(QRect(200, 69, 80, 40));
    send->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnSpace = new QPushButton(manual);
    btnSpace->setObjectName(QString::fromUtf8("btnSpace"));
    btnSpace->setGeometry(QRect(270, 240, 40, 40));
    btnSpace->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnE = new QPushButton(manual);
    btnE->setObjectName(QString::fromUtf8("btnE"));
    btnE->setGeometry(QRect(120, 120, 40, 40));
    btnE->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnF = new QPushButton(manual);
    btnF->setObjectName(QString::fromUtf8("btnF"));
    btnF->setGeometry(QRect(170, 120, 40, 40));
    btnF->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnM = new QPushButton(manual);
    btnM->setObjectName(QString::fromUtf8("btnM"));
    btnM->setGeometry(QRect(70, 120, 40, 40));
    btnM->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnG = new QPushButton(manual);
    btnG->setObjectName(QString::fromUtf8("btnG"));
    btnG->setGeometry(QRect(20, 120, 40, 40));
    btnG->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnS = new QPushButton(manual);
    btnS->setObjectName(QString::fromUtf8("btnS"));
    btnS->setGeometry(QRect(220, 120, 40, 40));
    btnS->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnT = new QPushButton(manual);
    btnT->setObjectName(QString::fromUtf8("btnT"));
    btnT->setGeometry(QRect(270, 120, 40, 40));
    btnT->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnY = new QPushButton(manual);
    btnY->setObjectName(QString::fromUtf8("btnY"));
    btnY->setGeometry(QRect(270, 180, 40, 40));
    btnY->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnX = new QPushButton(manual);
    btnX->setObjectName(QString::fromUtf8("btnX"));
    btnX->setGeometry(QRect(220, 180, 40, 40));
    btnX->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnZ = new QPushButton(manual);
    btnZ->setObjectName(QString::fromUtf8("btnZ"));
    btnZ->setGeometry(QRect(220, 240, 40, 40));
    btnZ->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    tabWidget->addTab(manual, QString());
    test = new QWidget();
    test->setObjectName(QString::fromUtf8("test"));
    box_platformTest = new QGroupBox(test);
    box_platformTest->setObjectName(QString::fromUtf8("box_platformTest"));
    box_platformTest->setGeometry(QRect(10, 40, 261, 191));
    box_platformTest->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    bed_tip = new QLabel(box_platformTest);
    bed_tip->setObjectName(QString::fromUtf8("bed_tip"));
    bed_tip->setGeometry(QRect(10, 138, 61, 51));
    bed_tip->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    bed_start = new QToolButton(box_platformTest);
    bed_start->setObjectName(QString::fromUtf8("bed_start"));
    bed_start->setGeometry(QRect(170, 30, 70, 51));
    bed_start->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    bed_count = new QLabel(box_platformTest);
    bed_count->setObjectName(QString::fromUtf8("bed_count"));
    bed_count->setGeometry(QRect(80, 138, 71, 51));
    bed_count->setStyleSheet(QString::fromUtf8("color:#FFFFFF;font:25px"));
    bed_count->setAlignment(Qt::AlignCenter);
    bed_stop = new QToolButton(box_platformTest);
    bed_stop->setObjectName(QString::fromUtf8("bed_stop"));
    bed_stop->setGeometry(QRect(170, 80, 70, 51));
    bed_stop->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    bed_dec = new QToolButton(box_platformTest);
    bed_dec->setObjectName(QString::fromUtf8("bed_dec"));
    bed_dec->setGeometry(QRect(120, 80, 50, 50));
    bed_dec->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    bed_inc = new QToolButton(box_platformTest);
    bed_inc->setObjectName(QString::fromUtf8("bed_inc"));
    bed_inc->setGeometry(QRect(10, 80, 50, 50));
    bed_inc->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    bed_value = new QLineEdit(box_platformTest);
    bed_value->setObjectName(QString::fromUtf8("bed_value"));
    bed_value->setGeometry(QRect(65, 80, 50, 50));
    bed_value->setAlignment(Qt::AlignCenter);
    bed_value_t = new QLineEdit(box_platformTest);
    bed_value_t->setObjectName(QString::fromUtf8("bed_value_t"));
    bed_value_t->setGeometry(QRect(65, 30, 50, 50));
    bed_value_t->setAlignment(Qt::AlignCenter);
    bed_dec_t = new QToolButton(box_platformTest);
    bed_dec_t->setObjectName(QString::fromUtf8("bed_dec_t"));
    bed_dec_t->setGeometry(QRect(120, 30, 50, 50));
    bed_dec_t->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    bed_inc_t = new QToolButton(box_platformTest);
    bed_inc_t->setObjectName(QString::fromUtf8("bed_inc_t"));
    bed_inc_t->setGeometry(QRect(10, 30, 50, 50));
    bed_inc_t->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    box_extruderTest = new QGroupBox(test);
    box_extruderTest->setObjectName(QString::fromUtf8("box_extruderTest"));
    box_extruderTest->setGeometry(QRect(10, 245, 261, 181));
    box_extruderTest->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    nozzle_tip = new QLabel(box_extruderTest);
    nozzle_tip->setObjectName(QString::fromUtf8("nozzle_tip"));
    nozzle_tip->setGeometry(QRect(14, 134, 61, 51));
    nozzle_tip->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    nozzle_start = new QToolButton(box_extruderTest);
    nozzle_start->setObjectName(QString::fromUtf8("nozzle_start"));
    nozzle_start->setGeometry(QRect(160, 30, 71, 51));
    nozzle_start->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    nozzle_count = new QLabel(box_extruderTest);
    nozzle_count->setObjectName(QString::fromUtf8("nozzle_count"));
    nozzle_count->setGeometry(QRect(74, 134, 81, 51));
    nozzle_count->setStyleSheet(QString::fromUtf8("color:#FFFFFF;font:25px"));
    nozzle_count->setAlignment(Qt::AlignCenter);
    nozzle_stop = new QToolButton(box_extruderTest);
    nozzle_stop->setObjectName(QString::fromUtf8("nozzle_stop"));
    nozzle_stop->setGeometry(QRect(160, 80, 71, 51));
    nozzle_stop->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    nozzle_dec = new QToolButton(box_extruderTest);
    nozzle_dec->setObjectName(QString::fromUtf8("nozzle_dec"));
    nozzle_dec->setGeometry(QRect(113, 80, 50, 50));
    nozzle_dec->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    nozzle_inc = new QToolButton(box_extruderTest);
    nozzle_inc->setObjectName(QString::fromUtf8("nozzle_inc"));
    nozzle_inc->setGeometry(QRect(10, 80, 50, 50));
    nozzle_inc->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    nozzle_value = new QLineEdit(box_extruderTest);
    nozzle_value->setObjectName(QString::fromUtf8("nozzle_value"));
    nozzle_value->setGeometry(QRect(58, 80, 50, 50));
    nozzle_value->setAlignment(Qt::AlignCenter);
    nozzle_value_t = new QLineEdit(box_extruderTest);
    nozzle_value_t->setObjectName(QString::fromUtf8("nozzle_value_t"));
    nozzle_value_t->setGeometry(QRect(58, 30, 50, 50));
    nozzle_value_t->setAlignment(Qt::AlignCenter);
    nozzle_dec_t = new QToolButton(box_extruderTest);
    nozzle_dec_t->setObjectName(QString::fromUtf8("nozzle_dec_t"));
    nozzle_dec_t->setGeometry(QRect(113, 30, 50, 50));
    nozzle_dec_t->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    nozzle_inc_t = new QToolButton(box_extruderTest);
    nozzle_inc_t->setObjectName(QString::fromUtf8("nozzle_inc_t"));
    nozzle_inc_t->setGeometry(QRect(10, 30, 50, 50));
    nozzle_inc_t->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    temperature = new QLabel(test);
    temperature->setObjectName(QString::fromUtf8("temperature"));
    temperature->setGeometry(QRect(10, 4, 501, 31));
    temperature->setStyleSheet(QString::fromUtf8("color:#FFFFFF;font:25px"));
    temperature->setAlignment(Qt::AlignCenter);
    box_changeCfg = new QGroupBox(test);
    box_changeCfg->setObjectName(QString::fromUtf8("box_changeCfg"));
    box_changeCfg->setGeometry(QRect(280, 40, 231, 121));
    box_changeCfg->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    getCfg = new QPushButton(box_changeCfg);
    getCfg->setObjectName(QString::fromUtf8("getCfg"));
    getCfg->setGeometry(QRect(9, 40, 80, 40));
    getCfg->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    putCfg = new QPushButton(box_changeCfg);
    putCfg->setObjectName(QString::fromUtf8("putCfg"));
    putCfg->setGeometry(QRect(130, 40, 80, 40));
    putCfg->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    box_XYTest = new QGroupBox(test);
    box_XYTest->setObjectName(QString::fromUtf8("box_XYTest"));
    box_XYTest->setGeometry(QRect(520, 40, 271, 141));
    box_XYTest->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    xyStart = new QPushButton(box_XYTest);
    xyStart->setObjectName(QString::fromUtf8("xyStart"));
    xyStart->setGeometry(QRect(190, 34, 71, 41));
    xyStart->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    xyTip = new QLabel(box_XYTest);
    xyTip->setObjectName(QString::fromUtf8("xyTip"));
    xyTip->setGeometry(QRect(20, 90, 61, 51));
    xyTip->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    xyCount = new QLabel(box_XYTest);
    xyCount->setObjectName(QString::fromUtf8("xyCount"));
    xyCount->setGeometry(QRect(90, 90, 101, 51));
    xyCount->setStyleSheet(QString::fromUtf8("color:#FFFFFF;font:25px"));
    xyCount->setAlignment(Qt::AlignCenter);
    xyValue = new QLineEdit(box_XYTest);
    xyValue->setObjectName(QString::fromUtf8("xyValue"));
    xyValue->setGeometry(QRect(65, 30, 61, 50));
    xyValue->setAlignment(Qt::AlignCenter);
    xyDec = new QToolButton(box_XYTest);
    xyDec->setObjectName(QString::fromUtf8("xyDec"));
    xyDec->setGeometry(QRect(130, 30, 50, 50));
    xyDec->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    xyInc = new QToolButton(box_XYTest);
    xyInc->setObjectName(QString::fromUtf8("xyInc"));
    xyInc->setGeometry(QRect(10, 30, 50, 50));
    xyInc->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    xyStop = new QPushButton(box_XYTest);
    xyStop->setObjectName(QString::fromUtf8("xyStop"));
    xyStop->setGeometry(QRect(190, 90, 71, 41));
    xyStop->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    box_ZTest = new QGroupBox(test);
    box_ZTest->setObjectName(QString::fromUtf8("box_ZTest"));
    box_ZTest->setGeometry(QRect(520, 180, 271, 121));
    box_ZTest->setStyleSheet(QString::fromUtf8("color:#FFFFFF;"));
    zStart = new QPushButton(box_ZTest);
    zStart->setObjectName(QString::fromUtf8("zStart"));
    zStart->setGeometry(QRect(190, 30, 71, 41));
    zStart->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    zTip = new QLabel(box_ZTest);
    zTip->setObjectName(QString::fromUtf8("zTip"));
    zTip->setGeometry(QRect(10, 70, 61, 51));
    zTip->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    zCount = new QLabel(box_ZTest);
    zCount->setObjectName(QString::fromUtf8("zCount"));
    zCount->setGeometry(QRect(80, 80, 101, 41));
    zCount->setStyleSheet(QString::fromUtf8("color:#FFFFFF;font:25px"));
    zCount->setAlignment(Qt::AlignCenter);
    zValue = new QLineEdit(box_ZTest);
    zValue->setObjectName(QString::fromUtf8("zValue"));
    zValue->setGeometry(QRect(65, 30, 61, 50));
    zValue->setAlignment(Qt::AlignCenter);
    zDec = new QToolButton(box_ZTest);
    zDec->setObjectName(QString::fromUtf8("zDec"));
    zDec->setGeometry(QRect(130, 30, 50, 50));
    zDec->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    zInc = new QToolButton(box_ZTest);
    zInc->setObjectName(QString::fromUtf8("zInc"));
    zInc->setGeometry(QRect(10, 30, 50, 50));
    zInc->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    zStop = new QPushButton(box_ZTest);
    zStop->setObjectName(QString::fromUtf8("zStop"));
    zStop->setGeometry(QRect(190, 80, 71, 41));
    zStop->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    box_filterFan = new QGroupBox(test);
    box_filterFan->setObjectName(QString::fromUtf8("box_filterFan"));
    box_filterFan->setGeometry(QRect(280, 160, 231, 141));
    box_filterFan->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    internelFan = new QPushButton(box_filterFan);
    internelFan->setObjectName(QString::fromUtf8("internelFan"));
    internelFan->setGeometry(QRect(140, 34, 80, 40));
    internelFan->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    external = new QPushButton(box_filterFan);
    external->setObjectName(QString::fromUtf8("external"));
    external->setGeometry(QRect(140, 84, 80, 40));
    external->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    filter_value = new QLineEdit(box_filterFan);
    filter_value->setObjectName(QString::fromUtf8("filter_value"));
    filter_value->setGeometry(QRect(23, 86, 81, 50));
    filter_value->setAlignment(Qt::AlignCenter);
    filter_inc = new QToolButton(box_filterFan);
    filter_inc->setObjectName(QString::fromUtf8("filter_inc"));
    filter_inc->setGeometry(QRect(10, 30, 50, 50));
    filter_inc->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    filter_dec = new QToolButton(box_filterFan);
    filter_dec->setObjectName(QString::fromUtf8("filter_dec"));
    filter_dec->setGeometry(QRect(70, 30, 50, 50));
    filter_dec->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    box_PID = new QGroupBox(test);
    box_PID->setObjectName(QString::fromUtf8("box_PID"));
    box_PID->setGeometry(QRect(280, 300, 231, 141));
    box_PID->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    pidStart = new QPushButton(box_PID);
    pidStart->setObjectName(QString::fromUtf8("pidStart"));
    pidStart->setGeometry(QRect(140, 34, 80, 40));
    pidStart->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    pidSave = new QPushButton(box_PID);
    pidSave->setObjectName(QString::fromUtf8("pidSave"));
    pidSave->setGeometry(QRect(140, 84, 80, 40));
    pidSave->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    pid_value = new QLineEdit(box_PID);
    pid_value->setObjectName(QString::fromUtf8("pid_value"));
    pid_value->setGeometry(QRect(23, 86, 81, 50));
    pid_value->setAlignment(Qt::AlignCenter);
    pid_inc = new QToolButton(box_PID);
    pid_inc->setObjectName(QString::fromUtf8("pid_inc"));
    pid_inc->setGeometry(QRect(10, 30, 50, 50));
    pid_inc->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    pid_dec = new QToolButton(box_PID);
    pid_dec->setObjectName(QString::fromUtf8("pid_dec"));
    pid_dec->setGeometry(QRect(70, 30, 50, 50));
    pid_dec->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    tempTest = new QGroupBox(test);
    tempTest->setObjectName(QString::fromUtf8("tempTest"));
    tempTest->setGeometry(QRect(520, 300, 271, 121));
    tempTest->setStyleSheet(QString::fromUtf8("color:#FFFFFF;"));
    tempStart = new QPushButton(tempTest);
    tempStart->setObjectName(QString::fromUtf8("tempStart"));
    tempStart->setGeometry(QRect(190, 30, 71, 41));
    tempStart->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    tempValue = new QLineEdit(tempTest);
    tempValue->setObjectName(QString::fromUtf8("tempValue"));
    tempValue->setGeometry(QRect(65, 30, 61, 50));
    tempValue->setAlignment(Qt::AlignCenter);
    tempDec = new QToolButton(tempTest);
    tempDec->setObjectName(QString::fromUtf8("tempDec"));
    tempDec->setGeometry(QRect(130, 30, 50, 50));
    tempDec->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    tempInc = new QToolButton(tempTest);
    tempInc->setObjectName(QString::fromUtf8("tempInc"));
    tempInc->setGeometry(QRect(10, 30, 50, 50));
    tempInc->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    tempStop = new QPushButton(tempTest);
    tempStop->setObjectName(QString::fromUtf8("tempStop"));
    tempStop->setGeometry(QRect(190, 80, 71, 41));
    tempStop->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    home = new QToolButton(test);
    home->setObjectName(QString::fromUtf8("home"));
    home->setGeometry(QRect(530, 0, 121, 41));
    home->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    home->setToolButtonStyle(Qt::ToolButtonIconOnly);
    tabWidget->addTab(test, QString());
    Shaper = new QWidget();
    Shaper->setObjectName(QString::fromUtf8("Shaper"));
    startX = new QToolButton(Shaper);
    startX->setObjectName(QString::fromUtf8("startX"));
    startX->setGeometry(QRect(30, 130, 160, 48));
    startX->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:15px;\nborder:0px;\n}"));
    startX->setToolButtonStyle(Qt::ToolButtonIconOnly);
    textEditShaper = new QTextEdit(Shaper);
    textEditShaper->setObjectName(QString::fromUtf8("textEditShaper"));
    textEditShaper->setGeometry(QRect(390, 10, 321, 361));
    textEditShaper->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    startY = new QToolButton(Shaper);
    startY->setObjectName(QString::fromUtf8("startY"));
    startY->setGeometry(QRect(30, 260, 160, 48));
    startY->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:15px;\nborder:0px;\n}"));
    startY->setToolButtonStyle(Qt::ToolButtonIconOnly);
    setX = new QToolButton(Shaper);
    setX->setObjectName(QString::fromUtf8("setX"));
    setX->setGeometry(QRect(210, 130, 160, 48));
    setX->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:15px;\nborder:0px;\n}"));
    setX->setToolButtonStyle(Qt::ToolButtonIconOnly);
    setY = new QToolButton(Shaper);
    setY->setObjectName(QString::fromUtf8("setY"));
    setY->setGeometry(QRect(210, 260, 160, 48));
    setY->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:15px;\nborder:0px;\n}"));
    setY->setToolButtonStyle(Qt::ToolButtonIconOnly);
    lineEditX = new QLineEdit(Shaper);
    lineEditX->setObjectName(QString::fromUtf8("lineEditX"));
    lineEditX->setGeometry(QRect(30, 70, 341, 41));
    lineEditX->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;font:15px"));
    lineEditY = new QLineEdit(Shaper);
    lineEditY->setObjectName(QString::fromUtf8("lineEditY"));
    lineEditY->setGeometry(QRect(30, 210, 341, 41));
    lineEditY->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;font:15px"));
    Home = new QToolButton(Shaper);
    Home->setObjectName(QString::fromUtf8("Home"));
    Home->setGeometry(QRect(120, 10, 160, 48));
    Home->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:15px;\nborder:0px;\n}"));
    Home->setToolButtonStyle(Qt::ToolButtonIconOnly);
    startXY = new QToolButton(Shaper);
    startXY->setObjectName(QString::fromUtf8("startXY"));
    startXY->setGeometry(QRect(30, 360, 160, 48));
    startXY->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:15px;\nborder:0px;\n}"));
    startXY->setToolButtonStyle(Qt::ToolButtonIconOnly);
    tabWidget->addTab(Shaper, QString());
    close = new QToolButton(MoreInfo);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(720, 0, 80, 80));
    close->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/build/close.png);\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/build/close_p.png);\n}"));
    retranslateUi(MoreInfo);
    tabWidget->setCurrentIndex(0);
    QMetaObject::connectSlotsByName(MoreInfo);
}

