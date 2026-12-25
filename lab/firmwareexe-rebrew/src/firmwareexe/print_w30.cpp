#include <memory>
#include <stdint.h>
#include <string>
#include <unistd.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

static const char _rodata_anchor_print_w30[] = "x";
extern "C" const char *_get_rodata_anchor_print_w30() { return _rodata_anchor_print_w30; }

namespace ffsdk {
class Mutex {
public:
    void lock();
    void unlock();
};
class MutexLocker {
public:
    MutexLocker(Mutex *m);
    ~MutexLocker();
private:
    Mutex *m_mutex;
};
class FileManager {
public:
    static bool exists(const std::string &path);
    static bool removeDir(const std::string &path, bool recursive);
    static bool mkdir(const std::string &path);
};
} // namespace ffsdk

enum Enum_Print_State {
    Print_State_None = 0,
    Print_State_Heating = 1,
    Print_State_Play = 2,
    Print_State_Pause = 3,
    Print_State_Paused = 4,
    Print_State_Resuming = 5,
    Print_State_Stop = 6,
    Print_State_Complete = 7
};

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

struct EXCLUDE_OBJECT {
    std::string s_0; // +0x00
    bool b_04;       // +0x04
    struct {
        int a;
        int b;
    } p_08;          // +0x08
    bool b_10;       // +0x10
    std::string s_1; // +0x14
};

struct FanInfo {
    uint8_t pad00[2];
    bool isChamberFanOpen; // +0x02
    bool isFanOpen;        // +0x03
    bool isLedOpen;        // +0x04
    bool isTvocFanOpen;    // +0x05
};

class FanRunInfo {
public:
    static ffsdk::Mutex m_mutex;
    static std::unique_ptr<FanRunInfo> m_instance;
    uint8_t pad00[0x24];
    FanRunInfo();
    ~FanRunInfo();
    static FanRunInfo *getInstance() {
        if (!m_instance) {
            ffsdk::MutexLocker locker(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new FanRunInfo());
            }
        }
        return m_instance.get();
    }
    FanInfo &getFanInfo();
};

struct PrintSetInfo {
    std::string m_s0;        // +0x00
    float m_progress;        // +0x04
    int m_f08;               // +0x08
    int m_layer;             // +0x0c
    int m_f10;               // +0x10
    int m_f14;               // +0x14
    int m_f18;               // +0x18
    int m_f1c;               // +0x1c
    float m_zOffset;         // +0x20
    int m_chamberFan;        // +0x24
    int m_f28;               // +0x28
    int m_f2c;               // +0x2c
    std::string m_s1;        // +0x30
    std::string m_s2;        // +0x34
};

class LcdProtect : public QDialog {
public:
    static LcdProtect *instLcdProtect;
};

class OneLableDialog : public QDialog {
public:
    static OneLableDialog *instOneLableDialog;
    OneLableDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
    uint8_t pad14[0x1c - 0x14];
};

class SelectDialog : public QDialog {
public:
    static SelectDialog *instSelectDialog;
    SelectDialog(Icon_Type icon, QString msg, QString yesText, QString noText, QWidget *parent = 0);
    void setLabelText(QString text);
    uint8_t pad14[0x18 - 0x14];
};

enum APIType {
    API_TYPE_0 = 0
};

class Config {
public:
    void setzProbeOffset(float offset);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();
void deleteLevelPrintData();

class SerialObject {
public:
    QString getRecoveryExcludeObjects();
    void setRecoveryExcludeObjects(const QString &objects);
    void setChamberFanControl(float value);
    void setAsynGcodeAdjustChamberFan(QString cmd, QString value);
    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_TYPE_0, bool b2 = false, bool b3 = false);
    void setAsynGcodeAdjustZ(QString cmd);
    void setzAdjustPrinting(QString value);
};

namespace Ui {
class Print {
public:
    uint8_t pad00[0x178];
    QLabel *label_zOffset;    // +0x178
    uint8_t pad17c[0x1ac - 0x17c];
    QLabel *label_chamberFan; // +0x1ac
};
} // namespace Ui

