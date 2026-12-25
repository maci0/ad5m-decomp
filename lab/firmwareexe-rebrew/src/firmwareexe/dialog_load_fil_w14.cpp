#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

#include <iostream>
#include <string>

static const char _rodata_anchor_lf[16] = "loadFilament";
extern "C" const char *_get_rodata_anchor_lf() { return _rodata_anchor_lf; }

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

enum ExtruderType {
    EXTRUDER_LEFT = 0
};

enum SetTempType {
    SET_TEMP_PRINT_SPEED = 5
};

class SerialObject {
public:
    static SerialObject *getInstance(const QString &name, int id);
};

class Ui_SetParameter {
public:
    void *pad[4];
    QLabel *title;  // +0x10
    void *pad2[2];
    QLabel *value;  // +0x1c
    void setupUi(QDialog *SetParameter);
};

class SetParameter : public QDialog {
    Q_OBJECT
public:
    explicit SetParameter(SetTempType type, int val, QWidget *parent = 0);
    virtual ~SetParameter();
private:
    Ui_SetParameter *ui;    // +0x14
    int m_max;              // +0x18
    int m_min;              // +0x1c
    int m_val;              // +0x20
};

// ADDRESS: FIRMWAREEXE 0x0012859c
// SYMBOL: _ZN12SetParameterC2E11SetTempTypeiP7QWidget
SetParameter::SetParameter(SetTempType type, int val, QWidget *parent) :
    QDialog(parent),
    ui(new Ui_SetParameter)
{
    qCritical() << "../source/dialog/setParameter.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    if (type == SET_TEMP_PRINT_SPEED) {
        ui->title->setText(tr("Print speed"));
        m_max = 200;
        m_min = 30;
        if (val == 0) {
            m_val = 100;
        } else {
            m_val = val;
        }
    }
    ui->value->setText(QString().number(m_val));
}

class Ui_LoadFilament {
public:
    void *pad[11];
    void setupUi(QWidget *LoadFilament);
};

class LoadFilament : public QWidget {
public:
    static LoadFilament *instLoadFilament;
    explicit LoadFilament(ExtruderType type, QWidget *parent = 0);
    virtual ~LoadFilament();
    void initWidget();
private:
    Ui_LoadFilament *ui;        // +0x14
    QTimer *m_timer;            // +0x18
    SerialObject *m_serial;     // +0x1c
    uint8_t pad_20[0x10];       // +0x20..0x2f
    ExtruderType m_type;        // +0x30
    uint8_t pad_34[0x08];       // +0x34..0x3b
    int m_targetLen;            // +0x3c
};

LoadFilament *LoadFilament::instLoadFilament = 0;

// ADDRESS: FIRMWAREEXE 0x0011bb68
// SYMBOL: _ZN12LoadFilamentC2E12ExtruderTypeP7QWidget
LoadFilament::LoadFilament(ExtruderType type, QWidget *parent) :
    QWidget(parent),
    ui(new Ui_LoadFilament)
{
    qCritical() << "../source/UI/loadFilament.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    instLoadFilament = this;
    m_serial = SerialObject::getInstance("", 202);
    m_timer = new QTimer();
    connect(m_timer, SIGNAL(timeout()), this, SLOT(doLoadProgress()));
    m_timer->start();
    m_targetLen = 300;
    m_type = type;
    move(5, 0);
    initWidget();
}
