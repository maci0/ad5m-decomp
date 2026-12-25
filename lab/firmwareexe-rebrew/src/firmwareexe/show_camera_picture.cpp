#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QPair>
#include <QtCore/QRect>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QCheckBox>
#include <QtGui/QDialog>
#include <QtGui/QGroupBox>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <string>
#include <vector>

namespace mqtt {
static const std::string VERSION = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
}

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

enum ShowCameraImageVideo {
    ShowCamera_Image = 0,
    ShowCamera_Video = 1
};

namespace ffsdk {
struct FileInfo {
    int type;
    int field_04;
    int field_08;
    std::string path;
    std::string name;
};
}

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
};

class SelectDialog : public QDialog {
public:
    static SelectDialog *instSelectDialog;
};

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    explicit ConfirmDialog(Icon_Type icon, QString text, QString okText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString text);
private:
    uint8_t pad[0x18 - sizeof(QDialog)];
};

class Ui_ShowCameraPicture {
public:
    QWidget *dataWidget;
    QLabel *label_3;
    QWidget *widget;
    QToolButton *label;
    QToolButton *up;
    QToolButton *down;
    QToolButton *back;
    QToolButton *tbtn1;
    QLabel *label1;
    QToolButton *tbtn3;
    QToolButton *tbtn2;
    QLabel *label3;
    QCheckBox *box3;
    QCheckBox *box1;
    QCheckBox *box2;
    QLabel *label2;
    QLabel *label4;
    QToolButton *tbtn4;
    QCheckBox *box4;
    QPushButton *widgetTip;
    QGroupBox *groupBox2;
    QToolButton *selectCancel;
    QToolButton *deleteBtn;
    QToolButton *copyBtn;
    QToolButton *selectAllBtn;
    QGroupBox *groupBox;
    QToolButton *select;
    QToolButton *listChara;
    QToolButton *listTime;

    void setupUi(QDialog *ShowCameraPicture);
    void retranslateUi(QDialog *ShowCameraPicture);
};


namespace Ui {
class ShowCameraPicture : public Ui_ShowCameraPicture {};
}

class ShowCameraPicture : public QDialog {
public:
    static ShowCameraPicture *instShowCameraPicture;

    uint8_t pad_14[0x18 - sizeof(QDialog)];
    QList<QString> m_selectedList;
    QList<QPair<QString, QString> > m_pairList;
    Ui::ShowCameraPicture *ui;
    std::vector<ffsdk::FileInfo> m_files;
    ShowCameraImageVideo m_mode;
    QString m_curPath;
    QPushButton *m_picBtns[4];
    QCheckBox *m_checkBoxes[4];
    QLabel *m_labels[4];
    int m_field68;
    int m_page;
    int m_field70;
    int m_field74;
    int m_field78;
    bool m_bSelectMode;
    bool m_bSelectAll;

    ~ShowCameraPicture();
    void oneButtonDialogShow(QString text, QString okText);
    void on_selectAllBtn_clicked();
    std::vector<std::string> currentSuffix();
};

void CameraCopyProgressCB(int, int) {}

// ADDRESS: FIRMWAREEXE 0x00037b38
// SYMBOL: _GLOBAL__sub_I__Z20CameraCopyProgressCBii
void _show_camera_picture_init_anchor() {}

