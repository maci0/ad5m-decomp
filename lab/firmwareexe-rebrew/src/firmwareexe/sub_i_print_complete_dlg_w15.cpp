#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class PrintCompleteDialog {
public:
    static PrintCompleteDialog *instPrintCompleteDialog;
};

PrintCompleteDialog *PrintCompleteDialog::instPrintCompleteDialog = 0;

// ADDRESS: FIRMWAREEXE 0x00036318
// SYMBOL: _GLOBAL__sub_I__ZN19PrintCompleteDialog23instPrintCompleteDialogE
static void _sub_i_anchor() {}
