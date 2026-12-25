#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class CustomTemp {
public:
    static CustomTemp *instCustomTemp;
};

CustomTemp *CustomTemp::instCustomTemp = 0;

// ADDRESS: FIRMWAREEXE 0x00037cf4
// SYMBOL: _GLOBAL__sub_I__ZN10CustomTemp14instCustomTempE
static void _sub_i_anchor() {}
