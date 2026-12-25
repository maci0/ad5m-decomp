#include <string>

#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QToolButton>

class Config {
public:
    std::string getExtruderTypeInfo();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

namespace Ui {
class ExtruderTypeInfo {
public:
    QWidget *onePagewidget;   // +0x00
    QToolButton *btnType1;    // +0x04
    QToolButton *btnType2;    // +0x08
    QToolButton *btnType4;    // +0x0c
    QToolButton *btnType3;    // +0x10
};
} // namespace Ui

class ExtruderTypeInfo : public QDialog {
public:
    Ui::ExtruderTypeInfo *ui; // +0x14 (after QDialog 20B)
    void initWidget();
};

// ADDRESS: FIRMWAREEXE 0x001e4fb4
// SYMBOL: _ZN16ExtruderTypeInfo10initWidgetEv
void ExtruderTypeInfo::initWidget() {
    QString typeInfo = QString().fromStdString(getConfigFile()->configFile()->getExtruderTypeInfo());
    if (typeInfo == "0.25mm") {
        ui->btnType1->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (typeInfo == "0.4mm") {
        ui->btnType2->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (typeInfo == "0.6mm") {
        ui->btnType3->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (typeInfo == "0.8mm") {
        ui->btnType4->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    }
}
