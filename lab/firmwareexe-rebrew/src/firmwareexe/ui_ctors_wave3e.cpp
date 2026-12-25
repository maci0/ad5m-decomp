#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QWidget>
#include <stdint.h>

struct Ui_Filament_Stub { int dummy; };
class Filament : public QDialog {
public:
    static Filament *instFilament;
    ~Filament();
private:
    Ui_Filament_Stub *ui; // +0x14
};
struct _Bss_Filament { uint8_t pad[16]; Filament *inst; };
extern _Bss_Filament _bss_Filament;

// ADDRESS: FIRMWAREEXE 0x0008b494
// SYMBOL: _ZN8FilamentD2Ev
Filament::~Filament() {
    qCritical() << "../source/UI/filament.cpp" << "~Filament";
    _bss_Filament.inst = 0;
    delete ui;
}

struct Ui_SelectDialog_Stub { int dummy; };
class SelectDialog : public QDialog {
public:
    static SelectDialog *instSelectDialog;
    ~SelectDialog();
private:
    Ui_SelectDialog_Stub *ui; // +0x14
};
struct _Bss_SelectDialog { uint8_t pad[16]; SelectDialog *inst; };
extern _Bss_SelectDialog _bss_SelectDialog;

// ADDRESS: FIRMWAREEXE 0x000cf188
// SYMBOL: _ZN12SelectDialogD2Ev
SelectDialog::~SelectDialog() {
    qCritical() << "../source/dialog/selectDialog.cpp" << "~SelectDialog";
    _bss_SelectDialog.inst = 0;
    delete ui;
}

struct Ui_ConfirmDialog_Stub { int dummy; };
class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    ~ConfirmDialog();
private:
    Ui_ConfirmDialog_Stub *ui; // +0x14
};
struct _Bss_ConfirmDialog { uint8_t pad[4]; ConfirmDialog *inst; };
extern _Bss_ConfirmDialog _bss_ConfirmDialog;

// ADDRESS: FIRMWAREEXE 0x000d04e8
// SYMBOL: _ZN13ConfirmDialogD1Ev
ConfirmDialog::~ConfirmDialog() {
    qCritical() << "../source/dialog/confirmDialog.cpp" << "~ConfirmDialog";
    _bss_ConfirmDialog.inst = 0;
    delete ui;
}

struct Ui_ProgressDialog_Stub { int dummy; };
class ProgressDialog : public QDialog {
public:
    static ProgressDialog *instProgressDialog;
    ~ProgressDialog();
private:
    Ui_ProgressDialog_Stub *ui; // +0x14
    uint8_t pad_18[0x4];
    QString m_str_1c; // +0x1c
    QString m_str_20; // +0x20
};
struct _Bss_ProgressDialog { uint8_t pad[4]; ProgressDialog *inst; };
extern _Bss_ProgressDialog _bss_ProgressDialog;

// ADDRESS: FIRMWAREEXE 0x000d2c60
// SYMBOL: _ZN14ProgressDialogD1Ev
ProgressDialog::~ProgressDialog() {
    qCritical() << "../source/dialog/progressdialog.cpp" << __FUNCTION__;
    _bss_ProgressDialog.inst = 0;
    delete ui;
}

struct Ui_NetworkEth_Stub { int dummy; };
class NetworkEth : public QDialog {
public:
    static NetworkEth *instNetworkEth;
    ~NetworkEth();
private:
    Ui_NetworkEth_Stub *ui; // +0x14
    QObject *m_obj; // +0x18
};
struct _Bss_NetworkEth { uint8_t pad[16]; NetworkEth *inst; };
extern _Bss_NetworkEth _bss_NetworkEth;

// ADDRESS: FIRMWAREEXE 0x0010bdd8
// SYMBOL: _ZN10NetworkEthD2Ev
NetworkEth::~NetworkEth() {
    qCritical() << "../source/UI/networkEth.cpp" << "~NetworkEth";
    if (m_obj != 0) {
        delete m_obj;
        m_obj = 0;
    }
    _bss_NetworkEth.inst = 0;
    delete ui;
}

