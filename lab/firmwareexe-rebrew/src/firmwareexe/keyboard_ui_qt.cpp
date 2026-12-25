#include <QtCore/QDebug>
#include <stdint.h>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QFrame>
#include <QtGui/QGridLayout>
#include <QtGui/QGroupBox>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QLineEdit>
#include <QtGui/QPalette>
#include <QtGui/QProgressBar>
#include <QtGui/QPushButton>
#include <QtGui/QSizePolicy>
#include <QtGui/QTabWidget>
#include <QtGui/QTextEdit>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

class Ui_Keyboard {
public:
    QWidget *widgetLetter; // +0x0
    QToolButton *toolButton_m; // +0x4
    QToolButton *toolButton_n; // +0x8
    QToolButton *toolButton_cap; // +0xc
    QToolButton *toolButton_b; // +0x10
    QToolButton *toolButton_q; // +0x14
    QToolButton *toolButton_r; // +0x18
    QToolButton *toolButton_z; // +0x1c
    QToolButton *toolButton_o; // +0x20
    QToolButton *toolButton_p; // +0x24
    QToolButton *toolButton_v; // +0x28
    QToolButton *toolButton_h; // +0x2c
    QToolButton *toolButton_t; // +0x30
    QToolButton *toolButton_w; // +0x34
    QToolButton *toolButton_c; // +0x38
    QToolButton *toolButton_l; // +0x3c
    QToolButton *toolButton_space; // +0x40
    QToolButton *toolButton_i; // +0x44
    QToolButton *toolButton_del; // +0x48
    QToolButton *toolButton_d; // +0x4c
    QToolButton *toolButton_g; // +0x50
    QToolButton *toolButton_y; // +0x54
    QToolButton *toolButton_a; // +0x58
    QToolButton *toolButton_j; // +0x5c
    QToolButton *toolButton_x; // +0x60
    QToolButton *toolButton_f; // +0x64
    QToolButton *toolButton_u; // +0x68
    QToolButton *toolButton_e; // +0x6c
    QToolButton *toolButton_s; // +0x70
    QToolButton *toolButton_k; // +0x74
    QToolButton *digital; // +0x78
    QToolButton *sign; // +0x7c
    QToolButton *back; // +0x80
    QToolButton *point; // +0x84
    QWidget *widgetNumber; // +0x88
    QToolButton *toolButton_1; // +0x8c
    QToolButton *toolButton_2; // +0x90
    QToolButton *toolButton_3; // +0x94
    QToolButton *toolButton_6; // +0x98
    QToolButton *toolButton_4; // +0x9c
    QToolButton *toolButton_5; // +0xa0
    QToolButton *toolButton_9; // +0xa4
    QToolButton *toolButton_7; // +0xa8
    QToolButton *toolButton_8; // +0xac
    QToolButton *toolButton_0; // +0xb0
    QToolButton *letter; // +0xb4
    QToolButton *toolButton_del_number; // +0xb8
    QToolButton *pointNumber; // +0xbc
    QToolButton *spaceNumber; // +0xc0
    QToolButton *backNumber; // +0xc4
    QToolButton *singNumber; // +0xc8
    QWidget *widgetSpecial; // +0xcc
    QToolButton *special1; // +0xd0
    QToolButton *special2; // +0xd4
    QToolButton *special3; // +0xd8
    QToolButton *special6; // +0xdc
    QToolButton *special4; // +0xe0
    QToolButton *special5; // +0xe4
    QToolButton *special9; // +0xe8
    QToolButton *special7; // +0xec
    QToolButton *special8; // +0xf0
    QToolButton *special_letter; // +0xf4
    QToolButton *specialDel; // +0xf8
    QToolButton *specialUp; // +0xfc
    QToolButton *specialDown; // +0x100
    QToolButton *backSpecial; // +0x104
    QToolButton *special_digital; // +0x108
    QToolButton *specialSpace; // +0x10c
    QWidget *widget; // +0x110
    QToolButton *hidePasswd; // +0x114
    QLineEdit *pinyin; // +0x118
    QToolButton *back2; // +0x11c
    QToolButton *pushButton_Enter; // +0x120
    QLabel *tip; // +0x124

    void setupUi(QDialog *Keyboard);
    void retranslateUi(QDialog *Keyboard);
};


namespace Ui {
    class Keyboard : public Ui_Keyboard {};
}

class Keyboard : public QDialog {
public:
    static QString LowerKeyCode[26];
    static QString CapKeyCode[26];
    static QString SpecialCode[27];
    static Keyboard *instKeyboard;
    ~Keyboard();
private:
    Ui::Keyboard *ui;        // +0x14
    uint8_t pad18[0xac - 0x18];
    QString m_text;          // +0xac
    QString m_initText;      // +0xb0
    uint8_t padb4[0xc8 - 0xb4];
};

