#include <stdint.h>
#include <string>
#include <unistd.h>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QPoint>
#include <QtCore/QString>
#include <QtGui/QAbstractButton>
#include <QtGui/QDialog>
#include <QtGui/QIcon>
#include <QtGui/QLineEdit>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

class Config {
public:
    void setPrinterSerialNumber(const std::string &sn);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

namespace Ui {
class Scanner {
public:
    char pad[0x14];
    QPushButton *lineEdit; // +0x14
};

class Keyboard {
public:
    QWidget *widget_letter;  // +0x00
    char pad0[0x08];
    QPushButton *btnCap;     // +0x0c
    char pad1[0x78];
    QWidget *widget_num;     // +0x88
    char pad2[0x40];
    QWidget *widget_special; // +0xcc
    char pad3[0x48];
    QLineEdit *lineEdit;     // +0x118
};
}

class Scanner : public QDialog {
public:
    Ui::Scanner *ui;   // +0x14
    int pad0;          // +0x18
    int m_fd;          // +0x1c

    void on_ok_pressed();
    void showScanStr(QString str);
};

enum Table_Diaplay_Mode {
    MODE_LOWER = 0,
    MODE_CAP = 1,
    MODE_NUM = 2,
    MODE_SPECIAL = 3
};

class Keyboard : public QDialog {
public:
    static QString LowerKeyCode[26];
    static QString CapKeyCode[26];
    static QString SpecialCode[26];

    Ui::Keyboard *ui;           // +0x14
    int pad0;                   // +0x18
    int m_flag;                 // +0x1c
    QPushButton *m_letters[26]; // +0x20 .. +0x87
    QPushButton *m_specials[9]; // +0x88 .. +0xab
    QString m_str;              // +0xac
    char pad2[0x09];            // +0xb0 .. +0xb8
    bool m_isPassword;          // +0xb9

    void displayMode(Table_Diaplay_Mode mode);
    void get_key_letter(QString letter);
};

QString Keyboard::LowerKeyCode[26];
QString Keyboard::CapKeyCode[26];
QString Keyboard::SpecialCode[26];
static QString s_kb_gap;
static QString ICON_PATH;

// UNPROMOTED: FIRMWAREEXE 0x001867e8
// UNPROMOTED_SYMBOL: _ZN7Scanner13on_ok_pressedEv
void Scanner::on_ok_pressed() {
    qCritical() << "../source/UI/scanner.cpp" << __FUNCTION__;
    Config *cfg = getConfigFile()->configFile();
    cfg->setPrinterSerialNumber(ui->lineEdit->text().toAscii().constData());
    sync();
    if (m_fd > 0) {
        ::close(m_fd);
        m_fd = -1;
    }
    accept();
    close();
}

// UNPROMOTED: FIRMWAREEXE 0x00186514
// UNPROMOTED_SYMBOL: _ZN7Scanner11showScanStrE7QString
void Scanner::showScanStr(QString scanStr) {
    qCritical() << "../source/UI/scanner.cpp" << __FUNCTION__ << "scanStr=" << scanStr;
    if (scanStr == "") {
        return;
    }
    ui->lineEdit->setText("");
    ui->lineEdit->setText(scanStr);
}

// UNPROMOTED: FIRMWAREEXE 0x000e50b4
// UNPROMOTED_SYMBOL: _ZN8Keyboard11displayModeE18Table_Diaplay_Mode
void Keyboard::displayMode(Table_Diaplay_Mode mode) {
    switch (mode) {
    case MODE_CAP:
        ui->widget_letter->move(QPoint(0, 260));
        ui->widget_num->setVisible(false);
        ui->widget_letter->setVisible(true);
        ui->widget_special->setVisible(false);
        for (int i = 0; i < 26; ++i) {
            m_letters[i]->setText(CapKeyCode[i]);
        }
        ui->btnCap->setIcon(QIcon(ICON_PATH + "keyboard/Cap_h.png"));
        break;
    default:
        break;
    case MODE_SPECIAL:
        ui->widget_special->move(QPoint(0, 260));
        ui->widget_num->setVisible(false);
        ui->widget_letter->setVisible(false);
        ui->widget_special->setVisible(true);
        m_flag = 0;
        for (int i = 0; i < 9; ++i) {
            m_specials[i]->setText(SpecialCode[i]);
        }
        break;
    case MODE_LOWER:
        ui->widget_letter->move(QPoint(0, 260));
        ui->widget_num->setVisible(false);
        ui->widget_letter->setVisible(true);
        ui->widget_special->setVisible(false);
        for (int i = 0; i < 26; ++i) {
            m_letters[i]->setText(LowerKeyCode[i]);
        }
        ui->btnCap->setIcon(QIcon(ICON_PATH + "keyboard/Cap.png"));
        break;
    case MODE_NUM:
        ui->widget_num->move(QPoint(0, 260));
        ui->widget_num->setVisible(true);
        ui->widget_letter->setVisible(false);
        ui->widget_special->setVisible(false);
        break;
    }
}

// ADDRESS: FIRMWAREEXE 0x000e6320
// SYMBOL: _ZN8Keyboard14get_key_letterE7QString
void Keyboard::get_key_letter(QString letter) {
    qDebug() << "../source/UI/keyboard.cpp" << __FUNCTION__ << "letter: " << letter;
    int pos = ui->lineEdit->cursorPosition();
    for (int i = 0; i < letter.length(); ++i) {
        m_str.insert(pos + i, letter.at(i));
    }
    if (m_isPassword) {
        QString stars;
        stars.fill('*', pos);
        ui->lineEdit->setText(stars + letter);
    } else {
        ui->lineEdit->setText(m_str);
    }
    ui->lineEdit->setCursorPosition(pos + letter.length());
}