struct Ui_SetTempDialog_Stub { int dummy; };
class SetTempDialog : public QDialog {
public:
    static SetTempDialog *instSetTempDialog;
    ~SetTempDialog();
private:
    Ui_SetTempDialog_Stub *ui; // +0x14
};
struct _Bss_SetTempDialog { uint8_t pad[4]; SetTempDialog *inst; };
extern _Bss_SetTempDialog _bss_SetTempDialog;

// ADDRESS: FIRMWAREEXE 0x00117734
// SYMBOL: _ZN13SetTempDialogD2Ev
SetTempDialog::~SetTempDialog() {
    qCritical() << "../source/dialog/setTempDialog.cpp" << "~SetTempDialog";
    _bss_SetTempDialog.inst = 0;
    delete ui;
}

struct Ui_SelectFilament_Stub { int dummy; };
class SelectFilament : public QDialog {
public:
    static SelectFilament *instSelectFilament;
    ~SelectFilament();
private:
    Ui_SelectFilament_Stub *ui; // +0x14
};
struct _Bss_SelectFilament { uint8_t pad[16]; SelectFilament *inst; };
extern _Bss_SelectFilament _bss_SelectFilament;

// ADDRESS: FIRMWAREEXE 0x001196e8
// SYMBOL: _ZN14SelectFilamentD1Ev
SelectFilament::~SelectFilament() {
    qCritical() << "../source/dialog/selectFilament.cpp" << "~SelectFilament";
    _bss_SelectFilament.inst = 0;
    delete ui;
}

struct Ui_FlashConfig_Stub { int dummy; };
class FlashConfig : public QWidget {
public:
    static FlashConfig *instFlashConfig;
    ~FlashConfig();
private:
    Ui_FlashConfig_Stub *ui; // +0x14
};
struct _Bss_FlashConfig { uint8_t pad[16]; FlashConfig *inst; };
extern _Bss_FlashConfig _bss_FlashConfig;

// ADDRESS: FIRMWAREEXE 0x001223d0
// SYMBOL: _ZN11FlashConfigD2Ev
FlashConfig::~FlashConfig() {
    qCritical() << "../source/UI/flashConfig.cpp" << "~FlashConfig";
    if (_bss_FlashConfig.inst != 0) {
        _bss_FlashConfig.inst = 0;
        delete ui;
    }
}

struct Ui_Language_Stub { int dummy; };
class Language : public QDialog {
public:
    static Language *instLanguage;
    ~Language();
private:
    Ui_Language_Stub *ui; // +0x14
};
struct _Bss_Language { uint8_t pad[16]; Language *inst; };
extern _Bss_Language _bss_Language;

// ADDRESS: FIRMWAREEXE 0x00126f90
// SYMBOL: _ZN8LanguageD2Ev
Language::~Language() {
    qCritical() << "../source/dialog/language.cpp" << "~Language";
    _bss_Language.inst = 0;
    delete ui;
}

struct Ui_SetParameter_Stub { int dummy; };
class SetParameter : public QDialog {
public:
    static SetParameter *instSetParameter;
    ~SetParameter();
private:
    Ui_SetParameter_Stub *ui; // +0x14
};
struct _Bss_SetParameter { uint8_t pad[4]; SetParameter *inst; };
extern _Bss_SetParameter _bss_SetParameter;

// ADDRESS: FIRMWAREEXE 0x001283d8
// SYMBOL: _ZN12SetParameterD1Ev
SetParameter::~SetParameter() {
    qCritical() << "../source/dialog/setParameter.cpp" << "~SetParameter";
    _bss_SetParameter.inst = 0;
    delete ui;
}