// ADDRESS: FIRMWAREEXE 0x00174914
// SYMBOL: _ZN20Ui_ShowCameraPicture13retranslateUiEP7QDialog
void Ui_ShowCameraPicture::retranslateUi(QDialog *ShowCameraPicture) {
    ShowCameraPicture->setWindowTitle(QApplication::translate("ShowCameraPicture", "Dialog", 0, QApplication::UnicodeUTF8));
    label_3->setText(QString());
    label->setText(QApplication::translate("ShowCameraPicture", "1 / 2", 0, QApplication::UnicodeUTF8));
    up->setText(QString());
    down->setText(QString());
    back->setText(QString());
    tbtn1->setText(QString());
    label1->setText(QApplication::translate("ShowCameraPicture", "TextLabel", 0, QApplication::UnicodeUTF8));
    tbtn3->setText(QString());
    tbtn2->setText(QString());
    label3->setText(QApplication::translate("ShowCameraPicture", "TextLabel", 0, QApplication::UnicodeUTF8));
    box3->setText(QApplication::translate("ShowCameraPicture", "CheckBox", 0, QApplication::UnicodeUTF8));
    box1->setText(QApplication::translate("ShowCameraPicture", "CheckBox", 0, QApplication::UnicodeUTF8));
    box2->setText(QApplication::translate("ShowCameraPicture", "CheckBox", 0, QApplication::UnicodeUTF8));
    label2->setText(QApplication::translate("ShowCameraPicture", "TextLabel", 0, QApplication::UnicodeUTF8));
    label4->setText(QApplication::translate("ShowCameraPicture", "TextLabel", 0, QApplication::UnicodeUTF8));
    tbtn4->setText(QString());
    box4->setText(QApplication::translate("ShowCameraPicture", "CheckBox", 0, QApplication::UnicodeUTF8));
    widgetTip->setText(QApplication::translate("ShowCameraPicture", "Pictures", 0, QApplication::UnicodeUTF8));
    groupBox2->setTitle(QString());
    selectCancel->setText(QString());
    deleteBtn->setText(QString());
    copyBtn->setText(QString());
    selectAllBtn->setText(QString());
    groupBox->setTitle(QString());
    select->setText(QString());
    listChara->setText(QApplication::translate("ShowCameraPicture", "Chara", 0, QApplication::UnicodeUTF8));
    listTime->setText(QApplication::translate("ShowCameraPicture", "Time", 0, QApplication::UnicodeUTF8));
}


