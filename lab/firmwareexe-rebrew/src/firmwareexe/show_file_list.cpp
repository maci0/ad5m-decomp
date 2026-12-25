#include <QtCore/QMetaObject>
#include <QtCore/QRect>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QCheckBox>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QGroupBox>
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

class Ui_ShowFileList {
public:
    QWidget *widget;
    QWidget *widgetFile;
    QLabel *label2;
    QCheckBox *box2;
    QToolButton *tbtn2;
    QCheckBox *box5;
    QToolButton *back;
    QToolButton *tbtn3;
    QToolButton *tbtn4;
    QToolButton *tbtn5;
    QCheckBox *printed2;
    QLabel *label3;
    QLabel *label6;
    QCheckBox *box3;
    QCheckBox *printed4;
    QToolButton *tbtn1;
    QCheckBox *printed3;
    QCheckBox *box6;
    QLabel *label4;
    QLabel *label5;
    QCheckBox *printed6;
    QLabel *label1;
    QCheckBox *box1;
    QCheckBox *box4;
    QToolButton *tbtn6;
    QCheckBox *printed1;
    QCheckBox *printed5;
    QWidget *pageWidget;
    QToolButton *label;
    QToolButton *up;
    QToolButton *down;
    QGroupBox *groupBox;
    QToolButton *select;
    QToolButton *listChara;
    QToolButton *listTime;
    QGroupBox *groupBox2;
    QToolButton *selectCancel;
    QToolButton *deleteBtn;
    QToolButton *copyBtn;
    QToolButton *selectAllBtn;
    QWidget *widget_2;
    QToolButton *local;
    QToolButton *usb;

    void setupUi(QDialog *ShowFileList);
    void retranslateUi(QDialog *ShowFileList);
};


void CopyProgressCBResult(int, int) {}

// ADDRESS: FIRMWAREEXE 0x00035b8c
// SYMBOL: _GLOBAL__sub_I__Z20CopyProgressCBResultii
void _show_file_list_init_anchor() {}

// ADDRESS: FIRMWAREEXE 0x00072678
// SYMBOL: _ZN15Ui_ShowFileList13retranslateUiEP7QDialog
void Ui_ShowFileList::retranslateUi(QDialog *ShowFileList) {
    ShowFileList->setWindowTitle(QApplication::translate("ShowFileList", "Dialog", 0, QApplication::UnicodeUTF8));
    label2->setText(QApplication::translate("ShowFileList", "TextLabel", 0, QApplication::UnicodeUTF8));
    box2->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    tbtn2->setText(QString());
    box5->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    back->setText(QString());
    tbtn3->setText(QString());
    tbtn4->setText(QString());
    tbtn5->setText(QString());
    printed2->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    label3->setText(QApplication::translate("ShowFileList", "TextLabel", 0, QApplication::UnicodeUTF8));
    label6->setText(QApplication::translate("ShowFileList", "TextLabel", 0, QApplication::UnicodeUTF8));
    box3->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    printed4->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    tbtn1->setText(QString());
    printed3->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    box6->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    label4->setText(QApplication::translate("ShowFileList", "TextLabel", 0, QApplication::UnicodeUTF8));
    label5->setText(QApplication::translate("ShowFileList", "TextLabel", 0, QApplication::UnicodeUTF8));
    printed6->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    label1->setText(QApplication::translate("ShowFileList", "TextLabel", 0, QApplication::UnicodeUTF8));
    box1->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    box4->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    tbtn6->setText(QString());
    printed1->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    printed5->setText(QApplication::translate("ShowFileList", "CheckBox", 0, QApplication::UnicodeUTF8));
    label->setText(QApplication::translate("ShowFileList", "1 / 2", 0, QApplication::UnicodeUTF8));
    up->setText(QString());
    down->setText(QString());
    groupBox->setTitle(QString());
    select->setText(QString());
    listChara->setText(QApplication::translate("ShowFileList", "Chara", 0, QApplication::UnicodeUTF8));
    listTime->setText(QApplication::translate("ShowFileList", "Time", 0, QApplication::UnicodeUTF8));
    groupBox2->setTitle(QString());
    selectCancel->setText(QString());
    deleteBtn->setText(QString());
    copyBtn->setText(QString());
    selectAllBtn->setText(QString());
    local->setText(QString());
    usb->setText(QString());
}


