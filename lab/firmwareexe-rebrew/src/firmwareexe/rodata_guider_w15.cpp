#include <iostream>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

static const char _rodata_anchor_gs[16] = "guiderStart";
extern "C" const char *_get_rodata_anchor_gs() { return _rodata_anchor_gs; }

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

class Ui_GuiderStart {
public:
    void *pad[3];
    QLabel *label; // +0x0c
    void *pad2[2];
    void setupUi(QDialog *GuiderStart);
};

class GuiderStart : public QDialog {
public:
    static GuiderStart *instGuiderStart;
    explicit GuiderStart(QWidget *parent = 0);
    virtual ~GuiderStart();
private:
    Ui_GuiderStart *ui; // +0x14
};

GuiderStart *GuiderStart::instGuiderStart = 0;

// ADDRESS: FIRMWAREEXE 0x0018c7cc
// SYMBOL: _ZN11GuiderStartC2EP7QWidget
GuiderStart::GuiderStart(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_GuiderStart)
{
    qCritical() << "../source/guider/guiderStart.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    instGuiderStart = this;
    ui->label->setStyleSheet("background-image: url(:/res/icon/guider/ad5mpro.png);font:25px;border:0px;color:#FFFFFF;font-weight:bold;background-repeat: no-repeat;background-position: center;");
    ui->label->setVisible(false);
}
