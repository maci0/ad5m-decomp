#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

class Ui_MakeImg {
public:
    QWidget *widget;

    void setupUi(QDialog *MakeImg) {
        if (MakeImg->objectName().isEmpty())
            MakeImg->setObjectName(QString::fromUtf8("MakeImg"));
        MakeImg->resize(800, 480);
        MakeImg->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
        widget = new QWidget(MakeImg);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(0, 0, 800, 480));
        widget->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/main/logo.png);"));

        retranslateUi(MakeImg);

        QMetaObject::connectSlotsByName(MakeImg);
    }

    void retranslateUi(QDialog *MakeImg) {
        MakeImg->setWindowTitle(QApplication::translate("MakeImg", "Dialog", 0, QApplication::UnicodeUTF8));
    }
};

namespace Ui {
    class MakeImg : public Ui_MakeImg {};
}

class MakeImg : public QDialog {
public:
    static MakeImg *instMakeImg;
    explicit MakeImg(QWidget *parent = 0);
    ~MakeImg();

private:
    Ui::MakeImg *ui;
};

MakeImg *MakeImg::instMakeImg = 0;

// ADDRESS: FIRMWAREEXE 0x001a88fc
// SYMBOL: _ZN7MakeImgD1Ev
MakeImg::~MakeImg() {
    qCritical() << "../source/dialog/makeImg.cpp" << "~MakeImg";
    instMakeImg = 0;
    delete ui;
}

// ADDRESS: FIRMWAREEXE 0x001a8ac0
// SYMBOL: _ZN7MakeImgC2EP7QWidget
MakeImg::MakeImg(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MakeImg)
{
    qCritical() << "../source/dialog/makeImg.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    instMakeImg = this;
    move(0, 0);
}
