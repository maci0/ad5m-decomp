#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>

class QtLog {
public:
    static int logType;
};

int QtLog::logType = 0;

// ADDRESS: FIRMWAREEXE 0x000361d0
// SYMBOL: _GLOBAL__sub_I__ZN5QtLog7logTypeE
static void _sub_i_anchor() {}
