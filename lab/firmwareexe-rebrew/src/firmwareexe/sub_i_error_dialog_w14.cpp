#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class ErrorDialog {
public:
    static ErrorDialog *instErrorDialog;
};

ErrorDialog *ErrorDialog::instErrorDialog = 0;

// ADDRESS: FIRMWAREEXE 0x00038f00
// SYMBOL: _GLOBAL__sub_I__ZN11ErrorDialog15instErrorDialogE
static void _sub_i_anchor() {}
