#include <QtCore/QMetaObject>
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

class Ui_PrintCompleteDialog {
public:
    QWidget *widget;      // +0x00
    QLabel *title;        // +0x04
    QToolButton *close;   // +0x08
    QToolButton *confirm; // +0x0c
    QLabel *label;        // +0x10
    QToolButton *next;    // +0x14

    void setupUi(QDialog *PrintCompleteDialog);
    inline void retranslateUi(QDialog *PrintCompleteDialog) {
        PrintCompleteDialog->setWindowTitle(QApplication::translate("PrintCompleteDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        title->setText(QString());
        close->setText(QApplication::translate("PrintCompleteDialog", "Cancel", 0, QApplication::UnicodeUTF8));
        confirm->setText(QApplication::translate("PrintCompleteDialog", "Continue", 0, QApplication::UnicodeUTF8));
        next->setText(QApplication::translate("PrintCompleteDialog", "Next", 0, QApplication::UnicodeUTF8));
    }
};

// ADDRESS: FIRMWAREEXE 0x000d18dc
// SYMBOL: _ZN22Ui_PrintCompleteDialog7setupUiEP7QDialog
void Ui_PrintCompleteDialog::setupUi(QDialog *PrintCompleteDialog) {
    if (PrintCompleteDialog->objectName().isEmpty())
        PrintCompleteDialog->setObjectName(QString::fromUtf8("PrintCompleteDialog"));
    PrintCompleteDialog->resize(800, 480);
    PrintCompleteDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(PrintCompleteDialog);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(150, 70, 500, 300));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    title = new QLabel(widget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(11, 2, 0, 0));
    QFont font;
    font.setBold(false);
    font.setItalic(false);
    font.setWeight(50);
    title->setFont(font);
    title->setAutoFillBackground(false);
    title->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:rgb(0,0,0);font: 14px;"));
    title->setAlignment(Qt::AlignCenter);
    title->setWordWrap(true);
    close = new QToolButton(widget);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(328, 220, 170, 79));
    close->setFont(font);
    close->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 20px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor: #328DFB;\nfont: 20px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    confirm = new QToolButton(widget);
    confirm->setObjectName(QString::fromUtf8("confirm"));
    confirm->setGeometry(QRect(1, 220, 175, 79));
    confirm->setFont(font);
    confirm->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 20px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor: #328DFB;\nfont: 20px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(8, 20, 481, 181));
    QPalette palette;
    QBrush brush(QColor(0, 0, 0, 255));
    brush.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
    QBrush brush1(QColor(0, 0, 0, 0));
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
    label->setPalette(palette);
    label->setFont(font);
    label->setAutoFillBackground(false);
    label->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:#000000;\nfont: 22px;"));
    label->setAlignment(Qt::AlignCenter);
    label->setWordWrap(true);
    next = new QToolButton(widget);
    next->setObjectName(QString::fromUtf8("next"));
    next->setGeometry(QRect(173, 220, 161, 79));
    next->setFont(font);
    next->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#328DFB;\nfont: 20px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:1px solid #EEEEEE;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor:#328DFB;\nfont: 20px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:1px solid #EEEEEE;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
    label->raise();
    title->raise();
    close->raise();
    confirm->raise();
    next->raise();

    retranslateUi(PrintCompleteDialog);

    QMetaObject::connectSlotsByName(PrintCompleteDialog);
}

#include <string>
#include <QtGui/QToolButton>

class Config {
public:
    std::string getPrinterLanguage();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

namespace Ui {
class Language {
public:
    QToolButton *btnPo;         // +0x00
    QToolButton *btnChinese;    // +0x04
    QToolButton *btnEnglish;    // +0x08
    QToolButton *btnJapanese;   // +0x0c
    QToolButton *btnGerman;     // +0x10
    QToolButton *btnFrence;     // +0x14
    QToolButton *btnSpanish;    // +0x18
    QToolButton *btnKorean;     // +0x1c
    QToolButton *btnItaliano;   // +0x20
    QToolButton *btnPortuguese; // +0x24
    QToolButton *btnTurkish;    // +0x28
    QToolButton *btnRussian;    // +0x2c
    QToolButton *btnChineseTra; // +0x30
    QToolButton *btnPolish;     // +0x34
    QToolButton *toolButton;    // +0x38
};
} // namespace Ui

class Language : public QDialog {
public:
    void initWidget();
private:
    Ui::Language *ui; // +0x14
};

// UNPROMOTED: FIRMWAREEXE 0x00124024
// UNPROMOTED_SYMBOL: _ZN8Language10initWidgetEv
void Language::initWidget() {
    QString language = QString().fromStdString(getConfigFile()->configFile()->getPrinterLanguage());

    if (language == "chinese-cn") {
        ui->btnChinese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "english") {
        ui->btnEnglish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "german") {
        ui->btnGerman->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "spanish") {
        ui->btnSpanish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "french") {
        ui->btnFrence->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "japanese") {
        ui->btnJapanese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "korean") {
        ui->btnKorean->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "italiano") {
        ui->btnItaliano->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "portuguese") {
        ui->btnPortuguese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "turkish") {
        ui->btnTurkish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "russian") {
        ui->btnRussian->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "chinese-tra") {
        ui->btnChineseTra->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "polish") {
        ui->btnPolish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    }
}

#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtGui/QGraphicsOpacityEffect>
#include <QtGui/QPushButton>

struct EXCLUDE_OBJECT {
    std::string s_0;
    bool b_04;
    uint32_t pair_08[2];
    bool b_10;
    uint8_t reserved_11[3];
    std::string s_1;
};

class Ui_DrawWidget {
public:
    QWidget *widget;
    QPushButton *xDec;
    QPushButton *xInc;
    QPushButton *xLeft;
    QPushButton *xRight;
    QPushButton *yDown;
    QPushButton *yUp;
    QToolButton *close;
    QToolButton *set;

    void setupUi(QDialog *DrawWidget);
};

class DrawWidget : public QDialog {
public:
    Ui_DrawWidget *ui;
    float m_scaleX;
    float m_scaleY;
    float m_x;
    float m_y;
    QList<EXCLUDE_OBJECT> m_exclude;
    QMutex m_mutex;

    DrawWidget(QList<EXCLUDE_OBJECT> list, QWidget *parent = 0);
};

// Ensure __func__ in DrawWidget::DrawWidget has a non-zero .rodata offset
// (matching drawWidget.cpp, where earlier methods also emit __func__ into .rodata).
static const char kRodataAnchor[] = "drawWidget";
const void *ui_setup_2100_w41_rodata_anchor() { return kRodataAnchor; }

// ADDRESS: FIRMWAREEXE 0x00245b38
// SYMBOL: _ZN10DrawWidgetC2E5QListI14EXCLUDE_OBJECTEP7QWidget
DrawWidget::DrawWidget(QList<EXCLUDE_OBJECT> list, QWidget *parent) :
    QDialog(parent),
    ui(new Ui_DrawWidget),
    m_exclude(list)
{
    qCritical() << "../source/dialog/drawWidget.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    m_scaleX = 2.0f;
    m_scaleY = 1.8f;
    m_x = -50.0f;
    m_y = 0.0f;
    ui->set->setEnabled(false);
    QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(ui->set);
    effect->setOpacity(0.4f);
    ui->set->setGraphicsEffect(effect);
    qDebug() << "m_exclude_list.length : " << m_exclude.length();
    for (int i = 0; i < m_exclude.length(); ++i) {
        qDebug() << "name: " << QString().fromStdString(m_exclude.at(i).s_0);
        qDebug() << "polygon: " << QString().fromStdString(m_exclude.at(i).s_1);
    }
}
