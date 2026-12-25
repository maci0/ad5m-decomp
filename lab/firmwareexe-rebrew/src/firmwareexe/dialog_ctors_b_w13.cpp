#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

class Ui_SelectFilament {
public:
    void *pad[8];
    QWidget *f20;
    QWidget *f24;
    void *pad2;
    void setupUi(QDialog *SelectFilament);
};

class SelectFilament : public QDialog {
public:
    explicit SelectFilament(QWidget *parent = 0);
    virtual ~SelectFilament();
private:
    Ui_SelectFilament *ui;
    int m_temp;
    int m_flag;
};

// ADDRESS: FIRMWAREEXE 0x001198ac
// SYMBOL: _ZN14SelectFilamentC2EP7QWidget
SelectFilament::SelectFilament(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_SelectFilament)
{
    qCritical() << "../source/dialog/selectFilament.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    m_flag = 0;
    m_temp = 220;
    ui->f24->setVisible(true);
    ui->f20->setVisible(true);
}

#include <QtCore/QCoreApplication>
#include <QtCore/QFile>
#include <QtCore/QTimer>
#include <QtGui/QLabel>

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
};

class Ui_License {
public:
    void *pad[6];
    void setupUi(QDialog *License);
};

class License : public QDialog {
public:
    explicit License(QWidget *parent = 0);
    virtual ~License();
    void initWidget();
private:
    Ui_License *ui;
    QFile m_file;
    bool m_pad;
    bool m_b1;
    bool m_b2;
};

// ADDRESS: FIRMWAREEXE 0x001994cc
// SYMBOL: _ZN7LicenseC2EP7QWidget
License::License(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_License)
{
    qCritical() << "../source/dialog/license.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    m_b1 = false;
    m_b2 = false;
    initWidget();
}

class Ui_PrintCompleteDialog {
public:
    void *pad[4];
    QLabel *f10;
    void *pad2;
    void setupUi(QDialog *PrintCompleteDialog);
};

class PrintCompleteDialog : public QDialog {
public:
    explicit PrintCompleteDialog(QWidget *parent, QString msg);
    virtual ~PrintCompleteDialog();
private:
    Ui_PrintCompleteDialog *ui;
};

// ADDRESS: FIRMWAREEXE 0x000d1684
// SYMBOL: _ZN19PrintCompleteDialogC2EP7QWidget7QString
PrintCompleteDialog::PrintCompleteDialog(QWidget *parent, QString msg) :
    QDialog(parent),
    ui(new Ui_PrintCompleteDialog)
{
    qCritical() << "../source/dialog/printCompleteDialog.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    ui->f10->setText(msg);
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
        QCoreApplication::processEvents();
    }
}

class Ui_DelayDialog {
public:
    void *pad[4];
    void setupUi(QDialog *DelayDialog);
};

class DelayDialog : public QDialog {
public:
    explicit DelayDialog(QWidget *parent = 0);
    virtual ~DelayDialog();
private:
    Ui_DelayDialog *ui;
    int m_count;
};

// ADDRESS: FIRMWAREEXE 0x0018bce0
// SYMBOL: _ZN11DelayDialogC2EP7QWidget
DelayDialog::DelayDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_DelayDialog)
{
    qCritical() << "../source/dialog/delayDialog.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    m_count = 5;
    QTimer::singleShot(1000, this, SLOT(slot_delay()));
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
        QCoreApplication::processEvents();
    }
}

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

// UNPROMOTED: FIRMWAREEXE 0x001a80a4
// UNPROMOTED_SYMBOL: _ZN17MaintenanceDialogC2EP7QWidget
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
    m_i = 0;
    m_b = false;
    m_serial = SerialObject::getInstance(QString(""), 202);
}
