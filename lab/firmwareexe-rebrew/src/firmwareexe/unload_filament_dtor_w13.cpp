#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

class SerialObject {
public:
    uint8_t pad_00[0x72];
    bool m_isPreheating; // +0x72
    void setNozzleHeat(int temp);
};

class Print : public QDialog {
public:
    static Print *instPrint;
};

class UnloadFilament : public QWidget {
public:
    static UnloadFilament *instUnloadFilament;
    void *ui;               // +0x14
    QTimer *m_timer;        // +0x18
    SerialObject *m_serial; // +0x1c

    virtual ~UnloadFilament();
};

#include <iostream>
#include <string>

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

UnloadFilament *UnloadFilament::instUnloadFilament = 0;

// ADDRESS: FIRMWAREEXE 0x0011f830
// SYMBOL: _ZN14UnloadFilamentD2Ev
UnloadFilament::~UnloadFilament() {
    qCritical() << "../source/UI/unloadFilament.cpp" << "~UnloadFilament";
    m_timer->stop();
    if (Print::instPrint != 0) {
        if (m_serial->m_isPreheating) {
            m_serial->setNozzleHeat(0);
        }
    } else {
        m_serial->setNozzleHeat(0);
    }
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
    instUnloadFilament = 0;
    delete ui;
}
