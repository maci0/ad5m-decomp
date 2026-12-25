#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class ConfirmDialog {
public:
    static ConfirmDialog *instConfirmDialog;
};

ConfirmDialog *ConfirmDialog::instConfirmDialog = 0;

// ADDRESS: FIRMWAREEXE 0x000362e0
// SYMBOL: _GLOBAL__sub_I__ZN13ConfirmDialog17instConfirmDialogE
static void _sub_i_anchor() {}
