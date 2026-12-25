#include <pthread.h>
#include <stdint.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

void *pthreadUncompressPrebuild(void *arg);

class UncompressDialog : public QDialog {
public:
    static UncompressDialog *instUncompressDialog;
    char pad[0x28 - sizeof(QDialog)];
    UncompressDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
};

class Ui_PreBuild {
public:
    void *pad0;
    void *pad1;
    QWidget *closeBtn; // +0x08
};

namespace Ui {
class PreBuild : public Ui_PreBuild {};
}

class PreBuild : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    Ui::PreBuild *ui;   // +0x14
    int isUncompressing;// +0x18

    void slot_usbRemove();
    void startPthreadUncompress();
};

// ADDRESS: FIRMWAREEXE 0x0009ae44
// SYMBOL: _ZN8PreBuild14slot_usbRemoveEv
void PreBuild::slot_usbRemove() {
    qCritical() << "../source/dialog/preBuild.cpp" << __FUNCTION__;
    ui->closeBtn->hide();
    update();
    if (isUncompressing == 0) {
        QTimer::singleShot(200, this, SLOT(on_close_clicked()));
    }
}

// ADDRESS: FIRMWAREEXE 0x0009ba5c
// SYMBOL: _ZN8PreBuild22startPthreadUncompressEv
void PreBuild::startPthreadUncompress() {
    QString tip = staticMetaObject.tr("Extracting file,please wait...", 0);
    if (UncompressDialog::instUncompressDialog != 0) {
        UncompressDialog::instUncompressDialog->setLabelText(tip);
    } else {
        UncompressDialog::instUncompressDialog = new UncompressDialog(tip, 0);
    }
    UncompressDialog::instUncompressDialog->show();
    repaint();
    QCoreApplication::processEvents();
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x400000);
    if (pthread_create(&tid, &attr, pthreadUncompressPrebuild, this) != 0) {
        qCritical() << "../source/dialog/preBuild.cpp" << __FUNCTION__ << "create pthread error";
        if (UncompressDialog::instUncompressDialog != 0) {
            UncompressDialog::instUncompressDialog->hide();
            UncompressDialog::instUncompressDialog->close();
            UncompressDialog::instUncompressDialog = 0;
        }
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/dialog/preBuild.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}
