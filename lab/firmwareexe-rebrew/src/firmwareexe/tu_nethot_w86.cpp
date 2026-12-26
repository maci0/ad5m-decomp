// Whole-TU class closer for NetworkHot.cpp (Wave 69)
// Already-matched NetworkHot methods are included in original VA order as
// // CONTEXT-ONLY (zero // ADDRESS: or // UNPROMOTED: tags on context).
// Targets:
//   0x0010dbc8 (1,792 B) _ZN10NetworkHot11receiveDataE7QString
//   0x0010eb40 (3,208 B) _ZN10NetworkHot11openHotspotEv

#include <pthread.h>
#include <stdint.h>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <unistd.h>

#include <QtCore/QByteArray>
#include <QtCore/QChar>
#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QEvent>
#include <QtCore/QMetaObject>
#include <QtCore/QProcess>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QFontMetrics>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

namespace mqtt {
static const std::string VERSION = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
}

namespace ffsdk {
class Mutex {
public:
    uint8_t pad[0x18];
    Mutex();
    ~Mutex();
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
} // namespace ffsdk

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

enum NetworkType {
    NetworkType_0 = 0,
    NetworkType_3 = 3
};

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

class Config {
public:
    QString getPrinterLanguage();
    bool getFlashCloudStatus();
    bool getWifiHotspotStatus();
    void setWifiHotspotStatus(bool status);
    void setWifiStationStatus(bool status);
    void setEthernetStatus(bool status);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class FlashClient {
public:
    void clouldStop();
};

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    ConfirmDialog(Icon_Type type, QString msg, QString okText, QWidget *parent = 0);
    void setLabelText(Icon_Type type, QString msg);
    uint8_t pad_14[0x18 - 0x14];
};

namespace WIFINAMESPACE {
class Wifi {
public:
    void wifiApConfig(std::string ssid, std::string password);
    void wifiApStart();
    void wifiApStop();
};
} // namespace WIFINAMESPACE

class MainWindow : public QDialog {
public:
    static MainWindow *instMainWindow;
    void setNetworkType(NetworkType type);
    void setMainNetworkIp(std::string ip);
    uint8_t pad_14[0x1b0 - 0x14];
    WIFINAMESPACE::Wifi *m_wifi;        // +0x1b0
    uint8_t pad_1b4[0x2e0 - 0x1b4];
    FlashClient *m_flashClient;         // +0x2e0
};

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

    void setupUi(QDialog *NetworkHot);
    void retranslateUi(QDialog *NetworkHot);
};

namespace Ui {
class NetworkHot : public Ui_NetworkHot {};
} // namespace Ui

class NetworkHot : public QDialog {
public:
    static NetworkHot *instNetworkHot;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;

    WIFINAMESPACE::Wifi *m_wifi; // +0x14
    Ui::NetworkHot *ui;          // +0x18
    QString m_ssid;              // +0x1c
    QString m_password;          // +0x20
    QString m_ssidEdit;          // +0x24
    QString m_passwordEdit;      // +0x28
    bool m_passwordVisible;      // +0x2c
    bool m_hotspotOn;            // +0x2d
    uint8_t pad_2e[0x02];        // +0x2e
    pthread_t m_thread;          // +0x30
    int m_editTarget;            // +0x34

    NetworkHot(QWidget *parent = 0);
    virtual ~NetworkHot();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);

    void initShowMsgPage();
    void on_hidePasswd_pressed();
    void enableInputStatus(bool enable);
    void pthreadApThreadEnd();
    bool eventFilter(QObject *obj, QEvent *event);
    void doApThreadEnd();
    void receiveData(QString data);
    void stopThread();
    void closeHotspot();
    void openHotspot();
    void on_switchHot_clicked();
    QString getSSIDName();
    QString getPassword();
    void apThreadEnd();
};

NetworkHot *NetworkHot::instNetworkHot = 0;

