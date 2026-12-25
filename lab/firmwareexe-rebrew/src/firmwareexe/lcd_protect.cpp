#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

class Ui_LcdProtect {
public:
    QToolButton *btnClose;

    void setupUi(QDialog *LcdProtect) {
        if (LcdProtect->objectName().isEmpty())
            LcdProtect->setObjectName(QString::fromUtf8("LcdProtect"));
        LcdProtect->resize(800, 480);
        LcdProtect->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,10);"));
        btnClose = new QToolButton(LcdProtect);
        btnClose->setObjectName(QString::fromUtf8("btnClose"));
        btnClose->setGeometry(QRect(0, 0, 801, 481));
        btnClose->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/main/logo.gray.png);\nborder:0px;"));

        retranslateUi(LcdProtect);

        QMetaObject::connectSlotsByName(LcdProtect);
    }

    void retranslateUi(QDialog *LcdProtect) {
        LcdProtect->setWindowTitle(QApplication::translate("LcdProtect", "Dialog", 0, QApplication::UnicodeUTF8));
        btnClose->setText(QString());
    }
};

namespace Ui {
    class LcdProtect : public Ui_LcdProtect {};
}

class LcdProtect : public QDialog {
public:
    static LcdProtect *instLcdProtect;
    explicit LcdProtect(QWidget *parent = 0);
    ~LcdProtect();

private:
    Ui::LcdProtect *ui;
    QString m_str;
};

LcdProtect *LcdProtect::instLcdProtect = 0;

// ADDRESS: FIRMWAREEXE 0x00038738
// SYMBOL: _GLOBAL__sub_I__ZN10LcdProtect14instLcdProtectE
void _lcd_protect_init_anchor() {}

// ADDRESS: FIRMWAREEXE 0x001a9ef4
// SYMBOL: _ZN10LcdProtectD2Ev
LcdProtect::~LcdProtect() {
    qCritical() << "../source/dialog/lcdProtect.cpp" << __FUNCTION__;
    instLcdProtect = 0;
    delete ui;
}

// ADDRESS: FIRMWAREEXE 0x001aa0d4
// SYMBOL: _ZN10LcdProtectC1EP7QWidget
LcdProtect::LcdProtect(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::LcdProtect)
{
    qCritical() << "../source/dialog/lcdProtect.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Dialog);
    setAttribute(Qt::WA_DeleteOnClose);
    setStyleSheet("background-color: rgba(0, 0, 0,30);");
    instLcdProtect = this;
    move(0, 0);
}
