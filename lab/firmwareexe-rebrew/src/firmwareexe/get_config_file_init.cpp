#include <QtCore/QString>

class GetConfigFile {
public:
    GetConfigFile();
};

static const QString ICON_PATH = ":/res/icon/";

// ADDRESS: FIRMWAREEXE 0x00036ee0
// SYMBOL: _GLOBAL__sub_I__Z13getConfigFilev
GetConfigFile &getConfigFile() {
    static GetConfigFile getConfigFile;
    return getConfigFile;
}