static const QString ICON_PATH = ":/res/icon/";
QString Keyboard::LowerKeyCode[26] = { "q", "w", "e", "r", "t", "y", "u", "i", "o", "p", "a", "s", "d", "f", "g", "h", "j", "k", "l", "z", "x", "c", "v", "b", "n", "m" };
QString Keyboard::CapKeyCode[26] = { "Q", "W", "E", "R", "T", "Y", "U", "I", "O", "P", "A", "S", "D", "F", "G", "H", "J", "K", "L", "Z", "X", "C", "V", "B", "N", "M" };
QString Keyboard::SpecialCode[27] = { "&&", "@", "~", ",", ":", "*", "!", "-", "#", "?", "/", "%", "(", ")", "$", ";", "^", "=", "+", "_", "{", "}", "[", "]", "'", "<", ">" };
Keyboard *Keyboard::instKeyboard = 0;

// ADDRESS: FIRMWAREEXE 0x000365fc
// SYMBOL: _GLOBAL__sub_I__ZN8Keyboard12LowerKeyCodeE
void _keyboard_init_anchor() {}


// ADDRESS: FIRMWAREEXE 0x000e5858
// SYMBOL: _ZN8KeyboardD2Ev
Keyboard::~Keyboard() {
    qCritical() << "../source/UI/keyboard.cpp" << "~Keyboard";
    if (instKeyboard != 0) {
        instKeyboard = 0;
        delete ui;
    }
}

// ADDRESS: FIRMWAREEXE 0x000e7364
// SYMBOL: _ZN11Ui_Keyboard13retranslateUiEP7QDialog
void Ui_Keyboard::retranslateUi(QDialog *Keyboard) {
    Keyboard->setWindowTitle(QApplication::translate("Keyboard", "Dialog", 0, QApplication::UnicodeUTF8));
    toolButton_m->setText(QApplication::translate("Keyboard", "m", 0, QApplication::UnicodeUTF8));
    toolButton_n->setText(QApplication::translate("Keyboard", "n", 0, QApplication::UnicodeUTF8));
    toolButton_cap->setText(QString());
    toolButton_b->setText(QApplication::translate("Keyboard", "b", 0, QApplication::UnicodeUTF8));
    toolButton_q->setText(QApplication::translate("Keyboard", "q", 0, QApplication::UnicodeUTF8));
    toolButton_r->setText(QApplication::translate("Keyboard", "r", 0, QApplication::UnicodeUTF8));
    toolButton_z->setText(QApplication::translate("Keyboard", "z", 0, QApplication::UnicodeUTF8));
    toolButton_o->setText(QApplication::translate("Keyboard", "o", 0, QApplication::UnicodeUTF8));
    toolButton_p->setText(QApplication::translate("Keyboard", "p", 0, QApplication::UnicodeUTF8));
    toolButton_v->setText(QApplication::translate("Keyboard", "v", 0, QApplication::UnicodeUTF8));
    toolButton_h->setText(QApplication::translate("Keyboard", "h", 0, QApplication::UnicodeUTF8));
    toolButton_t->setText(QApplication::translate("Keyboard", "t", 0, QApplication::UnicodeUTF8));
    toolButton_w->setText(QApplication::translate("Keyboard", "w", 0, QApplication::UnicodeUTF8));
    toolButton_c->setText(QApplication::translate("Keyboard", "c", 0, QApplication::UnicodeUTF8));
    toolButton_l->setText(QApplication::translate("Keyboard", "l", 0, QApplication::UnicodeUTF8));
    toolButton_space->setText(QString());
    toolButton_i->setText(QApplication::translate("Keyboard", "i", 0, QApplication::UnicodeUTF8));
    toolButton_del->setText(QString());
    toolButton_d->setText(QApplication::translate("Keyboard", "d", 0, QApplication::UnicodeUTF8));
    toolButton_g->setText(QApplication::translate("Keyboard", "g", 0, QApplication::UnicodeUTF8));
    toolButton_y->setText(QApplication::translate("Keyboard", "y", 0, QApplication::UnicodeUTF8));
    toolButton_a->setText(QApplication::translate("Keyboard", "a", 0, QApplication::UnicodeUTF8));
    toolButton_j->setText(QApplication::translate("Keyboard", "j", 0, QApplication::UnicodeUTF8));
    toolButton_x->setText(QApplication::translate("Keyboard", "s", 0, QApplication::UnicodeUTF8));
    toolButton_f->setText(QApplication::translate("Keyboard", "f", 0, QApplication::UnicodeUTF8));
    toolButton_u->setText(QApplication::translate("Keyboard", "u", 0, QApplication::UnicodeUTF8));
    toolButton_e->setText(QApplication::translate("Keyboard", "e", 0, QApplication::UnicodeUTF8));
    toolButton_s->setText(QApplication::translate("Keyboard", "s", 0, QApplication::UnicodeUTF8));
    toolButton_k->setText(QApplication::translate("Keyboard", "k", 0, QApplication::UnicodeUTF8));
    digital->setText(QApplication::translate("Keyboard", "123", 0, QApplication::UnicodeUTF8));
    sign->setText(QApplication::translate("Keyboard", "%#*", 0, QApplication::UnicodeUTF8));
    back->setText(QString());
    point->setText(QApplication::translate("Keyboard", ".", 0, QApplication::UnicodeUTF8));
    toolButton_1->setText(QApplication::translate("Keyboard", "1", 0, QApplication::UnicodeUTF8));
    toolButton_2->setText(QApplication::translate("Keyboard", "2", 0, QApplication::UnicodeUTF8));
    toolButton_3->setText(QApplication::translate("Keyboard", "3", 0, QApplication::UnicodeUTF8));
    toolButton_6->setText(QApplication::translate("Keyboard", "6", 0, QApplication::UnicodeUTF8));
    toolButton_4->setText(QApplication::translate("Keyboard", "4", 0, QApplication::UnicodeUTF8));
    toolButton_5->setText(QApplication::translate("Keyboard", "5", 0, QApplication::UnicodeUTF8));
    toolButton_9->setText(QApplication::translate("Keyboard", "9", 0, QApplication::UnicodeUTF8));
    toolButton_7->setText(QApplication::translate("Keyboard", "7", 0, QApplication::UnicodeUTF8));
    toolButton_8->setText(QApplication::translate("Keyboard", "8", 0, QApplication::UnicodeUTF8));
    toolButton_0->setText(QApplication::translate("Keyboard", "0", 0, QApplication::UnicodeUTF8));
    letter->setText(QApplication::translate("Keyboard", "ABC", 0, QApplication::UnicodeUTF8));
    toolButton_del_number->setText(QString());
    pointNumber->setText(QApplication::translate("Keyboard", ".", 0, QApplication::UnicodeUTF8));
    spaceNumber->setText(QString());
    backNumber->setText(QString());
    singNumber->setText(QApplication::translate("Keyboard", "%#*", 0, QApplication::UnicodeUTF8));
    special1->setText(QString());
    special2->setText(QString());
    special3->setText(QString());
    special6->setText(QString());
    special4->setText(QString());
    special5->setText(QString());
    special9->setText(QString());
    special7->setText(QString());
    special8->setText(QString());
    special_letter->setText(QApplication::translate("Keyboard", "ABC", 0, QApplication::UnicodeUTF8));
    specialDel->setText(QString());
    specialUp->setText(QApplication::translate("Keyboard", ".", 0, QApplication::UnicodeUTF8));
    specialDown->setText(QString());
    backSpecial->setText(QString());
    special_digital->setText(QApplication::translate("Keyboard", "123", 0, QApplication::UnicodeUTF8));
    specialSpace->setText(QString());
    hidePasswd->setText(QApplication::translate("Keyboard", "hide", 0, QApplication::UnicodeUTF8));
    back2->setText(QApplication::translate("Keyboard", "Cancel", 0, QApplication::UnicodeUTF8));
    pushButton_Enter->setText(QApplication::translate("Keyboard", "Ok", 0, QApplication::UnicodeUTF8));
    tip->setText(QApplication::translate("Keyboard", "tip", 0, QApplication::UnicodeUTF8));
}

