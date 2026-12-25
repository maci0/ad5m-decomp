#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

static QString ICON_PATH;

#include <iostream>
#include <string>
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

class SerialObject : public QObject {
public:
    static SerialObject *getInstance(const QString &name, int id);
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    void setPrinterStatus(bool a, bool b);
};

struct BedPt {
    float a;
    float b;
    float c;
};

class Ui_GuiderLevelPrint {
public:
    QWidget *w00;         // +0x00
    void *pad04;          // +0x04
    QWidget *w08;         // +0x08
    void *pad0c[4];       // +0x0c..0x1b
    QWidget *w1c;         // +0x1c
    QWidget *w20;         // +0x20
    QWidget *w24;         // +0x24
    QLabel *l28;          // +0x28
    void *pad2c[10];      // +0x2c..0x53 (total 0x54 = 84)

    void setupUi(QDialog *parent);
};

class GuiderLevelPrint : public QDialog {
public:
    static GuiderLevelPrint *instGuiderLevelPrint;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    explicit GuiderLevelPrint(QWidget *parent = 0);
    virtual ~GuiderLevelPrint();

private:
    Ui_GuiderLevelPrint *ui;  // +0x14
    SerialObject *m_serial;   // +0x18
    BedPt m_pts[25];          // +0x1c..+0x147
    int m_148;                // +0x148
    int m_14c;                // +0x14c
    QTimer *m_timer;          // +0x150
    int m_154;                // +0x154
    int m_158;                // +0x158
    bool m_15c;               // +0x15c
    bool m_15d;               // +0x15d
    uint8_t pad_15e[2];       // +0x15e..0x15f
    float m_160;              // +0x160
    bool m_164;               // +0x164
};

GuiderLevelPrint *GuiderLevelPrint::instGuiderLevelPrint = 0;

// ADDRESS: FIRMWAREEXE 0x00193afc
// SYMBOL: _ZN16GuiderLevelPrintC2EP7QWidget
GuiderLevelPrint::GuiderLevelPrint(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_GuiderLevelPrint)
{
    qCritical() << "../source/guider/guiderLevelPrint.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    instGuiderLevelPrint = this;
    m_serial = SerialObject::getInstance("", 202);
    m_148 = 0;
    m_14c = 0;
    for (int i = 0; i < 25; ++i) {
        m_pts[i].a = 0;
        m_pts[i].b = 0;
        m_pts[i].c = 0;
    }
    connect(m_serial, SIGNAL(bedMeshInfo(QString)), this, SLOT(showBedMeshInfo(QString)));
    connect(this, SIGNAL(sig_doAutoCalibrationMesh(QString)), this, SLOT(slot_doAutoCalibrationMesh(QString)));
    connect(this, SIGNAL(sig_recommendX()), this, SLOT(doRecommendX()));
    connect(this, SIGNAL(sig_recommendY()), this, SLOT(doRecommendY()));
    connect(this, SIGNAL(sig_shapeComplete()), this, SLOT(completeTestShaper()));
    connect(this, SIGNAL(sig_saveCfg()), this, SLOT(doSaveCfg()));
    ui->w00->setVisible(false);
    ui->w1c->setVisible(false);
    ui->w20->setVisible(true);
    ui->w08->setVisible(false);
    m_164 = false;
    m_160 = 0;
    m_15c = false;
    m_15d = false;
    ui->w24->setVisible(false);
    m_154 = 540;
    m_158 = 0;
    m_timer = new QTimer();
    m_timer->start();
    connect(m_timer, SIGNAL(timeout()), this, SLOT(doRemainTime()));
    ui->l28->setText(tr("The printer is under self-detecting and it may take several minutes"));
    MainWindow::instMainWindow->setPrinterStatus(true, true);
    QTimer::singleShot(20, this, SLOT(doStartLeveling()));
}
