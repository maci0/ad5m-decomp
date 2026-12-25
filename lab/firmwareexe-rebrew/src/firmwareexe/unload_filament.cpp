#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QFont>
#include <QtGui/QLabel>
#include <QtGui/QPalette>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <string>

namespace mqtt {
static const std::string VERSION = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
}

enum ExtruderType {
    ExtruderType_0 = 0
};

enum Filament_Type {
    FILAMENT_PLA = 1,
    FILAMENT_PLA_CF = 2,
    FILAMENT_ABS = 3,
    FILAMENT_PETG = 4,
    FILAMENT_PETG_CF = 5,
    FILAMENT_PA = 6,
    FILAMENT_7 = 7,
    FILAMENT_8 = 8,
    FILAMENT_PAHT = 9,
    FILAMENT_PA_CF = 10,
    FILAMENT_PET_CF = 11,
    FILAMENT_CUSTOM = 12
};

enum APIType {
    APIType_0 = 0
};

class SerialObject {
public:
    uint8_t pad[0x72];
    bool m_field72;
    static SerialObject *getInstance(const QString &port = QString(), int baud = 0);
    void setNozzleHeat(int temp);
    QString sendGcodeCmd(QString cmd, bool wait = true, APIType api = APIType_0, bool b1 = false, bool b2 = false);
};

class Print : public QWidget {
public:
    static Print *instPrint;
};

class Ui_UnloadFilament {
public:
    QWidget *widget;
    QWidget *heatWidget;
    QToolButton *close;
    QLabel *description;
    QToolButton *showFilamentType;
    QToolButton *start;
    QLabel *labelImage;
    QLabel *tipFilament;
    QWidget *filamentWidget;
    QToolButton *btnPA_CF;
    QToolButton *btnPETG;
    QToolButton *btnPA;
    QToolButton *btnPAHT;
    QToolButton *btnPLA;
    QToolButton *btnPET_CF;
    QToolButton *btnPETG_CF;
    QToolButton *btnPLA_CF;
    QToolButton *btnABS;
    QToolButton *defineType;
    QLabel *step;

    void setupUi(QWidget *UnloadFilament);
    void retranslateUi(QWidget *UnloadFilament);
};

namespace Ui {
    class UnloadFilament : public Ui_UnloadFilament {};
}

class UnloadFilament : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    static UnloadFilament *instUnloadFilament;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    explicit UnloadFilament(ExtruderType type, QWidget *parent = 0);
    ~UnloadFilament();

    void initWidget();
    void showFilamentType(Filament_Type type);

private:
    Ui::UnloadFilament *ui; // +0x14
    QTimer *m_timer;        // +0x18
    SerialObject *m_serial; // +0x1c
    int m_targetTemp;       // +0x20
    int m_retryCount;       // +0x24
    int m_elapsedSec;       // +0x28
    bool m_isIdle;          // +0x2c
    ExtruderType m_type;    // +0x30
    int m_state;            // +0x34
    int m_field38;          // +0x38
};

UnloadFilament *UnloadFilament::instUnloadFilament = 0;

// ADDRESS: FIRMWAREEXE 0x0003755c
// SYMBOL: _GLOBAL__sub_I__ZN14UnloadFilament18instUnloadFilamentE
void _unload_filament_init_anchor() {}

