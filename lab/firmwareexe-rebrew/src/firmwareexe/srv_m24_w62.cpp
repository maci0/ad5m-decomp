#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <pthread.h>
#include <memory>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>

static const char *__attribute__((used)) s_srv_m24_w62_rodata_anchor() { return __func__; }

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
    uint8_t pad_0c[0x10c];          // +0x0c..+0x117
    void *m_serialObject;           // +0x118

    void sig_printAction(std::string action);

    int cmd_M24(std::string &rsp);
};

// ADDRESS: FIRMWAREEXE 0x000fb100
// SYMBOL: _ZN14ServerListener7cmd_M24ERSs
int ServerListener::cmd_M24(std::string &rsp)
{
    cmd_default("M", 24, "", rsp);
    qDebug() << "ack: " << QString().fromStdString(rsp);
    emit sig_printAction("continue");
    return 0;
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
