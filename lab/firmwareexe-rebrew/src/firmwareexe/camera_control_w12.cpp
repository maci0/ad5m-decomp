#include <pthread.h>
#include <signal.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

namespace ffsdk {
class Mutex {
public:
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
    uint8_t pad00[0x18];
};
} // namespace ffsdk

struct global_control_camera {
    int f00;                        // +0x00 (CameraControl+0x10)
    int f04;                        // +0x04 (CameraControl+0x14)
    int f08;                        // +0x08 (CameraControl+0x18)
    pthread_mutex_t m0c;            // +0x0c (CameraControl+0x1c)
    pthread_mutex_t m24;            // +0x24 (CameraControl+0x34)
    uint8_t pad3c[0x40 - 0x3c];
    pthread_cond_t c40;             // +0x40 (CameraControl+0x50)
    uint8_t pad70[0x78 - 0x70];
};

class InputCamera : public QObject {
public:
    uint8_t pad08[0x3a4 - 0x08];
    InputCamera(global_control_camera *cam, QObject *parent = 0);
    virtual ~InputCamera();
    virtual void v2();
    virtual void v3();
    virtual void stop();
    void setSnapShot(bool flag);
    bool getSnapShot();
};

class OutputHttp {
public:
    uint8_t pad00[0x20];
    OutputHttp(global_control_camera *cam);
    ~OutputHttp();
};

class CameraControl : public QObject {
public:
    QString m_rtmpUrl;              // +0x08
    uint8_t pad0c[0x10 - 0x0c];
    global_control_camera m_cam;    // +0x10
    InputCamera *m_inputCamera;     // +0x88
    OutputHttp *m_outputHttp;       // +0x8c
    ffsdk::Mutex m_mutex90;         // +0x90
    QString m_strA8;                // +0xa8
    bool m_suspended;               // +0xac
    uint8_t padad[0xb0 - 0xad];
    ffsdk::Mutex m_suspendMutex;    // +0xb0

    CameraControl();
    ~CameraControl();
    void createInputAndOutputClass();
    void destroyInputAndOutputClass();
    void suspendForEncode(bool suspend);
    void setRtmpStreamStatus(bool status);
    int syncCreateSnapShot();
};

// ADDRESS: FIRMWAREEXE 0x00230500
// SYMBOL: _ZN13CameraControlC1Ev
CameraControl::CameraControl()
    : QObject(0)
{
    qCritical() << "../source/videoStreamer/CameraControl.cpp" << __FUNCTION__;
    signal(SIGPIPE, SIG_IGN);
    m_inputCamera = 0;
    m_outputHttp = 0;
    m_rtmpUrl = "rtmp://115.231.29.49:2045/Adventurer5M/SNMOMC9900796";
    m_strA8 = "";
    m_suspendMutex.lock();
    m_suspended = false;
    m_suspendMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x0022fcc0
// SYMBOL: _ZN13CameraControlD1Ev
CameraControl::~CameraControl()
{
    qCritical() << "../source/videoStreamer/CameraControl.cpp" << __FUNCTION__;
}

// ADDRESS: FIRMWAREEXE 0x002300c4
// SYMBOL: _ZN13CameraControl25createInputAndOutputClassEv
void CameraControl::createInputAndOutputClass()
{
    qCritical() << "../source/videoStreamer/CameraControl.cpp" << __FUNCTION__;
    m_cam.f00 = 0;
    m_cam.f04 = 0;
    m_cam.f08 = 0;
    pthread_mutex_init(&m_cam.m0c, 0);
    pthread_mutex_init(&m_cam.m24, 0);
    pthread_cond_init(&m_cam.c40, 0);
    m_inputCamera = new InputCamera(&m_cam, 0);
    m_outputHttp = new OutputHttp(&m_cam);
}

#line 225 "../source/videoStreamer/CameraControl.cpp"
void CameraControl::destroyInputAndOutputClass()
{
    qCritical() << __FUNCTION__ << __LINE__;
    if (m_inputCamera != 0) {
        m_inputCamera->stop();
        m_inputCamera = 0;
    }
    if (m_outputHttp != 0) {
        delete m_outputHttp;
        m_outputHttp = 0;
    }
    pthread_mutex_destroy(&m_cam.m24);
    pthread_cond_destroy(&m_cam.c40);
    pthread_mutex_destroy(&m_cam.m0c);
    system("echo 3 > /proc/sys/vm/drop_caches");
}

void CameraControl::suspendForEncode(bool suspend)
{
    qDebug() << "../source/videoStreamer/CameraControl.cpp" << __FUNCTION__ << "suspend: " << suspend;
    if (suspend) {
        setRtmpStreamStatus(false);
        m_suspendMutex.lock();
        m_suspended = true;
        m_suspendMutex.unlock();
    } else {
        m_suspendMutex.lock();
        m_suspended = false;
        m_suspendMutex.unlock();
    }
}

int CameraControl::syncCreateSnapShot()
{
    m_suspendMutex.lock();
    bool suspended = m_suspended;
    m_suspendMutex.unlock();
    if (suspended || m_inputCamera == 0) {
        return 0;
    }
    m_inputCamera->setSnapShot(true);
    int retry = 30;
    while (retry > 0) {
        usleep(200000);
        m_suspendMutex.lock();
        bool s = m_suspended;
        m_suspendMutex.unlock();
        if (s) {
            m_inputCamera->setSnapShot(false);
            return 0;
        }
        if (m_inputCamera == 0) {
            m_inputCamera->setSnapShot(false);
            return 0;
        }
        if (!m_inputCamera->getSnapShot()) {
            sync();
            m_inputCamera->setSnapShot(false);
            return 0;
        }
        retry--;
    }
    qCritical() << "../source/videoStreamer/CameraControl.cpp" << __FUNCTION__ << " getSnapShot timeOut : " << m_inputCamera->getSnapShot();
    m_inputCamera->setSnapShot(false);
    return -1;
}
