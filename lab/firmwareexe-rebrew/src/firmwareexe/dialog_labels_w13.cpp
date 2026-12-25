#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QPoint>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

enum Icon_Type {
    ICON_NONE = 0,
    ICON_WARN = 1,
    ICON_OK = 2,
    ICON_INFO = 3,
    ICON_WRAP = 4
};

enum Enum_Maintenance_Page {
    MAINTENANCE_VIBRATION = 0,
    MAINTENANCE_LEVELING = 1
};

namespace Ui {

struct ErrorDialog {
    void *pad_00[3];
    QLabel *label; // +0x0c
    QLabel *icon;  // +0x10
};

struct ResumeDialog {
    void *pad_00[3];
    QLabel *label; // +0x0c
    QLabel *icon;  // +0x10
};

struct CancelDialog {
    void *pad_00[3];
    QLabel *label; // +0x0c
    QLabel *icon;  // +0x10
};

struct ConfirmDialog {
    void *pad_00[3];
    QLabel *label; // +0x0c
    QLabel *icon;  // +0x10
};

struct MaintenanceDialog {
    void *pad_00;
    QLabel *label; // +0x04
    QWidget *btn0; // +0x08
    QWidget *btn1; // +0x0c
};

} // namespace Ui

class ErrorDialog : public QDialog {
public:
    Ui::ErrorDialog *ui; // +0x14
    void setLabelText(Icon_Type icon, QString msg);
};

class ResumeDialog : public QDialog {
public:
    Ui::ResumeDialog *ui; // +0x14
    void setLabelText(Icon_Type icon, QString msg);
};

class CancelDialog : public QDialog {
public:
    Ui::CancelDialog *ui; // +0x14
    void setLabelText(Icon_Type icon, QString msg);
};

class ConfirmDialog : public QDialog {
public:
    Ui::ConfirmDialog *ui; // +0x14
    void setLabelText(Icon_Type icon, QString msg);
};

class MaintenanceDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    Ui::MaintenanceDialog *ui; // +0x14
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    void setMaintenanceText(Enum_Maintenance_Page page);
};

// ADDRESS: FIRMWAREEXE 0x0023650c
// SYMBOL: _ZN11ErrorDialog12setLabelTextE9Icon_Type7QString
void ErrorDialog::setLabelText(Icon_Type icon, QString msg) {
    switch (icon) {
    case ICON_NONE:
        ui->icon->setVisible(false);
        ui->label->move(8, 40);
        break;
    case ICON_WARN:
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/fail.png);background-repeat: no-repeat;background-position: center;}");
        break;
    case ICON_OK:
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    case ICON_INFO:
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    default:
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    }
    ui->label->setText(msg);
}

// ADDRESS: FIRMWAREEXE 0x002477b4
// SYMBOL: _ZN12ResumeDialog12setLabelTextE9Icon_Type7QString
void ResumeDialog::setLabelText(Icon_Type icon, QString msg) {
    switch (icon) {
    case ICON_NONE:
        ui->icon->setVisible(false);
        ui->label->move(8, 40);
        break;
    case ICON_WARN:
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/fail.png);background-repeat: no-repeat;background-position: center;}");
        break;
    case ICON_OK:
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    case ICON_INFO:
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    default:
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    }
    ui->label->setText(msg);
}

// ADDRESS: FIRMWAREEXE 0x00253c08
// SYMBOL: _ZN12CancelDialog12setLabelTextE9Icon_Type7QString
void CancelDialog::setLabelText(Icon_Type icon, QString msg) {
    switch (icon) {
    case ICON_NONE:
        ui->icon->setVisible(false);
        ui->label->move(8, 40);
        break;
    case ICON_WARN:
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/fail.png);background-repeat: no-repeat;background-position: center;}");
        break;
    case ICON_OK:
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    case ICON_INFO:
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    default:
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    }
    ui->label->setText(msg);
}

// ADDRESS: FIRMWAREEXE 0x000d0294
// SYMBOL: _ZN13ConfirmDialog12setLabelTextE9Icon_Type7QString
void ConfirmDialog::setLabelText(Icon_Type icon, QString msg) {
    switch (icon) {
    case ICON_NONE:
        ui->icon->setVisible(false);
        ui->label->move(8, 40);
        break;
    case ICON_WARN:
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/fail.png);background-repeat: no-repeat;background-position: center;}");
        break;
    case ICON_OK:
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    case ICON_INFO:
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    case ICON_WRAP:
        ui->label->setWordWrap(true);
        ui->label->setAlignment(Qt::AlignCenter);
        ui->label->adjustSize();
        ui->icon->setVisible(false);
        ui->label->move(8, 40);
        break;
    default:
        ui->icon->setVisible(true);
        ui->label->move(8, 90);
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    }
    ui->label->setText(msg);
    if (icon == ICON_WRAP) {
        ui->label->adjustSize();
    }
}

// ADDRESS: FIRMWAREEXE 0x001a7d9c
// SYMBOL: _ZN17MaintenanceDialog18setMaintenanceTextE21Enum_Maintenance_Page
void MaintenanceDialog::setMaintenanceText(Enum_Maintenance_Page page) {
    QString text;
    switch (page) {
    case MAINTENANCE_VIBRATION:
        text = tr("Vibration compensation is required when...\n\n"
                  "a) When there is visible ringing/ghosting on prints;\n"
                  "b) After adjusting the tension of the synchronous belt;\n"
                  "c) When the device has been unused for a long time.");
        ui->label->setText(text);
        ui->btn1->setEnabled(true);
        ui->btn0->setEnabled(false);
        break;
    case MAINTENANCE_LEVELING:
        text = tr("When to perform leveling and calibration?\n\n"
                  "a) When the nozzle is too far from the platform, filament cannot adhere properly, causing warping in certain areas;\n"
                  "b) When the nozzle is too close to the platform, causing scraping;\n"
                  "c) After replacing or reinstalling the nozzle;\n"
                  "d) When the device has been unused for a long time.");
        ui->label->setText(text);
        ui->btn1->setEnabled(false);
        ui->btn0->setEnabled(true);
        break;
    }
}
