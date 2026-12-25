#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <QtCore/QObject>

class OrcaServer {
public:
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
};

// ADDRESS: FIRMWAREEXE 0x0003a8a4
// SYMBOL: _GLOBAL__sub_I__ZN10OrcaServer18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void OrcaServer::qt_static_metacall(QObject *o, QMetaObject::Call c, int id, void **a) {
    (void)o; (void)c; (void)id; (void)a;
}