// ADDRESS: FIRMWAREEXE 0x0011cb48
// SYMBOL: _ZN14UnloadFilament16showFilamentTypeE13Filament_Type
void UnloadFilament::showFilamentType(Filament_Type type) {
    switch (type) {
    case FILAMENT_PLA:
        ui->showFilamentType->setText("PLA");
        ui->btnPLA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;}");
        ui->btnABS->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPETG->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPAHT->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPLA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPETG_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPET_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->defineType->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;background-image: url(:/res/icon/filament/custom.png);");
        break;
    case FILAMENT_PLA_CF:
        ui->showFilamentType->setText("PLA-CF");
        ui->btnPLA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnABS->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPETG->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPAHT->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPLA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;}");
        ui->btnPETG_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPET_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->defineType->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;background-image: url(:/res/icon/filament/custom.png);");
        break;
    case FILAMENT_ABS:
        ui->showFilamentType->setText("ABS");
        ui->btnPLA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnABS->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;}");
        ui->btnPETG->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPAHT->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPLA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPETG_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPET_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->defineType->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;background-image: url(:/res/icon/filament/custom.png);");
        break;
    case FILAMENT_PETG:
        ui->showFilamentType->setText("PETG");
        ui->btnPLA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnABS->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPETG->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;}");
        ui->btnPA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPAHT->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPLA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPETG_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPET_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->defineType->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;background-image: url(:/res/icon/filament/custom.png);");
        break;
    case FILAMENT_PA:
        ui->showFilamentType->setText("PA");
        ui->btnPLA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnABS->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPETG->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;}");
        ui->btnPAHT->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPLA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPETG_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPET_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->defineType->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;background-image: url(:/res/icon/filament/custom.png);");
        break;
    case FILAMENT_PAHT:
        ui->showFilamentType->setText("PAHT");
        ui->btnPLA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnABS->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPETG->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPAHT->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;}");
        ui->btnPLA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPETG_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPET_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->defineType->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;background-image: url(:/res/icon/filament/custom.png);");
        break;
    case FILAMENT_PA_CF:
        ui->showFilamentType->setText("PA-CF");
        ui->btnPLA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnABS->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPETG->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;}");
        ui->btnPA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPAHT->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPLA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPETG_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPET_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->defineType->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;background-image: url(:/res/icon/filament/custom.png);");
        break;
    case FILAMENT_PETG_CF:
        ui->showFilamentType->setText("PETG-CF");
        ui->btnPLA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnABS->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPETG->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPAHT->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPLA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPETG_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;}");
        ui->btnPET_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->defineType->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;background-image: url(:/res/icon/filament/custom.png);");
        break;
    case FILAMENT_PET_CF:
        ui->showFilamentType->setText("PET-CF");
        ui->btnPLA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnABS->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPETG->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPAHT->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPLA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPETG_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPET_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;}");
        ui->defineType->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;background-image: url(:/res/icon/filament/custom.png);");
        break;
    case FILAMENT_CUSTOM:
        ui->showFilamentType->setText(tr("Custom"));
        ui->btnPLA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnABS->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPETG->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPA->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPAHT->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPLA_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPETG_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->btnPET_CF->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
        ui->defineType->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;background-image: url(:/res/icon/filament/custom_c.png);");
        break;
    default:
        break;
    }
}

// ADDRESS: FIRMWAREEXE 0x00120298
// SYMBOL: _ZN17Ui_UnloadFilament13retranslateUiEP7QWidget
void Ui_UnloadFilament::retranslateUi(QWidget *UnloadFilament) {
    UnloadFilament->setWindowTitle(QApplication::translate("UnloadFilament", "Form", 0, QApplication::UnicodeUTF8));
    close->setText(QApplication::translate("UnloadFilament", "Cancel", 0, QApplication::UnicodeUTF8));
    description->setText(QApplication::translate("UnloadFilament", "Heating", 0, QApplication::UnicodeUTF8));
    showFilamentType->setText(QApplication::translate("UnloadFilament", "PLA", 0, QApplication::UnicodeUTF8));
    start->setText(QApplication::translate("UnloadFilament", "Start", 0, QApplication::UnicodeUTF8));
    labelImage->setText(QString());
    tipFilament->setText(QApplication::translate("UnloadFilament", "Select the filament, and then click [Start].", 0, QApplication::UnicodeUTF8));
    btnPA_CF->setText(QApplication::translate("UnloadFilament", "PA-CF", 0, QApplication::UnicodeUTF8));
    btnPETG->setText(QApplication::translate("UnloadFilament", "PETG", 0, QApplication::UnicodeUTF8));
    btnPA->setText(QApplication::translate("UnloadFilament", "PA", 0, QApplication::UnicodeUTF8));
    btnPAHT->setText(QApplication::translate("UnloadFilament", "PAHT", 0, QApplication::UnicodeUTF8));
    btnPLA->setText(QApplication::translate("UnloadFilament", "PLA", 0, QApplication::UnicodeUTF8));
    btnPET_CF->setText(QApplication::translate("UnloadFilament", "PET-CF", 0, QApplication::UnicodeUTF8));
    btnPETG_CF->setText(QApplication::translate("UnloadFilament", "PETG-CF", 0, QApplication::UnicodeUTF8));
    btnPLA_CF->setText(QApplication::translate("UnloadFilament", "PLA-CF", 0, QApplication::UnicodeUTF8));
    btnABS->setText(QApplication::translate("UnloadFilament", "ABS", 0, QApplication::UnicodeUTF8));
    defineType->setText(QString());
    step->setText(QApplication::translate("UnloadFilament", "After filament is extruded\npress the extruder pressing\nplate tightly and then pull it\nout quickly.", 0, QApplication::UnicodeUTF8));
}

