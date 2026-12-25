#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

enum Icon_Type {};

class SelectDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static SelectDialog *instSelectDialog;
    char pad[0x18 - sizeof(QDialog)];
    SelectDialog(Icon_Type type, QString text, QString okText, QString cancelText, QWidget *parent = 0);
};

class GuiderLevelPrint : public QDialog {
public:
    static GuiderLevelPrint *instGuiderLevelPrint;
    char pad[0x168 - sizeof(QDialog)];
    GuiderLevelPrint(QWidget *parent = 0);
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void mainAppCloseFromQrencode();
};

#include "../../include/classes/GuiderQrencode.h"

// ADDRESS: FIRMWAREEXE 0x0023f6cc
// SYMBOL: _ZN14GuiderQrencode15on_drop_clickedEv
void GuiderQrencode::on_drop_clicked() {
    qDebug() << "../source/guider/guiderQrencode.cpp" << __FUNCTION__;
    if (GuiderLevelPrint::instGuiderLevelPrint == 0) {
        GuiderLevelPrint::instGuiderLevelPrint = new GuiderLevelPrint(0);
    }
    GuiderLevelPrint::instGuiderLevelPrint->show();
    close();
}

// ADDRESS: FIRMWAREEXE 0x0023f898
// SYMBOL: _ZN14GuiderQrencode15on_Next_clickedEv
void GuiderQrencode::on_Next_clicked() {
    qDebug() << "../source/guider/guiderQrencode.cpp" << __FUNCTION__;
    if (GuiderLevelPrint::instGuiderLevelPrint == 0) {
        GuiderLevelPrint::instGuiderLevelPrint = new GuiderLevelPrint(0);
    }
    GuiderLevelPrint::instGuiderLevelPrint->show();
    close();
}

// ADDRESS: FIRMWAREEXE 0x0023fa64
// SYMBOL: _ZN14GuiderQrencode14on_out_clickedEv
void GuiderQrencode::on_out_clicked() {
    qDebug() << "../source/guider/guiderQrencode.cpp" << __FUNCTION__;
    SelectDialog::instSelectDialog = new SelectDialog(
        (Icon_Type)1,
        staticMetaObject.tr("Are you sure you want to unbind\nthe device from this account ?", 0),
        SelectDialog::staticMetaObject.tr("Yes", 0),
        SelectDialog::staticMetaObject.tr("No", 0),
        0);
    if (SelectDialog::instSelectDialog->exec() == 1) {
        MainWindow::instMainWindow->mainAppCloseFromQrencode();
    }
}

// ADDRESS: FIRMWAREEXE 0x002429dc
// SYMBOL: _ZN14GuiderQrencode12showExistOutEv
void GuiderQrencode::showExistOut() {
    qDebug() << "../source/guider/guiderQrencode.cpp" << __FUNCTION__;
    createQrencode();
    update();
}