// ADDRESS: FIRMWAREEXE 0x00072d24
// SYMBOL: _ZN15Ui_ShowFileList7setupUiEP7QDialog
void Ui_ShowFileList::setupUi(QDialog *ShowFileList) {
    if (ShowFileList->objectName().isEmpty())
        ShowFileList->setObjectName(QString::fromUtf8("ShowFileList"));
    ShowFileList->resize(714, 425);
    ShowFileList->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;"));
    widget = new QWidget(ShowFileList);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(2, 60, 701, 360));
    widget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder-bottom-right-radius:10px;\nborder-bottom-left-radius:10px;\nborder-top-left-radius:0px;\nborder-top-right-radius:10px;"));
    widgetFile = new QWidget(widget);
    widgetFile->setObjectName(QString::fromUtf8("widgetFile"));
    widgetFile->setGeometry(QRect(2, 30, 691, 321));
    widgetFile->setStyleSheet(QString::fromUtf8("border:0px;"));
    label2 = new QLabel(widgetFile);
    label2->setObjectName(QString::fromUtf8("label2"));
    label2->setGeometry(QRect(200, 120, 150, 31));
    label2->setStyleSheet(QString::fromUtf8("border:0px solid;\nbackground-color: #3E3E3E;\ncolor:#FFFFFF;\nfont:15px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
    label2->setAlignment(Qt::AlignCenter);
    box2 = new QCheckBox(widgetFile);
    box2->setObjectName(QString::fromUtf8("box2"));
    box2->setGeometry(QRect(202, 3, 28, 28));
    box2->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);  \n}  \nborder:0px;"));
    box2->setChecked(true);
    tbtn2 = new QToolButton(widgetFile);
    tbtn2->setObjectName(QString::fromUtf8("tbtn2"));
    tbtn2->setGeometry(QRect(200, 0, 150, 120));
    tbtn2->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;\nborder:0px ;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
    box5 = new QCheckBox(widgetFile);
    box5->setObjectName(QString::fromUtf8("box5"));
    box5->setGeometry(QRect(202, 173, 28, 28));
    box5->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);  \n}  \nborder:0px;"));
    box5->setChecked(true);
    back = new QToolButton(widgetFile);
    back->setObjectName(QString::fromUtf8("back"));
    back->setGeometry(QRect(585, 248, 91, 61));
    back->setStyleSheet(QString::fromUtf8("font:18px;\ncolor:#FFFFFF;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/build/back.png"), QSize(), QIcon::Normal, QIcon::Off);
    back->setIcon(icon);
    back->setIconSize(QSize(72, 72));
    tbtn3 = new QToolButton(widgetFile);
    tbtn3->setObjectName(QString::fromUtf8("tbtn3"));
    tbtn3->setGeometry(QRect(380, 0, 150, 120));
    tbtn3->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;\nborder:0px ;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
    tbtn4 = new QToolButton(widgetFile);
    tbtn4->setObjectName(QString::fromUtf8("tbtn4"));
    tbtn4->setGeometry(QRect(20, 170, 150, 120));
    tbtn4->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;\nborder:0px ;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
    tbtn5 = new QToolButton(widgetFile);
    tbtn5->setObjectName(QString::fromUtf8("tbtn5"));
    tbtn5->setGeometry(QRect(200, 170, 150, 120));
    tbtn5->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;\nborder:0px ;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
    printed2 = new QCheckBox(widgetFile);
    printed2->setObjectName(QString::fromUtf8("printed2"));
    printed2->setGeometry(QRect(320, 4, 26, 22));
    printed2->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/printed.png);  \n}  \n"));
    label3 = new QLabel(widgetFile);
    label3->setObjectName(QString::fromUtf8("label3"));
    label3->setGeometry(QRect(380, 120, 150, 31));
    label3->setStyleSheet(QString::fromUtf8("border:0px solid;\nbackground-color: #3E3E3E;\ncolor:#FFFFFF;\nfont:15px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
    label3->setAlignment(Qt::AlignCenter);
    label6 = new QLabel(widgetFile);
    label6->setObjectName(QString::fromUtf8("label6"));
    label6->setGeometry(QRect(380, 290, 150, 31));
    label6->setStyleSheet(QString::fromUtf8("border:0px solid;\nbackground-color: #3E3E3E;\ncolor:#FFFFFF;\nfont:15px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
    label6->setAlignment(Qt::AlignCenter);
    box3 = new QCheckBox(widgetFile);
    box3->setObjectName(QString::fromUtf8("box3"));
    box3->setGeometry(QRect(382, 3, 28, 28));
    box3->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);  \n}  \nborder:0px;"));
    box3->setChecked(true);
    printed4 = new QCheckBox(widgetFile);
    printed4->setObjectName(QString::fromUtf8("printed4"));
    printed4->setGeometry(QRect(142, 173, 26, 22));
    printed4->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/printed.png);  \n}  \n"));
    tbtn1 = new QToolButton(widgetFile);
    tbtn1->setObjectName(QString::fromUtf8("tbtn1"));
    tbtn1->setGeometry(QRect(20, 0, 150, 120));
    tbtn1->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;\nborder:0px ;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
    printed3 = new QCheckBox(widgetFile);
    printed3->setObjectName(QString::fromUtf8("printed3"));
    printed3->setGeometry(QRect(501, 3, 26, 22));
    printed3->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/printed.png);  \n}  \n"));
    box6 = new QCheckBox(widgetFile);
    box6->setObjectName(QString::fromUtf8("box6"));
    box6->setGeometry(QRect(382, 173, 28, 28));
    box6->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);  \n}  \nborder:0px;"));
    box6->setChecked(true);
    label4 = new QLabel(widgetFile);
    label4->setObjectName(QString::fromUtf8("label4"));
    label4->setGeometry(QRect(20, 290, 150, 31));
    label4->setStyleSheet(QString::fromUtf8("border:0px solid;\nbackground-color: #3E3E3E;\ncolor:#FFFFFF;\nfont:15px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
    label4->setAlignment(Qt::AlignCenter);
    label5 = new QLabel(widgetFile);
    label5->setObjectName(QString::fromUtf8("label5"));
    label5->setGeometry(QRect(200, 290, 150, 31));
    label5->setStyleSheet(QString::fromUtf8("border:0px solid;\nbackground-color: #3E3E3E;\ncolor:#FFFFFF;\nfont:15px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
    label5->setAlignment(Qt::AlignCenter);
    printed6 = new QCheckBox(widgetFile);
    printed6->setObjectName(QString::fromUtf8("printed6"));
    printed6->setGeometry(QRect(500, 174, 26, 22));
    printed6->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/printed.png);  \n}  \n"));
    label1 = new QLabel(widgetFile);
    label1->setObjectName(QString::fromUtf8("label1"));
    label1->setGeometry(QRect(20, 120, 150, 31));
    label1->setStyleSheet(QString::fromUtf8("border:0px solid;\nbackground-color: #3E3E3E;\ncolor:#FFFFFF;\nfont:15px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
    label1->setAlignment(Qt::AlignCenter);
    box1 = new QCheckBox(widgetFile);
    box1->setObjectName(QString::fromUtf8("box1"));
    box1->setGeometry(QRect(22, 3, 28, 28));
    box1->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);\n}  \n\n\n"));
    box1->setChecked(true);
    box4 = new QCheckBox(widgetFile);
    box4->setObjectName(QString::fromUtf8("box4"));
    box4->setGeometry(QRect(22, 173, 28, 28));
    box4->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);  \n}  \nborder:0px;"));
    box4->setChecked(true);
    tbtn6 = new QToolButton(widgetFile);
    tbtn6->setObjectName(QString::fromUtf8("tbtn6"));
    tbtn6->setGeometry(QRect(380, 170, 150, 120));
    tbtn6->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;\nborder:0px ;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
    printed1 = new QCheckBox(widgetFile);
    printed1->setObjectName(QString::fromUtf8("printed1"));
    printed1->setGeometry(QRect(140, 4, 26, 22));
    printed1->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/printed.png);  \n}  \n"));
    printed5 = new QCheckBox(widgetFile);
    printed5->setObjectName(QString::fromUtf8("printed5"));
    printed5->setGeometry(QRect(320, 174, 26, 22));
    printed5->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/printed.png);  \n}  \n"));
    pageWidget = new QWidget(widgetFile);
    pageWidget->setObjectName(QString::fromUtf8("pageWidget"));
    pageWidget->setGeometry(QRect(580, 2, 101, 311));
    pageWidget->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;"));
    label = new QToolButton(pageWidget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(0, 92, 101, 51));
    label->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-color: #3E3E3E;\nborder: 0px;\ncolor:#FFFFFF;\nfont:24px;\nfont-weight:bold;\n}\n"));
    label->setIconSize(QSize(60, 60));
    label->setToolButtonStyle(Qt::ToolButtonTextOnly);
    up = new QToolButton(pageWidget);
    up->setObjectName(QString::fromUtf8("up"));
    up->setGeometry(QRect(10, 4, 80, 81));
    up->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color: #3E3E3E;\n\tbackground-image: url(:/res/icon/build/previous.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/build/previous_c.png);\n}\nQToolButton:released{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/build/previous.png);\n}\nQToolButton:disabled{\nborder:0px;\nbackground-color:#3E3E3E;\nbackground-image: url(:/res/icon/build/previous_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/build/previous.png);\n}"));
    up->setIconSize(QSize(60, 60));
    up->setToolButtonStyle(Qt::ToolButtonIconOnly);
    down = new QToolButton(pageWidget);
    down->setObjectName(QString::fromUtf8("down"));
    down->setGeometry(QRect(11, 136, 80, 81));
    down->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color: #3E3E3E;\n\tbackground-image: url(:/res/icon/build/next.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/build/next_c.png);\n}\nQToolButton:released{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/build/next.png);\n}\nQToolButton:disabled{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/build/next_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/build/next.png);\n}\n"));
    down->setIconSize(QSize(60, 60));
    down->setToolButtonStyle(Qt::ToolButtonIconOnly);
    label2->raise();
    tbtn2->raise();
    tbtn3->raise();
    tbtn4->raise();
    tbtn5->raise();
    printed2->raise();
    label3->raise();
    label6->raise();
    box3->raise();
    printed4->raise();
    tbtn1->raise();
    printed3->raise();
    label4->raise();
    label5->raise();
    label1->raise();
    box1->raise();
    box4->raise();
    tbtn6->raise();
    printed1->raise();
    printed5->raise();
    printed6->raise();
    box2->raise();
    box5->raise();
    box6->raise();
    pageWidget->raise();
    back->raise();
    groupBox = new QGroupBox(ShowFileList);
    groupBox->setObjectName(QString::fromUtf8("groupBox"));
    groupBox->setGeometry(QRect(410, -2, 290, 60));
    groupBox->setStyleSheet(QString::fromUtf8("font:20px;color:#FFFFFF;border:0px;\nbackground-color:#3E3E3E"));
    groupBox->setAlignment(Qt::AlignCenter);
    select = new QToolButton(groupBox);
    select->setObjectName(QString::fromUtf8("select"));
    select->setGeometry(QRect(230, 0, 60, 60));
    select->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/build/List_edit.png);\nbackground-repeat: no-repeat;\nbackground-position: center;\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/build/List_edit_c.png);\nbackground-repeat: no-repeat;\nbackground-position: center;\n}"));
    listChara = new QToolButton(groupBox);
    listChara->setObjectName(QString::fromUtf8("listChara"));
    listChara->setGeometry(QRect(90, 0, 60, 60));
    listChara->setStyleSheet(QString::fromUtf8("font:18px;\ncolor:#FFFFFF;\nborder:0px;"));
    QIcon icon1;
    icon1.addFile(QString::fromUtf8(":/res/icon/build/charA.png"), QSize(), QIcon::Normal, QIcon::Off);
    listChara->setIcon(icon1);
    listChara->setIconSize(QSize(68, 68));
    listTime = new QToolButton(groupBox);
    listTime->setObjectName(QString::fromUtf8("listTime"));
    listTime->setGeometry(QRect(160, 0, 60, 60));
    listTime->setStyleSheet(QString::fromUtf8("font:18px;\ncolor:#FFFFFF;\nborder:0px;"));
    QIcon icon2;
    icon2.addFile(QString::fromUtf8(":/res/icon/build/timeD.png"), QSize(), QIcon::Normal, QIcon::Off);
    listTime->setIcon(icon2);
    listTime->setIconSize(QSize(68, 68));
    listChara->raise();
    listTime->raise();
    select->raise();
    groupBox2 = new QGroupBox(ShowFileList);
    groupBox2->setObjectName(QString::fromUtf8("groupBox2"));
    groupBox2->setGeometry(QRect(410, -2, 290, 60));
    groupBox2->setStyleSheet(QString::fromUtf8("font:20px;\ncolor:#FFFFFF;\nborder:0px;\nbackground-color:#3E3E3E"));
    groupBox2->setAlignment(Qt::AlignCenter);
    selectCancel = new QToolButton(groupBox2);
    selectCancel->setObjectName(QString::fromUtf8("selectCancel"));
    selectCancel->setGeometry(QRect(230, 0, 60, 60));
    selectCancel->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/build/cancel.png);\nbackground-repeat: no-repeat;\nbackground-position: center;\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/build/cancel.png);\nbackground-repeat: no-repeat;\nbackground-position: center;\n}"));
    deleteBtn = new QToolButton(groupBox2);
    deleteBtn->setObjectName(QString::fromUtf8("deleteBtn"));
    deleteBtn->setGeometry(QRect(160, 0, 60, 60));
    deleteBtn->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/delete.png);\n}\nQToolButton:pressed{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/delete_c.png);\n}\nQToolButton:released{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/delete.png);\n}"));
    copyBtn = new QToolButton(groupBox2);
    copyBtn->setObjectName(QString::fromUtf8("copyBtn"));
    copyBtn->setGeometry(QRect(90, 0, 60, 60));
    copyBtn->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/copy.png);\n}\nQToolButton:pressed{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/copy_c.png);\n}\nQToolButton:released{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/copy.png);\n}"));
    selectAllBtn = new QToolButton(groupBox2);
    selectAllBtn->setObjectName(QString::fromUtf8("selectAllBtn"));
    selectAllBtn->setGeometry(QRect(20, 0, 60, 60));
    selectAllBtn->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/build/select.png);\nbackground-repeat: no-repeat;\nbackground-position: center;"));
    widget_2 = new QWidget(ShowFileList);
    widget_2->setObjectName(QString::fromUtf8("widget_2"));
    widget_2->setGeometry(QRect(10, 0, 691, 60));
    widget_2->setStyleSheet(QString::fromUtf8("border-bottom:2px solid rgb(85, 87, 83);background-color:#3E3E3E"));
    local = new QToolButton(widget_2);
    local->setObjectName(QString::fromUtf8("local"));
    local->setGeometry(QRect(0, 0, 115, 60));
    local->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/build/local.png);\nbackground-color: #3E3E3E;\nborder:0px;\nborder-bottom:2px solid rgb(85, 87, 83);\n"));
    usb = new QToolButton(widget_2);
    usb->setObjectName(QString::fromUtf8("usb"));
    usb->setGeometry(QRect(130, 0, 115, 60));
    usb->setStyleSheet(QString::fromUtf8("QToolButton\n{\nbackground-image: url(:/res/icon/build/usb.png);\nbackground-color: #3E3E3E;\nborder:0px;\nborder-bottom:2px solid rgb(85, 87, 83);\n}\nQToolButton:pressed\n{\nbackground-image: url(:/res/icon/filament/usb_c.png);\nbackground-color: #3E3E3E;\nborder:0px;\nborder-bottom:2px solid #328DF8;\n}"));
    usb->raise();
    local->raise();
    widget->raise();
    widget_2->raise();
    groupBox2->raise();
    groupBox->raise();

    retranslateUi(ShowFileList);

    QMetaObject::connectSlotsByName(ShowFileList);
}

