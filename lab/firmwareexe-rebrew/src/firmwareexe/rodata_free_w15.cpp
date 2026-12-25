#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QWidget>

#include <atomic>
#include <pthread.h>
#include <unistd.h>

static const char _rodata_anchor_rf[16] = "rodata_free";
extern "C" const char *_get_rodata_anchor_rf() { return _rodata_anchor_rf; }

// ADDRESS: FIRMWAREEXE 0x002556e4
// SYMBOL: _Z14NimMultispotCBPKcPKv
void NimMultispotCB(const char *json_extension, const void *user_data)
{
    (void)user_data;
    qDebug() << __FUNCTION__ << "msg: " << QString(json_extension);
}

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
        for (int i = 0; i < delaySteps && !client->m_regStop.load(); i++) {
            usleep(100000);
            if (client->m_regReset.load()) {
                retryCount = 0;
                timedOut = false;
                client->m_regReset.store(false);
            }
        }
    }
    client->m_regReset.store(false);
    client->m_regStop.store(false);
    return NULL;
}

// UNPROMOTED: FIRMWAREEXE 0x000524fc
// UNPROMOTED_SYMBOL: _Z18cameraHappendErrorPv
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
    return NULL;
}

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

class ConfirmDialog : public QWidget {
public:
    int _pad;
    static ConfirmDialog *instConfirmDialog;
    static const QMetaObject staticMetaObject;
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    static QString tr(const char *s, const char *c = 0);
};

// UNPROMOTED: FIRMWAREEXE 0x000754a4
// UNPROMOTED_SYMBOL: _ZL23showMoveBoundaryWarningv
__attribute__((used))
static void showMoveBoundaryWarning()
{
    QString msg = QObject::tr("Axis limit reached, can't move any further.");
    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, QString(msg), ConfirmDialog::tr("Ok"));
    }
    ConfirmDialog::instConfirmDialog->show();
}
