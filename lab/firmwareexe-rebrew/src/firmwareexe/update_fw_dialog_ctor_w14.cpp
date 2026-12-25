#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QTextEdit>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

static QString ICON_PATH;
static QString s_isShowDialog_pad;

class LcdProtect : public QWidget {
public:
    static LcdProtect *instLcdProtect;
};

class Ui_UpdateFirmwareDialog {
public:
    void *pad0;           // +0x00
    QLabel *l04;          // +0x04
    QPushButton *b08;     // +0x08
    QPushButton *b0c;     // +0x0c
    QLabel *l10;          // +0x10
    QLabel *l14;          // +0x14
    QTextEdit *t18;       // +0x18
    void *pad1c[2];       // +0x1c..0x23 (total 0x24 = 36)

    void setupUi(QDialog *parent);
};

class UpdateFirmwareDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static bool isShowDialog;
    static UpdateFirmwareDialog *instUpdateFirmwareDialog;

    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    UpdateFirmwareDialog(QString s1, QString s2, QString s3, QString s4, QWidget *parent = 0);
    virtual ~UpdateFirmwareDialog();

private:
    Ui_UpdateFirmwareDialog *ui; // +0x14
    QString m_s18;               // +0x18
    QString m_s1c;               // +0x1c
    QString m_s20;               // +0x20
    QString m_s24;               // +0x24
    QString m_s28;               // +0x28
};

UpdateFirmwareDialog *UpdateFirmwareDialog::instUpdateFirmwareDialog = 0;
bool UpdateFirmwareDialog::isShowDialog = false;

// ADDRESS: FIRMWAREEXE 0x00180798
// SYMBOL: _ZN20UpdateFirmwareDialogC2E7QStringS0_S0_S0_P7QWidget
UpdateFirmwareDialog::UpdateFirmwareDialog(QString s1, QString s2, QString s3, QString s4, QWidget *parent) :
    QDialog(parent),
    ui(new Ui_UpdateFirmwareDialog),
    m_s18(s1),
    m_s1c(s2),
    m_s20(s3),
    m_s24(s4)
{
    qCritical() << "../source/dialog/updateFirmwareDialog.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    instUpdateFirmwareDialog = this;
    ui->l04->setText(s1);
    ui->l10->setText(s2);
    ui->t18->setReadOnly(true);
    ui->l04->setVisible(false);
    ui->l10->setVisible(false);
    if (!s3.isNull() && !s3.isEmpty()) {
        ui->b0c->setText(s3);
    }
    if (!s4.isNull() && !s4.isEmpty()) {
        ui->b08->setText(s4);
    }
    ui->l14->setText(tr("Update records:"));
    if (LcdProtect::instLcdProtect != 0) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents();
    }
}
