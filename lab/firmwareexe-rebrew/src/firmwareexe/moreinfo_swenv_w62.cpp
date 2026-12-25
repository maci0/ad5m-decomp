#include <stdint.h>
#include <stddef.h>
#include <string>
#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QTextEdit>

class Config {
public:
    bool getUpdateTestEnv();
    void setUpdateTestEnv(bool val);
    bool getManualEnvLock();
    void setManualEnvLock(bool val);
    std::string getPlatformAppUrl();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

namespace Ui {

struct MoreInfo {
    char pad_00[0x08];
    QTextEdit *textEdit;         // 0x08
};

} // namespace Ui

class MoreInfo : public QDialog {
public:
    Ui::MoreInfo *ui;            // 0x14

    void updateEnvButtonText();
    void updateEnvLockButtonText();
    void on_switchEnv_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0009135c
// SYMBOL: _ZN8MoreInfo20on_switchEnv_clickedEv
void MoreInfo::on_switchEnv_clicked() {
    bool testEnv = !getConfigFile()->configFile()->getUpdateTestEnv();
    getConfigFile()->configFile()->setUpdateTestEnv(testEnv);
    updateEnvButtonText();
    QString env = testEnv ? "TEST" : "RELEASE";
    QString url = QString::fromStdString(getConfigFile()->configFile()->getPlatformAppUrl());
    ui->textEdit->append("Switch env -> " + env + " (" + url + "), reboot to take effect");
#line 89
    qCritical() << __FUNCTION__ << __LINE__ << "switch env to" << env;
}

// Triggers GCC 4.9.4 to split std::string::_Rep::_M_dispose [clone .part.0],
// matching the stock TU where sibling on_envLock_clicked also disposes std::string.
static void __attribute__((used)) s_swenv_twin_anchor(MoreInfo *self) {
    bool locked = !getConfigFile()->configFile()->getManualEnvLock();
    getConfigFile()->configFile()->setManualEnvLock(locked);
    self->updateEnvLockButtonText();
    QString state = locked ? "ON (keep appUrl)" : "OFF (auto region)";
    QString url = QString::fromStdString(getConfigFile()->configFile()->getPlatformAppUrl());
    self->ui->textEdit->append("Env lock -> " + state + " (" + url + ")");
#line 116
    qCritical() << __FUNCTION__ << __LINE__ << "env lock to" << state;
}
