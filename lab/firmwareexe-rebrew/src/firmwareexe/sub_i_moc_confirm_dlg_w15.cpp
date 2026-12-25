#include <QtCore/QObject>
#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class ConfirmDialog {
public:
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
};

// ADDRESS: FIRMWAREEXE 0x000399b4
// SYMBOL: _GLOBAL__sub_I__ZN13ConfirmDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void ConfirmDialog::qt_static_metacall(QObject *o, QMetaObject::Call c, int id, void **a) {
    (void)o; (void)c; (void)id; (void)a;
}
