#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QMovie>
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

class Ui_WaitMovieDialog {
public:
    QWidget *widget;
    QLabel *label;
    QLabel *showMessage;

    void setupUi(QDialog *WaitMovieDialog) {
        if (WaitMovieDialog->objectName().isEmpty())
            WaitMovieDialog->setObjectName(QString::fromUtf8("WaitMovieDialog"));
        WaitMovieDialog->resize(800, 480);
        WaitMovieDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
        widget = new QWidget(WaitMovieDialog);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(150, 130, 500, 171));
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

        retranslateUi(WaitMovieDialog);

        QMetaObject::connectSlotsByName(WaitMovieDialog);
    }

    void retranslateUi(QDialog *WaitMovieDialog) {
        WaitMovieDialog->setWindowTitle(QApplication::translate("WaitMovieDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        label->setText(QString());
        showMessage->setText(QApplication::translate("WaitMovieDialog", "waiting", 0, QApplication::UnicodeUTF8));
    }
};

namespace Ui {
    class WaitMovieDialog : public Ui_WaitMovieDialog {};
}

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    explicit WaitMovieDialog(QString msg, QWidget *parent = 0);
    ~WaitMovieDialog();

private:
    Ui::WaitMovieDialog *ui;
    QMovie *m_movie;
    QString m_msg;
    bool b0;
    bool b1;
    bool b2;
    bool b3;
    bool b4;
    bool b5;
};

WaitMovieDialog *WaitMovieDialog::instWaitMovieDialog = 0;

// ADDRESS: FIRMWAREEXE 0x00036350
// SYMBOL: _GLOBAL__sub_I__ZN15WaitMovieDialog19instWaitMovieDialogE
void _wait_movie_init_anchor() {}

// ADDRESS: FIRMWAREEXE 0x000d2130
// SYMBOL: _ZN15WaitMovieDialogD2Ev
WaitMovieDialog::~WaitMovieDialog() {
    qCritical() << "../source/dialog/waitMovieDialog.cpp" << "~WaitMovieDialog";
    if (m_movie != 0) {
        delete m_movie;
        m_movie = 0;
    }
    instWaitMovieDialog = 0;
    delete ui;
}

// ADDRESS: FIRMWAREEXE 0x000d2320
// SYMBOL: _ZN15WaitMovieDialogC1E7QStringP7QWidget
WaitMovieDialog::WaitMovieDialog(QString msg, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::WaitMovieDialog)
{
    qCritical() << "../source/dialog/waitMovieDialog.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    instWaitMovieDialog = this;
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
