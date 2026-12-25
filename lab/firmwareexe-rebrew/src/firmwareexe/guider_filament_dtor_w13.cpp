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

class GuiderFilament : public QDialog {
public:
    static GuiderFilament *instGuiderFilament;
    void *ui;               // +0x14
    QTimer *m_timer;        // +0x18
    SerialObject *m_serial; // +0x1c

    virtual ~GuiderFilament();
};

#include <iostream>
#include <string>

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

GuiderFilament *GuiderFilament::instGuiderFilament = 0;

// ADDRESS: FIRMWAREEXE 0x0018dcd8
// SYMBOL: _ZN14GuiderFilamentD2Ev
GuiderFilament::~GuiderFilament() {
    qCritical() << "../source/guider/guiderFilament.cpp" << "~GuiderFilament";
    m_timer->stop();
    m_serial->setNozzleHeat(0);
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
    instGuiderFilament = 0;
    delete ui;
}
