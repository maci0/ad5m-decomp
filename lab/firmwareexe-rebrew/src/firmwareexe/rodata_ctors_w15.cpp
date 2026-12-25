#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

static const char _rodata_anchor_rc[16] = "rodata_ctors";
extern "C" const char *_get_rodata_anchor_rc() { return _rodata_anchor_rc; }

enum Enum_Maintenance_Page {
    MAINT_PAGE_0 = 0
};

class Ui_MaintenanceDialog {
public:
    void *pad[5];
    void setupUi(QDialog *MaintenanceDialog);
};

class MaintenanceDialog : public QDialog {
public:
    static MaintenanceDialog *instMaintenanceDialog;
    explicit MaintenanceDialog(QWidget *parent = 0);
    virtual ~MaintenanceDialog();
    void setMaintenanceText(Enum_Maintenance_Page page);
private:
    Ui_MaintenanceDialog *ui;
    QString m_str;
    Enum_Maintenance_Page m_page;
};

MaintenanceDialog *MaintenanceDialog::instMaintenanceDialog = 0;

// ADDRESS: FIRMWAREEXE 0x001a80a4
// SYMBOL: _ZN17MaintenanceDialogC2EP7QWidget
MaintenanceDialog::MaintenanceDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_MaintenanceDialog)
{
    qCritical() << "../source/dialog/maintenanceDialog.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    instMaintenanceDialog = this;
    move(0, 0);
    m_page = MAINT_PAGE_0;
    setMaintenanceText(m_page);
}

class SerialObject {
public:
    static SerialObject *getInstance(const QString &port, int baud);
};

class Ui_SetFanDialog {
public:
    void *pad[8];
    void setupUi(QDialog *SetFanDialog);
};

class SetFanDialog : public QDialog {
public:
    explicit SetFanDialog(QWidget *parent = 0);
    virtual ~SetFanDialog();
private:
    Ui_SetFanDialog *ui;
    bool m_b;
    int m_i;
    SerialObject *m_serial;
};

// UNPROMOTED: FIRMWAREEXE 0x0019a9b0
// UNPROMOTED_SYMBOL: _ZN12SetFanDialogC2EP7QWidget
SetFanDialog::SetFanDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_SetFanDialog)
{
    qCritical() << "../source/dialog/setFanDialog.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    m_b = false;
    m_i = 0;
    m_serial = SerialObject::getInstance("", 202);
}
