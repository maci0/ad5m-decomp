#include <stdio.h>
#include <string.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QString>

static const char *__attribute__((used)) s_cam_detect_w53_rodata_anchor() { return __func__; }

class CameraRun {
public:
    std::string m_deviceName; // +0x00
    int m_fd;                 // +0x04

    int detectingCameraDevices();
};

// ADDRESS: FIRMWAREEXE 0x000f8ef8
// SYMBOL: _ZN9CameraRun22detectingCameraDevicesEv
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
