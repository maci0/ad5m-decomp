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

static const char _rodata_anchor_wt[16] = "unloadFilament";
extern "C" const char *_get_rodata_anchor_wt() { return _rodata_anchor_wt; }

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

class Ui_WaitTempArrive {
public:
    void *pad[3];
    QLabel *label; // +0x0c
    void setupUi(QDialog *WaitTempArrive);
};

class WaitTempArrive : public QDialog {
    Q_OBJECT
public:
    explicit WaitTempArrive(QWidget *parent = 0);
    virtual ~WaitTempArrive();
private:
    Ui_WaitTempArrive *ui;  // +0x14
    SerialObject *m_serial; // +0x18
};

// ADDRESS: FIRMWAREEXE 0x0017fbe8
// SYMBOL: _ZN14WaitTempArriveC2EP7QWidget
WaitTempArrive::WaitTempArrive(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_WaitTempArrive)
{
    qCritical() << "../source/dialog/waitTempArrive.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    m_serial = SerialObject::getInstance("", 202);
    QString msg = tr("Please wait for the temperature to 32 ℃.");
    ui->label->setText(msg);
    QTimer::singleShot(100, this, SLOT(slot_move()));
}

class Ui_UnloadFilament {
public:
    void *pad[20];
    void setupUi(QWidget *UnloadFilament);
};

class UnloadFilament : public QWidget {
public:
    static UnloadFilament *instUnloadFilament;
    explicit UnloadFilament(ExtruderType type, QWidget *parent = 0);
    virtual ~UnloadFilament();
    void initWidget();
private:
    Ui_UnloadFilament *ui;      // +0x14
    QTimer *m_timer;            // +0x18
    SerialObject *m_serial;     // +0x1c
    uint8_t pad_20[0x10];       // +0x20..0x2f
    ExtruderType m_type;        // +0x30
};

UnloadFilament *UnloadFilament::instUnloadFilament = 0;

// ADDRESS: FIRMWAREEXE 0x00120018
// SYMBOL: _ZN14UnloadFilamentC2E12ExtruderTypeP7QWidget
UnloadFilament::UnloadFilament(ExtruderType type, QWidget *parent) :
    QWidget(parent),
    ui(new Ui_UnloadFilament)
{
    qCritical() << "../source/UI/unloadFilament.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    instUnloadFilament = this;
    m_serial = SerialObject::getInstance("", 202);
    m_timer = new QTimer();
    connect(m_timer, SIGNAL(timeout()), this, SLOT(doLoadProgress()));
    m_timer->start();
    m_type = type;
    move(5, 0);
    initWidget();
}
