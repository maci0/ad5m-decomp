#include <QtCore/QObject>
#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class PreBuild {
public:
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
};

// ADDRESS: FIRMWAREEXE 0x00039860
// SYMBOL: _GLOBAL__sub_I__ZN8PreBuild18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void PreBuild::qt_static_metacall(QObject *o, QMetaObject::Call c, int id, void **a) {
    (void)o; (void)c; (void)id; (void)a;
}
