#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <memory>
#include <string>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QMutex>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QFrame>
#include <QtGui/QLabel>
#include <QtGui/QMovie>
#include <QtGui/QProgressBar>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_print_w5_rodata_anchor() { return __func__; }

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};

class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *m);
    ~MutexLocker();
};

template <typename T>
class Singleton {
public:
    static T *instance() {
        if (!m_instance) {
            MutexLocker lock(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }
private:
    static Mutex m_mutex;
    static std::unique_ptr<T> m_instance;
};

template <typename T>
Mutex Singleton<T>::m_mutex;
template <typename T>
std::unique_ptr<T> Singleton<T>::m_instance;
} // namespace ffsdk

class FanRunInfo {
public:
    bool b0, b1;
    bool chamberFan; // +0x02
    bool b3;         // +0x03
    bool light;      // +0x04
    bool b5, b6, b7, b8, b9;
    bool tvocFanOn;  // +0x0a
    bool b11;
    ffsdk::Mutex m_mutex; // +0x0c
    FanRunInfo();
    ~FanRunInfo();
    FanRunInfo *getFanInfo();
};

namespace std {
template <>
struct default_delete<FanRunInfo> {
    // Stock keeps this out of line as the local clone
    // _ZNKSt14default_deleteI10FanRunInfoEclEPS0_.isra.48 (0x0012ed28).
    __attribute__((noinline))
    void operator()(FanRunInfo *p) const {
        delete p;
    }
};
} // namespace std

class Ui_Print {
public:
    QWidget *widgetCalData; // +0x0
    QWidget *dataWidget; // +0x4
    QLabel *min; // +0x8
    QLabel *max; // +0xc
    QLabel *dataInfo; // +0x10
    QToolButton *dataCancel; // +0x14
    QToolButton *dataReply; // +0x18
    QWidget *widget; // +0x1c
    uint8_t pad_20[0x114 - 0x20];
    QToolButton *led; // +0x114
};

class Print : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~Print();
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }

    QTimer *m_recoveryTimer;         // +0x14
    uint8_t pad_18[0x2c - 0x18];
    Ui_Print *ui;                    // +0x2c
    bool m_isCancel;                 // +0x30
    uint8_t pad_31[0xa4 - 0x31];
    bool m_dataCancel;               // +0xa4
    bool m_dataReply;                // +0xa5
    bool m_autoCalibClose_a6;        // +0xa6
    bool m_autoCalibClose_a7;        // +0xa7
    bool m_autoCalibClose_a8;        // +0xa8

    void homePrintCancel();
    void preHeatingPrint();
    void sig_endUncompress(int ret);

    void updateLedStatus();
    void on_dataCancel_clicked();
    void endUncompress(int ret);
    void hideDataWidget();
};

// ADDRESS: FIRMWAREEXE 0x00131854
// SYMBOL: _ZN5Print15updateLedStatusEv
void Print::updateLedStatus()
{
    if (ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->light) {
        ui->led->setStyleSheet("border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:0px;border-bottom-right-radius:0px;background-image: url(:/res/icon/home/led_c.png);");
    } else {
        ui->led->setStyleSheet("border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:0px;border-bottom-right-radius:0px;background-image: url(:/res/icon/home/led.png);");
    }
    update();
}

// ADDRESS: FIRMWAREEXE 0x00142388
// SYMBOL: _ZN5Print21on_dataCancel_clickedEv
void Print::on_dataCancel_clicked()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    m_dataCancel = true;
    homePrintCancel();
}

// ADDRESS: FIRMWAREEXE 0x0013e9cc
// SYMBOL: _ZN5Print13endUncompressEi
void Print::endUncompress(int ret)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    emit sig_endUncompress(ret);
}

// ADDRESS: FIRMWAREEXE 0x00142520
// SYMBOL: _ZN5Print14hideDataWidgetEv
void Print::hideDataWidget()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    if (m_autoCalibClose_a6 || m_autoCalibClose_a8 || m_autoCalibClose_a7) {
        on_dataCancel_clicked();
    } else {
        QTimer::singleShot(20, this, SLOT(preHeatingPrint()));
    }
}
