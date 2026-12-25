#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QFont>
#include <QtGui/QLabel>
#include <QtGui/QPalette>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>

enum ExtruderType {
    ExtruderType_0 = 0
};

class Ui_ClearFilament {
public:
    QWidget *widget;
    QLabel *description;

    // ADDRESS: FIRMWAREEXE 0x00121cd8
    // SYMBOL: _ZN16Ui_ClearFilament7setupUiEP7QWidget
    void setupUi(QWidget *ClearFilament) {
        if (ClearFilament->objectName().isEmpty())
            ClearFilament->setObjectName(QString::fromUtf8("ClearFilament"));
        ClearFilament->resize(710, 360);
        ClearFilament->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;"));
        widget = new QWidget(ClearFilament);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(0, 0, 710, 360));
        widget->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;\nborder-radius:15px;"));
        description = new QLabel(widget);
        description->setObjectName(QString::fromUtf8("description"));
        description->setGeometry(QRect(13, 14, 690, 341));
        QPalette palette;
        QBrush brush(QColor(255, 255, 255, 255));
        brush.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
        QBrush brush1(QColor(62, 62, 62, 255));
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
        description->setPalette(palette);
        QFont font;
        font.setBold(false);
        font.setStyle(QFont::StyleNormal);
        font.setWeight(50);
        description->setFont(font);
        description->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 16px;"));
        description->setAlignment(Qt::AlignLeading | Qt::AlignLeft | Qt::AlignTop);

        retranslateUi(ClearFilament);

        QMetaObject::connectSlotsByName(ClearFilament);
    }

    void retranslateUi(QWidget *ClearFilament) {
        ClearFilament->setWindowTitle(QApplication::translate("ClearFilament", "Form", 0, QApplication::UnicodeUTF8));
        description->setText(QApplication::translate("ClearFilament", "Tips for Nozzle Use\n\n\n1. It is recommended to use the same nozzle for similar material types. E.G., it is not \nsuggested to print other filaments with the nozzle used for composite fiber filaments \nor PETG printing\n2. Please use a new nozzle if the printing temperature of the new filament is lower \nthan the currently-loaded one.\n3. You may change the filament directly if the printing temperature of the new \nfilament is higher than the currently-loaded one.\n4. To clean the filament residues in the nozzle, you may repeat filament feeding for \nseveral times or unclogging it manually with pin tool\n5. Perform calibration and leveling again after replacing the nozzle to a new one.\n", 0, QApplication::UnicodeUTF8));
    }
};

namespace Ui {
    class ClearFilament : public Ui_ClearFilament {};
}

class ClearFilament : public QWidget {
public:
    static ClearFilament *instClearFilament;
    explicit ClearFilament(ExtruderType type, QWidget *parent = 0);
    ~ClearFilament();

private:
    Ui::ClearFilament *ui;
};

ClearFilament *ClearFilament::instClearFilament = 0;

// ADDRESS: FIRMWAREEXE 0x000375f0
// SYMBOL: _GLOBAL__sub_I__ZN13ClearFilament17instClearFilamentE
void _clear_filament_init_anchor() {}

// ADDRESS: FIRMWAREEXE 0x0012191c
// SYMBOL: _ZN13ClearFilamentD1Ev
ClearFilament::~ClearFilament() {
    qCritical() << "../source/UI/clearFilament.cpp" << "~ClearFilament";
    instClearFilament = 0;
    delete ui;
}

// ADDRESS: FIRMWAREEXE 0x00121ae0
// SYMBOL: _ZN13ClearFilamentC2E12ExtruderTypeP7QWidget
ClearFilament::ClearFilament(ExtruderType type, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ClearFilament)
{
    (void)type;
    qCritical() << "../source/UI/clearFilament.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::FramelessWindowHint);
    move(5, 0);
    instClearFilament = this;
}
