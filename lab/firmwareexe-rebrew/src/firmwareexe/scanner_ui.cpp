#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QRect>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QLabel>
#include <QtGui/QPalette>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

#include <pthread.h>
#include <unistd.h>
#include <iostream>
#include <map>
#include <string>

namespace mqtt {
static const std::string VERSION = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
}

struct ScannerInputEvent {
    long tv_sec;
    long tv_usec;
    uint16_t type;
    uint16_t code;
    int32_t value;
};

class Ui_Scanner {
public:
    QWidget *widget;
    QLabel *label;
    QLabel *tip;
    QToolButton *clear;
    QToolButton *ok;
    QToolButton *lineEdit;
    QToolButton *showMACAddress;

    void setupUi(QDialog *Scanner);
    void retranslateUi(QDialog *Scanner) {
        Scanner->setWindowTitle(QString());
        label->setText(QApplication::translate("Scanner", "Serial No", 0, QApplication::UnicodeUTF8));
        tip->setText(QApplication::translate("Scanner", "Successful", 0, QApplication::UnicodeUTF8));
        clear->setText(QApplication::translate("Scanner", "X", 0, QApplication::UnicodeUTF8));
        ok->setText(QApplication::translate("Scanner", "OK", 0, QApplication::UnicodeUTF8));
        lineEdit->setText(QString());
        showMACAddress->setText(QString());
    }
};

namespace Ui {
class Scanner : public Ui_Scanner {};
}

class Scanner : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static Scanner *instScanner;

    Ui::Scanner *ui;
    QString m_text;
    int m_fd;
    ScannerInputEvent m_event;
    std::map<signed char, char> m_keymap;
    pthread_t m_monitorThread;

    ~Scanner();
    void sig_showScanStr(QString str);
    int stop();
    void on_clear_pressed();
    void emitInputEvent(const QString &scanStr);
    void showScanStr(QString scanStr);
    void init_keymap();
};

Scanner *Scanner::instScanner = 0;

// ADDRESS: FIRMWAREEXE 0x00037f84
// SYMBOL: _GLOBAL__sub_I__ZN7Scanner11instScannerE
void _scanner_init_anchor() {}

// ADDRESS: FIRMWAREEXE 0x00185d40
// SYMBOL: _ZN7Scanner4stopEv
int Scanner::stop() {
    qCritical() << "../source/UI/scanner.cpp" << __FUNCTION__;
    if (m_monitorThread != 0) {
        pthread_cancel(m_monitorThread);
        pthread_join(m_monitorThread, NULL);
        m_monitorThread = 0;
        if (m_fd > 0) {
            ::close(m_fd);
            m_fd = -1;
        }
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00185efc
// SYMBOL: _ZN7Scanner16on_clear_pressedEv
void Scanner::on_clear_pressed() {
    qCritical() << "../source/UI/scanner.cpp" << __FUNCTION__;
    ui->lineEdit->setText("");
}

// ADDRESS: FIRMWAREEXE 0x001860d4
// SYMBOL: _ZN7ScannerD2Ev
Scanner::~Scanner() {
    qCritical() << "../source/UI/scanner.cpp" << __FUNCTION__;
    stop();
    instScanner = NULL;
    delete ui;
}

// ADDRESS: FIRMWAREEXE 0x001862c4
// SYMBOL: _ZN7Scanner14emitInputEventERK7QString
void Scanner::emitInputEvent(const QString &scanStr) {
    qCritical() << "../source/UI/scanner.cpp" << __FUNCTION__ << "scanStr=" << scanStr;
    sig_showScanStr(scanStr);
}

// ADDRESS: FIRMWAREEXE 0x00186f4c
// SYMBOL: _ZN7Scanner11init_keymapEv
void Scanner::init_keymap() {
    qCritical() << "../source/UI/scanner.cpp" << __FUNCTION__;
    m_keymap[2] = '1';
    m_keymap[3] = '2';
    m_keymap[4] = '3';
    m_keymap[5] = '4';
    m_keymap[6] = '5';
    m_keymap[7] = '6';
    m_keymap[8] = '7';
    m_keymap[9] = '8';
    m_keymap[10] = '9';
    m_keymap[11] = '0';
    m_keymap[16] = 'Q';
    m_keymap[17] = 'W';
    m_keymap[18] = 'E';
    m_keymap[19] = 'R';
    m_keymap[20] = 'T';
    m_keymap[21] = 'Y';
    m_keymap[22] = 'U';
    m_keymap[23] = 'I';
    m_keymap[24] = 'O';
    m_keymap[25] = 'P';
    m_keymap[30] = 'A';
    m_keymap[31] = 'S';
    m_keymap[32] = 'D';
    m_keymap[33] = 'F';
    m_keymap[34] = 'G';
    m_keymap[35] = 'H';
    m_keymap[36] = 'J';
    m_keymap[37] = 'K';
    m_keymap[38] = 'L';
    m_keymap[44] = 'Z';
    m_keymap[45] = 'X';
    m_keymap[46] = 'C';
    m_keymap[47] = 'V';
    m_keymap[48] = 'B';
    m_keymap[49] = 'N';
    m_keymap[50] = 'M';
}
