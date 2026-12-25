#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QProgressBar>
#include <QtGui/QWidget>

static const char _rodata_anchor_cd[16] = "cloudDownload";
extern "C" const char *_get_rodata_anchor_cd() { return _rodata_anchor_cd; }

class LcdProtect : public QDialog {
public:
    static LcdProtect *instLcdProtect;
    void closeLcdProtect();
};

class Ui_CloudDownLoadProgress {
public:
    void *pad0;
    QProgressBar *progressBar;  // +0x04
    QLabel *label2;             // +0x08
    QLabel *label1;             // +0x0c
    void *pad4;
    void setupUi(QDialog *CloudDownLoadProgress);
};

class CloudDownLoadProgress : public QDialog {
public:
    static CloudDownLoadProgress *instCloudDownLoadProgress;
    explicit CloudDownLoadProgress(QString title, QString msg, QWidget *parent = 0);
    virtual ~CloudDownLoadProgress();
private:
    Ui_CloudDownLoadProgress *ui;   // +0x14
    QString m_str1;                 // +0x18
    QString m_str2;                 // +0x1c
    int m_max;                      // +0x20
};

CloudDownLoadProgress *CloudDownLoadProgress::instCloudDownLoadProgress = 0;

// ADDRESS: FIRMWAREEXE 0x0012e330
// SYMBOL: _ZN21CloudDownLoadProgressC2E7QStringS0_P7QWidget
CloudDownLoadProgress::CloudDownLoadProgress(QString title, QString msg, QWidget *parent) :
    QDialog(parent),
    ui(new Ui_CloudDownLoadProgress)
{
    qCritical() << "../source/dialog/clouddownloadProgress.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    instCloudDownLoadProgress = this;
    m_max = 100;
    ui->label1->setText(title);
    ui->label2->setText(msg);
    ui->progressBar->setRange(0, 100);
    ui->progressBar->setValue(0);
    ui->progressBar->setVisible(true);
    if (LcdProtect::instLcdProtect != 0) {
        LcdProtect::instLcdProtect->closeLcdProtect();
        LcdProtect::instLcdProtect = 0;
    }
}
