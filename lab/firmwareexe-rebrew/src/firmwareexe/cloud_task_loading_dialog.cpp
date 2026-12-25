#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QLabel>
#include <QtGui/QMovie>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

class Ui_CloudTaskLoadingDialog {
public:
    QWidget *widget;
    QLabel *label_text;
    QLabel *label;

    void setupUi(QDialog *CloudTaskLoadingDialog) {
        if (CloudTaskLoadingDialog->objectName().isEmpty())
            CloudTaskLoadingDialog->setObjectName(QString::fromUtf8("CloudTaskLoadingDialog"));
        CloudTaskLoadingDialog->resize(800, 480);
        CloudTaskLoadingDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
        widget = new QWidget(CloudTaskLoadingDialog);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(210, 120, 380, 240));
        widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
        label_text = new QLabel(widget);
        label_text->setObjectName(QString::fromUtf8("label_text"));
        label_text->setGeometry(QRect(0, 32, 380, 50));
        QFont font;
        font.setWeight(75);
        font.setStyle(QFont::StyleNormal);
        label_text->setFont(font);
        label_text->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:#000000;font: 22px;font-weight: bold;"));
        label_text->setAlignment(Qt::AlignCenter);
        label_text->setWordWrap(true);
        label = new QLabel(widget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(171, 118, 40, 40));

        retranslateUi(CloudTaskLoadingDialog);

        QMetaObject::connectSlotsByName(CloudTaskLoadingDialog);
    }

    void retranslateUi(QDialog *CloudTaskLoadingDialog) {
        CloudTaskLoadingDialog->setWindowTitle(QApplication::translate("CloudTaskLoadingDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        label_text->setText(QString());
        label->setText(QString());
    }
};

namespace Ui {
    class CloudTaskLoadingDialog : public Ui_CloudTaskLoadingDialog {};
}

class CloudTaskLoadingDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    static CloudTaskLoadingDialog *instCloudTaskLoadingDialog;
    explicit CloudTaskLoadingDialog(QWidget *parent = 0);
    ~CloudTaskLoadingDialog();

private:
    Ui::CloudTaskLoadingDialog *ui;
    QMovie *m_movie;
};

CloudTaskLoadingDialog *CloudTaskLoadingDialog::instCloudTaskLoadingDialog = 0;

// ADDRESS: FIRMWAREEXE 0x0003958c
// SYMBOL: _GLOBAL__sub_I__ZN22CloudTaskLoadingDialog26instCloudTaskLoadingDialogE
void _cloud_task_loading_init_anchor() {}

// ADDRESS: FIRMWAREEXE 0x00265474
// SYMBOL: _ZN22CloudTaskLoadingDialogD1Ev
CloudTaskLoadingDialog::~CloudTaskLoadingDialog() {
    qCritical() << "../source/dialog/cloudTaskLoadingDialog.cpp" << "~CloudTaskLoadingDialog";
    if (instCloudTaskLoadingDialog == this) {
        instCloudTaskLoadingDialog = 0;
    }
    delete ui;
}

// ADDRESS: FIRMWAREEXE 0x00265640
// SYMBOL: _ZN22CloudTaskLoadingDialogC2EP7QWidget
CloudTaskLoadingDialog::CloudTaskLoadingDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CloudTaskLoadingDialog)
{
    instCloudTaskLoadingDialog = this;
    qCritical() << "../source/dialog/cloudTaskLoadingDialog.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    ui->label_text->setText(tr("Downloading cloud task..."));
    m_movie = new QMovie(":/res/icon/loading.gif");
    ui->label->setMovie(m_movie);
    m_movie->start();
    ui->label->show();
}
