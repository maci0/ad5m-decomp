#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class CancelDialog {
public:
    static CancelDialog *instCancelDialog;
};

CancelDialog *CancelDialog::instCancelDialog = 0;

// ADDRESS: FIRMWAREEXE 0x0003928c
// SYMBOL: _GLOBAL__sub_I__ZN12CancelDialog16instCancelDialogE
static void _sub_i_anchor() {}
