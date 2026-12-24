#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLineEdit>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

enum Icon_Type {
    ICON_NONE = 0,
    ICON_WARN = 1,
    ICON_OK = 2
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    explicit ConfirmDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    uint8_t pad[0x18 - sizeof(QDialog)];
};

namespace Ui {
class Keyboard {
public:
    uint8_t pad_00[0x118];
    QLineEdit *lineEdit; // +0x118
};
}

class Keyboard : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    Ui::Keyboard *ui;      // +0x14
    uint8_t pad_18[0x94];  // +0x18 .. +0xab
    QString m_str;         // +0xac
    uint8_t pad_b0[0x0b];  // +0xb0 .. +0xba
    bool m_isNotEmpty;     // +0xbb
    bool m_isLimit;        // +0xbc
    uint8_t pad_bd[0x03];  // +0xbd .. +0xbf
    int m_min;             // +0xc0
    int m_max;             // +0xc4

    void sendData(QString data);
    void on_pushButton_Enter_clicked();
};

// ADDRESS: FIRMWAREEXE 0x000e5a68
// SYMBOL: _ZN8Keyboard27on_pushButton_Enter_clickedEv
void Keyboard::on_pushButton_Enter_clicked() {
    qCritical() << "display is " << ui->lineEdit->text();
    qCritical() << "input is" << m_str;
    QString str;
    str = m_str;
    if (m_isNotEmpty && str.trimmed().isEmpty()) {
        if (ConfirmDialog::instConfirmDialog == 0) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                ICON_WARN,
                tr("Can not is empty."),
                ConfirmDialog::tr("Ok"),
                0);
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, tr("Can not is empty."));
        }
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (m_isLimit) {
        if (str.trimmed().size() < m_min || str.trimmed().size() > m_max) {
            QString msg = tr("The range of characters is: ") + QString().number(m_min) + "~" + QString().number(m_max);
            if (ConfirmDialog::instConfirmDialog != 0) {
                ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, msg);
            } else {
                ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                    ICON_WARN,
                    msg,
                    ConfirmDialog::tr("Ok"),
                    0);
            }
            ConfirmDialog::instConfirmDialog->show();
            return;
        }
    }
    sendData(str);
    close();
}
