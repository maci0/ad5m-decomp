#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class QObject;
class GlobalDomainManager {
public:
    GlobalDomainManager(QObject *parent);
};

// ADDRESS: FIRMWAREEXE 0x000389cc
// SYMBOL: _GLOBAL__sub_I__ZN19GlobalDomainManagerC2EP7QObject
GlobalDomainManager::GlobalDomainManager(QObject *parent) {
    (void)parent;
}
