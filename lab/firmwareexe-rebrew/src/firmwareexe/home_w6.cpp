#include <memory>
#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

namespace ffsdk {
class Mutex {};
class MutexLocker {
public:
    MutexLocker(Mutex *m);
    ~MutexLocker();
};
template <typename T>
class Singleton {
public:
    static std::unique_ptr<T> m_instance;
    static Mutex m_mutex;
    static T *getInstance() {
        if (!m_instance) {
            MutexLocker lock(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }
};
} // namespace ffsdk

struct FanInfo {
    char pad[4];
    bool led; // +4
};

class FanRunInfo {
public:
    char pad[0x24];
    FanRunInfo();
    ~FanRunInfo();
    FanInfo *getFanInfo();
};

class Ui_Home {
public:
    char pad[0x28];
    QToolButton *led; // +0x28
};

namespace Ui {
class Home : public Ui_Home {};
}

class Home : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    Ui::Home *ui; // +0x14
    void updateLedStatus();
};

// ADDRESS: FIRMWAREEXE 0x000624a8
// SYMBOL: _ZN4Home15updateLedStatusEv
void Home::updateLedStatus() {
    qDebug() << "../source/UI/home.cpp" << __FUNCTION__;
    if (ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo()->led) {
        ui->led->setStyleSheet("border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:0px;border-bottom-right-radius:0px;background-image: url(:/res/icon/home/led_c.png);");
    } else {
        ui->led->setStyleSheet("border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:0px;border-bottom-right-radius:0px;background-image: url(:/res/icon/home/led.png);");
    }
    update();
}
