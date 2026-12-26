
#include <stdint.h>
#include <stdlib.h>
#include <string>
#include <unistd.h>

#include <QtCore/QString>
#include <QtGui/QDialog>

class Config {
public:
    std::string getPrinterSerialNumber();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class AppClient {
public:
    bool logFileUpload(QString path);
};

class GlobalState {
public:
    uint8_t pad_00[0x144];
    AppClient *m_appClient; // +0x144
};

extern GlobalState *g_globalState;

class MachineInfo : public QDialog {
public:
    void pingCheckNetwork(std::string cmd);
    void deleteLogFile(QString path);
    void sig_uploadSuccessful();
    void sig_uploadFailed();
};

// ADDRESS: FIRMWAREEXE 0x001a1e6c
// SYMBOL: _Z21pthreadUploadLogfilesPv
void *pthreadUploadLogfiles(void *arg) {
    MachineInfo *self = static_cast<MachineInfo *>(arg);
    self->pingCheckNetwork("ping -c 5 8.8.8.8");
    QString dmesgCmd = "dmesg > /data/logFiles/dmesg.copyLog.log";
    system(dmesgCmd.toStdString().c_str());
    sync();
    QString sn = QString().fromStdString(getConfigFile()->configFile()->getPrinterSerialNumber()).trimmed();
    QString model = "Adventurer5MPro";
    QString zipFile = "/data/" + model + "-" + sn + "-log.zip";
    self->deleteLogFile(zipFile);
    QString zipCmd = "zip -r -P'FFP0286&*%root' /data/" + model + "-" + sn + "-log.zip /data/logFiles/*";
    int ret = system(zipCmd.toStdString().c_str());
    sync();
    sleep(1);
    if (g_globalState->m_appClient != 0 && ((unsigned)g_globalState->m_appClient->logFileUpload(zipFile) > (unsigned)(ret == -1))) {
        self->sig_uploadSuccessful();
    } else {
        self->sig_uploadFailed();
    }
    self->deleteLogFile(zipFile);
    return 0;
}

static void __attribute__((used)) ctx_trigger_mdispose(std::string a, std::string b) {
    (void)a;
    (void)b;
}
