#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

#include <iostream>
#include <string>

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

class Ui_GuiderPrintState {
public:
    QWidget *f00;
    void *pad[3];
    QWidget *f10;
    void *pad2[4];
    void setupUi(QDialog *GuiderPrintState);
};

class GuiderPrintState : public QDialog {
public:
    static GuiderPrintState *instGuiderPrintState;
    explicit GuiderPrintState(QWidget *parent = 0, bool flag = false);
    virtual ~GuiderPrintState();
private:
    Ui_GuiderPrintState *ui;
};

GuiderPrintState *GuiderPrintState::instGuiderPrintState = 0;

// ADDRESS: FIRMWAREEXE 0x00197570
// SYMBOL: _ZN16GuiderPrintStateC2EP7QWidgetb
GuiderPrintState::GuiderPrintState(QWidget *parent, bool flag) :
    QDialog(parent),
    ui(new Ui_GuiderPrintState)
{
    qCritical() << "../source/guider/guiderPrintState.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    instGuiderPrintState = this;
    if (flag) {
        ui->f00->setVisible(true);
        ui->f10->setVisible(false);
    } else {
        ui->f00->setVisible(false);
        ui->f10->setVisible(true);
    }
}
