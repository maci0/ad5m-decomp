#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <QtCore/QObject>

class WeightAdjust {
public:
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
};

// ADDRESS: FIRMWAREEXE 0x0003a360
// SYMBOL: _GLOBAL__sub_I__ZN12WeightAdjust18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void WeightAdjust::qt_static_metacall(QObject *o, QMetaObject::Call c, int id, void **a) {
    (void)o; (void)c; (void)id; (void)a;
}
