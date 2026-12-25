#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/select.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/types.h>
#include <linux/videodev2.h>
#include <iostream>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_input_camera_rodata_anchor() { return __func__; }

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
} // namespace ffsdk

struct global_control_camera;

struct VideoBuffer {
    void *start;
    size_t length;
};

void *camera_thread(void *arg);
void cameraThreadCancelCleanup(void *arg);

struct CameraClientInfo {
    unsigned char *buf;        // +0x00
    int size;                  // +0x04
    int clientCount;           // +0x08
    pthread_mutex_t mutex;     // +0x0c (24B -> +0x24)
    pthread_mutex_t condMutex; // +0x24 (24B -> +0x3c)
    uint32_t pad3c;            // +0x3c
    pthread_cond_t cond;       // +0x40 (48B -> +0x70)
    struct timeval timestamp;  // +0x70 (8B)
};

struct user_buffer_info {
    struct v4l2_buffer *v4l2Buf; // +0x00
    VideoBuffer *mmapStarts;     // +0x04
    int fd;                      // +0x08
    CameraClientInfo *clientInfo;// +0x0c
};

class InputCamera : public QObject {
public:
    InputCamera(global_control_camera *ctrl, QObject *parent = 0);
    virtual ~InputCamera();

    uint8_t pad0[0x18];                    // +0x08..+0x1f (QObject is 8B)
    bool m_rtmpStreamStatus;               // +0x20
    uint8_t pad1[3];                       // +0x21..+0x23
    ffsdk::Mutex m_rtmpMutex;              // +0x24 (24B -> +0x3c)
    ffsdk::Mutex m_mutex3c;                // +0x3c (24B -> +0x54)
    std::string m_devPath;                 // +0x54
    int m_fd;                              // +0x58
    int m_frameWidth;                      // +0x5c
    int m_frameHeight;                     // +0x60
    struct v4l2_capability m_cap;          // +0x64 (104B -> +0xcc)
    struct v4l2_fmtdesc m_fmtDesc;         // +0xcc (64B -> +0x10c)
    struct v4l2_format m_fmt;              // +0x10c (204B -> +0x1d8)
    struct v4l2_streamparm m_streamParm;   // +0x1d8 (204B -> +0x2a4)
    struct v4l2_requestbuffers m_reqBufs;  // +0x2a4 (20B -> +0x2b8)
    struct v4l2_buffer m_v4l2Buffer;       // +0x2b8 (68B -> +0x2fc)
    VideoBuffer *m_mmapStarts;             // +0x2fc
    pthread_t m_thread;                    // +0x300
    CameraClientInfo *m_clientInfo;        // +0x304
    pthread_mutex_t m_snapMutex;           // +0x308 (24B -> +0x320)
    pthread_mutex_t m_openMutex;           // +0x320 (24B -> +0x338)
    bool m_snapShot;                       // +0x338
    bool m_cameraOpenStatus;               // +0x339
    uint8_t pad33a[2];
    std::string m_snapDir;                 // +0x33c
    std::string m_snapFileName;            // +0x340
    int m_cameraCaptureWaitTime;           // +0x344
    bool m_transforImageError;             // +0x348
    uint8_t pad6[3];
    int m_streamFlag;                      // +0x34c
    bool m_canSendFrame;                   // +0x350
    uint8_t pad7[3];
    ffsdk::Mutex m_errorMutex;             // +0x354 (24B -> +0x36c)
    bool m_cameraRunning;                  // +0x36c
    uint8_t pad8[3];
    ffsdk::Mutex m_runningMutex;           // +0x370 (24B -> +0x388)
    bool m_cameraThreadExited;             // +0x388
    uint8_t pad9[3];
    ffsdk::Mutex m_exitMutex;              // +0x38c

    inline void setCameraThreadExited(bool exited) {
        m_exitMutex.lock();
        m_cameraThreadExited = exited;
        m_exitMutex.unlock();
    }

    inline bool getCameraThreadExited() {
        m_exitMutex.lock();
        bool exited = m_cameraThreadExited;
        m_exitMutex.unlock();
        return exited;
    }

    inline bool getCameraRunning() {
        m_runningMutex.lock();
        bool running = m_cameraRunning;
        m_runningMutex.unlock();
        return running;
    }

    inline int getConnectedClientNumber() {
        pthread_mutex_lock(&m_clientInfo->mutex);
        int n = m_clientInfo->clientCount;
        pthread_mutex_unlock(&m_clientInfo->mutex);
        return n;
    }

    inline bool getSnapShot() {
        pthread_mutex_lock(&m_snapMutex);
        bool s = m_snapShot;
        pthread_mutex_unlock(&m_snapMutex);
        return s;
    }

