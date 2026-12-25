#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>

#include <atomic>
#include <pthread.h>
#include <unistd.h>

static const char _rodata_anchor_rfdbg[16] = "rodata_dbg";
extern "C" const char *_get_rodata_anchor_rfdbg() { return _rodata_anchor_rfdbg; }

class QDebug {
    struct Stream {
        Stream(QtMsgType t) : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    QDebug(QtMsgType t);
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    QDebug &operator<<(const char *t);
    QDebug &operator<<(int t);
    inline QDebug &operator<<(bool t) { stream->ts << (t ? "true" : "false"); return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << t; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};

template <typename T>
class Singleton {
public:
    static T *instance();
};
}

namespace WIFINAMESPACE {
class Wifi {
public:
    void checkAndSetWifiCountry();
};
}

class CameraFacade {
public:
    bool getCameraRunning();
};

class Config {
public:
    bool getCameraVideoStatus();
    void setCameraVideoStatus(bool status);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class MainWindow {
public:
    static MainWindow *instMainWindow;
    char _pad[0x1b0];
    WIFINAMESPACE::Wifi *m_wifi;
    void doCloseCameraSync();
    void doOpenCameraSync();
};

class AppClient {
public:
    char _pad0[0x238];
    ffsdk::Mutex m_uploadMutex;
    char _pad1[0x26c - 0x238 - sizeof(ffsdk::Mutex)];
    std::atomic<bool> m_regStop;
    std::atomic<bool> m_regReset;
    void fileUploadList(int count);
    int appRegisterPrinter();
    void registerTimeOut();
};

// UNPROMOTED: FIRMWAREEXE 0x001cc77c
// UNPROMOTED_SYMBOL: _Z20uploadFileListThreadPv
void *uploadFileListThread(void *arg)
{
    AppClient *client = (AppClient *)arg;
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "start";
    client->m_uploadMutex.lock();
    client->fileUploadList(10);
    client->m_uploadMutex.unlock();
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "end";
    return NULL;
}

// UNPROMOTED: FIRMWAREEXE 0x001bbd94
// UNPROMOTED_SYMBOL: _Z12appRegThreadPv
void *appRegThread(void *arg)
{
    AppClient *client = (AppClient *)arg;
    qDebug() << __FUNCTION__ << "注册线程启动";
    bool timedOut = false;
    int retryCount = 0;
    while (!client->m_regStop.load()) {
        if (client->appRegisterPrinter() >= 0) {
            qDebug() << __FUNCTION__ << "注册成功，线程退出";
            if (MainWindow::instMainWindow && MainWindow::instMainWindow->m_wifi) {
                MainWindow::instMainWindow->m_wifi->checkAndSetWifiCountry();
            }
            break;
        }
        int delaySteps = (retryCount < 31) ? 50 : 600;
        retryCount++;
        if (retryCount > 30 && !timedOut) {
            timedOut = true;
            client->registerTimeOut();
        }
        for (int i = 0; i < delaySteps; i++) {
            if (client->m_regStop.load()) {
                goto done;
            }
            usleep(100000);
            if (client->m_regReset.load()) {
                retryCount = 0;
                timedOut = false;
                client->m_regReset.store(false);
            }
        }
    }
done:
    client->m_regReset.store(false);
    client->m_regStop.store(false);
    pthread_exit(NULL);
}

// ADDRESS: FIRMWAREEXE 0x000524fc
// SYMBOL: _Z18cameraHappendErrorPv
void *cameraHappendError(void *arg)
{
    MainWindow *w = (MainWindow *)arg;
    if (w) {
        bool oldStatus = getConfigFile()->configFile()->getCameraVideoStatus();
        w->doCloseCameraSync();
        sleep(1);
        w->doOpenCameraSync();
        if (oldStatus) {
            if (ffsdk::Singleton<CameraFacade>::instance()->getCameraRunning()) {
                getConfigFile()->configFile()->setCameraVideoStatus(true);
#line 2422 "../source/UI/mainwindow.cpp"
                qDebug() << __FUNCTION__ << __LINE__ << "restore camera video status";
            }
        }
    }
    pthread_exit(NULL);
}