// CONTEXT-ONLY: 0x0010d0d4 _ZN10NetworkHot15initShowMsgPageEv
void NetworkHot::initShowMsgPage() {
    if (getConfigFile()->configFile()->getPrinterLanguage() == "Arabic") {
        ui->labelPassword->setAlignment(QFlags<Qt::AlignmentFlag>(0x82));
    } else {
        ui->labelPassword->setAlignment(QFlags<Qt::AlignmentFlag>(0x81));
    }
}

// CONTEXT-ONLY: 0x0010d188 _ZN10NetworkHot21on_hidePasswd_pressedEv
void NetworkHot::on_hidePasswd_pressed() {
    if (!m_passwordVisible) {
        m_passwordVisible = true;
        ui->password->setText(m_password);
        ui->hidePasswd->setIcon(QIcon(":/res/icon/hide_c.png"));
    } else {
        m_passwordVisible = false;
        QString str;
        str.fill(QChar('*'), m_password.length());
        ui->password->setText(str);
        ui->hidePasswd->setIcon(QIcon(":/res/icon/hide.png"));
    }
}

// CONTEXT-ONLY: 0x0010d2e4 _ZN10NetworkHot17enableInputStatusEb
void NetworkHot::enableInputStatus(bool enable) {
    if (enable) {
        ui->name->setStyleSheet("border:0px;background-color: #000000;color: #FFFFFF;font: 24px;border-radius:5px;");
        ui->password->setStyleSheet("border:0px;background-color: #000000;color: #FFFFFF;font: 24px;border-radius:5px;");
        ui->name->installEventFilter(this);
        ui->password->installEventFilter(this);
    } else {
        ui->name->setStyleSheet("border:0px;background-color: #2E2E2E;color: #FFFFFF;font: 24px;border-radius:5px;");
        ui->password->setStyleSheet("border:0px;background-color: #2E2E2E;color: #FFFFFF;font: 24px;border-radius:5px;");
        ui->name->removeEventFilter(this);
        ui->password->removeEventFilter(this);
    }
}

// CONTEXT-ONLY: 0x0010d42c _ZN10NetworkHot18pthreadApThreadEndEv
void NetworkHot::pthreadApThreadEnd() {
    qDebug() << "../source/UI/networkHot.cpp" << "pthreadApThreadEnd";
    emit apThreadEnd();
}

// CONTEXT-ONLY: 0x0010d5c8 _Z13startApThreadPv
void *startApThread(void *arg) {
    NetworkHot *n = static_cast<NetworkHot *>(arg);
    n->m_wifi->wifiApStart();
    sleep(3);
    n->pthreadApThreadEnd();
    return 0;
}

// CONTEXT-ONLY: 0x0010d5e4 _ZN10NetworkHot11eventFilterEP7QObjectP6QEvent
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

// CONTEXT-ONLY: 0x0010d9a0 _ZN10NetworkHot13doApThreadEndEv
void NetworkHot::doApThreadEnd() {
    qDebug() << "../source/UI/networkHot.cpp" << __FUNCTION__;
    m_thread = 0;
    MainWindow::instMainWindow->setNetworkType(NetworkType_3);
    MainWindow::instMainWindow->setMainNetworkIp("192.168.0.240");
}

