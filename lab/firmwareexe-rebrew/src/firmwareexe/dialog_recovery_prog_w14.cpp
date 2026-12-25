#include <stdint.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QProgressBar>
#include <QtGui/QWidget>

static const char _rodata_anchor_rp[16] = "recoveryProg";
extern "C" const char *_get_rodata_anchor_rp() { return _rodata_anchor_rp; }

static QString ICON_PATH;

class LcdProtect : public QDialog {
public:
    static LcdProtect *instLcdProtect;
    void closeLcdProtect();
};

class Ui_RecoveryProgressDialog {
public:
    void *pad0;
    QProgressBar *progressBar;  // +0x04
    QLabel *label;              // +0x08
    void setupUi(QDialog *RecoveryProgressDialog);
};

class RecoveryProgressDialog : public QDialog {
public:
    static RecoveryProgressDialog *instRecoveryProgressDialog;
    explicit RecoveryProgressDialog(QString title, QWidget *parent = 0);
    virtual ~RecoveryProgressDialog();
private:
    Ui_RecoveryProgressDialog *ui;  // +0x14
    int m_value;                    // +0x18
    QString m_str1;                 // +0x1c
    QString m_str2;                 // +0x20
};

RecoveryProgressDialog *RecoveryProgressDialog::instRecoveryProgressDialog = 0;

// ADDRESS: FIRMWAREEXE 0x00253440
// SYMBOL: _ZN22RecoveryProgressDialogC2E7QStringP7QWidget
RecoveryProgressDialog::RecoveryProgressDialog(QString title, QWidget *parent) :
    QDialog(parent),
    ui(new Ui_RecoveryProgressDialog)
{
    qCritical() << "../source/dialog/recoveryProgressDialog.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    instRecoveryProgressDialog = this;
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
