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

static const char *__attribute__((used)) s_srv_m106_w62_rodata_anchor() { return __func__; }

namespace ffsdk {
struct DeviceEvent;
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    bool tryLock();
    void unlock();
    pthread_mutex_t *mutex();
};

class MutexLocker {
public:
    explicit MutexLocker(Mutex *mutex);
    ~MutexLocker();
private:
    Mutex *m_mutex;
};

template <typename T>
class Singleton {
public:
    static T *instance() {
        if (!m_instance) {
            MutexLocker lock(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }
private:
    static std::unique_ptr<T> m_instance;
    static Mutex m_mutex;
};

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

enum APIType {
    API_TYPE_0 = 0
};

struct FanInfoData {
    bool fan0;
    bool fan1;
    bool chamberFan;
    uint8_t pad[0x21];
};

class FanRunInfo {
public:
    uint8_t pad[0x24];
    FanRunInfo();
    ~FanRunInfo();
    FanInfoData &getFanInfo();
};

class SerialObject {
public:
    QString sendGcodeCmd(QString cmd, bool b1, APIType api, bool b2, bool b3);
};

class ServerListener : public QObject, public ffsdk::CommServer::CommListener {
public:
    uint8_t pad_0c[0x10c];          // +0x0c..+0x117
    SerialObject *m_serialObject;   // +0x118

    int cmd_M106(const std::string &param, std::string &rsp);
};

// ADDRESS: FIRMWAREEXE 0x000fbb50
// SYMBOL: _ZN14ServerListener8cmd_M106ERKSsRSs
int ServerListener::cmd_M106(const std::string &param, std::string &rsp)
{
    qDebug() << "M106 args: " << QString().fromStdString(param);
    cmd_default("M", 106, "", rsp);
    QString str = QString().fromStdString(param);
    if (str.contains("T0")) {
        m_serialObject->sendGcodeCmd(QString("M106 S255 T0"), true, API_TYPE_0, false, false);
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo().fan1 = true;
    } else {
        m_serialObject->sendGcodeCmd(QString("M106 S255 T1"), true, API_TYPE_0, false, false);
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo().fan0 = true;
    }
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
