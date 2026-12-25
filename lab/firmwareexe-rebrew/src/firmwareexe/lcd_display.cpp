#include <QtCore/QString>
static const QString ICON_PATH = ":/res/icon/";
#include <iostream>
#include <stdlib.h>
#include <string>

class LcdDisplay {
public:
    LcdDisplay();
    void setLcdDisplayLevel(int level);
};

// ADDRESS: FIRMWAREEXE 0x00038654
// SYMBOL: _GLOBAL__sub_I__ZN10LcdDisplayC2Ev
LcdDisplay::LcdDisplay() {}

// ADDRESS: FIRMWAREEXE 0x001a99e0
// SYMBOL: _ZN10LcdDisplay18setLcdDisplayLevelEi
void LcdDisplay::setLcdDisplayLevel(int level) {
    QString cmd = "echo " + QString().number(level) + " > /sys/kernel/debug/dispdbg/param";
    system(cmd.toStdString().c_str());
    system("echo 1 > /sys/kernel/debug/dispdbg/start");
}
