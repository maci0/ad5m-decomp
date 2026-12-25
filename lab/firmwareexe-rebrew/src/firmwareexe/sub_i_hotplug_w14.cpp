#include <iostream>

class QObject;

class HotPlug {
public:
    HotPlug(QObject *parent);
};

// ADDRESS: FIRMWAREEXE 0x00036220
// SYMBOL: _GLOBAL__sub_I__ZN7HotPlugC2EP7QObject
HotPlug::HotPlug(QObject *parent) {
    (void)parent;
}
