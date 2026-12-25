#include <iostream>
#include <QtCore/QObject>

class ClientAPI {
public:
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
};

// ADDRESS: FIRMWAREEXE 0x00039f88
// SYMBOL: _GLOBAL__sub_I__ZN9ClientAPI18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void ClientAPI::qt_static_metacall(QObject *o, QMetaObject::Call c, int id, void **a) {
    (void)o; (void)c; (void)id; (void)a;
}
