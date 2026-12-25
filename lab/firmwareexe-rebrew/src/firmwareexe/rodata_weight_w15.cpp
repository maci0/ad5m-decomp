#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

static const char _rodata_anchor_wa[16] = "weightAdjust";
extern "C" const char *_get_rodata_anchor_wa() { return _rodata_anchor_wa; }

class SerialObject {
public:
    static SerialObject *getInstance(const QString &port, int baud);
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    char _pad[40 - sizeof(QDialog)];
    WaitMovieDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
};

class Ui_WeightAdjust {
public:
    void *pad[10];
    void setupUi(QDialog *WeightAdjust);
};

class WeightAdjust : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    explicit WeightAdjust(QWidget *parent = 0);
    virtual ~WeightAdjust();
private:
    Ui_WeightAdjust *ui;    // +0x14
    SerialObject *m_serial; // +0x18
    float m_zPosition;      // +0x1c
    QTimer *m_timer;        // +0x20
};

// ADDRESS: FIRMWAREEXE 0x0018a798
// SYMBOL: _ZN12WeightAdjustC2EP7QWidget
WeightAdjust::WeightAdjust(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_WeightAdjust)
{
    qCritical() << "../source/dialog/weightAdjust.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    m_serial = SerialObject::getInstance("", 202);
    m_zPosition = 0.0f;
    QString msg = tr("Please wait...");
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(msg);
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(msg, 0);
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    QTimer::singleShot(50, this, SLOT(goMove()));
    m_timer = new QTimer();
    m_timer->setInterval(1000);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(getWeightValue()));
}
