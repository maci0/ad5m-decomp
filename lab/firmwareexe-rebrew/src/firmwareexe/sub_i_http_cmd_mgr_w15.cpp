#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class QObject;
class HttpCmdManager {
public:
    HttpCmdManager(QObject *parent);
};

// ADDRESS: FIRMWAREEXE 0x00038994
// SYMBOL: _GLOBAL__sub_I__ZN14HttpCmdManagerC2EP7QObject
HttpCmdManager::HttpCmdManager(QObject *parent) {
    (void)parent;
}
