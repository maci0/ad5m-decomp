#include <stdint.h>
#include <pthread.h>
#include <string>

#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtCore/QString>
#include <QtGui/QMainWindow>

extern "C" void curl_global_cleanup();

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
};
} // namespace ffsdk

struct MainWindowBar {
    uint8_t data[0x10];
};
extern template class QList<MainWindowBar>;

class CameraRun {
public:
    uint8_t data[0x9];
    ~CameraRun();
};

class LcdDisplay {
public:
    uint8_t data[0x3];
    ~LcdDisplay();
};

class MainWindow : public QMainWindow {
public:
    virtual ~MainWindow();

    uint8_t pad_14[0x18 - 0x14];
    QString m_str_18;                // +0x18
    uint8_t pad_1c[0x20 - 0x1c];
    QString m_str_20;                // +0x20
    uint8_t pad_24[0x2c - 0x24];
    ffsdk::Mutex m_mtx_2c;           // +0x2c
    ffsdk::Mutex m_mtx_44;           // +0x44
    QString m_str_5c;                // +0x5c
    ffsdk::Mutex m_mtx_60;           // +0x60
    ffsdk::Mutex m_mtx_78;           // +0x78
    uint8_t pad_90[0x94 - 0x90];
    ffsdk::Mutex m_mtx_94;           // +0x94
    pthread_mutex_t m_pmtx_ac;       // +0xac
    QString m_str_c4;                // +0xc4
    QMutex m_qmtx_c8;                // +0xc8
    ffsdk::Mutex m_mtx_cc;           // +0xcc
    ffsdk::Mutex m_mtx_e4;           // +0xe4
    uint8_t pad_fc[0x100 - 0xfc];
    std::string m_s_100;             // +0x100
    std::string m_s_104;             // +0x104
    std::string m_s_108;             // +0x108
    std::string m_s_10c;             // +0x10c
    std::string m_s_110;             // +0x110
    std::string m_s_114;             // +0x114
    std::string m_s_118;             // +0x118
    std::string m_s_11c;             // +0x11c
    uint8_t pad_120[0x128 - 0x120];
    std::string m_s_128;             // +0x128
    std::string m_s_12c;             // +0x12c
    uint8_t pad_130[0x15c - 0x130];
    QString m_str_15c;               // +0x15c
    QString m_str_160;               // +0x160
    QString m_str_164;               // +0x164
    QMutex m_qmtx_168;               // +0x168
    uint8_t pad_16c[0x170 - 0x16c];
    QMutex m_qmtx_170;               // +0x170
    pthread_mutex_t m_pmtx_174;      // +0x174
    uint8_t pad_18c[0x198 - 0x18c];
    void *m_ptr_198;                 // +0x198
    uint8_t pad_19c[0x1d8 - 0x19c];
    QString m_str_1d8;               // +0x1d8
    uint8_t pad_1dc[0x1e8 - 0x1dc];
    QString m_str_1e8;               // +0x1e8
    QString m_str_1ec;               // +0x1ec
    QString m_str_1f0;               // +0x1f0
    uint8_t pad_1f4[0x1fc - 0x1f4];
    QMutex m_qmtx_1fc;               // +0x1fc
    CameraRun m_cameraRun;           // +0x200
    LcdDisplay m_lcdDisplay;         // +0x209
    pthread_mutex_t m_pmtx_20c;      // +0x20c
    pthread_mutex_t m_pmtx_224;      // +0x224
    pthread_mutex_t m_pmtx_23c;      // +0x23c
    pthread_mutex_t m_pmtx_254;      // +0x254
    pthread_mutex_t m_pmtx_26c;      // +0x26c
    uint8_t pad_284[0x288 - 0x284];
    pthread_mutex_t m_pmtx_288;      // +0x288
    pthread_mutex_t m_pmtx_2a0;      // +0x2a0
    uint8_t pad_2b8[0x2bc - 0x2b8];
    QList<MainWindowBar> m_bars;     // +0x2bc
};

// ADDRESS: FIRMWAREEXE 0x00048ee8
// SYMBOL: _ZN10MainWindowD2Ev
MainWindow::~MainWindow() {
    curl_global_cleanup();
    pthread_mutex_destroy(&m_pmtx_20c);
    pthread_mutex_destroy(&m_pmtx_224);
    pthread_mutex_destroy(&m_pmtx_23c);
    pthread_mutex_destroy(&m_pmtx_254);
    pthread_mutex_destroy(&m_pmtx_288);
    pthread_mutex_destroy(&m_pmtx_2a0);
    pthread_mutex_destroy(&m_pmtx_ac);
    pthread_mutex_destroy(&m_pmtx_174);
    pthread_mutex_destroy(&m_pmtx_26c);
    delete static_cast<char *>(m_ptr_198);
}
