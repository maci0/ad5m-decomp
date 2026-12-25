#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

enum SetTempType {
    SET_TEMP_NONE = 0,
    SET_TEMP_EXTRUDER_1 = 1,
    SET_TEMP_EXTRUDER_2 = 2,
    SET_TEMP_BED = 3,
    SET_TEMP_CHAMBER = 4
};

class Ui_SetTempDialog {
public:
    void *pad0[4];    // +0x00..0x0f
    QLabel *l10;      // +0x10
    void *pad14[2];   // +0x14..0x1b
    QLabel *l1c;      // +0x1c
    QWidget *w20;     // +0x20
    void *pad24[13];  // +0x24..0x57 (total 0x58 = 88)

    void setupUi(QDialog *parent);
};

class SetTempDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    SetTempDialog(SetTempType type, int temp, QWidget *parent = 0);
    virtual ~SetTempDialog();

private:
    Ui_SetTempDialog *ui;  // +0x14
    int m_maxTemp;         // +0x18
    int m_minTemp;         // +0x1c
    int m_temp;            // +0x20
};

// ADDRESS: FIRMWAREEXE 0x001178f8
// SYMBOL: _ZN13SetTempDialogC2E11SetTempTypeiP7QWidget
SetTempDialog::SetTempDialog(SetTempType type, int temp, QWidget *parent) :
    QDialog(parent),
    ui(new Ui_SetTempDialog)
{
    qCritical() << "../source/dialog/setTempDialog.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);

    if (type == SET_TEMP_EXTRUDER_1) {
        ui->l10->setText(tr("Extruder temperature"));
        m_maxTemp = 280;
        m_minTemp = 100;
        if (temp == 0) {
            m_temp = 200;
        } else {
            m_temp = temp;
        }
    } else if (type == SET_TEMP_EXTRUDER_2) {
        ui->l10->setText(tr("Extruder temperature"));
        m_maxTemp = 280;
        m_minTemp = 100;
        if (temp == 0) {
            m_temp = 200;
        } else {
            m_temp = temp;
        }
    } else if (type == SET_TEMP_BED) {
        ui->l10->setText(tr("Bed temperature"));
        m_maxTemp = 110;
        m_minTemp = 0;
        if (temp == 0) {
            m_temp = 50;
        } else {
            m_temp = temp;
        }
    } else if (type == SET_TEMP_CHAMBER) {
        ui->l10->setText(tr("Chamber temperature"));
        m_maxTemp = 100;
        m_minTemp = 0;
        if (temp == 0) {
            m_temp = 50;
        } else {
            m_temp = temp;
        }
    }

    ui->l1c->setText(QString().number(m_temp));
    ui->w20->setVisible(false);
}
