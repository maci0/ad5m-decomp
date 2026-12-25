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
    void setLabelText(Icon_Type type, QString text);
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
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
    void oneButtonDialogShow(Icon_Type type, QString msg);
};

// UNPROMOTED: near-miss, not verified: FIRMWAREEXE 0x001785ec
// UNPROMOTED-SYMBOL: _ZN15PlayCameraVideo19oneButtonDialogShowE9Icon_Type7QString
void PlayCameraVideo::oneButtonDialogShow(Icon_Type type, QString msg) {
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText(type, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(type, msg, ConfirmDialog::tr("Ok"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
    repaint();
    QCoreApplication::processEvents();
}
