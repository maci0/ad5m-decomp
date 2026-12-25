#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>

static QString ICON_PATH;

class UpdateFirmwareDialog : public QDialog {
public:
    static bool isShowDialog;
    static UpdateFirmwareDialog *instUpdateFirmwareDialog;
    void *ui;       // +0x14
    QString m_s18;  // +0x18
    QString m_s1c;  // +0x1c
    QString m_s20;  // +0x20
    QString m_s24;  // +0x24
    QString m_s28;  // +0x28

    virtual ~UpdateFirmwareDialog();
};

bool UpdateFirmwareDialog::isShowDialog = false;
UpdateFirmwareDialog *UpdateFirmwareDialog::instUpdateFirmwareDialog = 0;

// ADDRESS: FIRMWAREEXE 0x00180540
// SYMBOL: _ZN20UpdateFirmwareDialogD2Ev
UpdateFirmwareDialog::~UpdateFirmwareDialog() {
    qCritical() << "../source/dialog/updateFirmwareDialog.cpp" << "~UpdateFirmwareDialog";
    isShowDialog = false;
    instUpdateFirmwareDialog = 0;
    delete ui;
}
