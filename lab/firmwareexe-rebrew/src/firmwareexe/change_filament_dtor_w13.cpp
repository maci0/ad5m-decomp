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

class ChangeFilament : public QWidget {
public:
    static ChangeFilament *instChangeFilament;
    void *ui;               // +0x14
    QTimer *m_timer;        // +0x18
    SerialObject *m_serial; // +0x1c

    virtual ~ChangeFilament();
};

#include <iostream>
#include <string>

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

ChangeFilament *ChangeFilament::instChangeFilament = 0;

// ADDRESS: FIRMWAREEXE 0x001a6ab4
// SYMBOL: _ZN14ChangeFilamentD2Ev
ChangeFilament::~ChangeFilament() {
    qCritical() << "../source/UI/changeFilament.cpp" << "~ChangeFilament";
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
    instChangeFilament = 0;
    delete ui;
}
