#include <stdint.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

enum Icon_Type {
    ICON_NONE = 0,
    ICON_WARN = 1,
    ICON_OK = 2
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    void *ui;
    ConfirmDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
};

class PlayCameraVideo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    QString videoPath; // +0x14
    void *ui;          // +0x18

    void oneButtonDialogShow(Icon_Type icon, QString msg);
};

// ADDRESS: FIRMWAREEXE 0x001785ec
// SYMBOL: _ZN15PlayCameraVideo19oneButtonDialogShowE9Icon_Type7QString
void PlayCameraVideo::oneButtonDialogShow(Icon_Type icon, QString msg) {
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText(icon, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(icon, QString(msg), ConfirmDialog::tr("Ok"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
    repaint();
    QCoreApplication::processEvents();
}
