#include <memory>
#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

enum APIType {
    API_TYPE_0 = 0
};

namespace ffsdk {
class Mutex {};
class MutexLocker {
public:
    Mutex *m_m;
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

class SerialObject {
public:
    QString sendGcodeCmd(QString cmd, bool b1, APIType type, bool b2, bool b3);
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    void setOpenLed(bool open);
};

class Ui_Home {
public:
    char pad[0x28];
    QToolButton *led; // +0x28
};

namespace Ui {
class Home : public Ui_Home {};
}

class Home : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    Ui::Home *ui;           // +0x14
    SerialObject *m_serial; // +0x18
    void on_led_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00063090
// SYMBOL: _ZN4Home14on_led_clickedEv
void Home::on_led_clicked() {
    qDebug() << "../source/UI/home.cpp" << __FUNCTION__ << "start isOpenLed: " << ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo()->led;
    if (ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo()->led) {
        ui->led->setStyleSheet("border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:0px;border-bottom-right-radius:0px;background-image: url(:/res/icon/home/led.png);");
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=0", true, API_TYPE_0, false, false);
    } else {
        ui->led->setStyleSheet("border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:0px;border-bottom-right-radius:0px;background-image: url(:/res/icon/home/led_c.png);");
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=1", true, API_TYPE_0, false, false);
    }
    ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo()->led = !ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo()->led;
    MainWindow::instMainWindow->setOpenLed(ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo()->led);
    qDebug() << "../source/UI/home.cpp" << __FUNCTION__ << "end isOpenLed: " << ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo()->led;
}
