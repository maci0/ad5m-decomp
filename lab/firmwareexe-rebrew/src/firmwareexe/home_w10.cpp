#include <stdint.h>

#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_home_w10_rodata_anchor() { return __func__; }

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    void *ui; // +0x14 (sizeof(ConfirmDialog) = 0x18)
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    float getNozzleRightRealTemp();
    float getBedRealTemp();
};

class Home : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    bool checkNozzleTemperature();
    bool checkBedTemperature();
};

// ADDRESS: FIRMWAREEXE 0x00061e40
// SYMBOL: _ZN4Home22checkNozzleTemperatureEv
bool Home::checkNozzleTemperature() {
    int temp = MainWindow::instMainWindow->getNozzleRightRealTemp();
    QString err("");
    if (temp < -10) {
        err = tr("Extruder temperature error !");
        if (ConfirmDialog::instConfirmDialog != NULL) {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, err);
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, QString(err), ConfirmDialog::tr("Ok"), 0);
        }
        ConfirmDialog::instConfirmDialog->show();
        return false;
    }
    return true;
}

// ADDRESS: FIRMWAREEXE 0x00061fe0
// SYMBOL: _ZN4Home19checkBedTemperatureEv
bool Home::checkBedTemperature() {
    int temp = MainWindow::instMainWindow->getBedRealTemp();
    QString err("");
    if (temp < -10) {
        err = tr("Platform temperature error !");
        if (ConfirmDialog::instConfirmDialog != NULL) {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, err);
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, QString(err), ConfirmDialog::tr("Ok"), 0);
        }
        ConfirmDialog::instConfirmDialog->show();
        return false;
    }
    return true;
}
