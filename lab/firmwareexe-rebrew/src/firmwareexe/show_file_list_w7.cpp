#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QWidget>
#include <stdint.h>

static const char *__attribute__((used)) s_rodata_anchor_sfl_w7() { return __func__; }

enum Icon_Type {
    ICON_TYPE_0 = 0,
    ICON_TYPE_1 = 1,
    ICON_TYPE_2 = 2
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    void *ui;
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
};

class ShowFileList : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ShowFileList *instShowFileList;

    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    void showFileBusyDialog();
};

// ADDRESS: FIRMWAREEXE 0x00067acc
// SYMBOL: _ZN12ShowFileList18showFileBusyDialogEv
void ShowFileList::showFileBusyDialog() {
    QString msg = tr("Printing,operation not allowed.");
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText(ICON_TYPE_1, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_1, QString(msg), ConfirmDialog::tr("Ok"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
}
