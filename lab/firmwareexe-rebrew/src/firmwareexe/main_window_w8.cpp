#include <stdint.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string>
#include <memory>

#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QMainWindow>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_main_window_w8_rodata_anchor() { return __func__; }

enum Machine_Status {
    Machine_Status_0 = 0
};

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
} // namespace ffsdk

class AppClient : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void nimStopFromMain(bool notNetwork);
    void appFastUpdateStatus();
};

class MainWindow : public QMainWindow {
public:
    static const QMetaObject staticMetaObject;

    uint8_t pad_00[0x28 - sizeof(QMainWindow)];
    Machine_Status m_machineStatus;    // +0x28
    uint8_t pad_2c[0x60 - 0x2c];
    ffsdk::Mutex m_statusMutex;        // +0x60 (0x18 -> +0x78)
    uint8_t pad_78[0x140 - 0x78];
    bool m_b140;                       // +0x140
    uint8_t pad_141[3];
    AppClient *m_appClient;            // +0x144
    uint8_t pad_148[0x158 - 0x148];
    bool m_videoStreamOpen;            // +0x158
    uint8_t pad_159[0x1c0 - 0x159];
    bool m_printFileIsGxFile;          // +0x1c0
    uint8_t pad_1c1[3];
    float m_printProgressValue;        // +0x1c4
    bool m_printFilamentStatus;        // +0x1c8

    void closeVideoStream();

    int setprintFileIsGxFile(bool isGx);
    int setPrintProgressValue(float value);
    int setPrintFilamentStatus(bool status);
    void setMainMachineStatus(Machine_Status status);
    void mainCloseAppClient(bool notNetwork);
};

// ADDRESS: FIRMWAREEXE 0x0004b754
// SYMBOL: _ZN10MainWindow20setprintFileIsGxFileEb
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=90
int MainWindow::setprintFileIsGxFile(bool isGx) {
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__ << isGx;
    m_printFileIsGxFile = isGx;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0004b854
// SYMBOL: _ZN10MainWindow21setPrintProgressValueEf
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=90
int MainWindow::setPrintProgressValue(float value) {
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__ << value;
    m_printProgressValue = value;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0004b944
// SYMBOL: _ZN10MainWindow22setPrintFilamentStatusEb
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=90
int MainWindow::setPrintFilamentStatus(bool status) {
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__ << status;
    m_printFilamentStatus = status;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0004bca8
// SYMBOL: _ZN10MainWindow20setMainMachineStatusE14Machine_Status
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=90
void MainWindow::setMainMachineStatus(Machine_Status status) {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__;
    m_statusMutex.lock();
    m_machineStatus = status;
    if (m_appClient != NULL) {
        m_appClient->appFastUpdateStatus();
    }
    m_statusMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x00050468
// SYMBOL: _ZN10MainWindow18mainCloseAppClientEb
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=90
void MainWindow::mainCloseAppClient(bool notNetwork) {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__;
    m_b140 = false;
    if (m_videoStreamOpen) {
        closeVideoStream();
    }
    if (m_appClient != NULL) {
        m_appClient->nimStopFromMain(notNetwork);
    }
}
