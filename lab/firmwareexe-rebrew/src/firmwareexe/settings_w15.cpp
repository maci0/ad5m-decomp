#include <QtCore/QTimer>
#include <QtGui/QWidget>

namespace Ui {
class Settings {
public:
    char pad0[0xe4];
    QWidget *label_e4;   // +0xe4
    QWidget *icon_e8;    // +0xe8
    QWidget *icon_ec;    // +0xec
    QWidget *label_f0;   // +0xf0
    QWidget *icon_f4;    // +0xf4
    QWidget *label_f8;   // +0xf8
    char pad1[0x04];
    QWidget *icon_100;   // +0x100
    QWidget *label_104;  // +0x104
    QWidget *widget_108; // +0x108
};
}

class Settings : public QWidget {
public:
    char pad0[0x18 - sizeof(QWidget)];
    Ui::Settings *ui;    // +0x18
    char pad1[0x1dc - 0x1c];
    bool m_flag1dc;      // +0x1dc
    bool m_flag1dd;      // +0x1dd
    bool m_flag1de;      // +0x1de

    void preTestShaper();
    void completeTestShaper();
    void doPidCalibrate();
};

// ADDRESS: FIRMWAREEXE 0x0007b268
// SYMBOL: _ZN8Settings13preTestShaperEv
void Settings::preTestShaper() {
    if (!m_flag1dc && m_flag1dd) {
        ui->icon_e8->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->icon_f4->setStyleSheet("background-image: url(:/res/icon/home/step2.png);");
        ui->icon_ec->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
        ui->icon_100->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
        ui->label_f8->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->label_e4->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
        ui->label_f0->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
        ui->label_104->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    } else {
        ui->icon_e8->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->icon_f4->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->icon_ec->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
        ui->icon_100->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
        ui->label_f8->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->label_e4->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->label_f0->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
        ui->label_104->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    }
    ui->widget_108->setVisible(true);
    QTimer::singleShot(50, this, SLOT(startTestShaper()));
}

// ADDRESS: FIRMWAREEXE 0x00080560
// SYMBOL: _ZN8Settings18completeTestShaperEv
void Settings::completeTestShaper() {
    if (m_flag1dc && m_flag1dd) {
        ui->icon_e8->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->icon_f4->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->icon_ec->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->icon_100->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
        ui->label_f8->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->label_e4->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->label_f0->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->label_104->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    } else {
        ui->icon_e8->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->icon_f4->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->icon_ec->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
        ui->icon_100->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
        ui->label_f8->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->label_e4->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->label_f0->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
        ui->label_104->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    }
    if (m_flag1de) {
        doPidCalibrate();
    } else {
        QTimer::singleShot(500, this, SLOT(startSavePrinter()));
    }
}