struct Ui_CloudDownLoadProgress_Stub { int dummy; };
class CloudDownLoadProgress : public QDialog {
public:
    static CloudDownLoadProgress *instCloudDownLoadProgress;
    ~CloudDownLoadProgress();
private:
    Ui_CloudDownLoadProgress_Stub *ui; // +0x14
    QString m_str_18; // +0x18
    QString m_str_1c; // +0x1c
};
extern CloudDownLoadProgress *_inst_CloudDownLoadProgress;

// ADDRESS: FIRMWAREEXE 0x0012e130
// SYMBOL: _ZN21CloudDownLoadProgressD2Ev
CloudDownLoadProgress::~CloudDownLoadProgress() {
    qCritical() << "../source/dialog/clouddownloadProgress.cpp" << __FUNCTION__;
    _inst_CloudDownLoadProgress = 0;
    delete ui;
}

struct Ui_CustomTemp_Stub { int dummy; };
class CustomTemp : public QDialog {
public:
    static CustomTemp *instCustomTemp;
    ~CustomTemp();
private:
    Ui_CustomTemp_Stub *ui; // +0x14
};
struct _Bss_CustomTemp { uint8_t pad[4]; CustomTemp *inst; };
extern _Bss_CustomTemp _bss_CustomTemp;

// ADDRESS: FIRMWAREEXE 0x0017d964
// SYMBOL: _ZN10CustomTempD1Ev
CustomTemp::~CustomTemp() {
    qCritical() << "../source/dialog/customTemp.cpp" << "~CustomTemp";
    _bss_CustomTemp.inst = 0;
    delete ui;
}

struct Ui_WaitTempArrive_Stub { int dummy; };
class WaitTempArrive : public QDialog {
public:
    static WaitTempArrive *instWaitTempArrive;
    ~WaitTempArrive();
private:
    Ui_WaitTempArrive_Stub *ui; // +0x14
};
struct _Bss_WaitTempArrive { uint8_t pad[16]; WaitTempArrive *inst; };
extern _Bss_WaitTempArrive _bss_WaitTempArrive;

// ADDRESS: FIRMWAREEXE 0x0017fa24
// SYMBOL: _ZN14WaitTempArriveD2Ev
WaitTempArrive::~WaitTempArrive() {
    qCritical() << "../source/dialog/waitTempArrive.cpp" << "~WaitTempArrive";
    _bss_WaitTempArrive.inst = 0;
    delete ui;
}

struct Ui_ShowFirmwareLogs_Stub { int dummy; };
class ShowFirmwareLogs : public QDialog {
public:
    static ShowFirmwareLogs *instShowFirmwareLogs;
    ~ShowFirmwareLogs();
private:
    Ui_ShowFirmwareLogs_Stub *ui; // +0x14
    QString m_str_18; // +0x18
};
struct _Bss_ShowFirmwareLogs { uint8_t pad[4]; ShowFirmwareLogs *inst; };
extern _Bss_ShowFirmwareLogs _bss_ShowFirmwareLogs;

// ADDRESS: FIRMWAREEXE 0x00184ba8
// SYMBOL: _ZN16ShowFirmwareLogsD1Ev
ShowFirmwareLogs::~ShowFirmwareLogs() {
    qCritical() << "../source/dialog/showFirmwareLogs.cpp" << "~ShowFirmwareLogs";
    _bss_ShowFirmwareLogs.inst = 0;
    delete ui;
}

struct Ui_WeightAdjust_Stub { int dummy; };
class WeightAdjust : public QDialog {
public:
    static WeightAdjust *instWeightAdjust;
    ~WeightAdjust();
private:
    Ui_WeightAdjust_Stub *ui; // +0x14
    uint8_t pad_18[0x8];
    QObject *m_obj; // +0x20
};
struct _Bss_WeightAdjust { uint8_t pad[16]; WeightAdjust *inst; };
extern _Bss_WeightAdjust _bss_WeightAdjust;

