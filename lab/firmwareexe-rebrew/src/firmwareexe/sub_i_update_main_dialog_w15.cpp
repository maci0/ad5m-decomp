#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <string>

static const std::string LIB_NAME("Paho MQTT C++ (mqttpp) v. 1.2");
static const std::string COPYRIGHT("Copyright (c) 2013-2020 Frank Pagliughi");

class UpdateMainDialog {
public:
    static UpdateMainDialog *instUpdateMainDialog;
};

UpdateMainDialog *UpdateMainDialog::instUpdateMainDialog = 0;

UpdateMainDialog *_ref_update_main_dialog() { return UpdateMainDialog::instUpdateMainDialog; }

// ADDRESS: FIRMWAREEXE 0x00037e78
// SYMBOL: _GLOBAL__sub_I__ZN16UpdateMainDialog20instUpdateMainDialogE
static void _sub_i_anchor() {}
