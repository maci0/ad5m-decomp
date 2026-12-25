#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QPoint>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

class SerialObject {
public:
    static SerialObject *getInstance(const QString &name, int port);
};

class Ui_SetFanDialog {
public:
    uint8_t pad[0x20];
    void setupUi(QDialog *dialog);
};

class SetFanDialog : public QDialog {
public:
    Ui_SetFanDialog *ui;    // +0x14
    bool m_b18;             // +0x18
    float m_i1c;            // +0x1c
    SerialObject *m_serial; // +0x20

    SetFanDialog(QWidget *parent = 0);
};

// ADDRESS: FIRMWAREEXE 0x0019a9b0
// SYMBOL: _ZN12SetFanDialogC1EP7QWidget
SetFanDialog::SetFanDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui_SetFanDialog)
{
    qCritical() << "../source/dialog/setFanDialog.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    m_b18 = false;
    m_i1c = 0.0f;
    m_serial = SerialObject::getInstance("", 202);
}
