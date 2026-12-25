#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QFontMetrics>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

enum Icon_Type {
    ICON_NONE = 0,
    ICON_WARN = 1,
    ICON_OK = 2
};

class SerialObject {
public:
    static SerialObject *getInstance(const QString &name, int port);
};

class Config {
public:
    std::string getPrinterName();
    void setPrinterName(const std::string &name);
    void setPrinterLocalName(const std::string &name);
    std::string getPrinterSerialNumber();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class UpdateManager;

class MainWindow {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_00[0x2e4];
    UpdateManager *m_updateManager;
    void setPrinterName();
};

class Print : public QDialog {
public:
    static Print *instPrint;
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    void *ui;
    ConfirmDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
};

namespace ffupserver {
struct PackageInfo {
    uint32_t word0;
    int flag;
    uint32_t words[6];
};
struct PackageUpdateInfo {
    uint32_t status;
    std::string a;
    std::string b;
    std::vector<PackageInfo> packages;
    ~PackageUpdateInfo();
};
}

class UpdateManager {
public:
    bool getPackageUpdateInfo(ffupserver::PackageUpdateInfo &info);
};

class UpdateMainDialog : public QDialog {
public:
    static UpdateMainDialog *instUpdateMainDialog;
    uint8_t pad_14[0x30 - sizeof(QDialog)];
    UpdateMainDialog(bool a, bool b, QWidget *parent = 0);
};

class Ui_MachineInfo {
public:
    QWidget *widgetTwo;
    QWidget *page2;
    QWidget *soundWidget;
    QPushButton *btnSound;
    QToolButton *btnSoundSwitch;
    QWidget *filamentWidget;
    QPushButton *btnFilament;
    QToolButton *btnFilamentSwitch;
    QWidget *powerWidget;
    QPushButton *btnPower;
    QToolButton *btnPowerSwitch;
    QWidget *languageWidget;
    QPushButton *btnLanguage;
    QPushButton *btnLanguageIcon;
    QPushButton *btnLanguage2;
    QWidget *lcdWidget;
    QPushButton *btnLcd;
    QToolButton *btnLcdSwitch;
    QWidget *AdmResetWidget;
    QPushButton *btnAdmReset;
    QPushButton *btnAdmResetIcon;
    QWidget *page1;
    QWidget *nameWidget;
    QPushButton *btnName;
    QPushButton *btnNameIcon;
    QPushButton *btnName2;
    QWidget *updateWidget;
    QPushButton *btnUpdate;
    QPushButton *btnUpdateIcon;
    QPushButton *btnUpdate2;
    QWidget *accountWidget;
    QPushButton *btnAccount;
    QPushButton *btnAccountIcon;
    QWidget *localWidget;
    QPushButton *btnLocal;
    QPushButton *btnLocalIcon;
    QPushButton *btnLocal2;
    QWidget *extruderTypeWidget;
    QPushButton *btnExtruderType;
    QPushButton *btnExtruderTypeIcon;
    QPushButton *btnExtruderType2;
    QPushButton *back;
    QWidget *title_2;
    QToolButton *left;
    QToolButton *right;
    QToolButton *labelPage;
    QWidget *page3;
    QWidget *resetWidget;
    QPushButton *btnReset;
    QPushButton *btnResetIcon;
    QWidget *saletWidget;
    QPushButton *btnSale;
    QPushButton *btnSaletIcon;
    QWidget *maintainWidget;
    QPushButton *btnMaintain;
    QPushButton *btnMaintainIcon;
    QWidget *licenseWidget;
    QPushButton *btnLicense;
    QPushButton *btnLicenseIcon;
    QWidget *logWidget;
    QPushButton *btnLogs;
    QPushButton *btnLogsIcon;
    QWidget *page4;
    QWidget *weightWidget;
    QPushButton *btnWeight;
    QPushButton *btnWeightIcon;
    QWidget *uploadWidget;
    QPushButton *btnUpload;
    QPushButton *btnUploadIcon;

    void setupUi(QDialog *MachineInfo);
};

class MachineInfo : public QDialog {
public:
    static MachineInfo *instMachineInfo;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    Ui_MachineInfo *ui;
    SerialObject *m_serial;
    QTimer *m_backTimer;

