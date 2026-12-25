#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class DelayDialog {
public:
    static DelayDialog *instDelayDialog;
};

DelayDialog *DelayDialog::instDelayDialog = 0;

// ADDRESS: FIRMWAREEXE 0x000380ac
// SYMBOL: _GLOBAL__sub_I__ZN11DelayDialog15instDelayDialogE
static void _sub_i_anchor() {}
