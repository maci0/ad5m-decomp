#include <QtCore/QString>
#include <QtCore/QObject>

static const QString ICON_PATH = ":/res/icon/";

class ShowFirmwareLogs {
public:
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
};

// ADDRESS: FIRMWAREEXE 0x0003a328
// SYMBOL: _GLOBAL__sub_I__ZN16ShowFirmwareLogs18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void ShowFirmwareLogs::qt_static_metacall(QObject *o, QMetaObject::Call c, int id, void **a) {
    (void)o; (void)c; (void)id; (void)a;
}
