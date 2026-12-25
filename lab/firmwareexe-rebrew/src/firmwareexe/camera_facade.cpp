#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <unistd.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QWidget>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ in all CameraFacade functions pools via ldr [pc].
static const char *__attribute__((used)) s_camera_facade_rodata_anchor() { return __func__; }

namespace ffsdk {
class Mutex {
public:
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
    pthread_mutex_t m_mutex;
};

class MutexLocker {
public:
    explicit MutexLocker(Mutex *m);
    ~MutexLocker();
    Mutex *m_mutex;
};

class FileManager {
public:
    static bool exists(const std::string &path);
};
} // namespace ffsdk

class Config {
public:
    bool getCameraStatus();
    void updateFileModifyTime(const std::string &path);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad[0x18 - sizeof(QWidget)];
    QString m_snapVideoName; // +0x18
};

class CameraControl {
public:
    int setSnapshotDir(const std::string &dir);
    int setSnapShotFileName(const std::string &name);
    int getSnapShotFilePathName(std::string &path);
    int syncCreateSnapShot();
};

void *threadSnapVideo(void *arg);
void *snapthreadShotPicture(void *arg);

class CameraFacade : public QObject {
public:
    ffsdk::Mutex m_mutex0;          // +0x08
    ffsdk::Mutex m_openMutex;       // +0x20
    ffsdk::Mutex m_shotMutex;       // +0x38
    ffsdk::Mutex m_mutex3;          // +0x50
    ffsdk::Mutex m_runningMutex;    // +0x68
    ffsdk::Mutex m_shotThreadMutex; // +0x80
    bool m_cameraRunning;           // +0x98
    uint8_t pad99[2];
    bool m_shotThreadStarted;       // +0x9b
    CameraControl *m_control;       // +0x9c

    inline bool getCameraRunning() {
        m_runningMutex.lock();
        bool ret = m_cameraRunning;
        m_runningMutex.unlock();
        return ret;
    }

    void sig_cameraHappendError();
    void createSnapShotVideo(QString fileName);
    void startShotPictureThread();
    int doShotPicture();
};

// ADDRESS: FIRMWAREEXE 0x002315b4
// SYMBOL: _ZN12CameraFacade19createSnapShotVideoE7QString
void CameraFacade::createSnapShotVideo(QString fileName) {
    MainWindow::instMainWindow->m_snapVideoName = fileName;
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 8 * 1024 * 1024);
    if (pthread_create(&tid, &attr, threadSnapVideo, this) != 0) {
        qCritical() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// ADDRESS: FIRMWAREEXE 0x00231a08
// SYMBOL: _ZN12CameraFacade22startShotPictureThreadEv
void CameraFacade::startShotPictureThread() {
    ffsdk::MutexLocker locker(&m_shotThreadMutex);
    if (m_shotThreadStarted || m_control == 0)
        return;

    m_control->setSnapshotDir("/data/camera");
    m_control->setSnapShotFileName("camera.jpg");

    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    pthread_t tid = 0;
    if (pthread_create(&tid, &attr, snapthreadShotPicture, this) != 0) {
        qCritical() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "create pthread error";
        pthread_attr_destroy(&attr);
        return;
    }

    m_shotThreadStarted = true;
    qCritical() << __FUNCTION__ << 178 << "shot picture thread started";
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}

// ADDRESS: FIRMWAREEXE 0x0023252c
// SYMBOL: _Z21snapthreadShotPicturePv
void *snapthreadShotPicture(void *arg) {
    CameraFacade *facade = (CameraFacade *)arg;
    int errorCount = 0;
    bool lastCanShot = true;
    while (true) {
        pthread_testcancel();
        bool cameraStatus = getConfigFile()->configFile()->getCameraStatus();
        bool cameraRunning = facade->getCameraRunning();
        bool canShot = cameraStatus && cameraRunning;
        if (canShot != lastCanShot) {
            qCritical() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__
                        << "canShot changed to:" << canShot
                        << "cameraStatus:" << cameraStatus
                        << "cameraRunning:" << cameraRunning;
            lastCanShot = canShot;
        }
        if (canShot) {
            if (facade->doShotPicture() < 0) {
                errorCount++;
                if (errorCount > 9) {
                    errorCount = 0;
                    facade->sig_cameraHappendError();
                }
            } else {
                errorCount = 0;
            }
        }
        sleep(5);
    }
}
