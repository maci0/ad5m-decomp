#include <iostream>
#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QMovie>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

class SerialObject : public QObject {
public:
    static SerialObject *getInstance(const QString &name, int id);
};

struct FanInfo {
    uint8_t pad[3];
    bool fan1; // +0x03
    bool led;  // +0x04
};

class FanRunInfo {
public:
    FanRunInfo();
    ~FanRunInfo();
    FanInfo *getFanInfo();
    char pad[0x24];
};

#include <memory>

namespace ffsdk {
class Mutex {
public:
    Mutex();
    ~Mutex();
private:
    char pad[0x18];
};

class MutexLocker {
public:
    explicit MutexLocker(Mutex *m);
    ~MutexLocker();
private:
    Mutex *m_mutex;
};

template <typename T>
class Singleton {
public:
    static T *getInstance() {
        if (!m_instance) {
            MutexLocker locker(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }
    static std::unique_ptr<T> m_instance;
    static Mutex m_mutex;
};
template <typename T> std::unique_ptr<T> Singleton<T>::m_instance;
template <typename T> Mutex Singleton<T>::m_mutex;
}

class Ui_Home {
public:
    QWidget *w00;        // +0x00
    void *pad04;         // +0x04
    QWidget *w08;        // +0x08
    QLabel *l0c;         // +0x0c
    QWidget *w10;        // +0x10
    QWidget *w14;        // +0x14
    QWidget *w18;        // +0x18
    QWidget *w1c;        // +0x1c
    void *pad20[2];      // +0x20..0x27
    QWidget *w28;        // +0x28
    void *pad2c;         // +0x2c
    QWidget *w30;        // +0x30
    void *pad34[2];      // +0x34..0x3b
    QWidget *w3c;        // +0x3c
    void *pad40[5];      // +0x40..0x53
    QWidget *w54;        // +0x54
    void *pad58[13];     // +0x58..0x8b
    QLabel *l8c;         // +0x8c
    void *pad90[10];     // +0x90..0xb7 (total 0xb8 = 184)

    void setupUi(QDialog *parent);
};

class Home : public QDialog {
public:
    static Home *instHome;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    explicit Home(QWidget *parent = 0);
    virtual ~Home();
    void initWidget();

private:
    Ui_Home *ui;             // +0x14
    SerialObject *m_serial;  // +0x18
    void *m_1c;              // +0x1c
    QMovie *m_movie;         // +0x20
    bool m_24;               // +0x24
    bool m_25;               // +0x25
};

Home *Home::instHome = 0;

// ADDRESS: FIRMWAREEXE 0x000646f0
// SYMBOL: _ZN4HomeC2EP7QWidget
Home::Home(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_Home)
{
    qCritical() << "../source/UI/home.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    instHome = this;
    ui->w00->move(0, 0);
    ui->w00->setVisible(true);
    ui->w54->move(0, 0);
    ui->w54->setVisible(false);
    m_1c = 0;
    m_24 = true;
    m_25 = true;
    m_serial = SerialObject::getInstance("", 202);
    QTimer::singleShot(10, this, SLOT(getTemperature()));
    initWidget();
    m_movie = new QMovie();
    m_movie->stop();
    ui->w1c->setVisible(true);
    ui->w3c->setVisible(false);
    ui->l8c->setText(tr("Adventurer 5M Pro"));

    if (ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo()->led) {
        ui->w28->setStyleSheet("border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:0px;border-bottom-right-radius:0px;background-image: url(:/res/icon/home/led_c.png);");
    } else {
        ui->w28->setStyleSheet("border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:0px;border-bottom-right-radius:0px;background-image: url(:/res/icon/home/led.png);");
    }

    if (ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo()->fan1) {
        ui->w30->setStyleSheet("background-image: url(:/res/icon/home/fan_c.png);border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:15px;border-bottom-right-radius:15px;border-top-left-radius:0px;border-top-right-radius:0px;");
    } else {
        ui->w30->setStyleSheet("background-image: url(:/res/icon/home/fan.png);border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:15px;border-bottom-right-radius:15px;border-top-left-radius:0px;border-top-right-radius:0px;");
    }

    ui->w08->setStyleSheet("background-image: url(:/res/icon/main/ADMPro.png);border:0px;background-repeat:no-repeat;background-position:center;");
    ui->l0c->setText(tr("Adventurer 5M Pro"));
    ui->w18->setVisible(false);
    ui->w10->setVisible(false);
    ui->w14->setVisible(false);
}
