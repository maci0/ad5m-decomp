#include <stdint.h>

#include <QtCore/QPoint>
#include <QtCore/QString>
#include <QtGui/QAbstractButton>
#include <QtGui/QDialog>
#include <QtGui/QIcon>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

namespace Ui {
class Keyboard {
public:
    QWidget *widget_letter;     // +0x00
    uint8_t pad_04[0x08];
    QPushButton *btnCap;        // +0x0c
    uint8_t pad_10[0x78];
    QWidget *widget_num;        // +0x88
    uint8_t pad_8c[0x40];
    QWidget *widget_special;    // +0xcc
};
}

enum Table_Diaplay_Mode {
    MODE_NUM = 0,
    MODE_CAP = 1,
    MODE_LOWER = 2,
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
};

QString Keyboard::LowerKeyCode[26];
QString Keyboard::CapKeyCode[26];
QString Keyboard::SpecialCode[26];
static QString s_gap;
static QString ICON_PATH;
QString *__attribute__((used)) s_kb_gap_ref() { return &s_gap; }

// ADDRESS: FIRMWAREEXE 0x000e50b4
// SYMBOL: _ZN8Keyboard11displayModeE18Table_Diaplay_Mode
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
