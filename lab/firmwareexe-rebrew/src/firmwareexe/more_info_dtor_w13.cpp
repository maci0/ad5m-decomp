#include <stdint.h>
#include <stddef.h>
#include <unistd.h>
#include <pthread.h>
#include <memory>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLineEdit>
#include <QtGui/QTextEdit>

enum APIType {
    APIType_0 = 0
};

namespace ffsdk {

class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
};

class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *m);
    ~MutexLocker();
};

} // namespace ffsdk

struct FanInfoData {
    bool b0;
    bool b1;
    bool chamberFan;
};

class FanRunInfo {
public:
    bool b0;
    bool b1;
    bool chamberFan;
    bool b3;
    bool light;
    bool loopFanOn;
    bool b6;
    bool b7;
    bool b8;
    bool b9;
    bool tvocFanOn;
    bool b11;
    ffsdk::Mutex m_mutex;
    FanRunInfo();
    ~FanRunInfo();
    FanInfoData *getFanInfo();
};

namespace std {
template <>
struct default_delete<FanRunInfo> {
    static __attribute__((noinline)) void destroy(FanRunInfo *p) {
        delete p;
    }
    void operator()(FanRunInfo *p) const {
        destroy(p);
    }
};
} // namespace std

namespace ffsdk {

template <typename T>
class Singleton {
public:
    static Mutex m_mutex;
    static std::unique_ptr<T> m_instance;
    static T *instance() {
        if (!Singleton<T>::m_instance) {
            MutexLocker locker(&Singleton<T>::m_mutex);
            if (!Singleton<T>::m_instance) {
                Singleton<T>::m_instance.reset(new T());
            }
        }
        return Singleton<T>::m_instance.get();
    }
};

template <typename T>
Mutex Singleton<T>::m_mutex;

template <typename T>
std::unique_ptr<T> Singleton<T>::m_instance;

} // namespace ffsdk

class SerialObject : public QObject {
public:
    void setSaveConfig(bool v);
    int apiClientOpen();
    QString sendGcodeCmd(QString cmd, bool wait = true, APIType type = APIType_0, bool a = false, bool b = false);
};

namespace Ui {
struct MoreInfo {
    void *pad_00;
    void *pad_04;
    QTextEdit *textEdit;
    uint8_t pad_0c[0xa4 - 0x0c];
    QLineEdit *lineEdit;
    void *pad_a8;
    QTextEdit *textEdit2;
};
} // namespace Ui

class MoreInfo : public QDialog {
public:
    Ui::MoreInfo *ui;            // 0x14
    SerialObject *m_serial;      // 0x18
    static MoreInfo *instMoreInfo;
    bool m_chamberFanOn;         // 0x1c
    bool m_extruderHeaterFanOff; // 0x1d

    virtual ~MoreInfo();
    void on_restart_clicked();
    void on_send_clicked();
    void on_restart2_clicked();
    void on_chamberFan_clicked();
    void on_extruderHeaterFan_clicked();
};

#include <iostream>
#include <string>

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

MoreInfo *MoreInfo::instMoreInfo = 0;

void MoreInfo::on_restart_clicked() {
    m_serial->setSaveConfig(true);
    sleep(2);
    QString cmd = "FIRMWARE_RESTART";
    QString str = m_serial->sendGcodeCmd(cmd);
    sleep(10);
    while (m_serial->apiClientOpen() < 0) {
        sleep(1);
    }
    m_serial->sendGcodeCmd("");
    m_serial->setSaveConfig(false);
    ui->textEdit->append(cmd + "->" + str);
}

void MoreInfo::on_send_clicked() {
    QString cmd = ui->lineEdit->text();
    QString str = m_serial->sendGcodeCmd(cmd);
    ui->textEdit2->append(cmd + "->" + str);
}

void MoreInfo::on_restart2_clicked() {
    QString cmd = "RESTART";
    QString str = m_serial->sendGcodeCmd(cmd);
    ui->textEdit->append(cmd + "->" + str);
}

void MoreInfo::on_chamberFan_clicked() {
    if (m_chamberFanOn) {
        m_chamberFanOn = false;
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=1");
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = true;
    } else {
        m_chamberFanOn = true;
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=0");
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = false;
    }
}

void MoreInfo::on_extruderHeaterFan_clicked() {
    if (m_extruderHeaterFanOff) {
        m_extruderHeaterFanOff = false;
        m_serial->sendGcodeCmd("M106 S255 T0");
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b0 = true;
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b1 = true;
    } else {
        m_extruderHeaterFanOff = true;
        m_serial->sendGcodeCmd("M106 S0 T0");
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b0 = false;
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b1 = false;
    }
}

// ADDRESS: FIRMWAREEXE 0x000923dc
// SYMBOL: _ZN8MoreInfoD2Ev
MoreInfo::~MoreInfo() {
    qCritical() << "../source/UI/moreInfo.cpp" << __FUNCTION__;
    MoreInfo::instMoreInfo = 0;
    delete ui;
}
