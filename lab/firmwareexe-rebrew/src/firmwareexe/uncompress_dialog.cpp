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

class Ui_UncompressDialog {
public:
    QWidget *widget;
    QLabel *label;
    QLabel *showMessage;

    void setupUi(QDialog *UncompressDialog) {
        if (UncompressDialog->objectName().isEmpty())
            UncompressDialog->setObjectName(QString::fromUtf8("UncompressDialog"));
        UncompressDialog->resize(800, 480);
        UncompressDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
        widget = new QWidget(UncompressDialog);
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

        retranslateUi(UncompressDialog);

        QMetaObject::connectSlotsByName(UncompressDialog);
    }

    void retranslateUi(QDialog *UncompressDialog) {
        UncompressDialog->setWindowTitle(QApplication::translate("UncompressDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        label->setText(QString());
        showMessage->setText(QApplication::translate("UncompressDialog", "waiting", 0, QApplication::UnicodeUTF8));
    }
};

namespace Ui {
    class UncompressDialog : public Ui_UncompressDialog {};
}

class UncompressDialog : public QDialog {
public:
    static UncompressDialog *instUncompressDialog;
    explicit UncompressDialog(QString msg, QWidget *parent = 0);
    ~UncompressDialog();

private:
    Ui::UncompressDialog *ui;
    QMovie *m_movie;
    QString m_msg;
    bool b0;
    bool b1;
    bool b2;
    bool b3;
    bool b4;
    bool b5;
};

UncompressDialog *UncompressDialog::instUncompressDialog = 0;

// ADDRESS: FIRMWAREEXE 0x0003912c
// SYMBOL: _GLOBAL__sub_I__ZN16UncompressDialog20instUncompressDialogE
void _uncompress_dialog_init_anchor() {}

// ADDRESS: FIRMWAREEXE 0x00251df8
// SYMBOL: _ZN16UncompressDialogD2Ev
UncompressDialog::~UncompressDialog() {
    qCritical() << "../source/dialog/uncompressDialog.cpp" << "~UncompressDialog";
    if (m_movie != 0) {
        delete m_movie;
        m_movie = 0;
    }
    instUncompressDialog = 0;
    delete ui;
}

// ADDRESS: FIRMWAREEXE 0x00251fe8
// SYMBOL: _ZN16UncompressDialogC2E7QStringP7QWidget
UncompressDialog::UncompressDialog(QString msg, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::UncompressDialog)
{
    qCritical() << "../source/dialog/uncompressDialog.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    instUncompressDialog = this;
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
