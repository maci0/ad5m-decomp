#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class RecoveryProgressDialog {
public:
    static RecoveryProgressDialog *instRecoveryProgressDialog;
};

RecoveryProgressDialog *RecoveryProgressDialog::instRecoveryProgressDialog = 0;

// ADDRESS: FIRMWAREEXE 0x00039254
// SYMBOL: _GLOBAL__sub_I__ZN22RecoveryProgressDialog26instRecoveryProgressDialogE
static void _sub_i_anchor() {}
