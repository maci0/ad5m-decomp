#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QMovie>
#include <QtGui/QWidget>

class LcdProtect : public QDialog {
public:
    static LcdProtect *instLcdProtect;
};

class Ui_CloudDecompressingDialog {
public:
    QWidget *widget;
    QLabel *label_title;
    QLabel *label_loading;

    void setupUi(QDialog *CloudDecompressingDialog) {
        if (CloudDecompressingDialog->objectName().isEmpty())
            CloudDecompressingDialog->setObjectName(QString::fromUtf8("CloudDecompressingDialog"));
        CloudDecompressingDialog->resize(800, 480);
        CloudDecompressingDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
        widget = new QWidget(CloudDecompressingDialog);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(210, 120, 380, 240));
        widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
        label_title = new QLabel(widget);
        label_title->setObjectName(QString::fromUtf8("label_title"));
        label_title->setGeometry(QRect(10, 30, 360, 61));
        label_title->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:#000000;font: 22px;font-weight: bold;"));
        label_title->setAlignment(Qt::AlignCenter);
        label_title->setWordWrap(true);
        label_loading = new QLabel(widget);
        label_loading->setObjectName(QString::fromUtf8("label_loading"));
        label_loading->setGeometry(QRect(155, 110, 70, 70));
        label_loading->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;"));
        label_loading->setAlignment(Qt::AlignCenter);

        retranslateUi(CloudDecompressingDialog);

        QMetaObject::connectSlotsByName(CloudDecompressingDialog);
    }

    void retranslateUi(QDialog *CloudDecompressingDialog) {
        CloudDecompressingDialog->setWindowTitle(QApplication::translate("CloudDecompressingDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        label_title->setText(QString());
        label_loading->setText(QString());
    }
};

namespace Ui {
    class CloudDecompressingDialog : public Ui_CloudDecompressingDialog {};
}

class CloudDecompressingDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    static CloudDecompressingDialog *instCloudDecompressingDialog;
    explicit CloudDecompressingDialog(QWidget *parent = 0);
    ~CloudDecompressingDialog();

private:
    Ui::CloudDecompressingDialog *ui;
};

CloudDecompressingDialog *CloudDecompressingDialog::instCloudDecompressingDialog = 0;

static const QString ICON_PATH = ":/res/icon/";

// ADDRESS: FIRMWAREEXE 0x000395c4
// SYMBOL: _GLOBAL__sub_I__ZN24CloudDecompressingDialog28instCloudDecompressingDialogE
void _cloud_decompressing_init_anchor() {
    if (CloudDecompressingDialog::instCloudDecompressingDialog) {
        CloudDecompressingDialog::instCloudDecompressingDialog->close();
    }
}

// ADDRESS: FIRMWAREEXE 0x00265d64
// SYMBOL: _ZN24CloudDecompressingDialogD2Ev
CloudDecompressingDialog::~CloudDecompressingDialog() {
    qCritical() << "../source/dialog/cloudDecompressingDialog.cpp" << "~CloudDecompressingDialog";
    instCloudDecompressingDialog = 0;
    delete ui;
}

// ADDRESS: FIRMWAREEXE 0x00265f28
// SYMBOL: _ZN24CloudDecompressingDialogC1EP7QWidget
CloudDecompressingDialog::CloudDecompressingDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CloudDecompressingDialog)
{
    qCritical() << "../source/dialog/cloudDecompressingDialog.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    instCloudDecompressingDialog = this;
    ui->label_title->setText(tr("Extracting files, please wait..."));
    QMovie *movie = new QMovie(":/res/icon/loading.gif");
    ui->label_loading->setMovie(movie);
    ui->label_loading->setAlignment(Qt::AlignCenter);
    movie->start();
    if (LcdProtect::instLcdProtect != 0) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents();
    }
}
