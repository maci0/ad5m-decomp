#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QBrush>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QPalette>
#include <QtGui/QPixmap>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

#include <iostream>
#include <string>

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
} // namespace mqtt

enum Icon_Type {
    ICON_NONE = 0,
    ICON_WARN = 1,
    ICON_OK = 2,
    ICON_INFO = 3,
    ICON_WRAP = 4
};

class Ui_ConfirmDialog {
public:
    void *pad_00[2];
    QPushButton *okBtn; // +0x08
    QLabel *label;      // +0x0c
    QLabel *icon;       // +0x10
    void setupUi(QDialog *ConfirmDialog);
};

class LcdProtect : public QWidget {
public:
    static LcdProtect *instLcdProtect;
};

class ConfirmDialog : public QDialog {
public:
    explicit ConfirmDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    virtual ~ConfirmDialog();

private:
    Ui_ConfirmDialog *ui;
};

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x000d06ac
// SYMBOL: _ZN13ConfirmDialogC2E9Icon_Type7QStringS1_P7QWidget
ConfirmDialog::ConfirmDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent) :
    QDialog(parent),
    ui(new Ui_ConfirmDialog)
{
    qCritical() << "../source/dialog/confirmDialog.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    ui->okBtn->setText(btnText);
    switch (icon) {
    case ICON_WRAP:
        ui->label->setWordWrap(true);
        ui->label->setAlignment(Qt::AlignCenter);
        ui->label->adjustSize();
        ui->label->setText(msg);
        ui->label->adjustSize();
        ui->icon->setVisible(false);
        ui->label->move(8, 40);
        break;
    case ICON_NONE:
        ui->label->setText(msg);
        ui->icon->setVisible(false);
        ui->label->move(8, 40);
        break;
    case ICON_OK:
        ui->label->setText(msg);
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    case ICON_WARN:
        ui->label->setText(msg);
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/fail.png);background-repeat: no-repeat;background-position: center;}");
        break;
    case ICON_INFO:
        ui->label->setText(msg);
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    default:
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    }
    QPalette palette;
    QPixmap pixmap(":/res/icon/dialog/background.png");
    palette.setBrush(QPalette::Background, QBrush(pixmap));
    setPalette(palette);
    if (LcdProtect::instLcdProtect != 0) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents();
    }
}
