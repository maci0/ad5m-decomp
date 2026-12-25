#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

class LcdProtect : public QDialog {
public:
    static LcdProtect *instLcdProtect;
};

class Ui_OneLableDialog {
public:
    QWidget *widget;
    QLabel *label;

    void setupUi(QDialog *OneLableDialog) {
        if (OneLableDialog->objectName().isEmpty())
            OneLableDialog->setObjectName(QString::fromUtf8("OneLableDialog"));
        OneLableDialog->resize(800, 480);
        OneLableDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
        widget = new QWidget(OneLableDialog);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(150, 104, 500, 231));
        widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
        label = new QLabel(widget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(20, 10, 461, 211));
        label->setStyleSheet(QString::fromUtf8("font:24px;\ncolor:#000000"));
        label->setAlignment(Qt::AlignCenter);
        label->setWordWrap(true);

        retranslateUi(OneLableDialog);

        QMetaObject::connectSlotsByName(OneLableDialog);
    }

    void retranslateUi(QDialog *OneLableDialog) {
        OneLableDialog->setWindowTitle(QApplication::translate("OneLableDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        label->setText(QString());
    }
};

namespace Ui {
    class OneLableDialog : public Ui_OneLableDialog {};
}

class OneLableDialog : public QDialog {
public:
    static OneLableDialog *instOneLableDialog;
    explicit OneLableDialog(QString msg, QWidget *parent = 0);
    ~OneLableDialog();

private:
    Ui::OneLableDialog *ui;
    QString m_message;
};

OneLableDialog *OneLableDialog::instOneLableDialog = 0;

// ADDRESS: FIRMWAREEXE 0x000365c4
// SYMBOL: _GLOBAL__sub_I__ZN14OneLableDialog18instOneLableDialogE
void _one_lable_init_anchor() {}

// ADDRESS: FIRMWAREEXE 0x000e48e8
// SYMBOL: _ZN14OneLableDialogD2Ev
OneLableDialog::~OneLableDialog() {
    qCritical() << "../source/dialog/oneLableDialog.cpp" << "~OneLableDialog";
    instOneLableDialog = 0;
    delete ui;
}

// ADDRESS: FIRMWAREEXE 0x000e4acc
// SYMBOL: _ZN14OneLableDialogC1E7QStringP7QWidget
OneLableDialog::OneLableDialog(QString msg, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::OneLableDialog)
{
    qCritical() << "../source/dialog/oneLableDialog.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    instOneLableDialog = this;
    ui->label->setText(msg);
    move(0, 0);
    if (LcdProtect::instLcdProtect != 0) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents();
    }
}
