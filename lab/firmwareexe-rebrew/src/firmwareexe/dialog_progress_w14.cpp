#include <stdint.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QProgressBar>
#include <QtGui/QWidget>

static const char _rodata_anchor_pd[16] = "progressdialog";
extern "C" const char *_get_rodata_anchor_pd() { return _rodata_anchor_pd; }

static QString ICON_PATH;

class LcdProtect : public QDialog {
public:
    static LcdProtect *instLcdProtect;
    void closeLcdProtect();
};

class Ui_ProgressDialog {
public:
    void *pad0;
    QProgressBar *progressBar;  // +0x04
    QLabel *label;              // +0x08
    void *pad3;
    void setupUi(QDialog *ProgressDialog);
};

class ProgressDialog : public QDialog {
public:
    static ProgressDialog *instProgressDialog;
    explicit ProgressDialog(QString title, QWidget *parent = 0);
    virtual ~ProgressDialog();
private:
    Ui_ProgressDialog *ui;  // +0x14
    int m_value;            // +0x18
    QString m_str1;         // +0x1c
    QString m_str2;         // +0x20
};

ProgressDialog *ProgressDialog::instProgressDialog = 0;

// ADDRESS: FIRMWAREEXE 0x000d2e60
// SYMBOL: _ZN14ProgressDialogC2E7QStringP7QWidget
ProgressDialog::ProgressDialog(QString title, QWidget *parent) :
    QDialog(parent),
    ui(new Ui_ProgressDialog)
{
    qCritical() << "../source/dialog/progressdialog.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    instProgressDialog = this;
    m_value = 1;
    ui->label->setText(title);
    ui->progressBar->setRange(0, 100);
    ui->progressBar->setValue(m_value);
    ui->progressBar->setVisible(true);
    if (LcdProtect::instLcdProtect != 0) {
        LcdProtect::instLcdProtect->closeLcdProtect();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents(QEventLoop::AllEvents);
    }
}
