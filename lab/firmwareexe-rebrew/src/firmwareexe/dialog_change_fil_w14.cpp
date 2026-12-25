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

static const char _rodata_anchor_ct[16] = "changeFilament";
extern "C" const char *_get_rodata_anchor_ct() { return _rodata_anchor_ct; }

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

enum ExtruderType {
    EXTRUDER_LEFT = 0
};

class SerialObject {
public:
    static SerialObject *getInstance(const QString &name, int id);
};

class Ui_CustomTemp {
public:
    void *pad[6];
    QLabel *label; // +0x18
    void *pad2[14];
    void setupUi(QDialog *CustomTemp);
};

class CustomTemp : public QDialog {
public:
    explicit CustomTemp(QWidget *parent = 0);
    virtual ~CustomTemp();
private:
    Ui_CustomTemp *ui;  // +0x14
    int m_maxTemp;      // +0x18
    int m_minTemp;      // +0x1c
    int m_curTemp;      // +0x20
};

// ADDRESS: FIRMWAREEXE 0x0017db28
// SYMBOL: _ZN10CustomTempC2EP7QWidget
CustomTemp::CustomTemp(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_CustomTemp)
{
    qCritical() << "../source/dialog/customTemp.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    m_maxTemp = 280;
    m_minTemp = 180;
    m_curTemp = 200;
    ui->label->setText(QString().number(m_curTemp));
}

class Ui_ChangeFilament {
public:
    void *pad[12];
    void setupUi(QWidget *ChangeFilament);
};

class ChangeFilament : public QWidget {
public:
    static ChangeFilament *instChangeFilament;
    explicit ChangeFilament(ExtruderType type, QWidget *parent = 0);
    virtual ~ChangeFilament();
    void initWidget();
private:
    Ui_ChangeFilament *ui;      // +0x14
    QTimer *m_timer;            // +0x18
    SerialObject *m_serial;     // +0x1c
    uint8_t pad_20[0x10];       // +0x20..0x2f
    ExtruderType m_type;        // +0x30
};

ChangeFilament *ChangeFilament::instChangeFilament = 0;

// ADDRESS: FIRMWAREEXE 0x001a6cb4
// SYMBOL: _ZN14ChangeFilamentC2E12ExtruderTypeP7QWidget
ChangeFilament::ChangeFilament(ExtruderType type, QWidget *parent) :
    QWidget(parent),
    ui(new Ui_ChangeFilament)
{
    qCritical() << "../source/UI/changeFilament.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    instChangeFilament = this;
    m_serial = SerialObject::getInstance("", 202);
    m_timer = new QTimer();
    connect(m_timer, SIGNAL(timeout()), this, SLOT(doLoadProgress()));
    m_timer->start();
    m_type = type;
    move(5, 0);
    initWidget();
}
