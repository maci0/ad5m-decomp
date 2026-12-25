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

class Ui_PreBuild {
public:
    QWidget *dataWidget;
    QLabel *picture;
    QToolButton *copy;
    QToolButton *print;
    QToolButton *remove;
    QToolButton *close;
    QToolButton *boxLevel;
    QPushButton *btnBoxLevel;
    QToolButton *up;
    QToolButton *down;
    QWidget *onePagewidget;
    QLabel *showTatleTime;
    QLabel *labelUsedMaterial;
    QLabel *showUsedMaterial;
    QLabel *showFilamentType;
    QLabel *labelTatleTime;
    QLabel *labelLayerHight;
    QLabel *labelLayerTotal;
    QLabel *showLayerTotal;
    QLabel *showLayerHight;
    QLabel *labelFill;
    QLabel *showFill;
    QLabel *labelFilamentType;
    QLabel *showTatleTime_2;
    QLabel *labelPlateTemp;
    QLabel *showTatleTime_3;
    QLabel *labelNozzleTemp;

    void setupUi(QDialog *PreBuild);
    void retranslateUi(QDialog *PreBuild);
};


// ADDRESS: FIRMWAREEXE 0x000a05f4
// SYMBOL: _ZN11Ui_PreBuild13retranslateUiEP7QDialog
void Ui_PreBuild::retranslateUi(QDialog *PreBuild) {
    PreBuild->setWindowTitle(QApplication::translate("PreBuild", "Dialog", 0, QApplication::UnicodeUTF8));
    picture->setText(QString());
    copy->setText(QString());
    print->setText(QString());
    remove->setText(QString());
    close->setText(QApplication::translate("PreBuild", "Printer Info", 0, QApplication::UnicodeUTF8));
    boxLevel->setText(QString());
    btnBoxLevel->setText(QApplication::translate("PreBuild", "Leveling", 0, QApplication::UnicodeUTF8));
    up->setText(QString());
    down->setText(QString());
    showTatleTime->setText(QString());
    labelUsedMaterial->setText(QApplication::translate("PreBuild", "0.00", 0, QApplication::UnicodeUTF8));
    showUsedMaterial->setText(QString());
    showFilamentType->setText(QString());
    labelTatleTime->setText(QApplication::translate("PreBuild", "0", 0, QApplication::UnicodeUTF8));
    labelLayerHight->setText(QApplication::translate("PreBuild", "0.00mm", 0, QApplication::UnicodeUTF8));
    labelLayerTotal->setText(QApplication::translate("PreBuild", "0", 0, QApplication::UnicodeUTF8));
    showLayerTotal->setText(QString());
    showLayerHight->setText(QString());
    labelFill->setText(QApplication::translate("PreBuild", "0", 0, QApplication::UnicodeUTF8));
    showFill->setText(QString());
    labelFilamentType->setText(QApplication::translate("PreBuild", "0", 0, QApplication::UnicodeUTF8));
    showTatleTime_2->setText(QString());
    labelPlateTemp->setText(QApplication::translate("PreBuild", "0", 0, QApplication::UnicodeUTF8));
    showTatleTime_3->setText(QString());
    labelNozzleTemp->setText(QApplication::translate("PreBuild", "0", 0, QApplication::UnicodeUTF8));
}