    explicit MachineInfo(QWidget *parent = 0);
    virtual ~MachineInfo();
    void initWidget();
    void on_btnUpdate_clicked();
    void updatePrinterName();
    void receiveData(QString data);
    void receiveLocal(QString data);
    QString getMediaLogCount();
};

// UNPROMOTED: FIRMWAREEXE 0x0019c644
// UNPROMOTED_SYMBOL: _ZN11MachineInfo20on_btnUpdate_clickedEv
void MachineInfo::on_btnUpdate_clicked() {
    if (Print::instPrint != 0) {
        QString msg = tr("Printing now.\nPlease try again later.");
        if (ConfirmDialog::instConfirmDialog != 0) {
            ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, msg);
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_WARN, QString(msg), ConfirmDialog::tr("Ok"), 0);
        }
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (UpdateMainDialog::instUpdateMainDialog != 0) {
        return;
    }
    ffupserver::PackageUpdateInfo info;
    MainWindow::instMainWindow->m_updateManager->getPackageUpdateInfo(info);
    bool hasFlag = false;
    for (unsigned int i = 0; i < info.packages.size(); ++i) {
        if (info.packages[i].flag == 1) {
            hasFlag = true;
        }
    }
    UpdateMainDialog::instUpdateMainDialog = new UpdateMainDialog(false, hasFlag, 0);
    UpdateMainDialog::instUpdateMainDialog->show();
}

// ADDRESS: FIRMWAREEXE 0x0019bf70
// SYMBOL: _ZN11MachineInfo17updatePrinterNameEv
void MachineInfo::updatePrinterName() {
    QString name = QString().fromStdString(getConfigFile()->configFile()->getPrinterName()).trimmed();
    QString elided;
    QFontMetrics fm(ui->btnName2->font());
    elided = fm.elidedText(name, Qt::ElideRight, ui->btnName2->width());
    ui->btnName2->setText(elided);
}

// UNPROMOTED: FIRMWAREEXE 0x001a133c
// UNPROMOTED_SYMBOL: _ZN11MachineInfo11receiveDataE7QString
void MachineInfo::receiveData(QString data) {
    qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << data;
    getConfigFile()->configFile()->setPrinterName(data.trimmed().toStdString());
    MainWindow::instMainWindow->setPrinterName();
    initWidget();
}

// UNPROMOTED: FIRMWAREEXE 0x001a10b4
// UNPROMOTED_SYMBOL: _ZN11MachineInfo12receiveLocalE7QString
void MachineInfo::receiveLocal(QString data) {
    qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << data;
    getConfigFile()->configFile()->setPrinterLocalName(data.trimmed().toStdString());
    initWidget();
}

// UNPROMOTED: FIRMWAREEXE 0x0019fde0
// UNPROMOTED_SYMBOL: _ZN11MachineInfoC1EP7QWidget
MachineInfo::MachineInfo(QWidget *parent)
    : QDialog(parent),
      ui(new Ui_MachineInfo)
{
    qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    instMachineInfo = this;
    m_serial = SerialObject::getInstance("", 202);
    m_backTimer = new QTimer(0);
    m_backTimer->stop();
    connect(m_backTimer, SIGNAL(timeout()), this, SLOT(slot_debug()));
    initWidget();
    connect(this, SIGNAL(translationLabel()), this, SLOT(doTranslationLabel()));
    connect(this, SIGNAL(sig_copyFailed()), this, SLOT(slot_copyFailed()));
    connect(this, SIGNAL(sig_copySuccessful()), this, SLOT(slot_copySuccessful()));
    connect(this, SIGNAL(sig_uploadFailed()), this, SLOT(slot_uploadFailed()));
    connect(this, SIGNAL(sig_uploadSuccessful()), this, SLOT(slot_uploadSuccessful()));
    if (Print::instPrint != 0) {
        connect(this, SIGNAL(translationLabel()), Print::instPrint, SLOT(doTranslationLabel()));
    }
    resize(720, 430);
    ui->left->setEnabled(false);
    ui->labelPage->setText("1/2");
    ui->right->setEnabled(true);
    ui->page1->move(20, 65);
    ui->page2->move(370, 65);
    ui->page1->show();
    ui->page2->show();
    ui->page3->hide();
    ui->page4->hide();
}

// UNPROMOTED: FIRMWAREEXE 0x001a054c
// UNPROMOTED_SYMBOL: _ZN11MachineInfo16getMediaLogCountEv
QString MachineInfo::getMediaLogCount() {
    QString sn = QString().fromStdString(getConfigFile()->configFile()->getPrinterSerialNumber()).trimmed();
    QString model = "Adventurer5MPro";
    QString cmd = "ls /media/" + model + "-" + sn + "-log-*.zip | wc -l";
    FILE *fp = popen(cmd.toStdString().c_str(), "r");
    if (fp != 0) {
        char buf[10] = {0};
        fgets(buf, 10, fp);
        pclose(fp);
        qCritical() << "/media log count:" << QString(buf).trimmed();
        return QString(buf).trimmed();
    } else {
        qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "popen file error";
        return "0";
    }
}