// ADDRESS: FIRMWAREEXE 0x000e859c
// SYMBOL: _ZN11Ui_Keyboard7setupUiEP7QDialog
void Ui_Keyboard::setupUi(QDialog *Keyboard) {
    if (Keyboard->objectName().isEmpty())
        Keyboard->setObjectName(QString::fromUtf8("Keyboard"));
    Keyboard->resize(800, 920);
    Keyboard->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,10);"));
    widgetLetter = new QWidget(Keyboard);
    widgetLetter->setObjectName(QString::fromUtf8("widgetLetter"));
    widgetLetter->setGeometry(QRect(0, 260, 800, 220));
    widgetLetter->setStyleSheet(QString::fromUtf8("background-color: #303030;"));
    toolButton_m = new QToolButton(widgetLetter);
    toolButton_m->setObjectName(QString::fromUtf8("toolButton_m"));
    toolButton_m->setGeometry(QRect(209, 60, 72, 44));
    toolButton_m->setMinimumSize(QSize(0, 0));
    toolButton_m->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_n = new QToolButton(widgetLetter);
    toolButton_n->setObjectName(QString::fromUtf8("toolButton_n"));
    toolButton_n->setGeometry(QRect(284, 60, 72, 44));
    toolButton_n->setMinimumSize(QSize(0, 0));
    toolButton_n->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_cap = new QToolButton(widgetLetter);
    toolButton_cap->setObjectName(QString::fromUtf8("toolButton_cap"));
    toolButton_cap->setGeometry(QRect(28, 110, 104, 44));
    toolButton_cap->setMinimumSize(QSize(84, 44));
    toolButton_cap->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/keyboard/Cap.png"), QSize(), QIcon::Normal, QIcon::Off);
    toolButton_cap->setIcon(icon);
    toolButton_cap->setIconSize(QSize(64, 64));
    toolButton_b = new QToolButton(widgetLetter);
    toolButton_b->setObjectName(QString::fromUtf8("toolButton_b"));
    toolButton_b->setGeometry(QRect(102, 11, 72, 44));
    toolButton_b->setMinimumSize(QSize(0, 0));
    toolButton_b->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_q = new QToolButton(widgetLetter);
    toolButton_q->setObjectName(QString::fromUtf8("toolButton_q"));
    toolButton_q->setGeometry(QRect(508, 60, 72, 44));
    toolButton_q->setMinimumSize(QSize(0, 0));
    toolButton_q->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_r = new QToolButton(widgetLetter);
    toolButton_r->setObjectName(QString::fromUtf8("toolButton_r"));
    toolButton_r->setGeometry(QRect(583, 60, 72, 44));
    toolButton_r->setMinimumSize(QSize(0, 0));
    toolButton_r->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_z = new QToolButton(widgetLetter);
    toolButton_z->setObjectName(QString::fromUtf8("toolButton_z"));
    toolButton_z->setGeometry(QRect(583, 110, 72, 44));
    toolButton_z->setMinimumSize(QSize(0, 44));
    toolButton_z->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_o = new QToolButton(widgetLetter);
    toolButton_o->setObjectName(QString::fromUtf8("toolButton_o"));
    toolButton_o->setGeometry(QRect(358, 60, 72, 44));
    toolButton_o->setMinimumSize(QSize(0, 0));
    toolButton_o->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_p = new QToolButton(widgetLetter);
    toolButton_p->setObjectName(QString::fromUtf8("toolButton_p"));
    toolButton_p->setGeometry(QRect(433, 60, 72, 44));
    toolButton_p->setMinimumSize(QSize(0, 0));
    toolButton_p->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_v = new QToolButton(widgetLetter);
    toolButton_v->setObjectName(QString::fromUtf8("toolButton_v"));
    toolButton_v->setGeometry(QRect(284, 110, 72, 44));
    toolButton_v->setMinimumSize(QSize(0, 0));
    toolButton_v->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_h = new QToolButton(widgetLetter);
    toolButton_h->setObjectName(QString::fromUtf8("toolButton_h"));
    toolButton_h->setGeometry(QRect(552, 11, 72, 44));
    toolButton_h->setMinimumSize(QSize(0, 0));
    toolButton_h->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_t = new QToolButton(widgetLetter);
    toolButton_t->setObjectName(QString::fromUtf8("toolButton_t"));
    toolButton_t->setGeometry(QRect(135, 110, 72, 44));
    toolButton_t->setMinimumSize(QSize(0, 0));
    toolButton_t->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_w = new QToolButton(widgetLetter);
    toolButton_w->setObjectName(QString::fromUtf8("toolButton_w"));
    toolButton_w->setGeometry(QRect(358, 110, 72, 44));
    toolButton_w->setMinimumSize(QSize(0, 0));
    toolButton_w->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_c = new QToolButton(widgetLetter);
    toolButton_c->setObjectName(QString::fromUtf8("toolButton_c"));
    toolButton_c->setGeometry(QRect(177, 11, 72, 44));
    toolButton_c->setMinimumSize(QSize(0, 0));
    toolButton_c->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_l = new QToolButton(widgetLetter);
    toolButton_l->setObjectName(QString::fromUtf8("toolButton_l"));
    toolButton_l->setGeometry(QRect(135, 60, 72, 44));
    toolButton_l->setMinimumSize(QSize(0, 0));
    toolButton_l->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_space = new QToolButton(widgetLetter);
    toolButton_space->setObjectName(QString::fromUtf8("toolButton_space"));
    toolButton_space->setGeometry(QRect(243, 160, 301, 44));
    QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    sizePolicy.setHorizontalStretch(0);
    sizePolicy.setVerticalStretch(0);
    sizePolicy.setHeightForWidth(toolButton_space->sizePolicy().hasHeightForWidth());
    toolButton_space->setSizePolicy(sizePolicy);
    toolButton_space->setMinimumSize(QSize(84, 44));
    toolButton_space->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    QIcon icon1;
    icon1.addFile(QString::fromUtf8(":/res/icon/keyboard/space.png"), QSize(), QIcon::Normal, QIcon::Off);
    toolButton_space->setIcon(icon1);
    toolButton_space->setIconSize(QSize(90, 64));
    toolButton_i = new QToolButton(widgetLetter);
    toolButton_i->setObjectName(QString::fromUtf8("toolButton_i"));
    toolButton_i->setGeometry(QRect(627, 11, 72, 44));
    toolButton_i->setMinimumSize(QSize(0, 0));
    toolButton_i->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_del = new QToolButton(widgetLetter);
    toolButton_del->setObjectName(QString::fromUtf8("toolButton_del"));
    toolButton_del->setGeometry(QRect(658, 110, 101, 44));
    toolButton_del->setMinimumSize(QSize(84, 44));
    toolButton_del->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    QIcon icon2;
    icon2.addFile(QString::fromUtf8(":/res/icon/keyboard/kb_delete.png"), QSize(), QIcon::Normal, QIcon::Off);
    toolButton_del->setIcon(icon2);
    toolButton_del->setIconSize(QSize(64, 44));
    toolButton_d = new QToolButton(widgetLetter);
    toolButton_d->setObjectName(QString::fromUtf8("toolButton_d"));
    toolButton_d->setGeometry(QRect(252, 11, 72, 44));
    toolButton_d->setMinimumSize(QSize(0, 0));
    toolButton_d->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_g = new QToolButton(widgetLetter);
    toolButton_g->setObjectName(QString::fromUtf8("toolButton_g"));
    toolButton_g->setGeometry(QRect(477, 11, 72, 44));
    toolButton_g->setMinimumSize(QSize(0, 0));
    toolButton_g->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_y = new QToolButton(widgetLetter);
    toolButton_y->setObjectName(QString::fromUtf8("toolButton_y"));
    toolButton_y->setGeometry(QRect(508, 110, 72, 44));
    toolButton_y->setMinimumSize(QSize(0, 0));
    toolButton_y->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_a = new QToolButton(widgetLetter);
    toolButton_a->setObjectName(QString::fromUtf8("toolButton_a"));
    toolButton_a->setGeometry(QRect(27, 11, 72, 44));
    toolButton_a->setMinimumSize(QSize(0, 0));
    toolButton_a->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_j = new QToolButton(widgetLetter);
    toolButton_j->setObjectName(QString::fromUtf8("toolButton_j"));
    toolButton_j->setGeometry(QRect(702, 11, 72, 44));
    toolButton_j->setMinimumSize(QSize(0, 0));
    toolButton_j->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_x = new QToolButton(widgetLetter);
    toolButton_x->setObjectName(QString::fromUtf8("toolButton_x"));
    toolButton_x->setGeometry(QRect(433, 110, 72, 44));
    toolButton_x->setMinimumSize(QSize(0, 0));
    toolButton_x->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_f = new QToolButton(widgetLetter);
    toolButton_f->setObjectName(QString::fromUtf8("toolButton_f"));
    toolButton_f->setGeometry(QRect(402, 11, 72, 44));
    toolButton_f->setMinimumSize(QSize(0, 0));
    toolButton_f->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_u = new QToolButton(widgetLetter);
    toolButton_u->setObjectName(QString::fromUtf8("toolButton_u"));
    toolButton_u->setGeometry(QRect(209, 110, 72, 44));
    toolButton_u->setMinimumSize(QSize(0, 0));
    toolButton_u->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_e = new QToolButton(widgetLetter);
    toolButton_e->setObjectName(QString::fromUtf8("toolButton_e"));
    toolButton_e->setGeometry(QRect(327, 11, 72, 44));
    toolButton_e->setMinimumSize(QSize(0, 0));
    toolButton_e->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_s = new QToolButton(widgetLetter);
    toolButton_s->setObjectName(QString::fromUtf8("toolButton_s"));
    toolButton_s->setGeometry(QRect(658, 60, 72, 44));
    toolButton_s->setMinimumSize(QSize(0, 0));
    toolButton_s->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_k = new QToolButton(widgetLetter);
    toolButton_k->setObjectName(QString::fromUtf8("toolButton_k"));
    toolButton_k->setGeometry(QRect(60, 60, 72, 44));
    toolButton_k->setMinimumSize(QSize(0, 0));
    toolButton_k->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    digital = new QToolButton(widgetLetter);
    digital->setObjectName(QString::fromUtf8("digital"));
    digital->setGeometry(QRect(28, 160, 104, 44));
    digital->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    sign = new QToolButton(widgetLetter);
    sign->setObjectName(QString::fromUtf8("sign"));
    sign->setGeometry(QRect(135, 160, 104, 44));
    sign->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    back = new QToolButton(widgetLetter);
    back->setObjectName(QString::fromUtf8("back"));
    back->setGeometry(QRect(657, 160, 104, 44));
    back->setMinimumSize(QSize(84, 44));
    back->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    QIcon icon3;
    icon3.addFile(QString::fromUtf8(":/res/icon/keyboard/kb_back.png"), QSize(), QIcon::Normal, QIcon::Off);
    back->setIcon(icon3);
    back->setIconSize(QSize(64, 64));
    point = new QToolButton(widgetLetter);
    point->setObjectName(QString::fromUtf8("point"));
    point->setGeometry(QRect(548, 160, 104, 44));
    point->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    widgetNumber = new QWidget(Keyboard);
    widgetNumber->setObjectName(QString::fromUtf8("widgetNumber"));
    widgetNumber->setGeometry(QRect(0, 480, 800, 220));
    widgetNumber->setStyleSheet(QString::fromUtf8("background-color: #303030;"));
    toolButton_1 = new QToolButton(widgetNumber);
    toolButton_1->setObjectName(QString::fromUtf8("toolButton_1"));
    toolButton_1->setGeometry(QRect(30, 10, 183, 44));
    toolButton_1->setMinimumSize(QSize(0, 0));
    toolButton_1->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_2 = new QToolButton(widgetNumber);
    toolButton_2->setObjectName(QString::fromUtf8("toolButton_2"));
    toolButton_2->setGeometry(QRect(215, 10, 183, 44));
    toolButton_2->setMinimumSize(QSize(0, 0));
    toolButton_2->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_3 = new QToolButton(widgetNumber);
    toolButton_3->setObjectName(QString::fromUtf8("toolButton_3"));
    toolButton_3->setGeometry(QRect(400, 10, 183, 44));
    toolButton_3->setMinimumSize(QSize(0, 0));
    toolButton_3->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_6 = new QToolButton(widgetNumber);
    toolButton_6->setObjectName(QString::fromUtf8("toolButton_6"));
    toolButton_6->setGeometry(QRect(400, 60, 183, 44));
    toolButton_6->setMinimumSize(QSize(0, 0));
    toolButton_6->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_4 = new QToolButton(widgetNumber);
    toolButton_4->setObjectName(QString::fromUtf8("toolButton_4"));
    toolButton_4->setGeometry(QRect(30, 60, 183, 44));
    toolButton_4->setMinimumSize(QSize(0, 0));
    toolButton_4->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_5 = new QToolButton(widgetNumber);
    toolButton_5->setObjectName(QString::fromUtf8("toolButton_5"));
    toolButton_5->setGeometry(QRect(215, 60, 183, 44));
    toolButton_5->setMinimumSize(QSize(0, 0));
    toolButton_5->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_9 = new QToolButton(widgetNumber);
    toolButton_9->setObjectName(QString::fromUtf8("toolButton_9"));
    toolButton_9->setGeometry(QRect(400, 110, 183, 44));
    toolButton_9->setMinimumSize(QSize(0, 0));
    toolButton_9->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_7 = new QToolButton(widgetNumber);
    toolButton_7->setObjectName(QString::fromUtf8("toolButton_7"));
    toolButton_7->setGeometry(QRect(30, 110, 183, 44));
    toolButton_7->setMinimumSize(QSize(0, 0));
    toolButton_7->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_8 = new QToolButton(widgetNumber);
    toolButton_8->setObjectName(QString::fromUtf8("toolButton_8"));
    toolButton_8->setGeometry(QRect(215, 110, 183, 44));
    toolButton_8->setMinimumSize(QSize(0, 0));
    toolButton_8->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_0 = new QToolButton(widgetNumber);
    toolButton_0->setObjectName(QString::fromUtf8("toolButton_0"));
    toolButton_0->setGeometry(QRect(215, 160, 183, 44));
    toolButton_0->setMinimumSize(QSize(0, 0));
    toolButton_0->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    letter = new QToolButton(widgetNumber);
    letter->setObjectName(QString::fromUtf8("letter"));
    letter->setGeometry(QRect(30, 160, 183, 44));
    letter->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_del_number = new QToolButton(widgetNumber);
    toolButton_del_number->setObjectName(QString::fromUtf8("toolButton_del_number"));
    toolButton_del_number->setGeometry(QRect(585, 10, 183, 44));
    toolButton_del_number->setMinimumSize(QSize(0, 0));
    toolButton_del_number->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    toolButton_del_number->setIcon(icon2);
    toolButton_del_number->setIconSize(QSize(64, 64));
    pointNumber = new QToolButton(widgetNumber);
    pointNumber->setObjectName(QString::fromUtf8("pointNumber"));
    pointNumber->setGeometry(QRect(585, 60, 183, 44));
    pointNumber->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    spaceNumber = new QToolButton(widgetNumber);
    spaceNumber->setObjectName(QString::fromUtf8("spaceNumber"));
    spaceNumber->setGeometry(QRect(585, 110, 183, 44));
    QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Fixed);
    sizePolicy1.setHorizontalStretch(0);
    sizePolicy1.setVerticalStretch(0);
    sizePolicy1.setHeightForWidth(spaceNumber->sizePolicy().hasHeightForWidth());
    spaceNumber->setSizePolicy(sizePolicy1);
    spaceNumber->setMinimumSize(QSize(84, 44));
    spaceNumber->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    spaceNumber->setIcon(icon1);
    spaceNumber->setIconSize(QSize(90, 64));
    backNumber = new QToolButton(widgetNumber);
    backNumber->setObjectName(QString::fromUtf8("backNumber"));
    backNumber->setGeometry(QRect(585, 160, 183, 44));
    backNumber->setMinimumSize(QSize(84, 44));
    backNumber->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    backNumber->setIcon(icon3);
    backNumber->setIconSize(QSize(64, 64));
    singNumber = new QToolButton(widgetNumber);
    singNumber->setObjectName(QString::fromUtf8("singNumber"));
    singNumber->setGeometry(QRect(400, 160, 183, 44));
    singNumber->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    widgetSpecial = new QWidget(Keyboard);
    widgetSpecial->setObjectName(QString::fromUtf8("widgetSpecial"));
    widgetSpecial->setGeometry(QRect(0, 700, 800, 220));
    widgetSpecial->setStyleSheet(QString::fromUtf8("background-color: #303030;"));
    special1 = new QToolButton(widgetSpecial);
    special1->setObjectName(QString::fromUtf8("special1"));
    special1->setGeometry(QRect(30, 10, 183, 44));
    special1->setMinimumSize(QSize(0, 0));
    special1->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    special2 = new QToolButton(widgetSpecial);
    special2->setObjectName(QString::fromUtf8("special2"));
    special2->setGeometry(QRect(215, 10, 183, 44));
    special2->setMinimumSize(QSize(0, 0));
    special2->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    special3 = new QToolButton(widgetSpecial);
    special3->setObjectName(QString::fromUtf8("special3"));
    special3->setGeometry(QRect(400, 10, 183, 44));
    special3->setMinimumSize(QSize(0, 0));
    special3->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    special6 = new QToolButton(widgetSpecial);
    special6->setObjectName(QString::fromUtf8("special6"));
    special6->setGeometry(QRect(400, 60, 183, 44));
    special6->setMinimumSize(QSize(0, 0));
    special6->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    special4 = new QToolButton(widgetSpecial);
    special4->setObjectName(QString::fromUtf8("special4"));
    special4->setGeometry(QRect(30, 60, 183, 44));
    special4->setMinimumSize(QSize(0, 0));
    special4->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    special5 = new QToolButton(widgetSpecial);
    special5->setObjectName(QString::fromUtf8("special5"));
    special5->setGeometry(QRect(215, 60, 183, 44));
    special5->setMinimumSize(QSize(0, 0));
    special5->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    special9 = new QToolButton(widgetSpecial);
    special9->setObjectName(QString::fromUtf8("special9"));
    special9->setGeometry(QRect(400, 110, 183, 44));
    special9->setMinimumSize(QSize(0, 0));
    special9->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    special7 = new QToolButton(widgetSpecial);
    special7->setObjectName(QString::fromUtf8("special7"));
    special7->setGeometry(QRect(30, 110, 183, 44));
    special7->setMinimumSize(QSize(0, 0));
    special7->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    special8 = new QToolButton(widgetSpecial);
    special8->setObjectName(QString::fromUtf8("special8"));
    special8->setGeometry(QRect(215, 110, 183, 44));
    special8->setMinimumSize(QSize(0, 0));
    special8->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    special_letter = new QToolButton(widgetSpecial);
    special_letter->setObjectName(QString::fromUtf8("special_letter"));
    special_letter->setGeometry(QRect(30, 160, 183, 44));
    special_letter->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    specialDel = new QToolButton(widgetSpecial);
    specialDel->setObjectName(QString::fromUtf8("specialDel"));
    specialDel->setGeometry(QRect(585, 10, 183, 44));
    specialDel->setMinimumSize(QSize(0, 0));
    specialDel->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    specialDel->setIcon(icon2);
    specialDel->setIconSize(QSize(64, 64));
    specialUp = new QToolButton(widgetSpecial);
    specialUp->setObjectName(QString::fromUtf8("specialUp"));
    specialUp->setGeometry(QRect(585, 60, 183, 44));
    specialUp->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    QIcon icon4;
    icon4.addFile(QString::fromUtf8(":/res/icon/keyboard/kb3_previous.png"), QSize(), QIcon::Normal, QIcon::Off);
    specialUp->setIcon(icon4);
    specialUp->setIconSize(QSize(90, 64));
    specialDown = new QToolButton(widgetSpecial);
    specialDown->setObjectName(QString::fromUtf8("specialDown"));
    specialDown->setGeometry(QRect(585, 110, 183, 44));
    QSizePolicy sizePolicy2(QSizePolicy::Expanding, QSizePolicy::Fixed);
    sizePolicy2.setHorizontalStretch(0);
    sizePolicy2.setVerticalStretch(0);
    sizePolicy2.setHeightForWidth(specialDown->sizePolicy().hasHeightForWidth());
    specialDown->setSizePolicy(sizePolicy2);
    specialDown->setMinimumSize(QSize(84, 44));
    specialDown->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    QIcon icon5;
    icon5.addFile(QString::fromUtf8(":/res/icon/keyboard/kb3_next.png"), QSize(), QIcon::Normal, QIcon::Off);
    specialDown->setIcon(icon5);
    specialDown->setIconSize(QSize(90, 64));
    backSpecial = new QToolButton(widgetSpecial);
    backSpecial->setObjectName(QString::fromUtf8("backSpecial"));
    backSpecial->setGeometry(QRect(585, 160, 183, 44));
    backSpecial->setMinimumSize(QSize(84, 44));
    backSpecial->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    backSpecial->setIcon(icon3);
    backSpecial->setIconSize(QSize(64, 64));
    special_digital = new QToolButton(widgetSpecial);
    special_digital->setObjectName(QString::fromUtf8("special_digital"));
    special_digital->setGeometry(QRect(400, 160, 183, 44));
    special_digital->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    specialSpace = new QToolButton(widgetSpecial);
    specialSpace->setObjectName(QString::fromUtf8("specialSpace"));
    specialSpace->setGeometry(QRect(215, 160, 183, 44));
    QSizePolicy sizePolicy3(QSizePolicy::Expanding, QSizePolicy::Fixed);
    sizePolicy3.setHorizontalStretch(0);
    sizePolicy3.setVerticalStretch(0);
    sizePolicy3.setHeightForWidth(specialSpace->sizePolicy().hasHeightForWidth());
    specialSpace->setSizePolicy(sizePolicy3);
    specialSpace->setMinimumSize(QSize(84, 44));
    specialSpace->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#4B4B4B;\nborder: 0px;\nborder-radius:5px;\n}\nQToolButton::pressed{\ncolor:#FFFFFF;\nfont:28px;\nbackground-color:#328DFB;\nborder: 0px;\nborder-radius:5px;\n}"));
    specialSpace->setIcon(icon1);
    specialSpace->setIconSize(QSize(90, 64));
    widget = new QWidget(Keyboard);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(190, 20, 420, 220));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px;\nborder-radius:15px;"));
    hidePasswd = new QToolButton(widget);
    hidePasswd->setObjectName(QString::fromUtf8("hidePasswd"));
    hidePasswd->setGeometry(QRect(340, 77, 61, 48));
    hidePasswd->setStyleSheet(QString::fromUtf8("border:0px;\ncolor:#000000;\nbackground-color:#rgba(0,0,0,10);\nbackground:transparent;\n\n"));
    QIcon icon6;
    icon6.addFile(QString::fromUtf8(":/res/icon/hide.png"), QSize(), QIcon::Normal, QIcon::Off);
    hidePasswd->setIcon(icon6);
    hidePasswd->setIconSize(QSize(30, 20));
    pinyin = new QLineEdit(widget);
    pinyin->setObjectName(QString::fromUtf8("pinyin"));
    pinyin->setGeometry(QRect(20, 70, 381, 61));
    pinyin->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-color:rgba(0,0,0,10);\ncolor:#000000;\nfont: 24px;\nborder-radius:8px;\n"));
    pinyin->setEchoMode(QLineEdit::Normal);
    back2 = new QToolButton(widget);
    back2->setObjectName(QString::fromUtf8("back2"));
    back2->setGeometry(QRect(210, 160, 210, 61));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    back2->setFont(font);
    back2->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 24px;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\n\nQToolButton::pressed{\ncolor: #328DFB;\nfont: 24px;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    pushButton_Enter = new QToolButton(widget);
    pushButton_Enter->setObjectName(QString::fromUtf8("pushButton_Enter"));
    pushButton_Enter->setGeometry(QRect(0, 160, 210, 61));
    pushButton_Enter->setFont(font);
    pushButton_Enter->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#328DFB;\nfont: 24px;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\n\nQToolButton::pressed{\ncolor:#328DFB;\nfont: 24px;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    tip = new QLabel(widget);
    tip->setObjectName(QString::fromUtf8("tip"));
    tip->setGeometry(QRect(20, 10, 381, 51));
    QPalette palette;
    QBrush brush(QColor(0, 0, 0, 255));
    brush.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
    QBrush brush1(QColor(255, 255, 255, 255));
    brush1.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette.setBrush(QPalette::Active, QPalette::Text, brush);
    palette.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    tip->setPalette(palette);
    tip->setFont(font);
    tip->setAutoFillBackground(false);
    tip->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px;\ncolor:#000000;\nfont: 22px;"));
    tip->setAlignment(Qt::AlignCenter);
    pinyin->raise();
    back2->raise();
    pushButton_Enter->raise();
    hidePasswd->raise();
    tip->raise();
    retranslateUi(Keyboard);
    QMetaObject::connectSlotsByName(Keyboard);
}
