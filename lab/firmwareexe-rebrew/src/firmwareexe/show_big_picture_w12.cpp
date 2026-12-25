#include <stdint.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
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

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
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

class ShowBigPicture : public QDialog {
public:
    static ShowBigPicture *instShowBigPicture;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    QString m_filePath; // +0x14
    void *ui;           // +0x18

    virtual ~ShowBigPicture();
    void oneButtonDialogShow(Icon_Type icon, QString msg);
    void slot_copySuccessful();
    void slot_copyFailed();
};

#include <iostream>
#include <string>

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

ShowBigPicture *ShowBigPicture::instShowBigPicture = 0;

// ADDRESS: FIRMWAREEXE 0x00175f80
// SYMBOL: _ZN14ShowBigPicture19oneButtonDialogShowE9Icon_Type7QString
void ShowBigPicture::oneButtonDialogShow(Icon_Type icon, QString msg) {
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText(icon, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(icon, QString(msg), ConfirmDialog::tr("Ok"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
    repaint();
    QCoreApplication::processEvents();
}

// ADDRESS: FIRMWAREEXE 0x001760b8
// SYMBOL: _ZN14ShowBigPicture19slot_copySuccessfulEv
void ShowBigPicture::slot_copySuccessful() {
    qCritical() << "../source/dialog/showBigPicture.cpp" << __FUNCTION__;
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    oneButtonDialogShow(ICON_OK, tr("Copied"));
}

// ADDRESS: FIRMWAREEXE 0x001762a8
// SYMBOL: _ZN14ShowBigPicture15slot_copyFailedEv
void ShowBigPicture::slot_copyFailed() {
    qCritical() << "../source/dialog/showBigPicture.cpp" << __FUNCTION__;
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    oneButtonDialogShow(ICON_WARN, tr("Copy failed, please try again."));
}

// ADDRESS: FIRMWAREEXE 0x00176494
// SYMBOL: _ZN14ShowBigPictureD2Ev
ShowBigPicture::~ShowBigPicture() {
    qCritical() << "../source/dialog/showBigPicture.cpp" << __FUNCTION__;
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->close();
        ConfirmDialog::instConfirmDialog = 0;
    }
    disconnect(this, SIGNAL(sig_copyFailed()), this, SLOT(slot_copyFailed()));
    disconnect(this, SIGNAL(sig_copySuccessful()), this, SLOT(slot_copySuccessful()));
    instShowBigPicture = 0;
    delete ui;
}
