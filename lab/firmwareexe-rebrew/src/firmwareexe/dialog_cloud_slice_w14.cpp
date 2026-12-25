#include <stdint.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QProgressBar>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

#include <iostream>
#include <string>

static const char _rodata_anchor_cs[16] = "cloudSlice";
extern "C" const char *_get_rodata_anchor_cs() { return _rodata_anchor_cs; }

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

class LcdProtect : public QDialog {
public:
    static LcdProtect *instLcdProtect;
    void closeLcdProtect();
};

class Ui_CloudSliceProgressDialog {
public:
    void *pad0;
    QLabel *label;              // +0x04
    void *pad2;
    QProgressBar *progressBar;  // +0x0c
    QPushButton *cancelBtn;     // +0x10
    void setupUi(QDialog *CloudSliceProgressDialog);
};

class CloudSliceProgressDialog : public QDialog {
    Q_OBJECT
public:
    static CloudSliceProgressDialog *instCloudSliceProgressDialog;
    explicit CloudSliceProgressDialog(QWidget *parent = 0);
    virtual ~CloudSliceProgressDialog();
private:
    Ui_CloudSliceProgressDialog *ui; // +0x14
    bool m_canceled;                 // +0x18
};

CloudSliceProgressDialog *CloudSliceProgressDialog::instCloudSliceProgressDialog = 0;

// ADDRESS: FIRMWAREEXE 0x00264c28
// SYMBOL: _ZN24CloudSliceProgressDialogC2EP7QWidget
CloudSliceProgressDialog::CloudSliceProgressDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_CloudSliceProgressDialog),
    m_canceled(false)
{
    qCritical() << "../source/dialog/cloudSliceProgressDialog.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    instCloudSliceProgressDialog = this;
    ui->label->setText(tr("Cloud task is slicing..."));
    ui->cancelBtn->setText(tr("Cancel Slicing"));
    ui->progressBar->setRange(0, 100);
    ui->progressBar->setValue(0);
    if (LcdProtect::instLcdProtect != 0) {
        LcdProtect::instLcdProtect->closeLcdProtect();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents(QEventLoop::AllEvents);
    }
}