class Print : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    uint8_t pad14[0x2c - 0x14];
    Ui::Print *ui;                      // +0x2c
    bool m_isCancel;                    // +0x30
    uint8_t pad31[0x38 - 0x31];
    ffsdk::Mutex m_mutex;               // +0x38
    uint8_t pad39[0x54 - 0x39];
    QString m_fileName;                 // +0x54
    uint8_t pad58[0x60 - 0x58];
    SerialObject *m_serial;             // +0x60
    uint8_t pad64[0x65 - 0x64];
    bool m_prepared;                    // +0x65
    uint8_t pad66[0x9a - 0x66];
    bool m_isRecovery;                  // +0x9a
    bool m_isLevelPrintRecovery;        // +0x9b
    uint8_t pad9c[0xab - 0x9c];
    bool m_ab;                          // +0xab
    uint8_t padac[0xbc - 0xac];
    float m_zOffset;                    // +0xbc
    float m_zAdjust;                    // +0xc0
    uint8_t padc4[0x110 - 0xc4];
    Enum_Print_State m_printState;      // +0x110
    uint8_t pad114[0x3e4 - 0x114];
    float m_chamberFan;                 // +0x3e4
    uint8_t pad3e8[0x424 - 0x3e8];
    QList<EXCLUDE_OBJECT> m_exclude;    // +0x424
    bool m_hasExclude;                  // +0x428

    void showPrintState(Enum_Print_State state);
    void doCancelPrint();
    void getPrintSetInfo(PrintSetInfo &info);
    void setPrintSetInfo(PrintSetInfo &info);

    void makeJpgDir();
    void resetZOffset();
    void resetChamberFan();
    void clearLevelPrintData();
    void on_stop_clicked();
};

// UNPROMOTED: FIRMWAREEXE 0x00136cbc
// UNPROMOTED_SYMBOL: _ZN5Print10makeJpgDirEv
void Print::makeJpgDir()
{
    QFileInfo fi(m_fileName);
    QString baseName = fi.baseName().trimmed();
    if (baseName.contains(" ")) {
        baseName.replace(" ", " ");
    }
    QString dir = QString("/data/camera/jpeg") + QString("/") + baseName;
    if (ffsdk::FileManager::exists(dir.toStdString())) {
        if (m_isRecovery) {
            qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "Recovery Print Not removeDir";
        } else {
            ffsdk::FileManager::removeDir(dir.toStdString(), true);
            if (!ffsdk::FileManager::mkdir(dir.toStdString())) {
                qCritical() << "../source/UI/print.cpp" << __FUNCTION__ << "create video folder:" << dir << "\n";
            }
        }
    } else {
        ffsdk::FileManager::mkdir(dir.toStdString());
    }
}

// UNPROMOTED: FIRMWAREEXE 0x0013a510
// UNPROMOTED_SYMBOL: _ZN5Print15resetChamberFanEv
void Print::resetChamberFan()
{
    if (m_chamberFan < 0.1) {
        m_chamberFan = 0.0f;
    } else if (m_chamberFan > 1.0f) {
        m_chamberFan = 1.0f;
    }
    qDebug() << __FUNCTION__ << "chamberFan:" << m_chamberFan;
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_chamberFan = (int)(m_chamberFan * 100.0f);
    setPrintSetInfo(info);
    m_serial->setChamberFanControl(m_chamberFan);
    ui->label_chamberFan->setText(QString().number((int)(m_chamberFan * 100.0f)) + "%");
    m_serial->setAsynGcodeAdjustChamberFan(
        "SET_FAN_SPEED FAN=chamber_fan SPEED=" + QString().number(m_chamberFan),
        QString().number(m_chamberFan));
    if (m_chamberFan > 0.0f) {
        FanRunInfo::getInstance()->getFanInfo().isChamberFanOpen = true;
    } else {
        FanRunInfo::getInstance()->getFanInfo().isChamberFanOpen = false;
    }
    update();
}

