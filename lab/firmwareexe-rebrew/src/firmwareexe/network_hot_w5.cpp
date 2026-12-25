#include <pthread.h>
#include <stdint.h>

#include <QtCore/QChar>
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

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }


#include <QtCore/QCoreApplication>
#include <cstdlib>
#include <string>

enum NetworkType {
    NetworkType_0 = 0,
    NetworkType_3 = 3
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setNetworkType(NetworkType type);
    void setMainNetworkIp(std::string ip);
};

class Config {
public:
    void setWifiHotspotStatus(bool status);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

namespace WIFINAMESPACE {
class Wifi {
public:
    void wifiApStop();
};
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

    void setupUi(QDialog *NetworkHot);
    void retranslateUi(QDialog *NetworkHot);
};

namespace Ui {
class NetworkHot : public Ui_NetworkHot {};
}

class NetworkHot : public QDialog {
public:
    static NetworkHot *instNetworkHot;
    static const QMetaObject staticMetaObject;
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

    void enableInputStatus(bool enable);
    void on_hidePasswd_pressed();
    void pthreadApThreadEnd();
    void doApThreadEnd();
    void closeHotspot();
    void stopThread();
    void apThreadEnd();
};

// ADDRESS: FIRMWAREEXE 0x0010d2e4
// SYMBOL: _ZN10NetworkHot17enableInputStatusEb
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

// ADDRESS: FIRMWAREEXE 0x0010d188
// SYMBOL: _ZN10NetworkHot21on_hidePasswd_pressedEv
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

// ADDRESS: FIRMWAREEXE 0x0010d42c
// SYMBOL: _ZN10NetworkHot18pthreadApThreadEndEv
void NetworkHot::pthreadApThreadEnd() {
    qDebug() << "../source/UI/networkHot.cpp" << "pthreadApThreadEnd";
    emit apThreadEnd();
}

// ADDRESS: FIRMWAREEXE 0x0010d9a0
// SYMBOL: _ZN10NetworkHot13doApThreadEndEv
void NetworkHot::doApThreadEnd() {
    qDebug() << "../source/UI/networkHot.cpp" << __FUNCTION__;
    m_thread = 0;
    MainWindow::instMainWindow->setNetworkType(NetworkType_3);
    MainWindow::instMainWindow->setMainNetworkIp("192.168.0.240");
}

// ADDRESS: FIRMWAREEXE 0x0010e8d4
// SYMBOL: _ZN10NetworkHot12closeHotspotEv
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

// ADDRESS: FIRMWAREEXE 0x0010e2c8
// SYMBOL: _ZN10NetworkHot10stopThreadEv
void NetworkHot::stopThread() {
    qDebug() << "../source/UI/networkHot.cpp" << __FUNCTION__ << "start pid: " << m_thread;
    if (m_thread != 0) {
        pthread_cancel(m_thread);
        pthread_join(m_thread, 0);
        m_thread = 0;
    }
    qDebug() << "../source/UI/networkHot.cpp" << __FUNCTION__ << "end";
}
