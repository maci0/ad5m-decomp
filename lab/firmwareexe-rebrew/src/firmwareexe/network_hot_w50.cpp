#include <QtCore/QDebug>
#include <QtCore/QEvent>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>
#include <memory>
#include <pthread.h>
#include <stdint.h>

static QString ICON_PATH;

namespace ffsdk {
class Mutex {
public:
    uint8_t pad[0x18];
};

class MutexLocker {
public:
    explicit MutexLocker(Mutex *m);
    ~MutexLocker();
    Mutex *m_mutex;
};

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
}

class CameraFacade : public QObject {
public:
    CameraFacade();
    void clearCameraStreamer();
private:
    uint8_t pad[0xa0 - sizeof(QObject)];
};

class Keyboard : public QDialog {
public:
    static Keyboard *instKeyboard;
    uint8_t pad_14[0xc8 - 0x14];
    Keyboard(bool a, QString title, QString content, bool b, bool c, int d, int e, QString f, QWidget *parent = 0);
};

namespace WIFINAMESPACE {
class Wifi;
}

class Ui_NetworkHot {
public:
    QWidget *widget;
    QToolButton *hidePasswd;
    QLabel *name;
    QLabel *labelIPAddress;
    QLabel *password;
    QLabel *labelPassword;
    QLabel *IPAddress;
    QLabel *labelName;
    QToolButton *switchHot;
    QLabel *label;
    QPushButton *title;
};

namespace Ui {
class NetworkHot : public Ui_NetworkHot {};
}

class NetworkHot : public QDialog {
public:
    static NetworkHot *instNetworkHot;
    static const QMetaObject staticMetaObject;

    WIFINAMESPACE::Wifi *m_wifi;
    Ui::NetworkHot *ui;
    QString m_ssid;
    QString m_password;
    QString m_ssidEdit;
    QString m_passwordEdit;
    bool m_passwordVisible;
    bool m_hotspotOn;
    uint8_t pad_2e[0x02];
    pthread_t m_thread;
    int m_editTarget;

    void enableInputStatus(bool enable);
    void closeHotspot();
    void openHotspot();
    bool eventFilter(QObject *obj, QEvent *event);
    void on_switchHot_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0010d5e4
// SYMBOL: _ZN10NetworkHot11eventFilterEP7QObjectP6QEvent
bool NetworkHot::eventFilter(QObject *obj, QEvent *event) {
    qCritical() << "../source/UI/networkHot.cpp" << __func__;
    if (obj == ui->name) {
        if (event->type() == QEvent::MouseButtonPress) {
            if (Keyboard::instKeyboard == 0) {
                m_editTarget = 4;
                Keyboard::instKeyboard = new Keyboard(
                    false, m_ssidEdit, ui->labelName->text(), false, false, 0, 30, "", 0);
                QObject::connect(Keyboard::instKeyboard, "2sendData(QString)",
                                 this, "1receiveData(QString)");
                Keyboard::instKeyboard->show();
            }
            return true;
        }
        return false;
    }
    if (obj == ui->password) {
        if (event->type() == QEvent::MouseButtonPress) {
            if (Keyboard::instKeyboard == 0) {
                m_editTarget = 5;
                Keyboard::instKeyboard = new Keyboard(
                    false, m_passwordEdit, ui->labelPassword->text(), false, false, 0, 30, "", 0);
                QObject::connect(Keyboard::instKeyboard, "2sendData(QString)",
                                 this, "1receiveData(QString)");
                Keyboard::instKeyboard->show();
            }
            return true;
        }
        return false;
    }
    return NetworkHot::eventFilter(obj, event);
}

// ADDRESS: FIRMWAREEXE 0x0010f7c8
// SYMBOL: _ZN10NetworkHot20on_switchHot_clickedEv
void NetworkHot::on_switchHot_clicked() {
    ffsdk::Singleton<CameraFacade>::instance()->clearCameraStreamer();
    qDebug() << "../source/UI/networkHot.cpp" << __func__
             << "m_isOpenSwitch: " << m_hotspotOn;
    if (m_hotspotOn) {
        closeHotspot();
        enableInputStatus(true);
        ui->switchHot->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    } else {
        openHotspot();
        enableInputStatus(false);
        ui->switchHot->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    }
    m_hotspotOn = !m_hotspotOn;
}
