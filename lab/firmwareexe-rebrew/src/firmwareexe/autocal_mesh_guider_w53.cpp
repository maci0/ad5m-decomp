#include <stdint.h>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>

static const char *__attribute__((used)) s_autocal_mesh_guider_w53_rodata_anchor() { return __func__; }

enum APIType {
    API_TYPE_0 = 0
};

class SerialObject : public QObject {
public:
    void setPlatformHeat(int temp);
    void setRightNozzleTemp(int temp);
    bool waitArriveTemperature(bool b0, bool isNozzle, bool isBed);
    bool checkLevelPinStatus();
    QString sendGcodeCmd(QString cmd, bool b1, APIType api, bool b2, bool b3);
    QString cmdBedCalibration();
};

class GuiderLevelPrint : public QDialog {
public:
    void *ui;                 // +0x14
    SerialObject *m_serial;   // +0x18
    uint8_t pad_1c[0x138];    // +0x1c..+0x153
    int m_154;                // +0x154
    int m_158;                // +0x158
    bool m_hasZ;              // +0x15c
    bool m_singleZ;           // +0x15d
    uint8_t pad_15e[2];       // +0x15e..+0x15f
    float m_zVal;             // +0x160
    bool m_164;               // +0x164

    void sig_doAutoCalibrationMesh(QString msg);
    void doAutoCalibrationMesh();
};

// ADDRESS: FIRMWAREEXE 0x00194c20
// SYMBOL: _ZN16GuiderLevelPrint21doAutoCalibrationMeshEv
void GuiderLevelPrint::doAutoCalibrationMesh()
{
    m_hasZ = false;
    m_singleZ = true;
    m_zVal = 0.0f;
    m_serial->setPlatformHeat(60);
    sleep(2);
    while (!m_serial->waitArriveTemperature(false, false, true)) {
        sleep(1);
    }
    m_serial->setRightNozzleTemp(230);
    sleep(2);
    while (!m_serial->waitArriveTemperature(false, true, false)) {
        sleep(1);
    }
    m_serial->checkLevelPinStatus();
    sleep(1);
    QString ret = m_serial->sendGcodeCmd("PROBE_CALIBRATE", true, API_TYPE_0, false, false);
    if (ret.contains("No trigger") || ret.contains("Probe triggered prior to movement") || ret.contains("!!")) {
        sig_doAutoCalibrationMesh(ret);
        return;
    }
    do {
        sleep(1);
    } while (!m_hasZ);
    m_hasZ = false;
    m_singleZ = false;
    qDebug() << __func__ << "probe calibrate z: " << m_zVal;
    m_serial->sendGcodeCmd("ABORT", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M106 P0 S255", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G92 E0", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X-10 F3000", true, API_TYPE_0, false, false);
    float z = m_zVal + 0.15;
    m_serial->sendGcodeCmd("G1 X-10 Y111 Z" + QString().number(z) + " F3000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X20 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X20 Y110 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X0 Y110 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X0 Y109 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X20 Y109 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X-10 Y108 F1200", true, API_TYPE_0, false, false);
    float z2 = z - 0.1;
    m_serial->sendGcodeCmd("G1 Z" + QString().number(z2) + " F3000", true, API_TYPE_0, false, false);
    m_serial->setRightNozzleTemp(120);
    sleep(2);
    while (!m_serial->waitArriveTemperature(false, true, false)) {
        sleep(1);
    }
    sleep(1);
    m_158 = m_154;
    m_serial->sendGcodeCmd("G1 X-20 Y107 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 Z5 F6000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    m_serial->checkLevelPinStatus();
    sleep(1);
    m_164 = false;
    ret = m_serial->cmdBedCalibration();
    sig_doAutoCalibrationMesh(ret);
}
