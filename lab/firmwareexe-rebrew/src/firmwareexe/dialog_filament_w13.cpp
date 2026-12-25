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

class Ui_Filament {
public:
    void *pad[8];
    void setupUi(QDialog *Filament);
};

class Filament : public QDialog {
public:
    static Filament *instFilament;
    explicit Filament(QWidget *parent = 0);
    virtual ~Filament();
    void initLoadWidget();
private:
    Ui_Filament *ui;
    bool m_flag;
};

Filament *Filament::instFilament = 0;

// ADDRESS: FIRMWAREEXE 0x0008bd90
// SYMBOL: _ZN8FilamentC2EP7QWidget
Filament::Filament(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_Filament)
{
    qCritical() << "../source/UI/filament.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    m_flag = false;
    instFilament = this;
    initLoadWidget();
}
