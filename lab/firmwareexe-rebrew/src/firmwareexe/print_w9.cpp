#include <stdint.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QStringList>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_print_w9_rodata_anchor() { return __func__; }

enum APIType {
    API_TYPE_0 = 0
};

enum Icon_Type {
    ICON_TYPE_1 = 1
};

class ConfirmDialog : public QDialog {
    Q_OBJECT
public:
    uint8_t pad14[0x18 - 0x14];
    ConfirmDialog(Icon_Type type, QString msg, QString btnText, QWidget *parent = 0);
};

class RecoveryProgressDialog : public QDialog {
    Q_OBJECT
public:
    uint8_t pad14[0x24 - 0x14];
    RecoveryProgressDialog(QString msg, QWidget *parent = 0);
    void setMax(int max);
    void setValue(int val);
};

extern ConfirmDialog *g_confirmDialog;
extern RecoveryProgressDialog *g_recoveryProgressDialog;

class SerialObject {
public:
    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_TYPE_0, bool b2 = false, bool b3 = false);
};

class Print : public QDialog {
    Q_OBJECT
public:
    QTimer *m_timer14;              // +0x14
    uint8_t pad18[0x20 - 0x18];
    bool m_isPrepError;             // +0x20
    uint8_t pad21[0x24 - 0x21];
    QString m_errMsg;               // +0x24
    uint8_t pad28[0x54 - 0x28];
    QString m_filePath;             // +0x54
    uint8_t pad58[0x60 - 0x58];
    SerialObject *m_serial;         // +0x60
    uint8_t pad64[0xab - 0x64];
    bool m_isCanceled;              // +0xab

    void initWidget();
    void slot_preparationFinished();
    void doOpenRecoveryProgressDialog(int max);
    void startPthreadUncompress();
    void getPrintFileDetailMsg(QString path);
    void homePrintCancel();
};

// ADDRESS: FIRMWAREEXE 0x00131228
// SYMBOL: _ZN5Print28doOpenRecoveryProgressDialogEi
void Print::doOpenRecoveryProgressDialog(int max)
{
    QString msg = tr("Searching the line.") + "\n" + tr("Please wait...");
    if (g_recoveryProgressDialog != 0) {
        return;
    }
    g_recoveryProgressDialog = new RecoveryProgressDialog(msg, 0);
    g_recoveryProgressDialog->setMax(max);
    g_recoveryProgressDialog->setValue(1);
    g_recoveryProgressDialog->setVisible(true);
    QCoreApplication::processEvents();
    if (!m_timer14->isActive()) {
        m_timer14->start(1000);
    }
}

// ADDRESS: FIRMWAREEXE 0x00141fd8
// SYMBOL: _ZN5Print24slot_preparationFinishedEv
void Print::slot_preparationFinished()
{
    if (m_isCanceled) {
        m_serial->sendGcodeCmd("G1 Z200 F2000");
        homePrintCancel();
        return;
    }
    if (m_isPrepError) {
        g_confirmDialog = new ConfirmDialog(ICON_TYPE_1, QString(m_errMsg), ConfirmDialog::tr("Ok"), 0);
        g_confirmDialog->setVisible(true);
        repaint();
        QCoreApplication::processEvents();
        close();
        return;
    }
    QTimer::singleShot(10, this, SLOT(preHeatingPrint()));
}

// UNPROMOTED: Print::initWidget() 0x00146fe8 (430 B) - best 136/456 B at lui=100 iug=25 (NO -DQT_NO_EXCEPTIONS)
void Print::initWidget()
{
    QString suffix = m_filePath.split("/").last().split('.').last();
    QString path;
    if (suffix == "3mf") {
        startPthreadUncompress();
    } else {
        path = m_filePath;
        getPrintFileDetailMsg(path);
    }
}
