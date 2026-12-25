#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <QtCore/QObject>

class SerialObject {
public:
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
};

// ADDRESS: FIRMWAREEXE 0x000398d0
// SYMBOL: _GLOBAL__sub_I__ZN12SerialObject18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void SerialObject::qt_static_metacall(QObject *o, QMetaObject::Call c, int id, void **a) {
    (void)o; (void)c; (void)id; (void)a;
}