// UNPROMOTED: FIRMWAREEXE 0x0010dbc8
// UNPROMOTED_SYMBOL: _ZN10NetworkHot11receiveDataE7QString
void NetworkHot::receiveData(QString data) {
    qCritical() << "../source/UI/networkHot.cpp" << __func__ << data;
    if (m_editTarget == 4) {
        if (data.trimmed().length() <= 32) {
            m_ssidEdit = data.trimmed();
            QFont font;
            QFontMetrics fm(font);
            QString elided = fm.elidedText(m_ssidEdit, Qt::ElideRight, ui->name->width());
            ui->name->setText(elided);
        } else {
            m_ssidEdit = data.trimmed().left(32);
            QFont font;
            QFontMetrics fm(font);
            QString elided = fm.elidedText(m_ssidEdit, Qt::ElideRight, ui->name->width());
            ui->name->setText(elided);
        }
    } else if (m_editTarget == 5) {
        QString trimmed = data.trimmed();
        if (!trimmed.isNull() && !trimmed.isEmpty()) {
            if (trimmed.length() < 8) {
                ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                    Icon_Type_1,
                    tr("Password is less than 8 characters"),
                    ConfirmDialog::tr("Ok"),
                    0);
                ConfirmDialog::instConfirmDialog->show();
            } else if (trimmed.length() <= 32) {
                m_passwordEdit = trimmed;
                QFont font;
                QFontMetrics fm(font);
                QString elided = fm.elidedText(m_passwordEdit, Qt::ElideRight, ui->password->width());
                if (!m_passwordVisible) {
                    QString str;
                    str.fill(QChar('*'), m_passwordEdit.length());
                    ui->password->setText(str);
                } else {
                    ui->password->setText(elided);
                }
            } else {
                m_passwordEdit = trimmed.left(32);
                QFont font;
                QFontMetrics fm(font);
                QString elided = fm.elidedText(m_passwordEdit, Qt::ElideRight, ui->password->width());
                if (!m_passwordVisible) {
                    QString str;
                    str.fill(QChar('*'), m_passwordEdit.length());
                    ui->password->setText(str);
                } else {
                    ui->password->setText(elided);
                }
            }
        } else {
            m_passwordEdit = "";
            ui->password->setText("");
        }
    }
}

// CONTEXT-ONLY: 0x0010e2c8 _ZN10NetworkHot10stopThreadEv
void NetworkHot::stopThread() {
    qDebug() << "../source/UI/networkHot.cpp" << __FUNCTION__ << "start pid: " << m_thread;
    if (m_thread != 0) {
        pthread_cancel(m_thread);
        pthread_join(m_thread, 0);
        m_thread = 0;
    }
    qDebug() << "../source/UI/networkHot.cpp" << __FUNCTION__ << "end";
}

// CONTEXT-ONLY: 0x0010e690 _ZN10NetworkHotD1Ev
NetworkHot::~NetworkHot() {
    qCritical() << "../source/UI/networkHot.cpp" << __func__;
    stopThread();
    if (instNetworkHot != 0) {
        instNetworkHot = 0;
        delete ui;
    }
}

// CONTEXT-ONLY: 0x0010e8d4 _ZN10NetworkHot12closeHotspotEv
void NetworkHot::closeHotspot() {
    qDebug() << "../source/UI/networkHot.cpp" << __FUNCTION__;
    system("ipaddr flush dev eth0");
    system("ipaddr flush dev wlan0");
    MainWindow::instMainWindow->setNetworkType(NetworkType_0);
    MainWindow::instMainWindow->setMainNetworkIp("");
    QCoreApplication::processEvents();
    update();
    repaint();
    getConfigFile()->configFile()->setWifiHotspotStatus(false);
    stopThread();
    m_wifi->wifiApStop();
}

// ADDRESS: FIRMWAREEXE 0x0010eb40
// SYMBOL: _ZN10NetworkHot11openHotspotEv
void NetworkHot::openHotspot() {
    qDebug() << "../source/UI/networkHot.cpp" << __func__;
    if (m_ssidEdit.trimmed().isEmpty()) {
        QString msg = tr("SSID can not is null.");
        if (ConfirmDialog::instConfirmDialog != 0) {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                Icon_Type_1, QString(msg), ConfirmDialog::tr("Ok"), 0);
        }
        ConfirmDialog::instConfirmDialog->show();
        return;
    }

    if (getConfigFile()->configFile()->getFlashCloudStatus()) {
        MainWindow::instMainWindow->m_flashClient->clouldStop();
    }

    QString ssid = m_ssidEdit;
    QString password = m_passwordEdit;
    pthread_attr_t attr;
    if (password.isNull() || password.isEmpty()) {
        password = "";
    }
    if (password.length() > 0 && password.length() < 8) {
        password = "";
    }
    m_ssid = ssid;
    m_password = password;

    m_wifi->wifiApConfig(m_ssid.toStdString(), m_password.toStdString());
    size_t stacksize;

    system("killall udhcpc");
    system("ipaddr flush dev eth0");
    system("ipaddr flush dev wlan0");

    QCoreApplication::processEvents();
    update();
    repaint();

    getConfigFile()->configFile()->setWifiHotspotStatus(true);
    getConfigFile()->configFile()->setWifiStationStatus(false);
    getConfigFile()->configFile()->setEthernetStatus(false);

    if (m_thread != 0) {
        return;
    }
    qDebug() << "../source/UI/networkHot.cpp" << "startAPid : " << m_thread;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x400000);
    if (pthread_create(&m_thread, &attr, startApThread, this) != 0) {
        qCritical() << "../source/UI/networkHot.cpp" << __func__ << "create pthread error";
    }
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/networkHot.cpp" << __func__ << "pthread size: " << stacksize;
    pthread_detach(m_thread);
}

