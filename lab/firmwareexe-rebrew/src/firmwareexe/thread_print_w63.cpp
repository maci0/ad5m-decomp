#include <pthread.h>
#include <stdint.h>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QObject>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

class Config {
public:
    float getFilamentCumulative();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class Print {
public:
    static Print *instPrint;
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_00[0x1b8];
    int m_i1b8;     // +0x1b8
    int m_i1bc;     // +0x1bc
    bool m_b1c0;    // +0x1c0
    uint8_t pad_1c1[3];
    float m_f1c4;   // +0x1c4
    bool m_b1c8;    // +0x1c8

    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    int getPrinterStatusManager();
};

struct StatusRsp {
    uint8_t pad_00[0x38];
    int m_flag38;           // +0x38
    float m_filament;       // +0x3c
    uint8_t pad_40[0x5c - 0x40];
    float m_total;          // +0x5c
    int m_remain;           // +0x60
    int m_nozzleCur;        // +0x64
    int m_nozzleCur2;       // +0x68
    int m_nozzleTarget;     // +0x6c
    int m_nozzleTarget2;    // +0x70
    int m_bedCur;           // +0x74
    int m_bedTarget;        // +0x78
    uint8_t pad_7c[0x80 - 0x7c];
    float m_progress;       // +0x80
};

class FlashClient : public QObject {
public:
    StatusRsp *getStatus();
    void changeStatus();
};

// ADDRESS: FIRMWAREEXE 0x00105f98
// SYMBOL: _Z11threadPrintPv
void *threadPrint(void *arg)
{
    FlashClient *client = (FlashClient *)arg;
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << "start";
    StatusRsp *status = client->getStatus();
    float filament = getConfigFile()->configFile()->getFilamentCumulative();
    float progress = 0.0f;
    bool first = true;
    while (true) {
        pthread_testcancel();
        status = client->getStatus();
        if (MainWindow::instMainWindow->getPrinterStatusManager() == 1) {
            bool isPrinting = MainWindow::instMainWindow->m_b1c0;
            float totalTime = MainWindow::instMainWindow->m_f1c4;
            if (isPrinting) {
                progress = (float)(MainWindow::instMainWindow->m_i1bc / 60);
            } else if ((double)totalTime > 0.0001) {
                progress = (float)MainWindow::instMainWindow->m_i1b8 / totalTime / 60.0f;
            }
            status->m_remain = (int)((double)progress * (1.0 - (double)totalTime));
            status->m_total = totalTime;
            status->m_progress = progress;
            status->m_filament = getConfigFile()->configFile()->getFilamentCumulative() / 1000.0f;
            first = false;
        } else {
            if (!first) {
                sleep(5);
                filament = getConfigFile()->configFile()->getFilamentCumulative();
            }
            first = true;
            status->m_total = 0.0f;
            status->m_progress = 0.0f;
            status->m_remain = 0;
            status->m_filament = filament / 1000.0f;
        }
        if (Print::instPrint) {
            if (MainWindow::instMainWindow->m_b1c8)
                status->m_flag38 = 1;
            else
                status->m_flag38 = 0;
        } else {
            status->m_flag38 = 0;
        }
        status->m_nozzleCur = (int)MainWindow::instMainWindow->getNozzleRightRealTemp();
        status->m_nozzleCur2 = 0;
        status->m_nozzleTarget = (int)MainWindow::instMainWindow->getNozzleRightTargetTemp();
        status->m_nozzleTarget2 = 0;
        status->m_bedCur = (int)MainWindow::instMainWindow->getBedRealTemp();
        status->m_bedTarget = (int)MainWindow::instMainWindow->getBedTargetTemp();
        client->changeStatus();
        sleep(10);
    }
}
