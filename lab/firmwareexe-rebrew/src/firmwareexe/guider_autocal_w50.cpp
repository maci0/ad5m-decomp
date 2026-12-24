#include <pthread.h>
#include <stdint.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_guider_autocal_w50_rodata_anchor() { return __func__; }

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

enum APIType {
    API_TYPE_0 = 0
};

void *pthreadAutoCalibration(void *arg);

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    static const QMetaObject staticMetaObject;
    void *pad14;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    ConfirmDialog(Icon_Type type, QString text, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type type, QString text);
};

class SerialObject : public QObject {
public:
    bool checkLevelPinStatus();
    QString sendGcodeCmd(QString cmd, bool b1, APIType api, bool b2, bool b3);
    void setCanPoweroff(bool enable);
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
    void *pad28[11];      // +0x28..0x53
};

class GuiderLevelPrint : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    void doAutoCalibration();

private:
    Ui_GuiderLevelPrint *ui;  // +0x14
    SerialObject *m_serial;   // +0x18
    uint8_t pad_1c[0x134];    // +0x1c..+0x14f
    QTimer *m_timer;          // +0x150
    int m_154;                // +0x154
    int m_158;                // +0x158
    bool m_15c;               // +0x15c
    bool m_15d;               // +0x15d
    uint8_t pad_15e[2];       // +0x15e..0x15f
    float m_160;              // +0x160
    bool m_164;               // +0x164
};

// ADDRESS: FIRMWAREEXE 0x0019318c
// SYMBOL: _ZN16GuiderLevelPrint17doAutoCalibrationEv
void GuiderLevelPrint::doAutoCalibration()
{
    QString msg = "";
    if (!m_serial->checkLevelPinStatus()) {
        msg = tr("Level probe can not clear.\nPlease check the level probe.");
        if (!ConfirmDialog::instConfirmDialog) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, msg, ConfirmDialog::tr("Ok"), 0);
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
        }
        ConfirmDialog::instConfirmDialog->setVisible(true);
        repaint();
        QCoreApplication::processEvents();
        m_serial->sendGcodeCmd("G1 Z150 F6000", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
        ui->w00->setVisible(true);
        m_timer->stop();
        ui->w24->setVisible(false);
        m_154 = 0;
        m_164 = false;
        m_serial->setCanPoweroff(true);
        ui->w20->setVisible(false);
        ui->w08->setVisible(true);
        return;
    }

    if (!m_timer->isActive()) {
        m_timer->start(1000);
    }
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, pthreadAutoCalibration, this) != 0) {
        qCritical() << "../source/guider/guiderLevelPrint.cpp" << __func__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}
