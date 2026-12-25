#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class ProgressDialog {
public:
    static ProgressDialog *instProgressDialog;
};

ProgressDialog *ProgressDialog::instProgressDialog = 0;

// ADDRESS: FIRMWAREEXE 0x000363e4
// SYMBOL: _GLOBAL__sub_I__ZN14ProgressDialog18instProgressDialogE
static void _sub_i_anchor() {}
