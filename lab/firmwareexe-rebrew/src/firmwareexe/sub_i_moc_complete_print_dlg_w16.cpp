#include <QtCore/QString>
#include <QtCore/QObject>

static const QString ICON_PATH = ":/res/icon/";

class CompletePrintDialog {
public:
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
};

// ADDRESS: FIRMWAREEXE 0x0003a8f4
// SYMBOL: _GLOBAL__sub_I__ZN19CompletePrintDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void CompletePrintDialog::qt_static_metacall(QObject *o, QMetaObject::Call c, int id, void **a) {
    (void)o; (void)c; (void)id; (void)a;
}
