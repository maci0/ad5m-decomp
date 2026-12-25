#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class ResumeDialog {
public:
    static ResumeDialog *instResumeDialog;
};

ResumeDialog *ResumeDialog::instResumeDialog = 0;

// ADDRESS: FIRMWAREEXE 0x000390f4
// SYMBOL: _GLOBAL__sub_I__ZN12ResumeDialog16instResumeDialogE
static void _sub_i_anchor() {}