// ADDRESS: FIRMWAREEXE 0x0018a5c4
// SYMBOL: _ZN12WeightAdjustD2Ev
WeightAdjust::~WeightAdjust() {
    qCritical() << "../source/dialog/weightAdjust.cpp" << "~WeightAdjust";
    if (m_obj != 0) {
        delete m_obj;
        m_obj = 0;
    }
    _bss_WeightAdjust.inst = 0;
    delete ui;
}

struct Ui_DelayDialog_Stub { int dummy; };
class DelayDialog : public QDialog {
public:
    static DelayDialog *instDelayDialog;
    ~DelayDialog();
private:
    Ui_DelayDialog_Stub *ui; // +0x14
};
struct _Bss_DelayDialog { uint8_t pad[4]; DelayDialog *inst; };
extern _Bss_DelayDialog _bss_DelayDialog;

// ADDRESS: FIRMWAREEXE 0x0018bb1c
// SYMBOL: _ZN11DelayDialogD2Ev
DelayDialog::~DelayDialog() {
    qCritical() << "../source/dialog/delayDialog.cpp" << "~DelayDialog";
    _bss_DelayDialog.inst = 0;
    delete ui;
}

struct Ui_GuiderStart_Stub { int dummy; };
class GuiderStart : public QDialog {
public:
    static GuiderStart *instGuiderStart;
    ~GuiderStart();
private:
    Ui_GuiderStart_Stub *ui; // +0x14
};
struct _Bss_GuiderStart { uint8_t pad[16]; GuiderStart *inst; };
extern _Bss_GuiderStart _bss_GuiderStart;

// ADDRESS: FIRMWAREEXE 0x0018c608
// SYMBOL: _ZN11GuiderStartD2Ev
GuiderStart::~GuiderStart() {
    qCritical() << "../source/guider/guiderStart.cpp" << "~GuiderStart";
    _bss_GuiderStart.inst = 0;
    delete ui;
}

struct Ui_GuiderPrintState_Stub { int dummy; };
class GuiderPrintState : public QDialog {
public:
    static GuiderPrintState *instGuiderPrintState;
    ~GuiderPrintState();
private:
    Ui_GuiderPrintState_Stub *ui; // +0x14
};
struct _Bss_GuiderPrintState { uint8_t pad[16]; GuiderPrintState *inst; };
extern _Bss_GuiderPrintState _bss_GuiderPrintState;

// ADDRESS: FIRMWAREEXE 0x001973ac
// SYMBOL: _ZN16GuiderPrintStateD1Ev
GuiderPrintState::~GuiderPrintState() {
    qCritical() << "../source/guider/guiderPrintState.cpp" << "~GuiderPrintState";
    _bss_GuiderPrintState.inst = 0;
    delete ui;
}

struct Ui_GuiderComplete_Stub { int dummy; };
class GuiderComplete : public QDialog {
public:
    static GuiderComplete *instGuiderComplete;
    ~GuiderComplete();
private:
    Ui_GuiderComplete_Stub *ui; // +0x14
};
struct _Bss_GuiderComplete { uint8_t pad[16]; GuiderComplete *inst; };
extern _Bss_GuiderComplete _bss_GuiderComplete;

// ADDRESS: FIRMWAREEXE 0x00198100
// SYMBOL: _ZN14GuiderCompleteD2Ev
GuiderComplete::~GuiderComplete() {
    qCritical() << "../source/guider/guiderComplete.cpp" << "~GuiderComplete";
    _bss_GuiderComplete.inst = 0;
    delete ui;
}

struct Ui_License_Stub { int dummy; };
class License : public QDialog {
public:
    static License *instLicense;
    ~License();
private:
    Ui_License_Stub *ui; // +0x14
    QFile m_file_18; // +0x18
};
struct _Bss_License { uint8_t pad[16]; License *inst; };
extern _Bss_License _bss_License;

