#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <unistd.h>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QStringList>

struct PrintContinueConfig {
    QString powerFlag;
    QString fileName;
    QString position;
    QString position2;
    int lineNum;
    float zOffset;
    float eOffset;
    int speedOffset;
    int nozzleLeftTemp;
    int nozzleRightTemp;
    int bedTemp;
    int chamberTemp;
    int extruderUsed;
    QString polarId;
    QString leftFan;
    QString rightFan;
    QString chamberFan;
    QString clearFan;
    QString zAdjust;
    int gcodeTime;
    QString appJobId;
    QString appThum;
    QString absolute_extrude;
    QString levelPrint;
    int platerId;
    int filePos;
    QString excludeObjects;
};

class CPowerSavingModeFile {
public:
    CPowerSavingModeFile();
    ~CPowerSavingModeFile();
    int setPowerSavingMode(PrintContinueConfig cfg);
    int getPowerSavingMode(PrintContinueConfig &cfg);

private:
    QFile m_file;
    QMutex m_mutex;
};

static const QString ICON_PATH = ":/res/icon/";

// UNPROMOTED-CTX: _Z19PowerSavingModeFilev
CPowerSavingModeFile &PowerSavingModeFile() {
    static CPowerSavingModeFile PowerSavingModeFile;
    return PowerSavingModeFile;
}

// UNPROMOTED-CTX: _ZN20CPowerSavingModeFileC1Ev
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

// UNPROMOTED-CTX: _ZN20CPowerSavingModeFileD1Ev
CPowerSavingModeFile::~CPowerSavingModeFile() {
    qCritical() << "../source/config/powerSavingModeFile.cpp" << __func__ << 58;
}