// UNPROMOTED: FIRMWAREEXE 0x00143234
// UNPROMOTED_SYMBOL: _ZN5Print15on_stop_clickedEv
void Print::on_stop_clicked()
{
    m_mutex.lock();
    showPrintState(m_printState);
    if (m_printState == Print_State_Stop || m_isCancel) {
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "has cancel";
        m_mutex.unlock();
        return;
    }
    if (LcdProtect::instLcdProtect) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents();
    }
    if (!m_prepared) {
        QString msg = tr("Are you sure cancel the print ?");
        if (SelectDialog::instSelectDialog) {
            SelectDialog::instSelectDialog->setLabelText(QString(msg));
        } else {
            SelectDialog::instSelectDialog = new SelectDialog(
                Icon_Type_1, QString(msg), QObject::tr("Yes"), QObject::tr("No"), 0);
        }
        m_mutex.unlock();
        int ret = SelectDialog::instSelectDialog->exec();
        QCoreApplication::processEvents();
        if (ret == QDialog::Accepted) {
            m_printState = Print_State_Stop;
            m_ab = true;
            m_isCancel = true;
            if (OneLableDialog::instOneLableDialog) {
                OneLableDialog::instOneLableDialog->setLabelText(tr("Cancel printing..."));
            } else {
                OneLableDialog::instOneLableDialog = new OneLableDialog(tr("Cancel printing..."), 0);
            }
            OneLableDialog::instOneLableDialog->setVisible(true);
            m_mutex.unlock();
        }
        m_mutex.unlock();
    } else {
        m_mutex.unlock();
        QString msg = tr("Are you sure cancel the print ?");
        if (SelectDialog::instSelectDialog) {
            SelectDialog::instSelectDialog->setLabelText(QString(msg));
        } else {
            SelectDialog::instSelectDialog = new SelectDialog(
                Icon_Type_1, QString(msg), QObject::tr("Yes"), QObject::tr("No"), 0);
        }
        int ret = SelectDialog::instSelectDialog->exec();
        QCoreApplication::processEvents();
        if (ret == QDialog::Accepted) {
            m_isCancel = true;
            doCancelPrint();
        }
    }
}

// UNPROMOTED: FIRMWAREEXE 0x00139f3c
// UNPROMOTED_SYMBOL: _ZN5Print12resetZOffsetEv
void Print::resetZOffset()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "==================" << m_zOffset;
    if (m_zOffset < -5.0f) {
        m_zOffset = -5.0f;
    } else if (m_zOffset > 5.0f) {
        m_zOffset = 5.0f;
    }
    m_serial->setAsynGcodeAdjustZ(
        "SET_GCODE_OFFSET Z=" + QString().number(m_zOffset, 'f', 3) + " MOVE=1");
    qDebug() << __FUNCTION__ << "send offset : " << m_zOffset << " adjust: " << m_zAdjust;
    if (m_zOffset != 0.0f && m_zOffset < 0.009999 && m_zOffset > -0.00999) {
        m_zOffset = 0.0f;
    }
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_zOffset = m_zOffset + m_zAdjust;
    setPrintSetInfo(info);
    ui->label_zOffset->setText(QString().number(m_zOffset + m_zAdjust, 'f', 3) + "mm");
    m_serial->setzAdjustPrinting(QString().number(m_zOffset + m_zAdjust, 'f', 3));
    getConfigFile()->configFile()->setzProbeOffset(m_zOffset + m_zAdjust);
    update();
}

// ADDRESS: FIRMWAREEXE 0x001415dc
// SYMBOL: _ZN5Print19clearLevelPrintDataEv
void Print::clearLevelPrintData()
{
    m_serial->sendGcodeCmd(QString("BED_MESH_PROFILE REMOVE=default"), true, API_TYPE_0, false, false);
    qDebug() << __FUNCTION__ << "m_isRecovery: " << m_isRecovery << "m_isLevelPrintRecovery:" << m_isLevelPrintRecovery;
    if (m_isRecovery && m_isLevelPrintRecovery) {
        deleteLevelPrintData();
    }
    QFile file("/opt/config/levelPrint.cfg");
    if (file.exists()) {
        file.remove();
        sync();
    }
}