// ADDRESS: FIRMWAREEXE 0x0019924c
// SYMBOL: _ZN7LicenseD2Ev
License::~License() {
    qCritical() << "../source/dialog/license.cpp" << "~License";
    _bss_License.inst = 0;
    delete ui;
}

struct Ui_MaintenanceDialog_Stub { int dummy; };
class MaintenanceDialog : public QDialog {
public:
    static MaintenanceDialog *instMaintenanceDialog;
    ~MaintenanceDialog();
private:
    Ui_MaintenanceDialog_Stub *ui; // +0x14
    QString m_str_18; // +0x18
};
extern MaintenanceDialog *_inst_MaintenanceDialog;

// ADDRESS: FIRMWAREEXE 0x001a7ec0
// SYMBOL: _ZN17MaintenanceDialogD2Ev
MaintenanceDialog::~MaintenanceDialog() {
    qCritical() << "../source/dialog/maintenanceDialog.cpp" << "~MaintenanceDialog";
    _inst_MaintenanceDialog = 0;
    delete ui;
}

struct Ui_ExtruderTypeInfo_Stub { int dummy; };
class ExtruderTypeInfo : public QDialog {
public:
    static ExtruderTypeInfo *instExtruderTypeInfo;
    ~ExtruderTypeInfo();
private:
    Ui_ExtruderTypeInfo_Stub *ui; // +0x14
};
struct _Bss_ExtruderTypeInfo { uint8_t pad[16]; ExtruderTypeInfo *inst; };
extern _Bss_ExtruderTypeInfo _bss_ExtruderTypeInfo;

// ADDRESS: FIRMWAREEXE 0x001e5958
// SYMBOL: _ZN16ExtruderTypeInfoD1Ev
ExtruderTypeInfo::~ExtruderTypeInfo() {
    qCritical() << "../source/dialog/extruderTypeInfo.cpp" << "~ExtruderTypeInfo";
    _bss_ExtruderTypeInfo.inst = 0;
    delete ui;
}

struct Ui_NetworkMode_Stub { int dummy; };
class NetworkMode : public QDialog {
public:
    static NetworkMode *instNetworkMode;
    ~NetworkMode();
private:
    Ui_NetworkMode_Stub *ui; // +0x14
};
struct _Bss_NetworkMode { uint8_t pad[16]; NetworkMode *inst; };
extern _Bss_NetworkMode _bss_NetworkMode;

// ADDRESS: FIRMWAREEXE 0x001e68b0
// SYMBOL: _ZN11NetworkModeD1Ev
NetworkMode::~NetworkMode() {
    qCritical() << "../source/UI/networkMode.cpp" << "~NetworkMode";
    _bss_NetworkMode.inst = 0;
    delete ui;
}

struct Ui_TestQrencode_Stub { int dummy; };
class TestQrencode : public QDialog {
public:
    static TestQrencode *instTestQrencode;
    ~TestQrencode();
private:
    Ui_TestQrencode_Stub *ui; // +0x14
};
struct _Bss_TestQrencode { uint8_t pad[4]; TestQrencode *inst; };
extern _Bss_TestQrencode _bss_TestQrencode;

// ADDRESS: FIRMWAREEXE 0x002346fc
// SYMBOL: _ZN12TestQrencodeD2Ev
TestQrencode::~TestQrencode() {
    qCritical() << "../source/dialog/testQrencode.cpp" << "~TestQrencode";
    _bss_TestQrencode.inst = 0;
    delete ui;
}

struct Ui_ErrorDialog_Stub { int dummy; };
class ErrorDialog : public QDialog {
public:
    static ErrorDialog *instErrorDialog;
    ~ErrorDialog();
private:
    Ui_ErrorDialog_Stub *ui; // +0x14
};
struct _Bss_ErrorDialog { uint8_t pad[4]; ErrorDialog *inst; };
extern _Bss_ErrorDialog _bss_ErrorDialog;

