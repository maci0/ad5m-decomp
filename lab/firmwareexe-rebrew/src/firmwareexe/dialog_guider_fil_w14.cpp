#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

#include <iostream>
#include <string>

static const char _rodata_anchor_gf[16] = "guiderFilament";
extern "C" const char *_get_rodata_anchor_gf() { return _rodata_anchor_gf; }

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

class SerialObject {
public:
    static SerialObject *getInstance(const QString &name, int id);
};

class Ui_GuiderFilament {
public:
    void *pad0[2];
    QWidget *w08;       // +0x08
    void *pad1[9];
    QWidget *w30;       // +0x30
    void *pad2[5];
    void setupUi(QDialog *GuiderFilament);
};

class GuiderFilament : public QDialog {
public:
    static GuiderFilament *instGuiderFilament;
    explicit GuiderFilament(QWidget *parent = 0);
    virtual ~GuiderFilament();
    void initWidget();
private:
    Ui_GuiderFilament *ui;      // +0x14
    QTimer *m_timer;            // +0x18
    SerialObject *m_serial;     // +0x1c
    uint8_t pad_20[0x1c];       // +0x20..0x3b
    int m_targetLen;            // +0x3c
};

GuiderFilament *GuiderFilament::instGuiderFilament = 0;

// ADDRESS: FIRMWAREEXE 0x0018e694
// SYMBOL: _ZN14GuiderFilamentC2EP7QWidget
GuiderFilament::GuiderFilament(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_GuiderFilament)
{
    qCritical() << "../source/guider/guiderFilament.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    instGuiderFilament = this;
    m_serial = SerialObject::getInstance("", 202);
    m_timer = new QTimer();
    connect(m_timer, SIGNAL(timeout()), this, SLOT(doLoadProgress()));
    m_timer->start();
    ui->w30->setVisible(false);
    ui->w08->setVisible(true);
    m_targetLen = 300;
    initWidget();
}
