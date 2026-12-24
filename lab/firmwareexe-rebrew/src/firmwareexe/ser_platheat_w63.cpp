#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

static const char *__attribute__((used)) s_ser_platheat_w63_rodata_anchor() { return __func__; }

enum APIType {
    API_TYPE_0 = 0
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    float getBedRealTemp();
};

class SerialObject : public QObject {
public:
    unsigned char pad08[0xb0 - 0x08];
    bool m_flagB0; // +0xb0
    unsigned char padB1[0x156 - 0xb1];
    bool m_b156;   // +0x156

    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_TYPE_0, bool b2 = false, bool b3 = false);
    void setPlatformHeat(int temp);
};

// ADDRESS: FIRMWAREEXE 0x000bdb28
// SYMBOL: _ZN12SerialObject15setPlatformHeatEi
void SerialObject::setPlatformHeat(int temp)
{
    if (MainWindow::instMainWindow->getBedRealTemp() < -10.0f) {
        qDebug() << "../source/serial/SerialObject.cpp" << __func__ << " nozzle temp < -10";
        sendGcodeCmd("M140 S0", false, API_TYPE_0, false, false);
        return;
    }
    if (m_flagB0) {
        m_b156 = false;
        QString str;
        sendGcodeCmd("M140 S" + QString::number(temp), false, API_TYPE_0, false, false);
    } else {
        QString str;
        sendGcodeCmd("M140 S" + QString::number(temp), false, API_TYPE_0, false, false);
    }
}
