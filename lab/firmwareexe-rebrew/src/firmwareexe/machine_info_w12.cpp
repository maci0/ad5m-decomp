#include <stdint.h>
#include <stdlib.h>
#include <iostream>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QFontMetrics>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

extern QString resPath; // @0x006a2298

enum Icon_Type {
    ICON_NONE = 0,
    ICON_WARN = 1,
    ICON_OK = 2
};

class SerialObject {
public:
    void setRightFilamentDetect(bool on);
};

class Config {
public:
    bool getRightFilamentDetect();
    void setRightFilamentDetect(bool on);
    std::string getPrinterName();
    void setPrinterName(const std::string &name);
    void setPrinterLocalName(const std::string &name);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class UpdateManager;

class MainWindow {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_00[0x2e4];
    UpdateManager *m_updateManager; // +0x2e4
    void setPrinterName();
};

class Print : public QDialog {
public:
    static Print *instPrint;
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

class Keyboard : public QDialog {
public:
    static Keyboard *instKeyboard;
};

namespace ffupserver {
struct PackageInfo {
    uint32_t word0;
    int flag; // +0x04
    uint32_t words[6];
};
struct PackageUpdateInfo {
    uint32_t status; // +0x00
    std::string a;   // +0x04
    std::string b;   // +0x08
    std::vector<PackageInfo> packages; // +0x0c
    ~PackageUpdateInfo();
};
}

class UpdateManager {
public:
    bool getPackageUpdateInfo(ffupserver::PackageUpdateInfo &info);
};

class UpdateMainDialog : public QDialog {
public:
    static UpdateMainDialog *instUpdateMainDialog;
    uint8_t pad_14[0x30 - sizeof(QDialog)];
    UpdateMainDialog(bool a, bool b, QWidget *parent = 0);
};

struct MachineInfoUi {
    uint8_t pad_00[0x1c];
    QToolButton *btnFilamentSwitch; // +0x1c
    uint8_t pad_20[0x64 - 0x20];
    QLabel *labelName;              // +0x64
};

class MachineInfo : public QDialog {
public:
    static MachineInfo *instMachineInfo;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    MachineInfoUi *ui;      // +0x14
    SerialObject *m_serial; // +0x18

    virtual ~MachineInfo();
    void initWidget();
    void on_btnSale_clicked();
    void on_btnFilament_clicked();
    void deleteLogFile(QString path);
    void on_btnUpdate_clicked();
    void updatePrinterName();
    void receiveData(QString data);
    void receiveLocal(QString data);
};

MachineInfo *MachineInfo::instMachineInfo = 0;

// ADDRESS: FIRMWAREEXE 0x0019edcc
// SYMBOL: _ZN11MachineInfo18on_btnSale_clickedEv
void MachineInfo::on_btnSale_clicked() {
    if (ConfirmDialog::instConfirmDialog != 0) {
        return;
    }
    QString msg = tr("FlashForge after-sales Email:\nsupport@flashforge.com");
    ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_NONE, QString(msg), ConfirmDialog::tr("Ok"), 0);
    ConfirmDialog::instConfirmDialog->show();
}

// Candidate for FIRMWAREEXE 0x0019e93c (existing SIZE_MISMATCH - no // ADDRESS: during test)
void MachineInfo::on_btnFilament_clicked() {
    if (getConfigFile()->configFile()->getRightFilamentDetect()) {
        ui->btnFilamentSwitch->setIcon(QIcon(resPath + "settings/network/off.png"));
        getConfigFile()->configFile()->setRightFilamentDetect(false);
        m_serial->setRightFilamentDetect(false);
    } else {
        ui->btnFilamentSwitch->setIcon(QIcon(resPath + "settings/network/on.png"));
        getConfigFile()->configFile()->setRightFilamentDetect(true);
        m_serial->setRightFilamentDetect(true);
    }
}

// Candidate for FIRMWAREEXE 0x0019ca58 (existing SIZE_MISMATCH - no // ADDRESS: during test)
void MachineInfo::deleteLogFile(QString path) {
    QDir dir(path);
    if (!dir.exists() || dir.count() == 0) {
        return;
    }
    QString cmd = "rm " + path;
    system(cmd.toStdString().c_str());
}

// UNPROMOTED: FIRMWAREEXE 0x001a0f10 (416/384B)
// UNPROMOTED_SYMBOL: _ZN11MachineInfoD2Ev
MachineInfo::~MachineInfo() {
    qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__;
    instMachineInfo = 0;
    delete ui;
}

// UNPROMOTED: FIRMWAREEXE 0x001a133c (684/620B)
// UNPROMOTED_SYMBOL: _ZN11MachineInfo11receiveDataE7QString
void MachineInfo::receiveData(QString data) {
    qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << data;
    getConfigFile()->configFile()->setPrinterName(data.trimmed().toStdString());
    MainWindow::instMainWindow->setPrinterName();
    initWidget();
}

// UNPROMOTED: FIRMWAREEXE 0x001a10b4 (672/648B)
// UNPROMOTED_SYMBOL: _ZN11MachineInfo12receiveLocalE7QString
void MachineInfo::receiveLocal(QString data) {
    qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << data;
    getConfigFile()->configFile()->setPrinterLocalName(data.trimmed().toStdString());
    initWidget();
}

// UNPROMOTED: FIRMWAREEXE 0x0019c644 (484/448B)
// UNPROMOTED_SYMBOL: _ZN11MachineInfo20on_btnUpdate_clickedEv
void MachineInfo::on_btnUpdate_clicked() {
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
    if (UpdateMainDialog::instUpdateMainDialog != 0) {
        return;
    }
    ffupserver::PackageUpdateInfo info;
    MainWindow::instMainWindow->m_updateManager->getPackageUpdateInfo(info);
    bool hasFlag = false;
    for (size_t i = 0; i < info.packages.size(); ++i) {
        if (info.packages[i].flag == 1) {
            hasFlag = true;
        }
    }
    UpdateMainDialog::instUpdateMainDialog = new UpdateMainDialog(false, hasFlag, 0);
    UpdateMainDialog::instUpdateMainDialog->show();
}

// UNPROMOTED: FIRMWAREEXE 0x0019bf70 (410/452B)
// UNPROMOTED_SYMBOL: _ZN11MachineInfo17updatePrinterNameEv
void MachineInfo::updatePrinterName() {
    QString name = QString::fromStdString(getConfigFile()->configFile()->getPrinterName());
    QString elided;
    {
        QString tmp;
        elided = tmp;
    }
    elided = ui->labelName->fontMetrics().elidedText(name, Qt::ElideRight, ui->labelName->width());
    ui->labelName->setText(elided);
}

// UNPROMOTED-CTX: sibling calling toStdString() for std::string::_Rep::_M_dispose.part.0 TU outlining
static void __attribute__((used)) ctx_setPrinterName(QString s) {
    getConfigFile()->configFile()->setPrinterName(s.toStdString());
}
