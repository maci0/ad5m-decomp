#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class CompletePrintDialog {
public:
    static CompletePrintDialog *instCompletePrintDialog;
};

CompletePrintDialog *CompletePrintDialog::instCompletePrintDialog = 0;

// ADDRESS: FIRMWAREEXE 0x00038ec8
// SYMBOL: _GLOBAL__sub_I__ZN19CompletePrintDialog23instCompletePrintDialogE
static void _sub_i_anchor() {}
