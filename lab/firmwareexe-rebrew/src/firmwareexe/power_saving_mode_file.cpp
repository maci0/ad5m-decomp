#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QMutex>
#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class CPowerSavingModeFile {
public:
    CPowerSavingModeFile();
    ~CPowerSavingModeFile();

private:
    QFile m_file;
    QMutex m_mutex;
};

// ADDRESS: FIRMWAREEXE 0x0012ae00
// SYMBOL: _ZN20CPowerSavingModeFileD1Ev
CPowerSavingModeFile::~CPowerSavingModeFile() {
    qCritical() << "../source/config/powerSavingModeFile.cpp" << __func__ << 58;
}

// ADDRESS: FIRMWAREEXE 0x0012af9c
// SYMBOL: _ZN20CPowerSavingModeFileC1Ev
CPowerSavingModeFile::CPowerSavingModeFile() {
    qCritical() << "../source/config/powerSavingModeFile.cpp" << __func__ << 20;
    m_file.setFileName("/opt/config/PowerOff");
    if (!m_file.exists()) {
        m_file.open(QIODevice::WriteOnly);
        m_file.write("PowerFlag:OFF\r\n");
        m_file.write("FileName:0\r\n");
        m_file.write("LineNum:0\r\n");
        m_file.write("zOffset:0.0\r\n");
        m_file.write("eOffset:0.0\r\n");
        m_file.write("speedOffset:100\r\n");
        m_file.write("NozzleLeftTemp:0\r\n");
        m_file.write("NozzleRightTemp:0\r\n");
        m_file.write("BedTemp:0\r\n");
        m_file.write("ChamberTemp:0\r\n");
        m_file.write("extruderUsed:0\r\n");
        m_file.write("polarId:0\r\n");
        m_file.write("leftFan:0\r\n");
        m_file.write("rightFan:0\r\n");
        m_file.write("chamberFan:0\r\n");
        m_file.write("clearFan:0\r\n");
        m_file.write("zAdjust:0\r\n");
        m_file.write("gcodeTime:0\r\n");
        m_file.write("levelPrint:OFF\r\n");
        m_file.write("appJobId:12345678\r\n");
        m_file.write("appThum:0\r\n");
        m_file.write("absolute_extrude:M82\r\n");
        m_file.write("platerId:-1\r\n");
        m_file.write("filePos:0\r\n");
        m_file.write("position:0\r\n");
        m_file.write("position2:0\r\n");
        m_file.write("excludeObjects:\r\n");
        m_file.flush();
        m_file.close();
    }
}