// ADDRESS: FIRMWAREEXE 0x000a0c60
// SYMBOL: _ZN11Ui_PreBuild7setupUiEP7QDialog
void Ui_PreBuild::setupUi(QDialog *PreBuild) {
    if (PreBuild->objectName().isEmpty())
        PreBuild->setObjectName(QString::fromUtf8("PreBuild"));
    PreBuild->resize(720, 430);
    PreBuild->setStyleSheet(QString::fromUtf8("background-color: #303030"));
    dataWidget = new QWidget(PreBuild);
    dataWidget->setObjectName(QString::fromUtf8("dataWidget"));
    dataWidget->setGeometry(QRect(10, 10, 421, 411));
    dataWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:10px;"));
    picture = new QLabel(dataWidget);
    picture->setObjectName(QString::fromUtf8("picture"));
    picture->setGeometry(QRect(40, 71, 220, 200));
    picture->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-repeat: no-repeat;\nbackground-position: center;\nborder-radius:0px;"));
    picture->setAlignment(Qt::AlignCenter);
    copy = new QToolButton(dataWidget);
    copy->setObjectName(QString::fromUtf8("copy"));
    copy->setGeometry(QRect(300, 104, 80, 80));
    copy->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preBuild/copy.png);\nbackground-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;\n\n"));
    copy->setToolButtonStyle(Qt::ToolButtonFollowStyle);
    print = new QToolButton(dataWidget);
    print->setObjectName(QString::fromUtf8("print"));
    print->setGeometry(QRect(300, 304, 80, 80));
    print->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nbackground-image: url(:/res/icon/preBuild/print.png);\nborder:0px;\nborder-radius:0px;\n"));
    print->setToolButtonStyle(Qt::ToolButtonFollowStyle);
    remove = new QToolButton(dataWidget);
    remove->setObjectName(QString::fromUtf8("remove"));
    remove->setGeometry(QRect(300, 194, 80, 80));
    remove->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preBuild/delete.png);\nbackground-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;\n"));
    remove->setToolButtonStyle(Qt::ToolButtonFollowStyle);
    close = new QToolButton(dataWidget);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(10, 10, 391, 51));
    close->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:20px;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:0px;\nbackground-color:#3E3E3E;\nborder-radius:0px;\nmargin-left:-20px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/guider/back.png"), QSize(), QIcon::Normal, QIcon::Off);
    close->setIcon(icon);
    close->setIconSize(QSize(68, 68));
    close->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    boxLevel = new QToolButton(dataWidget);
    boxLevel->setObjectName(QString::fromUtf8("boxLevel"));
    boxLevel->setGeometry(QRect(10, 342, 50, 60));
    boxLevel->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/settings/checked.png);\nbackground-color: #3E3E3E;\nborder:0px;\nbackground-repeat: no-repeat;\nbackground-position: center;\n}"));
    btnBoxLevel = new QPushButton(dataWidget);
    btnBoxLevel->setObjectName(QString::fromUtf8("btnBoxLevel"));
    btnBoxLevel->setGeometry(QRect(70, 342, 211, 60));
    btnBoxLevel->setStyleSheet(QString::fromUtf8("QPushButton\n{background-color: #3E3E3E;\nborder:0px;\ncolor:#FFFFFF;\nfont:25px;\ntext-align:left;\n}\nQPushButton:focus{\n\toutline:none;\n}"));
    up = new QToolButton(dataWidget);
    up->setObjectName(QString::fromUtf8("up"));
    up->setGeometry(QRect(52, 284, 100, 48));
    up->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color: #3E3E3E;\nborder-top-right-radius:0px;\nborder-bottom-right-radius:0px;\n\tbackground-image: url(:/res/icon/plater/previous.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color: #3E3E3E;\nborder-top-right-radius:0px;\nborder-bottom-right-radius:0px;\nbackground-image: url(:/res/icon/plater/previous_c.png);\n}\nQToolButton:released{\nborder:0px;\nborder-top-right-radius:0px;\nborder-bottom-right-radius:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/plater/previous.png);\n}\nQToolButton:disabled{\nborder:0px;\nborder-top-right-radius:0px;\nborder-bottom-right-radius:0px;\nbackground-color:#3E3E3E;\nbackground-image: url(:/res/icon/plater/previous_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nborder-top-right-radius:0px;\nborder-bottom-right-radius:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/plater/previous.png);\n}"));
    up->setIconSize(QSize(60, 60));
    up->setToolButtonStyle(Qt::ToolButtonIconOnly);
    down = new QToolButton(dataWidget);
    down->setObjectName(QString::fromUtf8("down"));
    down->setGeometry(QRect(152, 284, 100, 48));
    down->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nborder-top-left-radius:0px;\nborder-bottom-left-radius:0px;\nbackground-color: #3E3E3E;\n\tbackground-image: url(:/res/icon/plater/next.png);\n}\nQToolButton:pressed{\nborder:0px;\nborder-top-left-radius:0px;\nborder-bottom-left-radius:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/plater/next_c.png);\n}\nQToolButton:released{\nborder:0px;\nborder-top-left-radius:0px;\nborder-bottom-left-radius:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/plater/next.png);\n}\nQToolButton:disabled{\nborder:0px;\nborder-top-left-radius:0px;\nborder-bottom-left-radius:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/plater/next_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nborder-top-left-radius:0px;\nborder-bottom-left-radius:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/plater/next.png);\n}\n"));
    down->setIconSize(QSize(60, 60));
    down->setToolButtonStyle(Qt::ToolButtonIconOnly);
    onePagewidget = new QWidget(PreBuild);
    onePagewidget->setObjectName(QString::fromUtf8("onePagewidget"));
    onePagewidget->setGeometry(QRect(440, 10, 261, 411));
    onePagewidget->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-color:#3E3E3E;\nborder-radius:10px;"));
    showTatleTime = new QLabel(onePagewidget);
    showTatleTime->setObjectName(QString::fromUtf8("showTatleTime"));
    showTatleTime->setGeometry(QRect(5, 140, 60, 50));
    QFont font;
    font.setWeight(50);
    font.setStyle(QFont::Style(0));
    font.setWeight(50);
    showTatleTime->setFont(font);
    showTatleTime->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preview-03.png);\nborder:0px;\nborder-radius:0px;"));
    labelUsedMaterial = new QLabel(onePagewidget);
    labelUsedMaterial->setObjectName(QString::fromUtf8("labelUsedMaterial"));
    labelUsedMaterial->setGeometry(QRect(69, 304, 181, 30));
    labelUsedMaterial->setFont(font);
    labelUsedMaterial->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;\nborder-radius:0px;"));
    showUsedMaterial = new QLabel(onePagewidget);
    showUsedMaterial->setObjectName(QString::fromUtf8("showUsedMaterial"));
    showUsedMaterial->setGeometry(QRect(5, 290, 60, 50));
    showUsedMaterial->setFont(font);
    showUsedMaterial->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preview-06.png);\nborder:0px;\nborder-radius:0px;"));
    showFilamentType = new QLabel(onePagewidget);
    showFilamentType->setObjectName(QString::fromUtf8("showFilamentType"));
    showFilamentType->setGeometry(QRect(5, 90, 60, 50));
    showFilamentType->setFont(font);
    showFilamentType->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preview-05.png);\nborder:0px;\nborder-radius:0px;"));
    labelTatleTime = new QLabel(onePagewidget);
    labelTatleTime->setObjectName(QString::fromUtf8("labelTatleTime"));
    labelTatleTime->setGeometry(QRect(67, 154, 200, 30));
    labelTatleTime->setFont(font);
    labelTatleTime->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;\nborder-radius:0px;"));
    labelLayerHight = new QLabel(onePagewidget);
    labelLayerHight->setObjectName(QString::fromUtf8("labelLayerHight"));
    labelLayerHight->setGeometry(QRect(70, 353, 200, 30));
    labelLayerHight->setFont(font);
    labelLayerHight->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;\nborder-radius:0px;"));
    labelLayerTotal = new QLabel(onePagewidget);
    labelLayerTotal->setObjectName(QString::fromUtf8("labelLayerTotal"));
    labelLayerTotal->setGeometry(QRect(67, 252, 200, 30));
    labelLayerTotal->setFont(font);
    labelLayerTotal->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;\nborder-radius:0px;"));
    showLayerTotal = new QLabel(onePagewidget);
    showLayerTotal->setObjectName(QString::fromUtf8("showLayerTotal"));
    showLayerTotal->setGeometry(QRect(5, 240, 60, 50));
    showLayerTotal->setFont(font);
    showLayerTotal->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preview-09.png);\nborder:0px;\nborder-radius:0px;"));
    showLayerHight = new QLabel(onePagewidget);
    showLayerHight->setObjectName(QString::fromUtf8("showLayerHight"));
    showLayerHight->setGeometry(QRect(5, 340, 60, 60));
    showLayerHight->setFont(font);
    showLayerHight->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preview-10.png);\nborder:0px;\nborder-radius:0px;"));
    labelFill = new QLabel(onePagewidget);
    labelFill->setObjectName(QString::fromUtf8("labelFill"));
    labelFill->setGeometry(QRect(67, 203, 200, 30));
    labelFill->setFont(font);
    labelFill->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;\nborder-radius:0px;"));
    showFill = new QLabel(onePagewidget);
    showFill->setObjectName(QString::fromUtf8("showFill"));
    showFill->setGeometry(QRect(5, 190, 60, 50));
    showFill->setFont(font);
    showFill->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preview-07.png);\nborder:0px;\nborder-radius:0px;"));
    labelFilamentType = new QLabel(onePagewidget);
    labelFilamentType->setObjectName(QString::fromUtf8("labelFilamentType"));
    labelFilamentType->setGeometry(QRect(70, 105, 180, 30));
    labelFilamentType->setFont(font);
    labelFilamentType->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;"));
    showTatleTime_2 = new QLabel(onePagewidget);
    showTatleTime_2->setObjectName(QString::fromUtf8("showTatleTime_2"));
    showTatleTime_2->setGeometry(QRect(20, 53, 30, 30));
    showTatleTime_2->setFont(font);
    showTatleTime_2->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preBuild/bed.png);\nborder:0px;\nborder-radius:0px;"));
    labelPlateTemp = new QLabel(onePagewidget);
    labelPlateTemp->setObjectName(QString::fromUtf8("labelPlateTemp"));
    labelPlateTemp->setGeometry(QRect(70, 54, 200, 30));
    labelPlateTemp->setFont(font);
    labelPlateTemp->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;\nborder-radius:0px;"));
    showTatleTime_3 = new QLabel(onePagewidget);
    showTatleTime_3->setObjectName(QString::fromUtf8("showTatleTime_3"));
    showTatleTime_3->setGeometry(QRect(20, 10, 30, 30));
    showTatleTime_3->setFont(font);
    showTatleTime_3->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preBuild/extruder.png);\nborder:0px;\nborder-radius:0px;"));
    labelNozzleTemp = new QLabel(onePagewidget);
    labelNozzleTemp->setObjectName(QString::fromUtf8("labelNozzleTemp"));
    labelNozzleTemp->setGeometry(QRect(70, 10, 200, 30));
    labelNozzleTemp->setFont(font);
    labelNozzleTemp->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;\nborder-radius:0px;"));

    retranslateUi(PreBuild);

    QMetaObject::connectSlotsByName(PreBuild);
}