// ADDRESS: FIRMWAREEXE 0x002366e8
// SYMBOL: _ZN11ErrorDialogD1Ev
ErrorDialog::~ErrorDialog() {
    qCritical() << "../source/dialog/errorDialog.cpp" << "~ErrorDialog";
    _bss_ErrorDialog.inst = 0;
    delete ui;
}

struct Ui_ResumeDialog_Stub { int dummy; };
class ResumeDialog : public QDialog {
public:
    static ResumeDialog *instResumeDialog;
    ~ResumeDialog();
private:
    Ui_ResumeDialog_Stub *ui; // +0x14
};
struct _Bss_ResumeDialog { uint8_t pad[4]; ResumeDialog *inst; };
extern _Bss_ResumeDialog _bss_ResumeDialog;

// ADDRESS: FIRMWAREEXE 0x00247980
// SYMBOL: _ZN12ResumeDialogD1Ev
ResumeDialog::~ResumeDialog() {
    qCritical() << "../source/dialog/resumeDialog.cpp" << "~ResumeDialog";
    _bss_ResumeDialog.inst = 0;
    delete ui;
}

struct Ui_RecoveryProgressDialog_Stub { int dummy; };
class RecoveryProgressDialog : public QDialog {
public:
    static RecoveryProgressDialog *instRecoveryProgressDialog;
    ~RecoveryProgressDialog();
private:
    Ui_RecoveryProgressDialog_Stub *ui; // +0x14
    uint8_t pad_18[0x4];
    QString m_str_1c; // +0x1c
    QString m_str_20; // +0x20
};
struct _Bss_RecoveryProgressDialog { uint8_t pad[4]; RecoveryProgressDialog *inst; };
extern _Bss_RecoveryProgressDialog _bss_RecoveryProgressDialog;

// ADDRESS: FIRMWAREEXE 0x00253240
// SYMBOL: _ZN22RecoveryProgressDialogD2Ev
RecoveryProgressDialog::~RecoveryProgressDialog() {
    qCritical() << "../source/dialog/recoveryProgressDialog.cpp" << __FUNCTION__;
    _bss_RecoveryProgressDialog.inst = 0;
    delete ui;
}

struct Ui_CancelDialog_Stub { int dummy; };
class CancelDialog : public QDialog {
public:
    static CancelDialog *instCancelDialog;
    ~CancelDialog();
private:
    Ui_CancelDialog_Stub *ui; // +0x14
};
struct _Bss_CancelDialog { uint8_t pad[4]; CancelDialog *inst; };
extern _Bss_CancelDialog _bss_CancelDialog;

// ADDRESS: FIRMWAREEXE 0x00253df8
// SYMBOL: _ZN12CancelDialogD2Ev
CancelDialog::~CancelDialog() {
    qCritical() << "../source/dialog/cancelDialog.cpp" << "~CancelDialog";
    _bss_CancelDialog.inst = 0;
    delete ui;
}

struct Ui_CloudSliceQueueDialog_Stub { int dummy; };
class CloudSliceQueueDialog : public QDialog {
public:
    static CloudSliceQueueDialog *instCloudSliceQueueDialog;
    ~CloudSliceQueueDialog();
private:
    Ui_CloudSliceQueueDialog_Stub *ui; // +0x14
};
struct _Bss_CloudSliceQueueDialog { uint8_t pad[16]; CloudSliceQueueDialog *inst; };
extern _Bss_CloudSliceQueueDialog _bss_CloudSliceQueueDialog;

// ADDRESS: FIRMWAREEXE 0x00263cf0
// SYMBOL: _ZN21CloudSliceQueueDialogD1Ev
CloudSliceQueueDialog::~CloudSliceQueueDialog() {
    qCritical() << "../source/dialog/cloudSliceQueueDialog.cpp" << "~CloudSliceQueueDialog";
    _bss_CloudSliceQueueDialog.inst = 0;
    delete ui;
}

