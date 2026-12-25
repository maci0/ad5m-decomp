#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>

#include <iostream>
#include <string>

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

class CloudSliceProgressDialog : public QDialog {
public:
    static CloudSliceProgressDialog *instCloudSliceProgressDialog;
    void *ui; // +0x14

    virtual ~CloudSliceProgressDialog();
};

CloudSliceProgressDialog *CloudSliceProgressDialog::instCloudSliceProgressDialog = 0;

// ADDRESS: FIRMWAREEXE 0x00264a5c
// SYMBOL: _ZN24CloudSliceProgressDialogD2Ev
CloudSliceProgressDialog::~CloudSliceProgressDialog() {
    qDebug() << "../source/dialog/cloudSliceProgressDialog.cpp" << "~CloudSliceProgressDialog";
    if (instCloudSliceProgressDialog == this) {
        instCloudSliceProgressDialog = 0;
    }
    delete ui;
}
