#include <stddef.h>
#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QEvent>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static QString ICON_PATH;

static const char *__attribute__((used)) s_network_static_w14_rodata_anchor() { return __func__; }

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    explicit WaitMovieDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
private:
    uint8_t pad[0x28 - sizeof(QDialog)];
};

class Keyboard : public QDialog {
public:
    static Keyboard *instKeyboard;
    Keyboard(bool isNum, QString title, QString text, bool isPwd, bool isEmail,
             int maxLen, int type, QString placeholder, QWidget *parent = 0);
private:
    uint8_t pad[0xc8 - sizeof(QDialog)];
};

class Ui_NetworkStatic {
public:
    QWidget *network_static_widget; // +0x00
    QLabel *labelIp;                // +0x04
    QLabel *labelDns;               // +0x08
    QLabel *editIp;                 // +0x0c
    QLabel *editDns;                // +0x10
    QLabel *labelNetmask;           // +0x14
    QLabel *editGateway;            // +0x18
    QLabel *editNetmask;            // +0x1c
    QLabel *labelGateway;           // +0x20
    QWidget *help;                  // +0x24
    QToolButton *switchStatic;      // +0x28
};

class NetworkStatic : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    Ui_NetworkStatic *ui;   // +0x14
    bool m_isStatic;        // +0x18
    uint8_t pad_19[3];
    int m_editIndex;        // +0x1c

    bool eventFilter(QObject *obj, QEvent *event);
    void closeStaticSetting();
};

// UNPROMOTED: 0x1122e8 size 890
// UNPROMOTED_SYMBOL: _ZN13NetworkStatic11eventFilterEP7QObjectP6QEvent
bool NetworkStatic::eventFilter(QObject *obj, QEvent *event)
{
    if (!m_isStatic) {
        return false;
    }
    QString title("");
    QString text("");
    if (obj == ui->editIp) {
        if (event->type() != QEvent::MouseButtonPress) {
            return false;
        }
        m_editIndex = 6;
        text = ui->labelIp->text();
        title = ui->editIp->text();
    } else if (obj == ui->editGateway) {
        if (event->type() != QEvent::MouseButtonPress) {
            return false;
        }
        m_editIndex = 7;
        text = ui->labelGateway->text();
        title = ui->editGateway->text();
    } else if (obj == ui->editNetmask) {
        if (event->type() != QEvent::MouseButtonPress) {
            return false;
        }
        m_editIndex = 9;
        text = ui->labelNetmask->text();
        title = ui->editNetmask->text();
    } else if (obj == ui->editDns) {
        if (event->type() != QEvent::MouseButtonPress) {
            return false;
        }
        m_editIndex = 8;
        text = ui->labelDns->text();
        title = ui->editDns->text();
    } else {
        return false;
    }

    if (Keyboard::instKeyboard == nullptr) {
        Keyboard::instKeyboard = new Keyboard(m_editIndex != 8, title, text, false, false, 30, 0, QString(""), nullptr);
        connect(Keyboard::instKeyboard, SIGNAL(sendData(QString)), this, SLOT(receiveData(QString)));
        Keyboard::instKeyboard->setVisible(true);
    }
    return true;
}

// ADDRESS: FIRMWAREEXE 0x00112918
// SYMBOL: _ZN13NetworkStatic18closeStaticSettingEv
void NetworkStatic::closeStaticSetting()
{
    qDebug() << "../source/UI/networkStatic.cpp" << __FUNCTION__;
    ui->switchStatic->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    if (WaitMovieDialog::instWaitMovieDialog == nullptr) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(staticMetaObject.tr("Please wait...", 0));
    } else {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(staticMetaObject.tr("Please wait...", 0));
    }
    WaitMovieDialog::instWaitMovieDialog->setVisible(true);
    repaint();
    QApplication::processEvents();
    QTimer::singleShot(100, this, SLOT(doCloseStaticSetting()));
}
