#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

#include <iostream>
#include <string>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

class LcdProtect : public QWidget {
public:
    static LcdProtect *instLcdProtect;
};

class Ui_CloudSliceQueueDialog {
public:
    void *pad0;           // +0x00
    QLabel *l04;          // +0x04
    QLabel *l08;          // +0x08
    void *pad0c;          // +0x0c
    QLabel *l10;          // +0x10
    QPushButton *b14;     // +0x14

    void setupUi(QDialog *parent);
};

class CloudSliceQueueDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static CloudSliceQueueDialog *instCloudSliceQueueDialog;

    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    explicit CloudSliceQueueDialog(QWidget *parent = 0);
    virtual ~CloudSliceQueueDialog();

private:
    Ui_CloudSliceQueueDialog *ui; // +0x14
    bool m_flag;                  // +0x18
};

CloudSliceQueueDialog *CloudSliceQueueDialog::instCloudSliceQueueDialog = 0;

// ADDRESS: FIRMWAREEXE 0x00263eb4
// SYMBOL: _ZN21CloudSliceQueueDialogC2EP7QWidget
CloudSliceQueueDialog::CloudSliceQueueDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_CloudSliceQueueDialog),
    m_flag(false)
{
    qCritical() << "../source/dialog/cloudSliceQueueDialog.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    instCloudSliceQueueDialog = this;
    ui->l04->setText(tr("Cloud slicing queued..."));
    ui->l08->setText(tr("Jobs ahead:"));
    ui->l10->setText(tr("Starts slicing and printing once the queue clears."));
    ui->b14->setText(tr("Cancel Queue"));
    if (LcdProtect::instLcdProtect != 0) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents();
    }
}
