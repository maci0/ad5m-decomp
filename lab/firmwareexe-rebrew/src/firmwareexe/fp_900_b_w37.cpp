#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QToolButton>

// Minimal class declarations matching stock AD5M Pro firmwareExe layouts.
class InputCamera {
public:
    bool getCameraOpenStatus();
    int runCamera();
};

class OutputHttp {
public:
    void startHttpServerPthread();
};

namespace ffsdk {
class Mutex {
public:
    uint8_t m_mutex[24];
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
} // namespace ffsdk

class CameraControl : public QObject {
public:
    QString m_headText;
    uint8_t m_reservedHead[0x88 - sizeof(QObject) - sizeof(QString)];
    InputCamera *m_inputCamera;
    OutputHttp *m_outputHttp;
    ffsdk::Mutex m_mtx1;
    QString m_stopText;
    bool m_stopSnapshot;
    uint8_t m_reserved_ad[3];
    ffsdk::Mutex m_stopMutex;

    void createInputAndOutputClass();
    void destroyInputAndOutputClass();
    int openCamera();
};

class Config {
public:
    std::string getPrinterSerialNumber();
    std::string getExtruderTypeInfo();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class MachineInfo : public QObject {
public:
    QString getMediaLogCount();
    bool pingCheckNetwork(std::string cmd);
    void sig_copySuccessful();
    void sig_copyFailed();
};

namespace Ui {
class ExtruderTypeInfo {
public:
    QWidget *onePagewidget;   // +0x00
    QToolButton *btnType1;    // +0x04
    QToolButton *btnType2;    // +0x08
    QToolButton *btnType4;    // +0x0c
    QToolButton *btnType3;    // +0x10
};
} // namespace Ui

class ExtruderTypeInfo : public QDialog {
public:
    Ui::ExtruderTypeInfo *ui; // +0x14 (after QDialog 20B)
    void initWidget();
};

// UNPROMOTED: FIRMWAREEXE 0x00230798
// UNPROMOTED_SYMBOL: _ZN13CameraControl10openCameraEv
int CameraControl::openCamera() {
    qCritical() << "../source/videoStreamer/CameraControl.cpp" << __FUNCTION__;
    if (m_inputCamera != NULL && m_outputHttp != NULL && m_inputCamera->getCameraOpenStatus()) {
        return 0;
    }
    if (m_inputCamera != NULL || m_outputHttp != NULL) {
        qCritical() << "../source/videoStreamer/CameraControl.cpp" << __FUNCTION__
                    << "residual camera object not truly opened, rebuild";
        destroyInputAndOutputClass();
        if (m_inputCamera != NULL || m_outputHttp != NULL) {
            return 0;
        }
    }
    createInputAndOutputClass();
    int ret = m_inputCamera->runCamera();
    if (ret < 0) {
        destroyInputAndOutputClass();
    } else {
        m_outputHttp->startHttpServerPthread();
    }
    return ret;
}

// UNPROMOTED: FIRMWAREEXE 0x001a054c
// UNPROMOTED_SYMBOL: _ZN11MachineInfo16getMediaLogCountEv
QString MachineInfo::getMediaLogCount() {
    QString sn = QString().fromStdString(getConfigFile()->configFile()->getPrinterSerialNumber()).trimmed();
    QString machineType = "Adventurer5MPro";
    QString cmd = "ls /media/" + machineType + "-" + sn + "-log-*.zip | wc -l";
    FILE *fp = popen(cmd.toStdString().c_str(), "r");
    if (fp == NULL) {
        qWarning() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "popen file error";
        return "0";
    }
    char buf[10] = {0};
    fread(buf, 1, sizeof(buf), fp);
    pclose(fp);
    qDebug() << "/media log count:" << QString(buf).trimmed();
    return QString(buf).trimmed();
}

// UNPROMOTED: FIRMWAREEXE 0x001a1a14
// UNPROMOTED_SYMBOL: _ZN11MachineInfo16pingCheckNetworkESs
bool MachineInfo::pingCheckNetwork(std::string cmd) {
    FILE *fp = popen(cmd.c_str(), "r");
    if (fp == NULL) {
        qWarning() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "popen file error";
        return false;
    }
    char buff[2048];
    memset(buff, 0, sizeof(buff));
    fread(buff, 1, sizeof(buff), fp);
    pclose(fp);
    qDebug() << "buff:" << QString(buff);
    QRegExp rx("(\\d+)(% packet loss)");
    if (rx.indexIn(buff, 0) < 0) {
        qWarning() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "reg error ";
        return false;
    }
    int loss = rx.cap(1).toInt(0, 10);
    qDebug() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "loss value: " << loss;
    return loss <= 80;
}

// ADDRESS: FIRMWAREEXE 0x001a2380
// SYMBOL: _Z19pthreadCopyLogfilesPv
void *pthreadCopyLogfiles(void *arg) {
    MachineInfo *info = (MachineInfo *)arg;
    QString logCount = info->getMediaLogCount();
    info->pingCheckNetwork("ping -c 5 8.8.8.8");
    QString cmdDmesg("dmesg > /data/logFiles/dmesg.copyLog.log");
    system(cmdDmesg.toStdString().c_str());
    sync();
    QString sn = QString().fromStdString(getConfigFile()->configFile()->getPrinterSerialNumber()).trimmed();
    QString machineType = "Adventurer5MPro";
    QString cmdZip = "zip -r -P'FFP0286&*%root' /media/" + machineType + "-" + sn + "-log-" + logCount + ".zip /data/logFiles/*";
    int ret = system(cmdZip.toStdString().c_str());
    sync();
    sleep(1);
    if (ret != -1) {
        info->sig_copySuccessful();
    } else {
        info->sig_copyFailed();
    }
    return NULL;
}

// UNPROMOTED: FIRMWAREEXE 0x001e4fb4
// UNPROMOTED_SYMBOL: _ZN16ExtruderTypeInfo10initWidgetEv
void ExtruderTypeInfo::initWidget() {
    QString typeInfo = QString().fromStdString(getConfigFile()->configFile()->getExtruderTypeInfo());
    if (typeInfo == "0.25mm") {
        ui->btnType1->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (typeInfo == "0.4mm") {
        ui->btnType2->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (typeInfo == "0.6mm") {
        ui->btnType3->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (typeInfo == "0.8mm") {
        ui->btnType4->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    }
}