    inline void setSnapShot(bool snap) {
        pthread_mutex_lock(&m_snapMutex);
        m_snapShot = snap;
        pthread_mutex_unlock(&m_snapMutex);
    }

    inline bool getRtmpStreamStatus() {
        m_rtmpMutex.lock();
        bool st = m_rtmpStreamStatus;
        m_rtmpMutex.unlock();
        return st;
    }

    int getUserBufferInfo(user_buffer_info &info);
    int getSnapShotFilePathName(std::string &path);
    void sendFrame(unsigned char *data, int len);

    int closeCameraDevice();
    int startCaptureImageError();
    int getCameraFrameFormat();
    int setCameraFrameFormat();
    int checkCameraCapability();
    int openCameraDevice();
    int detectingCameraDevices();
    int setCameraCaptureFps();
    int stopCameraThreadAndWait();
    int stopCaptureImage();
    int setRtmpStreamStatus(bool status);
    void stopCameraThread();
    int stopCamera();
    int startCaptureImage();
    int requestVideoBufferFromTheKernel();
    int mapVideoBufferToUserSpace();
    int runCamera();
};

// ADDRESS: FIRMWAREEXE 0x0021fb14
// SYMBOL: _ZN11InputCamera20setCameraFrameFormatEv
int InputCamera::setCameraFrameFormat() {
    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__;
    m_fmt.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    m_fmt.fmt.pix.height = m_frameHeight;
    m_fmt.fmt.pix.width = m_frameWidth;
    m_fmt.fmt.pix.pixelformat = V4L2_PIX_FMT_MJPEG;
    m_fmt.fmt.pix.field = V4L2_FIELD_INTERLACED;
    if (ioctl(m_fd, VIDIOC_S_FMT, &m_fmt) == -1) {
        getCameraFrameFormat();
        return -1;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0021ee78
// SYMBOL: _ZN11InputCamera17closeCameraDeviceEv
int InputCamera::closeCameraDevice() {
    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << m_fd;
    if (m_fd > 0) {
        int ret = close(m_fd);
        qDebug() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "close cameraFd ret: " << ret;
        m_fd = -1;
    }
    m_transforImageError = false;
    m_snapShot = false;
    pthread_mutex_lock(&m_openMutex);
    m_cameraOpenStatus = false;
    pthread_mutex_unlock(&m_openMutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0021f4a8
// SYMBOL: _ZN11InputCamera22startCaptureImageErrorEv
int InputCamera::startCaptureImageError() {
    if (m_fd > 0) {
        enum v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        if (ioctl(m_fd, VIDIOC_STREAMOFF, &type) == -1) {
            qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__
                        << "ioctl VIDIOC_STREAMOFF error: " << strerror(errno);
        }
    }
    if (m_mmapStarts) {
        for (int i = 0; i < 2; i++) {
            munmap(m_mmapStarts[i].start, m_mmapStarts[i].length);
        }
        free(m_mmapStarts);
        m_mmapStarts = NULL;
    }
    closeCameraDevice();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00223e74
// SYMBOL: _ZN11InputCamera31requestVideoBufferFromTheKernelEv
int InputCamera::requestVideoBufferFromTheKernel() {
    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__;
    m_reqBufs.count = 2;
    m_reqBufs.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    m_reqBufs.memory = V4L2_MEMORY_MMAP;
    if (ioctl(m_fd, VIDIOC_REQBUFS, &m_reqBufs) == -1) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "request for buffers error.";
        return -1;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0021f748
// SYMBOL: _ZN11InputCamera20getCameraFrameFormatEv
int InputCamera::getCameraFrameFormat() {
    if (ioctl(m_fd, VIDIOC_G_FMT, &m_fmt) == -1) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "Unable to get format.";
        return -1;
    }
    std::cout << "fmt.type:   " << m_fmt.type << std::endl;
    std::cout << "pix.height: " << m_fmt.fmt.pix.height << std::endl;
    std::cout << "pix.width:  " << m_fmt.fmt.pix.width << std::endl;
    std::cout << "pix.field:  " << m_fmt.fmt.pix.field << std::endl;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002213c8
// SYMBOL: _ZN11InputCamera19setCameraCaptureFpsEv
int InputCamera::setCameraCaptureFps() {
    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__;
    m_streamParm.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    m_streamParm.parm.capture.timeperframe.numerator = 1;
    m_streamParm.parm.capture.timeperframe.denominator = 15;
    if (ioctl(m_fd, VIDIOC_S_PARM, &m_streamParm) == -1) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "Unable to set fps.";
        return -1;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002231fc
// SYMBOL: _ZN11InputCamera10stopCameraEv
int InputCamera::stopCamera() {
    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "m_cameraFd:" << m_fd;
    setRtmpStreamStatus(false);
    stopCameraThread();
    try {
        if (stopCaptureImage() < 0) {
            qCritical() << "../source/videoStreamer/InputCamera.cpp" << "stopCaptureImage error";
        }
    } catch (QString e) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << "stopCaptureImage catch:" << e;
    } catch (...) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << "stopCaptureImage catch...";
    }
    m_transforImageError = false;
    int ret = closeCameraDevice();
    if (ret < 0) {
        return ret;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0021fcf0
// SYMBOL: _ZN11InputCamera21checkCameraCapabilityEv
int InputCamera::checkCameraCapability() {
    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__;
    int ret = ioctl(m_fd, VIDIOC_QUERYCAP, &m_cap);
    if (ret < 0) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "ioctl:VIDIOC_QUERYCAP error";
        return ret;
    }
    if (!(m_cap.capabilities & V4L2_CAP_VIDEO_CAPTURE)) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "/dev/video is no video capture device";
        return -1;
    }
    if (!(m_cap.capabilities & V4L2_CAP_STREAMING)) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "/dev/video does not support streaming i/o.";
        return -1;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00224204
// SYMBOL: _ZN11InputCamera25mapVideoBufferToUserSpaceEv
int InputCamera::mapVideoBufferToUserSpace() {
    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__;
    m_mmapStarts = (VideoBuffer *)malloc(m_reqBufs.count * sizeof(VideoBuffer));
    if (!m_mmapStarts) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "Out of memory.\n";
        return -1;
    }
    for (int i = 0; i < 2; i++) {
        m_v4l2Buffer.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        m_v4l2Buffer.memory = V4L2_MEMORY_MMAP;
        m_v4l2Buffer.index = i;
        if (ioctl(m_fd, VIDIOC_QUERYBUF, &m_v4l2Buffer) == -1) {
            qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "query buffer error.";
            return -1;
        }
        m_mmapStarts[i].length = m_v4l2Buffer.length;
        m_mmapStarts[i].start = mmap(NULL, m_v4l2Buffer.length, PROT_READ | PROT_WRITE, MAP_SHARED, m_fd, m_v4l2Buffer.m.offset);
        if (m_mmapStarts[i].start == MAP_FAILED) {
            qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "buffer map error\n";
            return -1;
        }
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0022369c
// SYMBOL: _ZN11InputCamera17startCaptureImageEv
int InputCamera::startCaptureImage() {
    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__;
    for (int i = 0; i < 2; i++) {
        m_v4l2Buffer.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        m_v4l2Buffer.memory = V4L2_MEMORY_MMAP;
        m_v4l2Buffer.index = i;
        ioctl(m_fd, VIDIOC_QBUF, &m_v4l2Buffer);
    }
    enum v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    if (ioctl(m_fd, VIDIOC_STREAMON, &type) == -1) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "start capture image error.";
        return -1;
    }
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 8 * 1024 * 1024);
    setCameraThreadExited(false);
    if (pthread_create(&m_thread, &attr, camera_thread, this) != 0) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "create camera capture image thread error.";
        pthread_attr_destroy(&attr);
        return -1;
    }
    size_t stackSize;
    pthread_attr_getstacksize(&attr, &stackSize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "pthread size: " << stackSize;
    pthread_detach(m_thread);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00221754
// SYMBOL: _ZN11InputCamera23stopCameraThreadAndWaitEv
int InputCamera::stopCameraThreadAndWait() {
    if (m_thread == 0) {
        return 0;
    }
    CameraClientInfo *p = m_clientInfo;
    if (p) {
        pthread_mutex_lock(&p->condMutex);
    }
    pthread_cond_broadcast(&m_clientInfo->cond);
    if (p) {
        pthread_mutex_unlock(&m_clientInfo->condMutex);
    }
    for (int i = 0; i < 10; i++) {
        if (getCameraThreadExited()) {
            break;
        }
        usleep(200000);
    }
    if (!getCameraThreadExited()) {
        int ret = pthread_cancel(m_thread);
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "pthread_cancel:" << ret;
        for (int i = 0; i < 5; i++) {
            if (getCameraThreadExited()) {
                break;
            }
            usleep(200000);
        }
    }
    if (getCameraThreadExited()) {
        qCritical() << __FUNCTION__ << 814
                    << "camera thread exited, skip join(detached). pid:" << m_thread;
        m_thread = 0;
        return 0;
    } else {
        qCritical() << __FUNCTION__ << 819 << "camera thread still alive!";
        m_thread = 0;
        return -1;
    }
}

// ADDRESS: FIRMWAREEXE 0x002203e8
// SYMBOL: _ZN11InputCamera16openCameraDeviceEv
int InputCamera::openCameraDevice() {
    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__;
    int ret = access(m_devPath.c_str(), F_OK);
    if (ret < 0) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__
                    << QString::fromStdString(m_devPath) << " does not exist.";
        return ret;
    }
    m_fd = open(m_devPath.c_str(), O_RDWR | O_CLOEXEC);
    if (m_fd < 0) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "open camera device error.\n";
        return m_fd;
    }
    qDebug() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "m_cameraFd:" << m_fd;
    pthread_mutex_lock(&m_openMutex);
    m_cameraOpenStatus = true;
    pthread_mutex_unlock(&m_openMutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00221dd8
// SYMBOL: _ZN11InputCameraD2Ev
InputCamera::~InputCamera() {
    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__;
    if (m_thread != 0) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "m_cameraThreadPid:" << m_thread;
        stopCameraThread();
        stopCameraThreadAndWait();
        m_thread = 0;
    }
    if (m_mmapStarts && getCameraThreadExited()) {
        for (int i = 0; i < 2; i++) {
            munmap(m_mmapStarts[i].start, m_mmapStarts[i].length);
        }
        free(m_mmapStarts);
        m_mmapStarts = NULL;
    }
    m_streamFlag = 0;
    pthread_mutex_destroy(&m_snapMutex);
    pthread_mutex_destroy(&m_openMutex);
}

// ADDRESS: FIRMWAREEXE 0x0021eb90
// SYMBOL: _ZN11InputCameraC1EP21global_control_cameraP7QObject
InputCamera::InputCamera(global_control_camera *ctrl, QObject *parent)
    : QObject(parent),
      m_devPath("/dev/video0"),
      m_frameWidth(480),
      m_frameHeight(640),
      m_snapDir("/data/camera"),
      m_snapFileName("camera.jpg"),
      m_cameraCaptureWaitTime(20000),
      m_cameraRunning(true) {
    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__;
    m_clientInfo = (CameraClientInfo *)ctrl;
    m_fd = -1;
    m_cameraThreadExited = true;
    m_thread = 0;
    m_mmapStarts = NULL;
    m_snapShot = false;
    m_cameraOpenStatus = false;
    m_transforImageError = false;
    m_streamFlag = 0;
    m_canSendFrame = false;
    pthread_mutex_init(&m_snapMutex, NULL);
    pthread_mutex_init(&m_openMutex, NULL);
}

// ADDRESS: FIRMWAREEXE 0x00222308
// SYMBOL: _ZN11InputCamera16stopCaptureImageEv
int InputCamera::stopCaptureImage() {
    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__
                << "cameraThreadPid:" << m_thread
                << " m_isTranforError: " << m_transforImageError;
    int ret = stopCameraThreadAndWait();
    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "close cameraThreadPid";
    if (ret < 0) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__
                    << "camera thread still alive, skip buffer release";
        return -1;
    }
    if (m_fd > 0) {
        enum v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        if (ioctl(m_fd, VIDIOC_STREAMOFF, &type) == -1) {
            qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__
                        << "m_cameraFd:" << m_fd;
            qCritical() << "ioctl VIDIOC_STREAMOFF error: " << strerror(errno);
        }
    }
    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "streamoff m_cameraFd";
    if (m_mmapStarts) {
        for (int i = 0; i < 2; i++) {
            munmap(m_mmapStarts[i].start, m_mmapStarts[i].length);
        }
        free(m_mmapStarts);
        m_mmapStarts = NULL;
    }
    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "munmap m_buffers";
    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "end";
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00220c00
// SYMBOL: _ZN11InputCamera22detectingCameraDevicesEv
int InputCamera::detectingCameraDevices() {
    std::string cmd = "/bin/ls /dev/video*";
    FILE *fp = popen(cmd.c_str(), "r");
    if (!fp) {
        std::cout << "popen error." << std::endl;
        return -1;
    }
    std::string result;
    char buf[128];
    while (!feof(fp)) {
        size_t n = fread(buf, 1, 128, fp);
        if (ferror(fp)) {
            std::cout << "fread error" << std::endl;
            return -1;
        }
        buf[n] = '\0';
        result.append(buf, strlen(buf));
    }
    pclose(fp);
    if (result.find("No") != std::string::npos) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "no find camera device";
        return -1;
    }
    result.erase(0, result.find_first_not_of(" "));
    m_devPath = result.substr(0, result.find_first_of("\n"));
    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__
                << "find camera device:" << QString::fromStdString(m_devPath);
    return 0;
}

