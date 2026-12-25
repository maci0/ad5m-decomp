#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <memory>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>

static const char *__attribute__((used)) s_srv_m29_w63_rodata_anchor() { return __func__; }

class Config {
public:
    void updateFileModifyTime(const std::string &path);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

namespace ffsdk {
struct DeviceEvent;

class CommServer {
public:
    class CommListener {
    public:
        static const char *MachineStatusMsg[8];
        static const char *MotionModeMsg[8];
        CommListener();
        virtual ~CommListener() {}
        virtual void cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled);
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        virtual void deviceEvent(const DeviceEvent &event);
        virtual int cmd_default(const std::string &ip, int port,
                                const std::string &cmd, std::string &rsp);
    };
};
} // namespace ffsdk

class ServerListener : public QObject, public ffsdk::CommServer::CommListener {
public:
    uint8_t pad_0c[0x84];           // +0x0c..+0x8f
    qint64 m_fileSize;              // +0x90..+0x97
    uint8_t pad_98[0x10];           // +0x98..+0xa7
    QFile m_tofile;                 // +0xa8

    void sig_cloudDownloadProgressClose();
    void sig_showMemoryList();

    int cmd_M29(std::string &rsp);
};

// ADDRESS: FIRMWAREEXE 0x0010068c
// SYMBOL: _ZN14ServerListener7cmd_M29ERSs
int ServerListener::cmd_M29(std::string &rsp)
{
    int ret = 0;
    rsp = "CMD M29 Received.\r\n";
    rsp += "Done saving file.\r\n";
    rsp += "ok\r\n";
    qDebug("ack: %s", rsp.c_str());

    sync();
    m_tofile.close();
    sync();

    qDebug() << "filesize = " << m_fileSize << "  tofile.size = " << m_tofile.size();
    if (m_fileSize != m_tofile.size()) {
        qCritical("File Is Not Aviable");
        m_tofile.remove();
        ret = -1;
    } else {
        getConfigFile()->configFile()->updateFileModifyTime(m_tofile.fileName().toStdString());
    }

    emit sig_cloudDownloadProgressClose();
    emit sig_showMemoryList();
    qDebug() << "ack: " << QString().fromStdString(rsp);
    return ret;
}

// UNPROMOTED-CTX: trigger _ZNSs4_Rep10_M_disposeERKSaIcE.part.0 partial inlining
extern std::string _ctx_get_str();
static void __attribute__((used)) _ctx_dispose_part0() {
    std::string a = _ctx_get_str();
    std::string b = _ctx_get_str();
    std::string c = _ctx_get_str();
    std::string d = _ctx_get_str();
    (void)a; (void)b; (void)c; (void)d;
}
