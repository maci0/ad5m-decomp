#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <QtCore/QObject>

class UnloadFilament {
public:
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
};

// ADDRESS: FIRMWAREEXE 0x00039dac
// SYMBOL: _GLOBAL__sub_I__ZN14UnloadFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void UnloadFilament::qt_static_metacall(QObject *o, QMetaObject::Call c, int id, void **a) {
    (void)o; (void)c; (void)id; (void)a;
}
