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
    std::string getPrinterLocalName();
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

    void initWidget();
    void slot_copySuccessful();
    void slot_uploadFailed();
    void on_btnName_clicked();
    void on_btnLocal_clicked();
    void on_btnWeight_clicked();
    void chooseExtruderInfo(QString info);
};

// UNPROMOTED-CTX: FIRMWAREEXE 0x0019ccb4
// UNPROMOTED-SYM: _ZN11MachineInfo19slot_copySuccessfulEv
void MachineInfo::slot_copySuccessful() {
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    QString msg = tr("Logs copy completed.");
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText(ICON_OK, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_OK, msg, ConfirmDialog::tr("Confirm"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
}

// UNPROMOTED-CTX: FIRMWAREEXE 0x0019cdd8
// UNPROMOTED-SYM: _ZN11MachineInfo17slot_uploadFailedEv
void MachineInfo::slot_uploadFailed() {
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    QString msg = tr("Fail to upload logs, please try again.");
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_WARN, msg, ConfirmDialog::tr("Confirm"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
}

// UNPROMOTED-CTX: FIRMWAREEXE 0x0019d7e4
// UNPROMOTED-SYM: _ZN11MachineInfo20on_btnWeight_clickedEv
void MachineInfo::on_btnWeight_clicked() {
    if (Print::instPrint != 0) {
        QString msg = tr("Printing now.\nPlease try again later.");
        if (ConfirmDialog::instConfirmDialog != 0) {
            ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, msg);
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_WARN, QString(msg), ConfirmDialog::tr("Ok"), 0);
        }
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (WeightAdjust::instWeightAdjust == 0) {
        WeightAdjust::instWeightAdjust = new WeightAdjust(0);
        WeightAdjust::instWeightAdjust->show();
    }
}

// ADDRESS: FIRMWAREEXE 0x0019fb60
// SYMBOL: _ZN11MachineInfo18chooseExtruderInfoE7QString
void MachineInfo::chooseExtruderInfo(QString info) {
    disconnect(ExtruderTypeInfo::instExtruderTypeInfo, SIGNAL(confirmTypeInfo(QString)),
               this, SLOT(chooseExtruderInfo(QString)));
    getConfigFile()->configFile()->setExtruderTypeInfo(info.toStdString());
    initWidget();
}

// UNPROMOTED-CTX: sibling for .part.0/_M_dispose TU context
void MachineInfo::on_btnName_clicked() {
    QString name = QString::fromStdString(getConfigFile()->configFile()->getPrinterName());
    if (Keyboard::instKeyboard != 0) {
        return;
    }
    Keyboard::instKeyboard = new Keyboard(false, name, tr("Name"), true, true, 1, 30, "", 0);
    connect(Keyboard::instKeyboard, SIGNAL(sendData(QString)), this, SLOT(receiveData(QString)));
    Keyboard::instKeyboard->show();
}

// UNPROMOTED-CTX: sibling for .part.0/_M_dispose TU context
void MachineInfo::on_btnLocal_clicked() {
    QString name = QString::fromStdString(getConfigFile()->configFile()->getPrinterLocalName());
    if (Keyboard::instKeyboard != 0) {
        return;
    }
    Keyboard::instKeyboard = new Keyboard(false, name, tr("Printer position"), true, true, 1, 64, "", 0);
    connect(Keyboard::instKeyboard, SIGNAL(sendData(QString)), this, SLOT(receiveLocal(QString)));
    Keyboard::instKeyboard->show();
}

// UNPROMOTED-CTX: sibling calling toStdString() for ~QByteArray() TU outlining
static void __attribute__((used)) ctx_setExtruderTypeInfo(QString s) {
    getConfigFile()->configFile()->setExtruderTypeInfo(s.toStdString());
}
