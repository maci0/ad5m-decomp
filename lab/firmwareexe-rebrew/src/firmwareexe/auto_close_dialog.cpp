#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

class LcdProtect : public QDialog {
public:
    static LcdProtect *instLcdProtect;
};

class Ui_AutoCloseDialog {
public:
    QWidget *widget;
    QLabel *label;

    void setupUi(QDialog *AutoCloseDialog) {
        if (AutoCloseDialog->objectName().isEmpty())
            AutoCloseDialog->setObjectName(QString::fromUtf8("AutoCloseDialog"));
        AutoCloseDialog->resize(800, 480);
        AutoCloseDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
        widget = new QWidget(AutoCloseDialog);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(150, 120, 500, 181));
        widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
        label = new QLabel(widget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(20, 10, 461, 151));
        label->setStyleSheet(QString::fromUtf8("font:24px;\ncolor:#000000"));
        label->setAlignment(Qt::AlignCenter);
        label->setWordWrap(true);

        retranslateUi(AutoCloseDialog);

        QMetaObject::connectSlotsByName(AutoCloseDialog);
    }

    void retranslateUi(QDialog *AutoCloseDialog) {
        AutoCloseDialog->setWindowTitle(QApplication::translate("AutoCloseDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        label->setText(QString());
    }
};

namespace Ui {
    class AutoCloseDialog : public Ui_AutoCloseDialog {};
}

class AutoCloseDialog : public QDialog {
public:
    static AutoCloseDialog *instAutoCloseDialog;
    explicit AutoCloseDialog(QString msg, int sec, QWidget *parent = 0);
    ~AutoCloseDialog();

private:
    Ui::AutoCloseDialog *ui;
    QString m_message;
};

AutoCloseDialog *AutoCloseDialog::instAutoCloseDialog = 0;

// ADDRESS: FIRMWAREEXE 0x000383c8
// SYMBOL: _GLOBAL__sub_I__ZN15AutoCloseDialog19instAutoCloseDialogE
void _auto_close_init_anchor() {}

// ADDRESS: FIRMWAREEXE 0x00198a70
// SYMBOL: _ZN15AutoCloseDialogD1Ev
AutoCloseDialog::~AutoCloseDialog() {
    qCritical() << "../source/dialog/autoCloseDialog.cpp" << "~AutoCloseDialog";
    instAutoCloseDialog = 0;
    delete ui;
}

// ADDRESS: FIRMWAREEXE 0x00198c54
// SYMBOL: _ZN15AutoCloseDialogC1E7QStringiP7QWidget
AutoCloseDialog::AutoCloseDialog(QString msg, int sec, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AutoCloseDialog)
{
    qCritical() << "../source/dialog/autoCloseDialog.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    instAutoCloseDialog = this;
    ui->label->setText(msg);
    move(0, 0);
    if (LcdProtect::instLcdProtect != 0) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents();
    }
    QTimer::singleShot(sec * 1000, this, SLOT(autoClose()));
}
