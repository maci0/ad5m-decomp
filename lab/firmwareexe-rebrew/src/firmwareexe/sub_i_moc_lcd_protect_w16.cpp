#include <QtCore/QString>
#include <QtCore/QObject>

static const QString ICON_PATH = ":/res/icon/";

class LcdProtect {
public:
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
};

// ADDRESS: FIRMWAREEXE 0x0003a6d4
// SYMBOL: _GLOBAL__sub_I__ZN10LcdProtect18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void LcdProtect::qt_static_metacall(QObject *o, QMetaObject::Call c, int id, void **a) {
    (void)o; (void)c; (void)id; (void)a;
}
