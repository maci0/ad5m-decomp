#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QPushButton>
#include <QtGui/QStackedWidget>
#include <QtGui/QWidget>

static const char _rodata_anchor_fil[] = "x";
extern "C" const char *_get_rodata_anchor_fil() { return _rodata_anchor_fil; }

enum ExtruderType {
    EXTRUDER_0 = 0,
    EXTRUDER_1 = 1,
    EXTRUDER_2 = 2
};

class AutoCloseDialog : public QDialog {
public:
    static AutoCloseDialog *instAutoCloseDialog;
    uint8_t pad_14[0x08];
    AutoCloseDialog(QString msg, int timeout, QWidget *parent = 0);
};

class LoadFilament : public QWidget {
public:
    static LoadFilament *instLoadFilament;
    uint8_t pad_14[0x04];
};

class ClearFilament : public QWidget {
public:
    static ClearFilament *instClearFilament;
    uint8_t pad_14[0x04];
    ClearFilament(ExtruderType type, QWidget *parent = 0);
};

class ChangeFilament : public QWidget {
public:
    static ChangeFilament *instChangeFilament;
    uint8_t pad_14[0x30];
    ChangeFilament(ExtruderType type, QWidget *parent = 0);
};

namespace Ui {

struct Filament {
    uint8_t pad_00[0x0c];
    QStackedWidget *stackedWidget; // 0x0c
    uint8_t pad_10[0x04];
    QPushButton *clearBtn;         // 0x14
    QPushButton *loadBtn;          // 0x18
    QPushButton *unloadBtn;        // 0x1c
};

} // namespace Ui

class Filament : public QWidget {
public:
    Ui::Filament *ui;              // 0x14
    bool m_isBusy;                 // 0x18

    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    void initUnloadWidget();
    void initLoadWidget();
    void initClearWidget();
};

// ADDRESS: FIRMWAREEXE 0x0008b658
// SYMBOL: _ZN8Filament16initUnloadWidgetEv
void Filament::initUnloadWidget() {
    qCritical() << "../source/UI/filament.cpp" << __func__;
    if (LoadFilament::instLoadFilament) {
        if (m_isBusy) {
            QString msg = tr("Operation filament.Please wait.");
            AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
            AutoCloseDialog::instAutoCloseDialog->setVisible(true);
            return;
        }
        ui->stackedWidget->removeWidget(LoadFilament::instLoadFilament);
        LoadFilament::instLoadFilament->deleteLater();
        LoadFilament::instLoadFilament = 0;
    }
    if (ClearFilament::instClearFilament) {
        ui->stackedWidget->removeWidget(ClearFilament::instClearFilament);
        ClearFilament::instClearFilament->deleteLater();
        ClearFilament::instClearFilament = 0;
    }
    if (!ChangeFilament::instChangeFilament) {
        ui->loadBtn->setStyleSheet(
            "background-image: url(:/res/icon/filament/loadFilament.png);background-color: #3E3E3E;border:0px;border-bottom:2px solid rgb(85, 87, 83);");
        ui->unloadBtn->setStyleSheet(
            "background-image: url(:/res/icon/filament/unloadFilament_c.png);border:0px;background-color: #3E3E3E;border-bottom:2px solid #328DF8;");
        ui->clearBtn->setStyleSheet(
            "background-image: url(:/res/icon/filament/clearFilament.png);background-color: #3E3E3E;border:0px;border-bottom:2px solid rgb(85, 87, 83);");
        ChangeFilament::instChangeFilament = new ChangeFilament(EXTRUDER_2, 0);
        ChangeFilament::instChangeFilament->setVisible(true);
        ui->stackedWidget->addWidget(ChangeFilament::instChangeFilament);
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x0008b9f4
// SYMBOL: _ZN8Filament14initLoadWidgetEv
void Filament::initLoadWidget() {
    qCritical() << "../source/UI/filament.cpp" << __func__;
    if (ChangeFilament::instChangeFilament) {
        if (m_isBusy) {
            QString msg = tr("Operation filament.Please wait.");
            AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
            AutoCloseDialog::instAutoCloseDialog->setVisible(true);
            return;
        }
        ui->stackedWidget->removeWidget(ChangeFilament::instChangeFilament);
        ChangeFilament::instChangeFilament->deleteLater();
        ChangeFilament::instChangeFilament = 0;
    }
    if (ClearFilament::instClearFilament) {
        ui->stackedWidget->removeWidget(ClearFilament::instClearFilament);
        ClearFilament::instClearFilament->deleteLater();
        ClearFilament::instClearFilament = 0;
    }
    if (!LoadFilament::instLoadFilament) {
        ui->loadBtn->setStyleSheet(
            "background-image: url(:/res/icon/filament/loadFilament_c.png);border:0px;background-color: #3E3E3E;border-bottom:2px solid #328DF8;");
        ui->unloadBtn->setStyleSheet(
            "background-image: url(:/res/icon/filament/unloadFilament.png);background-color: #3E3E3E;border:0px;border-bottom:2px solid rgb(85, 87, 83);");
        ui->clearBtn->setStyleSheet(
            "background-image: url(:/res/icon/filament/clearFilament.png);background-color: #3E3E3E;border:0px;border-bottom:2px solid rgb(85, 87, 83);");
        LoadFilament::instLoadFilament = reinterpret_cast<LoadFilament *>(new ChangeFilament(EXTRUDER_2, 0));
        LoadFilament::instLoadFilament->setVisible(true);
        ui->stackedWidget->addWidget(LoadFilament::instLoadFilament);
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x0008bf90
// SYMBOL: _ZN8Filament15initClearWidgetEv
void Filament::initClearWidget() {
    qCritical() << "../source/UI/filament.cpp" << __func__;
    if (LoadFilament::instLoadFilament) {
        if (m_isBusy) {
            QString msg = tr("Operation filament.Please wait.");
            AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
            AutoCloseDialog::instAutoCloseDialog->setVisible(true);
            return;
        }
        ui->stackedWidget->removeWidget(LoadFilament::instLoadFilament);
        LoadFilament::instLoadFilament->deleteLater();
        LoadFilament::instLoadFilament = 0;
    }
    if (ChangeFilament::instChangeFilament) {
        if (m_isBusy) {
            QString msg = tr("Operation filament.Please wait.");
            AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
            AutoCloseDialog::instAutoCloseDialog->setVisible(true);
            return;
        }
        ui->stackedWidget->removeWidget(ChangeFilament::instChangeFilament);
        ChangeFilament::instChangeFilament->deleteLater();
        ChangeFilament::instChangeFilament = 0;
    }
    if (!ClearFilament::instClearFilament) {
        ui->loadBtn->setStyleSheet(
            "background-image: url(:/res/icon/filament/loadFilament.png);background-color: #3E3E3E;border:0px;border-bottom:2px solid rgb(85, 87, 83);");
        ui->unloadBtn->setStyleSheet(
            "background-image: url(:/res/icon/filament/unloadFilament.png);background-color: #3E3E3E;border:0px;border-bottom:2px solid rgb(85, 87, 83);");
        ui->clearBtn->setStyleSheet(
            "background-image: url(:/res/icon/filament/clearFilament_c.png);border:0px;background-color: #3E3E3E;border-bottom:2px solid #328DF8;");
        ClearFilament::instClearFilament = new ClearFilament(EXTRUDER_2, 0);
        ClearFilament::instClearFilament->setVisible(true);
        ui->stackedWidget->addWidget(ClearFilament::instClearFilament);
        update();
    }
}
