#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class UpdateFirmwareDialog {
public:
    static bool isShowDialog;
};

bool UpdateFirmwareDialog::isShowDialog = false;

// ADDRESS: FIRMWAREEXE 0x00037e40
// SYMBOL: _GLOBAL__sub_I__ZN20UpdateFirmwareDialog12isShowDialogE
static void _sub_i_anchor() {}
