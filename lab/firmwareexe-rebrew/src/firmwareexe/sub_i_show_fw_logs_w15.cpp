#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class ShowFirmwareLogs {
public:
    static ShowFirmwareLogs *instShowFirmwareLogs;
};

ShowFirmwareLogs *ShowFirmwareLogs::instShowFirmwareLogs = 0;

// ADDRESS: FIRMWAREEXE 0x00037f4c
// SYMBOL: _GLOBAL__sub_I__ZN16ShowFirmwareLogs20instShowFirmwareLogsE
static void _sub_i_anchor() {}
