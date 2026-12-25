#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QLabel>
#include <QtGui/QMovie>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <string>

static const std::string LIB_NAME("Paho MQTT C++ (mqttpp) v. 1.2");
static const std::string COPYRIGHT("Copyright (c) 2013-2020 Frank Pagliughi");

class LcdProtect : public QDialog {
public:
    static LcdProtect *instLcdProtect;
};

class Ui_WaitMovieBtn {
public:
    QWidget *widget;
    QLabel *label;
    QLabel *showMessage;
    QToolButton *close;

    // ADDRESS: FIRMWAREEXE 0x0025ccf8
    // SYMBOL: _ZN15Ui_WaitMovieBtn7setupUiEP7QDialog
    void setupUi(QDialog *WaitMovieBtn) {
        if (WaitMovieBtn->objectName().isEmpty())
            WaitMovieBtn->setObjectName(QString::fromUtf8("WaitMovieBtn"));
        WaitMovieBtn->resize(800, 480);
        WaitMovieBtn->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
        widget = new QWidget(WaitMovieBtn);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(150, 80, 500, 271));
        widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
        label = new QLabel(widget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(230, 20, 40, 40));
        label->setStyleSheet(QString::fromUtf8("color:rgb(0,0,0);\nfont:20px;\nborder:0px;"));
        showMessage = new QLabel(widget);
        showMessage->setObjectName(QString::fromUtf8("showMessage"));
        showMessage->setGeometry(QRect(20, 70, 461, 91));
        showMessage->setStyleSheet(QString::fromUtf8("border:0px;\nfont:24px;\ncolor:#000000;"));
        showMessage->setAlignment(Qt::AlignCenter);
        close = new QToolButton(widget);
        close->setObjectName(QString::fromUtf8("close"));
        close->setGeometry(QRect(0, 190, 501, 79));
        QFont font;
        font.setBold(false);
        font.setStyle(QFont::StyleNormal);
        font.setWeight(50);
        close->setFont(font);
        close->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));

        retranslateUi(WaitMovieBtn);

        QMetaObject::connectSlotsByName(WaitMovieBtn);
    }

    void retranslateUi(QDialog *WaitMovieBtn) {
        WaitMovieBtn->setWindowTitle(QApplication::translate("WaitMovieBtn", "Dialog", 0, QApplication::UnicodeUTF8));
        label->setText(QString());
        showMessage->setText(QApplication::translate("WaitMovieBtn", "waiting", 0, QApplication::UnicodeUTF8));
        close->setText(QApplication::translate("WaitMovieBtn", "Ok", 0, QApplication::UnicodeUTF8));
    }
};

namespace Ui {
    class WaitMovieBtn : public Ui_WaitMovieBtn {};
}

class WaitMovieBtn : public QDialog {
public:
    static WaitMovieBtn *instWaitMovieBtn;
    explicit WaitMovieBtn(QString msg, QWidget *parent = 0);
    ~WaitMovieBtn();

private:
    Ui::WaitMovieBtn *ui;
    QMovie *m_movie;
    QString m_msg;
    bool b0;
    bool b1;
    bool b2;
    bool b3;
    bool b4;
    bool b5;
};

WaitMovieBtn *WaitMovieBtn::instWaitMovieBtn = 0;

// ADDRESS: FIRMWAREEXE 0x00039358
// SYMBOL: _GLOBAL__sub_I__ZN12WaitMovieBtn16instWaitMovieBtnE
void _wait_movie_btn_init_anchor() {}

// ADDRESS: FIRMWAREEXE 0x0025c7a4
// SYMBOL: _ZN12WaitMovieBtnD2Ev
WaitMovieBtn::~WaitMovieBtn() {
    qCritical() << "../source/dialog/waitMovieBtn.cpp" << "~WaitMovieBtn";
    if (m_movie != 0) {
        delete m_movie;
        m_movie = 0;
    }
    instWaitMovieBtn = 0;
    delete ui;
}

// ADDRESS: FIRMWAREEXE 0x0025c994
// SYMBOL: _ZN12WaitMovieBtnC2E7QStringP7QWidget
WaitMovieBtn::WaitMovieBtn(QString msg, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::WaitMovieBtn)
{
    qCritical() << "../source/dialog/waitMovieBtn.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    instWaitMovieBtn = this;
    m_movie = new QMovie(":/res/icon/loading.gif");
    ui->label->setMovie(m_movie);
    m_movie->start();
    ui->label->show();
    ui->showMessage->setText(msg);
    b0 = false;
    b1 = false;
    b3 = false;
    b2 = false;
    b4 = false;
    b5 = false;
    if (LcdProtect::instLcdProtect != 0) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents();
    }
}
