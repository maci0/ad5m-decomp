// Whole-TU recombination of ../source/common/cameraRun.cpp (w69).
// Already-matched CameraRun::detectingCameraDevices is included as // CONTEXT-ONLY.
// Only the unmatched target carries // UNPROMOTED:.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QString>

static const char *__attribute__((used)) s_camrun_w69_rodata_anchor() { return __func__; }

class CameraRun {
public:
    std::string m_deviceName; // +0x00
    int m_fd;                 // +0x04

    bool startCameraCmd();
    int detectingCameraDevices();
};

// ADDRESS: FIRMWAREEXE 0x000f8418
// SYMBOL: _ZN9CameraRun14startCameraCmdEv
bool CameraRun::startCameraCmd() {
    QString cmd(
        "/opt/mjpg-streamer/bin/mjpg_streamer -i \"input_uvc.so -r 1280x720 -f 30\" -o \"output_file.so -f /data/camera -d 3000 -s 2\" -o \"output_http.so -w /opt/mjpg-streamer/www --port 8080\" &");
    system(cmd.toStdString().c_str());
    return true;
}

// CONTEXT-ONLY: CameraRun::detectingCameraDevices (0x000f8ef8)
int CameraRun::detectingCameraDevices()
{
    std::string cmd = "/bin/ls /dev/video*";
    FILE *fp = popen(cmd.c_str(), "r");
    if (fp == NULL) {
        qCritical() << "../source/common/cameraRun.cpp" << __FUNCTION__ << "open camera device error";
        return -1;
    }

    std::string result;
    char buf[128];
    while (!feof(fp)) {
        size_t n = fread(buf, 1, sizeof(buf), fp);
        if (ferror(fp)) {
            return -1;
        }
        buf[n] = '\0';
        result.append(buf, strlen(buf));
    }
    pclose(fp);

    if (result.find("No") != std::string::npos) {
        qCritical() << "../source/common/cameraRun.cpp" << __FUNCTION__ << "no find camera device";
        return -1;
    }

    result.erase(0, result.find_first_not_of(" "));
    m_deviceName = result.substr(0, result.find_first_of("\n"));
    qCritical() << "../source/common/cameraRun.cpp" << __FUNCTION__ << "find camera device:" << QString::fromStdString(m_deviceName);

    if (QString().fromStdString(m_deviceName).trimmed().isEmpty()) {
        return -1;
    }
    return 0;
}
