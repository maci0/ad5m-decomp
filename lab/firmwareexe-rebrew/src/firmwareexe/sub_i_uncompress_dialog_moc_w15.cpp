#include <QtCore/QObject>
#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <string>

static const std::string LIB_NAME("Paho MQTT C++ (mqttpp) v. 1.2");
static const std::string COPYRIGHT("Copyright (c) 2013-2020 Frank Pagliughi");

class UncompressDialog : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

void UncompressDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a) {
    (void)_o; (void)_c; (void)_id; (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0003aaa0
// SYMBOL: _GLOBAL__sub_I__ZN16UncompressDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
static void _sub_i_anchor() {}
