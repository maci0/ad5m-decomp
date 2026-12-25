#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

#include <iostream>
#include <string>

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
} // namespace mqtt

static QString _bss_pad;

enum Icon_Type {
    ICON_NONE = 0,
    ICON_WARN = 1,
    ICON_OK = 2,
    ICON_INFO = 3,
    ICON_WRAP = 4
};

class Config {
public:
    std::string getPrinterLanguage();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class Ui_SelectDialog {
public:
    void *pad_00;
    QPushButton *cancelBtn; // +0x04
    QPushButton *okBtn;     // +0x08
    QLabel *label;          // +0x0c
    QLabel *icon;           // +0x10
    void setupUi(QDialog *SelectDialog);
};

class LcdProtect : public QWidget {
public:
    static LcdProtect *instLcdProtect;
};

class SelectDialog : public QDialog {
public:
    explicit SelectDialog(Icon_Type icon, QString msg, QString okText, QString cancelText, QWidget *parent = 0);
    virtual ~SelectDialog();

private:
    Ui_SelectDialog *ui;
};

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x000cf34c
// SYMBOL: _ZN12SelectDialogC2E9Icon_Type7QStringS1_S1_P7QWidget
SelectDialog::SelectDialog(Icon_Type icon, QString msg, QString okText, QString cancelText, QWidget *parent) :
    QDialog(parent),
    ui(new Ui_SelectDialog)
{
    qCritical() << "../source/dialog/selectDialog.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    ui->label->setText(msg);
    ui->okBtn->setText(okText);
    ui->cancelBtn->setText(cancelText);
    QString lang = QString::fromStdString(getConfigFile()->configFile()->getPrinterLanguage());
    static const QStringList specialLanguages = {
        "polish", "german", "french", "spanish", "italiano",
        "portuguese", "turkish", "russian", "english"
    };
    if (specialLanguages.contains(lang)) {
        ui->label->setStyleSheet("background:transparent;border:0px;color:#000000;font: 18px;");
    }
    switch (icon) {
    case ICON_NONE:
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/fail.png);background-repeat: no-repeat;background-position: center;}");
        break;
    case ICON_WARN:
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/fail.png);background-repeat: no-repeat;background-position: center;}");
        break;
    case ICON_OK:
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    case ICON_INFO:
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    default:
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    }
    if (LcdProtect::instLcdProtect != 0) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents();
    }
}
