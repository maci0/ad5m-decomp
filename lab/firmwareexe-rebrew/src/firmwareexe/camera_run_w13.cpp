#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QString>

class CameraRun {
public:
    int startCameraCmd();
    int closeCameraDevice();

private:
    uint32_t m_pad;
    int m_fd;
};

// UNPROMOTED: FIRMWAREEXE 0x000f8418
// UNPROMOTED_SYMBOL: _ZN9CameraRun14startCameraCmdEv
int CameraRun::startCameraCmd()
{
    QString cmd = "/opt/mjpg-streamer/bin/mjpg_streamer -i \"input_uvc.so -r 1280x720 -f 30\" -o \"output_file.so -f /data/camera -d 3000 -s 2\" -o \"output_http.so -w /opt/mjpg-streamer/www --port 8080\" &";
    system(cmd.toStdString().c_str());
    return 1;
}

// ADDRESS: FIRMWAREEXE 0x000f8528
// SYMBOL: _ZN9CameraRun17closeCameraDeviceEv
int CameraRun::closeCameraDevice()
{
    qCritical() << "../source/common/cameraRun.cpp" << __FUNCTION__ << m_fd;
    system("killall mjpg_streamer");
    if (m_fd > 0) {
        close(m_fd);
        m_fd = -1;
    }
    return 0;
}
