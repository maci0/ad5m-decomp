#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <QtCore/QObject>

class ChangeFilament {
public:
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
};

// ADDRESS: FIRMWAREEXE 0x0003a64c
// SYMBOL: _GLOBAL__sub_I__ZN14ChangeFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void ChangeFilament::qt_static_metacall(QObject *o, QMetaObject::Call c, int id, void **a) {
    (void)o; (void)c; (void)id; (void)a;
}
