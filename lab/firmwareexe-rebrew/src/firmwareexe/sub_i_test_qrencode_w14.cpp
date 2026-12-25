#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class TestQrencode {
public:
    static TestQrencode *instTestQrencode;
};

TestQrencode *TestQrencode::instTestQrencode = 0;

// ADDRESS: FIRMWAREEXE 0x00038e90
// SYMBOL: _GLOBAL__sub_I__ZN12TestQrencode16instTestQrencodeE
static void _sub_i_anchor() {}
