#include <pthread.h>
#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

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
    int runCamera();
    int getCameraOpenStatus();
};

class OutputHttp {
public:
    uint8_t pad00[0x20];
    int startHttpServerPthread();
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

    void createInputAndOutputClass();
    void destroyInputAndOutputClass();
    int openCamera();
};

// ADDRESS: FIRMWAREEXE 0x00230798
// SYMBOL: _ZN13CameraControl10openCameraEv
int CameraControl::openCamera() {
    qCritical() << "../source/videoStreamer/CameraControl.cpp" << __FUNCTION__;
    int ret = 0;
    if (m_inputCamera || m_outputHttp) {
        if (m_inputCamera && m_outputHttp && m_inputCamera->getCameraOpenStatus()) {
            return ret;
        }
        qCritical() << "../source/videoStreamer/CameraControl.cpp" << __FUNCTION__
                    << "residual camera object not truly opened, rebuild";
        destroyInputAndOutputClass();
    }
    if (!m_inputCamera && !m_outputHttp) {
        createInputAndOutputClass();
        ret = m_inputCamera->runCamera();
        if (ret < 0) {
            destroyInputAndOutputClass();
        } else {
            m_outputHttp->startHttpServerPthread();
        }
    }
    return ret;
}
