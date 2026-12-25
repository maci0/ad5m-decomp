#include <stdint.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QFileInfo>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

enum Icon_Type {};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    char pad[0x18 - sizeof(QDialog)];
    ConfirmDialog(Icon_Type type, QString text, QString okText, QWidget *parent = 0);
};

class AutoCloseDialog : public QDialog {
public:
    static AutoCloseDialog *instAutoCloseDialog;
    char pad[0x1c - sizeof(QDialog)];
    AutoCloseDialog(QString text, int timeout, QWidget *parent = 0);
};

class Print {
public:
    static Print *instPrint;
};

class Ui_PlayCameraVideo {
public:
    void *pad0;       // +0x00
    QWidget *widget4; // +0x04
    void *pad8;       // +0x08
    void *padc;       // +0x0c
    QWidget *widget10;// +0x10
};

namespace Ui {
class PlayCameraVideo : public Ui_PlayCameraVideo {};
}

class PlayCameraVideo : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    QString videoPath;       // +0x14
    Ui::PlayCameraVideo *ui; // +0x18

    void setEnableBtn(bool enable);
    void playVideo();
    void on_playBtn_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0017c5ec
// SYMBOL: _ZN15PlayCameraVideo18on_playBtn_clickedEv
void PlayCameraVideo::on_playBtn_clicked() {
    if (Print::instPrint != 0) {
        QString msg = staticMetaObject.tr("Printing,operation not allowed.", 0);
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    QFileInfo info(videoPath);
    int kb = info.size() / 1024;
    if (kb <= 30) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            (Icon_Type)1,
            staticMetaObject.tr("The file corruption !", 0),
            ConfirmDialog::staticMetaObject.tr("Ok", 0),
            0);
        ConfirmDialog::instConfirmDialog->show();
        QCoreApplication::processEvents();
    } else {
        ui->widget4->hide();
        ui->widget10->show();
        setEnableBtn(false);
        playVideo();
    }
}
