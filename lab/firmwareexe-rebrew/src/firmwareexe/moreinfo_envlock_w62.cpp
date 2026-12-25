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
    void on_envLock_clicked();
};

// Triggers GCC 4.9.4 to split std::string::_Rep::_M_dispose [clone .part.0]
// and emit PC-relative literal pool load for __FUNCTION__, matching the stock TU
// where sibling on_switchEnv_clicked precedes on_envLock_clicked.
static void __attribute__((used)) s_envlock_twin_anchor(MoreInfo *self) {
    bool testEnv = !getConfigFile()->configFile()->getUpdateTestEnv();
    getConfigFile()->configFile()->setUpdateTestEnv(testEnv);
    self->updateEnvButtonText();
    QString env = testEnv ? "TEST" : "RELEASE";
    QString url = QString::fromStdString(getConfigFile()->configFile()->getPlatformAppUrl());
    self->ui->textEdit->append("Switch env -> " + env + " (" + url + "), reboot to take effect");
#line 89
    qCritical() << __FUNCTION__ << __LINE__ << "switch env to" << env;
}

// ADDRESS: FIRMWAREEXE 0x0009166c
// SYMBOL: _ZN8MoreInfo18on_envLock_clickedEv
void MoreInfo::on_envLock_clicked() {
    bool locked = !getConfigFile()->configFile()->getManualEnvLock();
    getConfigFile()->configFile()->setManualEnvLock(locked);
    updateEnvLockButtonText();
    QString state = locked ? "ON (keep appUrl)" : "OFF (auto region)";
    QString url = QString::fromStdString(getConfigFile()->configFile()->getPlatformAppUrl());
    ui->textEdit->append("Env lock -> " + state + " (" + url + ")");
#line 116
    qCritical() << __FUNCTION__ << __LINE__ << "env lock to" << state;
}
