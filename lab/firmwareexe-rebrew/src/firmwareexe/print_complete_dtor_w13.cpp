#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>

static QString ICON_PATH;

class PrintCompleteDialog : public QDialog {
public:
    static PrintCompleteDialog *instPrintCompleteDialog;
    void *ui; // +0x14

    virtual ~PrintCompleteDialog();
};

PrintCompleteDialog *PrintCompleteDialog::instPrintCompleteDialog = 0;

// ADDRESS: FIRMWAREEXE 0x000d14c0
// SYMBOL: _ZN19PrintCompleteDialogD2Ev
PrintCompleteDialog::~PrintCompleteDialog() {
    qCritical() << "../source/dialog/printCompleteDialog.cpp" << "~PrintCompleteDialog";
    instPrintCompleteDialog = 0;
    delete ui;
}
