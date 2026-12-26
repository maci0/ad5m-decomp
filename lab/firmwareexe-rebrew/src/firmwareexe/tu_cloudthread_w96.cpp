#include <stdint.h>
#include <unistd.h>

#include <functional>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QObject>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_tu_cloudthread_w95_rodata_anchor() { return __func__; }

struct PrinterInfo {
    std::string s00;       // +0x00 (registrationCode)
    std::string s04;       // +0x04 (printerName)
    std::string s08;       // +0x08
    std::string s0c;       // +0x0c
    std::string s10;       // +0x10 (sn)
    std::string s14;       // +0x14
    std::string s18;       // +0x18 (printerType)
    std::string s1c;       // +0x1c (measure)
    int w20;               // +0x20
    int w24;               // +0x24
    std::string s28;       // +0x28 (firmwareVersion)
    std::string s2c;       // +0x2c (authToken)
};

class Config {
public:
    bool getCameraStatus();
    std::string getFlashCloudRegCode();
    void setFlashCloudRegCode(const std::string &code);
    std::string getFlashCloudAccount();
    void setFlashCloudAccount(const std::string &account);
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

namespace ffsdk {
class FileManager {
public:
    static int copy(const std::string &src, const std::string &dst,
                    const std::function<void(int, int)> &cb);
};
} // namespace ffsdk

class CloudClient {
public:
    void getConnectionStatus(bool &status);
    void registerPrinter(PrinterInfo &info);
};

class FlashClient : public QObject {
public:
    bool m_isStart;             // +0x08
    bool m_isRegistered;        // +0x09
    uint8_t m_pad0a[2];         // +0x0a..+0x0b
    std::string m_url;          // +0x0c
    CloudClient *m_cloudClient; // +0x10
    std::string m_dataPath;     // +0x14
    pthread_t m_printThread;    // +0x18
    pthread_t m_regThread;      // +0x1c
    PrinterInfo m_printerInfo;  // +0x20..+0x4f

    void sig_cloudregister_code();
    void emitCloudRegisterSuccess();
};

// UNPROMOTED: FIRMWAREEXE 0x0010a090
// UNPROMOTED_SYMBOL: _Z15snapShotPicturePvRSs
void snapShotPicture(void *arg, std::string &picPath) {
    qDebug() << "../source/cloud/FlashClient.cpp" << __FUNCTION__;
    FlashClient *client = (FlashClient *)arg;
    bool bCamera = getConfigFile()->configFile()->getCameraStatus();
    bool bConnected;
    client->m_cloudClient->getConnectionStatus(bConnected);
    if (bCamera && bConnected) {
        std::string srcPath = QString("/data/camera").toStdString() + "/camera.jpg";
        QString dstPath = "/data/camera/cloud/cloud.jpg";
        QFile dstFile(dstPath);
        if (dstFile.exists()) {
            dstFile.remove();
            sync();
        }

        int ret;
        int retry = 5;
        do {
            ret = ffsdk::FileManager::copy(srcPath, dstPath.toStdString(), std::function<void(int, int)>());
        } while (ret != 0 && --retry != 0);

        picPath = dstPath.toStdString();
        qDebug() << __FUNCTION__ << "ffsdk::FileManager::copy: " << ret;
        qDebug() << "flashprint shot picture: " << QString().fromStdString(picPath);
    }
}

// ADDRESS: FIRMWAREEXE 0x00106504
// SYMBOL: _Z14cloudRegThreadPv
void *cloudRegThread(void *arg) {
    FlashClient *client = (FlashClient *)arg;
    std::string savedRegCode = getConfigFile()->configFile()->getFlashCloudRegCode();
    while (1) {
        client->m_cloudClient->registerPrinter(client->m_printerInfo);
        qDebug() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << 60
                 << "RegistrationCode: " << QString::fromStdString(client->m_printerInfo.s00)
                 << " Save code: " << QString::fromStdString(savedRegCode);
        qDebug() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << 61
                 << "AuthToken: " << QString::fromStdString(client->m_printerInfo.s2c);
        if (!client->m_printerInfo.s00.empty() && savedRegCode != client->m_printerInfo.s00) {
            getConfigFile()->configFile()->setFlashCloudRegCode(client->m_printerInfo.s00);
            client->sig_cloudregister_code();
        }
        if (!client->m_printerInfo.s2c.empty()) {
            break;
        }
        sleep(10);
    }

    {
        std::string cloudAccount = getConfigFile()->configFile()->getFlashCloudAccount();
        qDebug() << "../source/cloud/FlashClient.cpp" << "register flashclient success";
        qDebug() << "../source/cloud/FlashClient.cpp"
                 << "RegistrationCode: " << QString::fromStdString(client->m_printerInfo.s00);
        qDebug() << "../source/cloud/FlashClient.cpp"
                 << "AuthToken: " << QString::fromStdString(client->m_printerInfo.s2c);
        qDebug() << "../source/cloud/FlashClient.cpp"
                 << "printName:" << QString::fromStdString(client->m_printerInfo.s04);
        qDebug() << "../source/cloud/FlashClient.cpp"
                 << "cloud Name:" << QString().fromStdString(cloudAccount);
        if (client->m_printerInfo.s04 != cloudAccount) {
            getConfigFile()->configFile()->setFlashCloudAccount(client->m_printerInfo.s04);
        }
        client->emitCloudRegisterSuccess();
        client->m_isRegistered = true;
    }
    return NULL;
}