// CONTEXT-ONLY: 0x0010f7c8 _ZN10NetworkHot20on_switchHot_clickedEv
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

// CONTEXT-ONLY: 0x0010fbc0 _ZN10NetworkHot11getSSIDNameEv
QString NetworkHot::getSSIDName() {
    QProcess p;
    QStringList args;
    args << "-c";
    args << "cat /etc/rtl_hostapd_2G.conf | grep ssid= | head -1";
    p.start("/bin/sh", args);
    p.waitForFinished();
    QByteArray out = p.readAllStandardOutput();
    QString str(out.trimmed());
    QString ssid = str.section('=', 1, 1).trimmed();
    qDebug() << "../source/UI/networkHot.cpp" << __FUNCTION__ << "ssid=" << ssid;
    return ssid;
}

// CONTEXT-ONLY: 0x0011001c _ZN10NetworkHot11getPasswordEv
QString NetworkHot::getPassword() {
    QProcess p;
    QStringList args;
    args << "-c";
    args << "cat /etc/rtl_hostapd_2G.conf | grep wpa_passphrase= | head -1";
    p.start("/bin/sh", args);
    p.waitForFinished();
    QByteArray out = p.readAllStandardOutput();
    QString str(out.trimmed());
    QString password = str.section('=', 1, 1).trimmed();
    qDebug() << "../source/UI/networkHot.cpp" << __FUNCTION__ << "psword=" << password;
    return password;
}

// CONTEXT-ONLY: 0x00110478 _ZN10NetworkHotC2EP7QWidget
NetworkHot::NetworkHot(QWidget *parent)
    : QDialog(parent),
      ui(new Ui::NetworkHot) {
    qCritical() << "../source/UI/networkHot.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(250, 2);
    m_thread = 0;
    instNetworkHot = this;
    initShowMsgPage();
    m_wifi = MainWindow::instMainWindow->m_wifi;
    m_ssid = getSSIDName();
    m_password = getPassword();
    if (m_password.isNull() || m_password.isEmpty()) {
        m_password = "";
    }
    if (m_password.length() > 0 && m_password.length() < 8) {
        m_password = "";
    }
    m_ssidEdit = m_ssid;
    m_passwordEdit = m_password;
    m_hotspotOn = getConfigFile()->configFile()->getWifiHotspotStatus();
    if (m_hotspotOn) {
        ui->switchHot->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        enableInputStatus(false);
    } else {
        ui->switchHot->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        enableInputStatus(true);
    }
    QFont font;
    QFontMetrics fm(font);
    QString elided = fm.elidedText(m_ssid, Qt::ElideRight, ui->name->width());
    ui->name->setText(elided);
    m_passwordVisible = false;
    ui->hidePasswd->setIcon(QIcon(":/res/icon/hide.png"));
    QString stars;
    stars.fill(QChar('*'), m_password.length());
    QFont font2;
    QFontMetrics fm2(font2);
    elided = fm2.elidedText(stars, Qt::ElideRight, ui->password->width());
    ui->password->setText(elided);
    QObject::connect(this, "2apThreadEnd()", this, "1doApThreadEnd()");
}
