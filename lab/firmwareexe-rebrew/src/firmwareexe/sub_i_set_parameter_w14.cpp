#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class SetParameter {
public:
    static SetParameter *instSetParameter;
};

SetParameter *SetParameter::instSetParameter = 0;

// ADDRESS: FIRMWAREEXE 0x00037768
// SYMBOL: _GLOBAL__sub_I__ZN12SetParameter16instSetParameterE
static void _sub_i_anchor() {}
