#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class SetTempDialog {
public:
    static SetTempDialog *instSetTempDialog;
};

SetTempDialog *SetTempDialog::instSetTempDialog = 0;

// ADDRESS: FIRMWAREEXE 0x000373fc
// SYMBOL: _GLOBAL__sub_I__ZN13SetTempDialog17instSetTempDialogE
static void _sub_i_anchor() {}
