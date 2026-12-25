#include <stdint.h>
#include <string>

#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QAbstractButton>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

enum Filament_Type {
    Filament_Type_0 = 0,
    Filament_Type_1 = 1,
    Filament_Type_2 = 2,
    Filament_Type_3 = 3,
    Filament_Type_4 = 4,
    Filament_Type_5 = 5,
    Filament_Type_6 = 6,
    Filament_Type_7 = 7,
    Filament_Type_8 = 8,
    Filament_Type_9 = 9,
    Filament_Type_10 = 10,
    Filament_Type_11 = 11,
    Filament_Type_12 = 12
};

class Config {
public:
    void setFilamentType(int type);
    void setFilament(std::string name);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    char _pad[0x1a9 - sizeof(QMainWindow)];
    bool m_usbMounted; // +0x1a9

    void mainAppFastUpdateStatus();
};

struct Ui_LoadFilament {
    char _pad[0x10];
    QPushButton *showFilamentType; // +0x10
};

class LoadFilament : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    Ui_LoadFilament *ui;     // +0x14
    char _pad[0x20];         // +0x18..+0x37
    int m_stateCountdown;    // +0x38
    int m_extrudeAmount;     // +0x3c
    Filament_Type m_filType; // +0x40

    void showFilamentType(Filament_Type type, bool flag);
};

// ADDRESS: FIRMWAREEXE 0x0011a5fc
// SYMBOL: _ZN12LoadFilament16showFilamentTypeE13Filament_Typeb
// Standalone TU: RELOC-NORMALIZED MATCH 1384/1384 bytes (91 relocations).
// Combined TU: 1304/1384 because GCC 4.9.4 emits _M_dispose.part.0 and out-of-line
// QByteArray::~QByteArray() in EH landing pads when multiple callers share the TU.
void LoadFilament::showFilamentType(Filament_Type type, bool flag) {
    m_filType = type;
    switch (type) {
    case Filament_Type_1:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->showFilamentType->setText("PLA");
        break;
    case Filament_Type_2:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->showFilamentType->setText("PLA-CF");
        break;
    case Filament_Type_3:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->showFilamentType->setText("ABS");
        break;
    case Filament_Type_4:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->showFilamentType->setText("PETG");
        break;
    case Filament_Type_5:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->showFilamentType->setText("PETG-CF");
        break;
    case Filament_Type_6:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->showFilamentType->setText("PA");
        break;
    case Filament_Type_7:
        m_extrudeAmount = 120;
        m_stateCountdown = 100;
        ui->showFilamentType->setText("TPU");
        break;
    case Filament_Type_8:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->showFilamentType->setText("PC");
        break;
    case Filament_Type_9:
        ui->showFilamentType->setText("PAHT");
        break;
    case Filament_Type_11:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->showFilamentType->setText("PET-CF");
        break;
    case Filament_Type_10:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->showFilamentType->setText("PA-CF");
        break;
    case Filament_Type_12:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->showFilamentType->setText(tr("Custom"));
        break;
    default:
        break;
    }
    if (flag) {
        QString filStr = ui->showFilamentType->text();
        getConfigFile()->configFile()->setFilamentType(type);
        getConfigFile()->configFile()->setFilament(filStr.toStdString());
        MainWindow::instMainWindow->mainAppFastUpdateStatus();
    }
}