// ADDRESS: FIRMWAREEXE 0x00120768
// SYMBOL: _ZN17Ui_UnloadFilament7setupUiEP7QWidget
void Ui_UnloadFilament::setupUi(QWidget *UnloadFilament) {
    if (UnloadFilament->objectName().isEmpty())
        UnloadFilament->setObjectName(QString::fromUtf8("UnloadFilament"));
    UnloadFilament->resize(710, 360);
    UnloadFilament->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;"));
    widget = new QWidget(UnloadFilament);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(5, 0, 710, 360));
    widget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:15px;"));
    heatWidget = new QWidget(widget);
    heatWidget->setObjectName(QString::fromUtf8("heatWidget"));
    heatWidget->setGeometry(QRect(10, 0, 710, 360));
    heatWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;"));
    close = new QToolButton(heatWidget);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(490, 290, 180, 50));
    close->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#ED516D;\nborder-radius:10px;\nborder:0px;\n}\nQToolButton:pressed{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#DD2A4A;\nborder-radius:10px;\nborder:0px;\n}\nQToolButton:released{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#ED516D;\nborder-radius:10px;\nborder:0px;\n}"));
    close->setToolButtonStyle(Qt::ToolButtonIconOnly);
    description = new QLabel(heatWidget);
    description->setObjectName(QString::fromUtf8("description"));
    description->setGeometry(QRect(180, 10, 461, 50));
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
    description->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;"));
    description->setAlignment(Qt::AlignLeading | Qt::AlignLeft | Qt::AlignVCenter);
    showFilamentType = new QToolButton(heatWidget);
    showFilamentType->setObjectName(QString::fromUtf8("showFilamentType"));
    showFilamentType->setGeometry(QRect(14, 10, 150, 50));
    showFilamentType->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:20px;\nborder:none;\nbackground-color:#4B4B4B;\nfont-weight:bold;\nborder-radius:10px;"));
    showFilamentType->setIconSize(QSize(28, 28));
    showFilamentType->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    start = new QToolButton(heatWidget);
    start->setObjectName(QString::fromUtf8("start"));
    start->setGeometry(QRect(490, 290, 180, 50));
    start->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    start->setToolButtonStyle(Qt::ToolButtonIconOnly);
    labelImage = new QLabel(heatWidget);
    labelImage->setObjectName(QString::fromUtf8("labelImage"));
    labelImage->setGeometry(QRect(80, 78, 127, 123));
    labelImage->setFont(font);
    labelImage->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/filament/unloadStep.png);"));
    labelImage->setAlignment(Qt::AlignCenter);
    tipFilament = new QLabel(heatWidget);
    tipFilament->setObjectName(QString::fromUtf8("tipFilament"));
    tipFilament->setGeometry(QRect(10, 10, 551, 50));
    QPalette palette1;
    QBrush brush2(QColor(142, 162, 191, 255));
    brush2.setStyle(Qt::SolidPattern);
    palette1.setBrush(QPalette::Active, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Active, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    tipFilament->setPalette(palette1);
    tipFilament->setFont(font);
    tipFilament->setStyleSheet(QString::fromUtf8("color: #8EA2BF;\nfont: 20px;"));
    tipFilament->setAlignment(Qt::AlignLeading | Qt::AlignLeft | Qt::AlignVCenter);
    filamentWidget = new QWidget(heatWidget);
    filamentWidget->setObjectName(QString::fromUtf8("filamentWidget"));
    filamentWidget->setGeometry(QRect(0, 70, 681, 231));
    btnPA_CF = new QToolButton(filamentWidget);
    btnPA_CF->setObjectName(QString::fromUtf8("btnPA_CF"));
    btnPA_CF->setGeometry(QRect(6, 150, 160, 60));
    btnPA_CF->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}"));
    btnPA_CF->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnPETG = new QToolButton(filamentWidget);
    btnPETG->setObjectName(QString::fromUtf8("btnPETG"));
    btnPETG->setGeometry(QRect(516, 10, 160, 60));
    btnPETG->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}"));
    btnPETG->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnPA = new QToolButton(filamentWidget);
    btnPA->setObjectName(QString::fromUtf8("btnPA"));
    btnPA->setGeometry(QRect(346, 80, 160, 60));
    btnPA->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}"));
    btnPA->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnPAHT = new QToolButton(filamentWidget);
    btnPAHT->setObjectName(QString::fromUtf8("btnPAHT"));
    btnPAHT->setGeometry(QRect(516, 80, 160, 60));
    btnPAHT->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}"));
    btnPAHT->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnPLA = new QToolButton(filamentWidget);
    btnPLA->setObjectName(QString::fromUtf8("btnPLA"));
    btnPLA->setGeometry(QRect(6, 10, 160, 60));
    btnPLA->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}"));
    btnPLA->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnPET_CF = new QToolButton(filamentWidget);
    btnPET_CF->setObjectName(QString::fromUtf8("btnPET_CF"));
    btnPET_CF->setGeometry(QRect(176, 80, 160, 60));
    btnPET_CF->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}"));
    btnPET_CF->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnPETG_CF = new QToolButton(filamentWidget);
    btnPETG_CF->setObjectName(QString::fromUtf8("btnPETG_CF"));
    btnPETG_CF->setGeometry(QRect(6, 80, 160, 60));
    btnPETG_CF->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}"));
    btnPETG_CF->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnPLA_CF = new QToolButton(filamentWidget);
    btnPLA_CF->setObjectName(QString::fromUtf8("btnPLA_CF"));
    btnPLA_CF->setGeometry(QRect(176, 10, 160, 60));
    btnPLA_CF->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}"));
    btnPLA_CF->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnABS = new QToolButton(filamentWidget);
    btnABS->setObjectName(QString::fromUtf8("btnABS"));
    btnABS->setGeometry(QRect(346, 10, 160, 60));
    btnABS->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}"));
    btnABS->setToolButtonStyle(Qt::ToolButtonTextOnly);
    defineType = new QToolButton(filamentWidget);
    defineType->setObjectName(QString::fromUtf8("defineType"));
    defineType->setGeometry(QRect(180, 150, 160, 60));
    defineType->setLayoutDirection(Qt::LeftToRight);
    defineType->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\nbackground-image: url(:/res/icon/filament/custom.png);\n}\n"));
    defineType->setIconSize(QSize(60, 52));
    defineType->setToolButtonStyle(Qt::ToolButtonTextOnly);
    step = new QLabel(heatWidget);
    step->setObjectName(QString::fromUtf8("step"));
    step->setGeometry(QRect(20, 230, 261, 131));
    step->setStyleSheet(QString::fromUtf8("color: #CCCCCC;\nfont: 16px;"));
    step->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    filamentWidget->raise();
    close->raise();
    start->raise();
    labelImage->raise();
    tipFilament->raise();
    step->raise();
    description->raise();
    showFilamentType->raise();

    retranslateUi(UnloadFilament);

    QMetaObject::connectSlotsByName(UnloadFilament);
}
