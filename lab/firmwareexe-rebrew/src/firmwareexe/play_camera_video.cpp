#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QDialog>
#include <QtGui/QFont>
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

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2,
    Icon_Type_3 = 3,
    Icon_Type_4 = 4
};

class Print : public QWidget {
public:
    static Print *instPrint;
};

class AutoCloseDialog : public QDialog {
public:
    static AutoCloseDialog *instAutoCloseDialog;
    explicit AutoCloseDialog(QString msg, int sec, QWidget *parent = 0);
private:
    uint8_t pad[0x1c - sizeof(QDialog)];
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

class Ui_PlayCameraVideo {
public:
    QWidget *dataWidget;
    QToolButton *playBtn;
    QToolButton *exportBtn;
    QToolButton *back;
    QLabel *label;
    QLabel *fileName;
    QToolButton *delectBtn;

    void setupUi(QDialog *PlayCameraVideo);

    void retranslateUi(QDialog *PlayCameraVideo) {
        PlayCameraVideo->setWindowTitle(QApplication::translate("PlayCameraVideo", "Dialog", 0, QApplication::UnicodeUTF8));
        playBtn->setText(QString());
        exportBtn->setText(QString());
        back->setText(QApplication::translate("PlayCameraVideo", "X", 0, QApplication::UnicodeUTF8));
        label->setText(QString());
        fileName->setText(QApplication::translate("PlayCameraVideo", "FileName", 0, QApplication::UnicodeUTF8));
        delectBtn->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x0017c7d8
// SYMBOL: _ZN18Ui_PlayCameraVideo7setupUiEP7QDialog
void Ui_PlayCameraVideo::setupUi(QDialog *PlayCameraVideo) {
    if (PlayCameraVideo->objectName().isEmpty())
        PlayCameraVideo->setObjectName(QString::fromUtf8("PlayCameraVideo"));
    PlayCameraVideo->resize(800, 480);
    PlayCameraVideo->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    dataWidget = new QWidget(PlayCameraVideo);
    dataWidget->setObjectName(QString::fromUtf8("dataWidget"));
    dataWidget->setGeometry(QRect(100, 60, 600, 350));
    dataWidget->setStyleSheet(QString::fromUtf8("background-color:#6C6C6C;\nborder:0px;\nborder-radius:15px;"));
    playBtn = new QToolButton(dataWidget);
    playBtn->setObjectName(QString::fromUtf8("playBtn"));
    playBtn->setGeometry(QRect(150, 160, 101, 101));
    playBtn->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/dialog/play.png);\nborder:0px;\nfont:20px;\n}\n"));
    playBtn->setIconSize(QSize(80, 80));
    exportBtn = new QToolButton(dataWidget);
    exportBtn->setObjectName(QString::fromUtf8("exportBtn"));
    exportBtn->setGeometry(QRect(380, 270, 61, 71));
    exportBtn->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/copy.png);\n}\nQToolButton:pressed{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/copy_c.png);\n}\nQToolButton:released{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/copy.png);\n}"));
    back = new QToolButton(dataWidget);
    back->setObjectName(QString::fromUtf8("back"));
    back->setGeometry(QRect(510, 3, 81, 61));
    back->setStyleSheet(QString::fromUtf8("font:40px;\ncolor:#FFFFFF\n"));
    label = new QLabel(dataWidget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(20, 70, 360, 270));
    fileName = new QLabel(dataWidget);
    fileName->setObjectName(QString::fromUtf8("fileName"));
    fileName->setGeometry(QRect(20, 20, 361, 31));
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
    font.setBold(false);
    font.setStyle(QFont::StyleNormal);
    font.setWeight(50);
    fileName->setFont(font);
    fileName->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 22px;"));
    fileName->setAlignment(Qt::AlignLeading | Qt::AlignLeft | Qt::AlignVCenter);
    delectBtn = new QToolButton(dataWidget);
    delectBtn->setObjectName(QString::fromUtf8("delectBtn"));
    delectBtn->setGeometry(QRect(470, 270, 71, 61));
    delectBtn->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/delete.png);\n}\nQToolButton:pressed{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/delete_c.png);\n}\nQToolButton:released{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/delete.png);\n}"));
    exportBtn->raise();
    fileName->raise();
    delectBtn->raise();
    label->raise();
    playBtn->raise();
    back->raise();

    retranslateUi(PlayCameraVideo);

    QMetaObject::connectSlotsByName(PlayCameraVideo);
}

namespace Ui {
    class PlayCameraVideo : public Ui_PlayCameraVideo {};
}

class PlayCameraVideo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static PlayCameraVideo *instPlayCameraVideo;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    ~PlayCameraVideo();

    void oneButtonDialogShow(Icon_Type icon, QString text);
    void on_playBtn_clicked();
    void setEnableBtn(bool enable);
    void playVideo();

private:
    QString m_filePath;          // +0x14
    Ui::PlayCameraVideo *ui;     // +0x18
};

PlayCameraVideo *PlayCameraVideo::instPlayCameraVideo = 0;

// ADDRESS: FIRMWAREEXE 0x0017885c
// SYMBOL: _ZN15PlayCameraVideoD2Ev
PlayCameraVideo::~PlayCameraVideo() {
    qCritical() << "../source/dialog/playCameraVideo.cpp" << "~PlayCameraVideo";
    instPlayCameraVideo = 0;
    delete ui;
}
