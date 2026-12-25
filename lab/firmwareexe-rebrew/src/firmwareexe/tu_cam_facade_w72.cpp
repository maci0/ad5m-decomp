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
    void setCameraStatus(bool status);
    void setCameraVideoStatus(bool status);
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
    CameraControl();
    ~CameraControl();
    int openCamera();
    void closeCamera();
    void clearCameraStreamer();
    void setRtmpStreamStatus(bool status);
    bool getCameraErrorStatus();
    void stopShotnapPicture(bool stop);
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

    CameraFacade();
    virtual ~CameraFacade();

    void sig_cameraHappendError();
    void sig_mainCameraStatus(bool status);

    void emitSigOpenError();
    void clearCameraStreamer();
    void setCameraRunning(bool running);
    bool getCameraRunning();
    void setRtmpStreamStatus(bool status);
    bool getCameraErrorStatus();
    void cameraHappendError();
    void emitSigCloseCamera();
    void emitSigOpenCamera();
    int openCamera();
    int closeCamera();
    void createSnapShotVideo(QString fileName);
    void startShotPictureThread();
    int doShotPicture();
};

// CONTEXT-ONLY: 0x0023252c _Z21snapthreadShotPicturePv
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

// ADDRESS: FIRMWAREEXE 0x00231f18
// SYMBOL: _ZN12CameraFacade13doShotPictureEv
int CameraFacade::doShotPicture() {
    ffsdk::MutexLocker locker(&m_shotMutex);
    qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "camera running: " << getCameraRunning();
    if (m_control == 0) {
        return 0;
    }
    if (!getCameraRunning()) {
        return 0;
    }
    if (m_control->syncCreateSnapShot() < 0) {
        return -1;
    }
    if (!getCameraRunning()) {
        return 0;
    }
    std::string pathName;
    QString qPath;
    m_control->getSnapShotFilePathName(pathName);
    for (int i = 0; i < 3; i++) {
        if (ffsdk::FileManager::exists(pathName)) {
            break;
        }
        usleep(100000);
    }
    qPath = QString().fromStdString(pathName);
    if (qPath.contains("/data/camera")) {
        getConfigFile()->configFile()->updateFileModifyTime(pathName);
        qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "set shot picture time";
    }
    return 0;
}

// CONTEXT-ONLY: 0x00231a08 _ZN12CameraFacade22startShotPictureThreadEv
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

// CONTEXT-ONLY: 0x002315b4 _ZN12CameraFacade19createSnapShotVideoE7QString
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

// CONTEXT-ONLY: 0x0023153c _ZN12CameraFacadeD1Ev
CameraFacade::~CameraFacade() {
    if (m_control) {
        closeCamera();
        delete m_control;
        m_control = 0;
    }
}

// CONTEXT-ONLY: 0x00231364 _ZN12CameraFacade11closeCameraEv
int CameraFacade::closeCamera() {
    qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __func__;
    m_openMutex.lock();
    m_runningMutex.lock();
    m_cameraRunning = false;
    m_runningMutex.unlock();
    m_control->stopShotnapPicture(true);
    if (m_control) {
        m_control->closeCamera();
    }
    emitSigCloseCamera();
    sync();
    m_openMutex.unlock();
    return 0;
}

// CONTEXT-ONLY: 0x00231324 _ZN12CameraFacade10openCameraEv
int CameraFacade::openCamera() {
    m_openMutex.lock();
    int ret = -1;
    if (m_control) {
        ret = m_control->openCamera();
        if (ret < 0) {
            emitSigOpenError();
            m_openMutex.unlock();
            return ret;
        }
        emitSigOpenCamera();
    }
    m_openMutex.unlock();
    return ret;
}

// CONTEXT-ONLY: 0x0023115c _ZN12CameraFacade17emitSigOpenCameraEv
void CameraFacade::emitSigOpenCamera() {
    qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __func__;
    setCameraRunning(true);
    getConfigFile()->configFile()->setCameraStatus(true);
    m_control->stopShotnapPicture(false);
    sig_mainCameraStatus(true);
}

// CONTEXT-ONLY: 0x00230fb4 _ZN12CameraFacade18emitSigCloseCameraEv
void CameraFacade::emitSigCloseCamera() {
    qDebug() << "../source/videoStreamer/CameraFacade.cpp" << "emitSigCloseCamera";
    getConfigFile()->configFile()->setCameraStatus(false);
    getConfigFile()->configFile()->setCameraVideoStatus(false);
}

// CONTEXT-ONLY: 0x00230fb0 _ZN12CameraFacade18cameraHappendErrorEv
void CameraFacade::cameraHappendError() {
    sig_cameraHappendError();
}

// CONTEXT-ONLY: 0x00230fa4 _ZN12CameraFacade20getCameraErrorStatusEv
bool CameraFacade::getCameraErrorStatus() {
    if (m_control) {
        return m_control->getCameraErrorStatus();
    }
    return false;
}

// CONTEXT-ONLY: 0x00230f98 _ZN12CameraFacade19setRtmpStreamStatusEb
void CameraFacade::setRtmpStreamStatus(bool status) {
    if (m_control) {
        m_control->setRtmpStreamStatus(status);
    }
}

// CONTEXT-ONLY: 0x00230f7c _ZN12CameraFacade16getCameraRunningEv
bool CameraFacade::getCameraRunning() {
    m_runningMutex.lock();
    bool ret = m_cameraRunning;
    m_runningMutex.unlock();
    return ret;
}

// CONTEXT-ONLY: 0x00230f5c _ZN12CameraFacade16setCameraRunningEb
void CameraFacade::setCameraRunning(bool running) {
    m_runningMutex.lock();
    m_cameraRunning = running;
    m_runningMutex.unlock();
}

// CONTEXT-ONLY: 0x00230f50 _ZN12CameraFacade19clearCameraStreamerEv
void CameraFacade::clearCameraStreamer() {
    if (m_control) {
        m_control->clearCameraStreamer();
    }
}

// CONTEXT-ONLY: 0x00230f20 _ZN12CameraFacade16emitSigOpenErrorEv
void CameraFacade::emitSigOpenError() {
    setCameraRunning(false);
    m_control->stopShotnapPicture(true);
    sig_mainCameraStatus(false);
}

// CONTEXT-ONLY: 0x00230e60 _ZN12CameraFacadeC1Ev
CameraFacade::CameraFacade()
    : QObject(0), m_mutex0(), m_openMutex(), m_shotMutex(), m_mutex3(), m_runningMutex(), m_shotThreadMutex() {
    m_shotThreadStarted = false;
    m_control = new CameraControl();
    m_runningMutex.lock();
    m_cameraRunning = false;
    m_runningMutex.unlock();
}
