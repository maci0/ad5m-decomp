#include <stdint.h>
#include <string>

#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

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

class ExtruderTypeInfo : public QDialog {
public:
    static ExtruderTypeInfo *instExtruderTypeInfo;
};

class Print : public QDialog {
public:
    static Print *instPrint;
};

class WeightAdjust : public QDialog {
public:
    static WeightAdjust *instWeightAdjust;
    uint8_t pad[0x24 - 0x14];
    WeightAdjust(QWidget *parent = 0);
};

class Keyboard : public QDialog {
public:
    static Keyboard *instKeyboard;
    uint8_t pad[0xc8 - 0x14];
    Keyboard(bool a, QString b, QString c, bool d, bool e, int f, int g, QString h, QWidget *parent = 0);
};

class Config {
public:
    std::string getPrinterName();
    void setExtruderTypeInfo(const std::string &info);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class MachineInfo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    void slot_copyFailed();
    void slot_uploadSuccessful();
};

// ADDRESS: FIRMWAREEXE 0x0019cb90
// SYMBOL: _ZN11MachineInfo15slot_copyFailedEv
void MachineInfo::slot_copyFailed() {
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    QString msg = tr("Fail to copy logs, please try again.");
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_WARN, msg, tr("Confirm"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
}

// ADDRESS: FIRMWAREEXE 0x0019cefc
// SYMBOL: _ZN11MachineInfo21slot_uploadSuccessfulEv
void MachineInfo::slot_uploadSuccessful() {
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    QString msg = tr("Logs upload completed.");
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText(ICON_OK, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_OK, msg, tr("Confirm"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
}