// ADDRESS: FIRMWAREEXE 0x0012b3a8
// SYMBOL: _ZN20CPowerSavingModeFile18getPowerSavingModeER19PrintContinueConfig
int CPowerSavingModeFile::getPowerSavingMode(PrintContinueConfig &cfg)
{
    qDebug() << "../source/config/powerSavingModeFile.cpp" << __func__;

    QMutexLocker locker(&m_mutex);
    m_file.open(QIODevice::ReadOnly);

    QString powerFlag = m_file.readLine().trimmed();
    cfg.powerFlag = powerFlag.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed();

    QString fileName = m_file.readLine().trimmed();
    cfg.fileName = fileName.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed();

    QString lineNum = m_file.readLine().trimmed();
    cfg.lineNum = lineNum.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toInt();

    QString zOffset = m_file.readLine().trimmed();
    cfg.zOffset = zOffset.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();

    QString eOffset = m_file.readLine().trimmed();
    cfg.eOffset = eOffset.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();

    QString speedOffset = m_file.readLine().trimmed();
    cfg.speedOffset = speedOffset.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toInt();

    QString nozzleLeftTemp = m_file.readLine().trimmed();
    cfg.nozzleLeftTemp = nozzleLeftTemp.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toInt();

    QString nozzleRightTemp = m_file.readLine().trimmed();
    cfg.nozzleRightTemp = nozzleRightTemp.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toInt();

    QString bedTemp = m_file.readLine().trimmed();
    cfg.bedTemp = bedTemp.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toInt();

    QString chamberTemp = m_file.readLine().trimmed();
    cfg.chamberTemp = chamberTemp.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toInt();

    QString extruderUsed = m_file.readLine().trimmed();
    cfg.extruderUsed = extruderUsed.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toInt();

    QString polarId = m_file.readLine().trimmed();
    cfg.polarId = polarId.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed();

    QString leftFan = m_file.readLine().trimmed();
    cfg.leftFan = leftFan.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed();

    QString rightFan = m_file.readLine().trimmed();
    cfg.rightFan = rightFan.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed();

    QString chamberFan = m_file.readLine().trimmed();
    cfg.chamberFan = chamberFan.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed();

    QString clearFan = m_file.readLine().trimmed();
    cfg.clearFan = clearFan.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed();

    QString zAdjust = m_file.readLine().trimmed();
    cfg.zAdjust = zAdjust.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed();

    QString gcodeTime = m_file.readLine().trimmed();
    cfg.gcodeTime = gcodeTime.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toInt();

    QString levelPrint = m_file.readLine().trimmed();
    cfg.levelPrint = levelPrint.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed();

    QString appJobId = m_file.readLine().trimmed();
    cfg.appJobId = appJobId.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed();

    QString appThum = m_file.readLine().trimmed();
    cfg.appThum = appThum.section(QRegExp("[:]"), 1, -1, QString::SectionSkipEmpty).trimmed();

    QString absolute_extrude = m_file.readLine().trimmed();
    cfg.absolute_extrude = absolute_extrude.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed();

    QString platerId = m_file.readLine().trimmed();
    cfg.platerId = platerId.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toInt();

    QString filePos = m_file.readLine().trimmed();
    cfg.filePos = filePos.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toInt();

    QString position = m_file.readLine().trimmed();
    cfg.position = position.split("position:").last();

    QString position2 = m_file.readLine().trimmed();
    cfg.position2 = position2.split("position2:").last();

    QString excludeObjects = m_file.readLine().trimmed();
    cfg.excludeObjects = excludeObjects.split("excludeObjects:").last();

    m_file.close();
    qDebug() << "../source/config/powerSavingModeFile.cpp" << __func__;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00129314
// SYMBOL: _ZN20CPowerSavingModeFile18setPowerSavingModeE19PrintContinueConfig
int CPowerSavingModeFile::setPowerSavingMode(PrintContinueConfig cfg)
{
    QMutexLocker locker(&m_mutex);

    QString powerFlag = "PowerFlag:" + cfg.powerFlag + "\r\n";
    QString fileName = "FileName:" + cfg.fileName + "\r\n";
    QString lineNum = "LineNum:" + QString("%1").number(cfg.lineNum) + "\r\n";
    QString zOffset = "zOffset:" + QString("%1").arg(cfg.zOffset) + "\r\n";
    QString eOffset = "eOffset:" + QString("%1").arg(cfg.eOffset) + "\r\n";
    QString speedOffset = "speedOffset:" + QString("%1").number(cfg.speedOffset) + "\r\n";
    QString nozzleLeftTemp = "NozzleLeftTemp:" + QString("%1").number(cfg.nozzleLeftTemp) + "\r\n";
    QString nozzleRightTemp = "NozzleRightTemp:" + QString("%1").number(cfg.nozzleRightTemp) + "\r\n";
    QString bedTemp = "BedTemp:" + QString("%1").number(cfg.bedTemp) + "\r\n";
    QString chamberTemp = "ChamberTemp:" + QString("%1").number(cfg.chamberTemp) + "\r\n";
    QString extruderUsed = "extruderUsed:" + QString("%1").number(cfg.extruderUsed) + "\r\n";
    QString polarId = "polarId:" + cfg.polarId + "\r\n";
    QString leftFan = "leftFan:" + cfg.leftFan + "\r\n";
    QString rightFan = "rightFan:" + cfg.rightFan + "\r\n";
    QString chamberFan = "chamberFan:" + cfg.chamberFan + "\r\n";
    QString clearFan = "clearFan:" + cfg.clearFan + "\r\n";
    QString zAdjust = "zAdjust:" + cfg.zAdjust + "\r\n";
    QString gcodeTime = "gcodeTime:" + QString("%1").number(cfg.gcodeTime) + "\r\n";
    QString levelPrint = "levelPrint:" + cfg.levelPrint + "\r\n";
    QString appJobId = "appJobId:" + cfg.appJobId + "\r\n";
    QString appThum = "appThum:" + cfg.appThum + "\r\n";
    QString absolute_extrude = "absolute_extrude:" + cfg.absolute_extrude + "\r\n";
    QString platerId = "platerId:" + QString("%1").number(cfg.platerId) + "\r\n";
    QString filePos = "filePos:" + QString("%1").number(cfg.filePos) + "\r\n";
    QString position = "position:" + cfg.position + "\r\n";
    QString position2 = "position2:" + cfg.position2 + "\r\n";
    QString excludeObjects = "excludeObjects:" + cfg.excludeObjects + "\r\n";

    QString content = powerFlag + fileName + lineNum + zOffset + eOffset + speedOffset +
                      nozzleLeftTemp + nozzleRightTemp + bedTemp + chamberTemp + extruderUsed +
                      polarId + leftFan + rightFan + chamberFan + clearFan + zAdjust + gcodeTime +
                      levelPrint + appJobId + appThum + absolute_extrude + platerId + filePos +
                      position + position2 + excludeObjects;

    int fd = open("/opt/config/PowerOff", O_RDWR | O_CREAT | O_TRUNC | O_SYNC);
    if (fd == -1) {
        qCritical() << "open: " << strerror(errno);
        return -1;
    }

    int ret = write(fd, content.toUtf8().data(), content.toUtf8().size());
    if (ret == -1) {
        qCritical() << "write: " << strerror(errno);
        close(fd);
        return -1;
    }

    close(fd);
    sync();
    return ret;
}
