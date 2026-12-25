#include <QtCore/QDebug>
#include <QtCore/QObject>

static const char *__attribute__((used)) s_serial_object_w7_rodata_anchor() { return __func__; }

class SerialObject : public QObject {
public:
    void serialClose();
};

// ADDRESS: FIRMWAREEXE 0x000b8eb8
// SYMBOL: _ZN12SerialObject11serialCloseEv
void SerialObject::serialClose()
{
    qCritical() << "../source/serial/SerialObject.cpp" << __FUNCTION__ << " " << 445 << "close serial device";
}