// ADDRESS: FIRMWAREEXE 0x00174da0
// SYMBOL: _ZN20Ui_ShowCameraPicture7setupUiEP7QDialog
void Ui_ShowCameraPicture::setupUi(QDialog *ShowCameraPicture) {
    if (ShowCameraPicture->objectName().isEmpty())
        ShowCameraPicture->setObjectName(QString::fromUtf8("ShowCameraPicture"));
    ShowCameraPicture->resize(440, 353);
    ShowCameraPicture->setStyleSheet(QString::fromUtf8("background-color: #303030"));
    dataWidget = new QWidget(ShowCameraPicture);
    dataWidget->setObjectName(QString::fromUtf8("dataWidget"));
    dataWidget->setGeometry(QRect(3, 3, 435, 353));
    dataWidget->setStyleSheet(QString::fromUtf8("background-color:#303030;\nborder:none;\nborder-radius:10px;"));
    label_3 = new QLabel(dataWidget);
    label_3->setObjectName(QString::fromUtf8("label_3"));
    label_3->setGeometry(QRect(20, 60, 400, 2));
    label_3->setStyleSheet(QString::fromUtf8("background-color: #4B4B4B;"));
    widget = new QWidget(dataWidget);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(335, 80, 81, 291));
    widget->setStyleSheet(QString::fromUtf8("background-color:#303030;"));
    label = new QToolButton(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(-6, 80, 101, 51));
    label->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-color:#303030;\nborder: 0px;\ncolor:#FFFFFF;\nfont:24px;\nfont-weight:bold;\n}\n"));
    label->setIconSize(QSize(60, 60));
    label->setToolButtonStyle(Qt::ToolButtonTextOnly);
    up = new QToolButton(widget);
    up->setObjectName(QString::fromUtf8("up"));
    up->setGeometry(QRect(4, -20, 80, 81));
    up->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color:#303030;\n\tbackground-image: url(:/res/icon/build/previous.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color:#303030;\nbackground-image: url(:/res/icon/build/previous_c.png);\n}\nQToolButton:released{\nborder:0px;\nbackground-color:#303030;\nbackground-image: url(:/res/icon/build/previous.png);\n}\nQToolButton:disabled{\nborder:0px;\nbackground-color:#303030;\nbackground-image: url(:/res/icon/build/previous_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nbackground-color:#303030;\nbackground-image: url(:/res/icon/build/previous.png);\n}"));
    up->setIconSize(QSize(60, 60));
    up->setToolButtonStyle(Qt::ToolButtonIconOnly);
    down = new QToolButton(widget);
    down->setObjectName(QString::fromUtf8("down"));
    down->setGeometry(QRect(5, 130, 80, 71));
    down->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color:#303030;\n\tbackground-image: url(:/res/icon/build/next.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color:#303030;\nbackground-image: url(:/res/icon/build/next_c.png);\n}\nQToolButton:released{\nborder:0px;\nbackground-color: #303030;\nbackground-image: url(:/res/icon/build/next.png);\n}\nQToolButton:disabled{\nborder:0px;\nbackground-color:#303030;\nbackground-image: url(:/res/icon/build/next_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nbackground-color:#303030;\nbackground-image: url(:/res/icon/build/next.png);\n}\n"));
    down->setIconSize(QSize(60, 60));
    down->setToolButtonStyle(Qt::ToolButtonIconOnly);
    back = new QToolButton(widget);
    back->setObjectName(QString::fromUtf8("back"));
    back->setGeometry(QRect(0, 214, 91, 61));
    back->setStyleSheet(QString::fromUtf8("border:0px;\nfont:18px;\ncolor:#FFFFFF;\n"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/build/back.png"), QSize(), QIcon::Normal, QIcon::Off);
    back->setIcon(icon);
    back->setIconSize(QSize(64, 64));
    tbtn1 = new QToolButton(dataWidget);
    tbtn1->setObjectName(QString::fromUtf8("tbtn1"));
    tbtn1->setGeometry(QRect(20, 66, 150, 115));
    tbtn1->setStyleSheet(QString::fromUtf8("color:#000000;\nbackground-color: #FFFFFF;\nborder-top:1px solid;\nborder-left:1px solid;\nborder-right:1px solid;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
    QIcon icon1;
    icon1.addFile(QString::fromUtf8(":/res/icon/Folder.png"), QSize(), QIcon::Normal, QIcon::Off);
    tbtn1->setIcon(icon1);
    tbtn1->setIconSize(QSize(150, 120));
    tbtn1->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    label1 = new QLabel(dataWidget);
    label1->setObjectName(QString::fromUtf8("label1"));
    label1->setGeometry(QRect(20, 180, 151, 31));
    label1->setStyleSheet(QString::fromUtf8("border:0px;\ncolor:#FFFFFF;\nfont:16px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
    label1->setAlignment(Qt::AlignCenter);
    tbtn3 = new QToolButton(dataWidget);
    tbtn3->setObjectName(QString::fromUtf8("tbtn3"));
    tbtn3->setGeometry(QRect(20, 210, 150, 115));
    tbtn3->setStyleSheet(QString::fromUtf8("color:#000000;\nbackground-color: #FFFFFF;\nborder-top:1px solid;\nborder-left:1px solid;\nborder-right:1px solid;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
    tbtn2 = new QToolButton(dataWidget);
    tbtn2->setObjectName(QString::fromUtf8("tbtn2"));
    tbtn2->setGeometry(QRect(180, 66, 150, 115));
    tbtn2->setStyleSheet(QString::fromUtf8("color:#000000;\nbackground-color: #FFFFFF;\nborder-top:1px solid;\nborder-left:1px solid;\nborder-right:1px solid;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
    QIcon icon2;
    icon2.addFile(QString::fromUtf8(":/res/icon/print.jpg"), QSize(), QIcon::Normal, QIcon::Off);
    tbtn2->setIcon(icon2);
    tbtn2->setIconSize(QSize(150, 120));
    label3 = new QLabel(dataWidget);
    label3->setObjectName(QString::fromUtf8("label3"));
    label3->setGeometry(QRect(20, 320, 151, 31));
    label3->setStyleSheet(QString::fromUtf8("border:0px;\ncolor:#FFFFFF;\nfont:16px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
    label3->setAlignment(Qt::AlignCenter);
    box3 = new QCheckBox(dataWidget);
    box3->setObjectName(QString::fromUtf8("box3"));
    box3->setGeometry(QRect(22, 215, 28, 28));
    box3->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);  \n}  \nborder:0px;"));
    box3->setChecked(true);
    box1 = new QCheckBox(dataWidget);
    box1->setObjectName(QString::fromUtf8("box1"));
    box1->setGeometry(QRect(22, 71, 28, 28));
    box1->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);\n}  \n\n\n"));
    box1->setChecked(true);
    box2 = new QCheckBox(dataWidget);
    box2->setObjectName(QString::fromUtf8("box2"));
    box2->setGeometry(QRect(182, 71, 28, 28));
    box2->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);  \n}  \nborder:0px;"));
    box2->setChecked(true);
    label2 = new QLabel(dataWidget);
    label2->setObjectName(QString::fromUtf8("label2"));
    label2->setGeometry(QRect(180, 180, 151, 31));
    label2->setStyleSheet(QString::fromUtf8("border:0px;\ncolor:#FFFFFF;\nfont:16px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
    label2->setAlignment(Qt::AlignCenter);
    label4 = new QLabel(dataWidget);
    label4->setObjectName(QString::fromUtf8("label4"));
    label4->setGeometry(QRect(180, 320, 151, 31));
    label4->setStyleSheet(QString::fromUtf8("border:0px;\ncolor:#FFFFFF;\nfont:16px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
    label4->setAlignment(Qt::AlignCenter);
    tbtn4 = new QToolButton(dataWidget);
    tbtn4->setObjectName(QString::fromUtf8("tbtn4"));
    tbtn4->setGeometry(QRect(180, 210, 150, 115));
    tbtn4->setStyleSheet(QString::fromUtf8("color:#000000;\nbackground-color: #FFFFFF;\nborder-top:1px solid;\nborder-left:1px solid;\nborder-right:1px solid;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
    box4 = new QCheckBox(dataWidget);
    box4->setObjectName(QString::fromUtf8("box4"));
    box4->setGeometry(QRect(182, 216, 28, 28));
    box4->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);  \n}  \nborder:0px;"));
    box4->setChecked(true);
    widgetTip = new QPushButton(dataWidget);
    widgetTip->setObjectName(QString::fromUtf8("widgetTip"));
    widgetTip->setGeometry(QRect(20, 4, 151, 51));
    widgetTip->setStyleSheet(QString::fromUtf8("QPushButton{color:#FFFFFF;\nfont:20px;\nborder:none;\nbackground-color:#303030;\ntext-align:left;\n}\nQPushButton:focus{outline:none;}"));
    widgetTip->setIconSize(QSize(28, 28));
    groupBox2 = new QGroupBox(dataWidget);
    groupBox2->setObjectName(QString::fromUtf8("groupBox2"));
    groupBox2->setGeometry(QRect(140, 0, 290, 60));
    groupBox2->setStyleSheet(QString::fromUtf8("font:20px;\ncolor:#FFFFFF;\nborder:0px;\nbackground-color:#303030"));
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
    groupBox = new QGroupBox(dataWidget);
    groupBox->setObjectName(QString::fromUtf8("groupBox"));
    groupBox->setGeometry(QRect(132, 0, 290, 60));
    groupBox->setStyleSheet(QString::fromUtf8("font:20px;color:#FFFFFF;border:0px;\nbackground-color:#303030"));
    groupBox->setAlignment(Qt::AlignCenter);
    select = new QToolButton(groupBox);
    select->setObjectName(QString::fromUtf8("select"));
    select->setGeometry(QRect(230, 0, 60, 60));
    select->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/build/List_edit.png);\nbackground-repeat: no-repeat;\nbackground-position: center;\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/build/List_edit_c.png);\nbackground-repeat: no-repeat;\nbackground-position: center;\n}"));
    listChara = new QToolButton(groupBox);
    listChara->setObjectName(QString::fromUtf8("listChara"));
    listChara->setGeometry(QRect(90, 0, 60, 60));
    listChara->setStyleSheet(QString::fromUtf8("font:18px;\ncolor:#FFFFFF;\nborder:0px;"));
    QIcon icon3;
    icon3.addFile(QString::fromUtf8(":/res/icon/build/charA.png"), QSize(), QIcon::Normal, QIcon::Off);
    listChara->setIcon(icon3);
    listChara->setIconSize(QSize(68, 68));
    listTime = new QToolButton(groupBox);
    listTime->setObjectName(QString::fromUtf8("listTime"));
    listTime->setGeometry(QRect(160, 0, 60, 60));
    listTime->setStyleSheet(QString::fromUtf8("font:18px;\ncolor:#FFFFFF;\nborder:0px;"));
    QIcon icon4;
    icon4.addFile(QString::fromUtf8(":/res/icon/build/timeD.png"), QSize(), QIcon::Normal, QIcon::Off);
    listTime->setIcon(icon4);
    listTime->setIconSize(QSize(68, 68));
    listChara->raise();
    listTime->raise();
    select->raise();
    widget->raise();
    tbtn1->raise();
    label1->raise();
    tbtn3->raise();
    tbtn2->raise();
    label3->raise();
    box3->raise();
    box1->raise();
    label2->raise();
    tbtn4->raise();
    box4->raise();
    label4->raise();
    box2->raise();
    groupBox->raise();
    groupBox2->raise();
    widgetTip->raise();
    label_3->raise();

    retranslateUi(ShowCameraPicture);

    QMetaObject::connectSlotsByName(ShowCameraPicture);
}

