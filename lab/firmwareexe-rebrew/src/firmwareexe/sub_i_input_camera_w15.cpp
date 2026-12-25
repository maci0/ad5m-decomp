#include <iostream>
#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

#include <string>

static const std::string LIB_NAME("Paho MQTT C++ (mqttpp) v. 1.2");
static const std::string COPYRIGHT("Copyright (c) 2013-2020 Frank Pagliughi");

struct global_control_camera;
class QObject;

class InputCamera {
public:
    InputCamera(global_control_camera *ctrl, QObject *parent);
};

// ADDRESS: FIRMWAREEXE 0x00038cf4
// SYMBOL: _GLOBAL__sub_I__ZN11InputCameraC2EP21global_control_cameraP7QObject
InputCamera::InputCamera(global_control_camera *ctrl, QObject *parent) {
    (void)ctrl;
    (void)parent;
}
