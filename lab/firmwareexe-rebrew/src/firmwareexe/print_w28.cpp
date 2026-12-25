#include <memory>
#include <stdint.h>
#include <string>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

static const char _rodata_anchor_print_w28[] = "x";
extern "C" const char *_get_rodata_anchor_print_w28() { return _rodata_anchor_print_w28; }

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
    int m_f20;               // +0x20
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

class SerialObject {
public:
    QString getRecoveryExcludeObjects();
    void setRecoveryExcludeObjects(const QString &objects);
    void setChamberFanControl(float value);
    void setAsynGcodeAdjustChamberFan(QString cmd, QString value);
};

namespace Ui {
class Print {
public:
    uint8_t pad00[0x1ac];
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
    uint8_t pad9b[0xab - 0x9b];
    bool m_ab;                          // +0xab
    uint8_t padac[0x110 - 0xac];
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
    void resetChamberFan();
    void saveExcludeObjectsToRecovery();
    void restoreRecoveryExcludeObjects();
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
    QString dir = QString("/data/camera/jpeg") + "/" + baseName;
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
        QString("SET_FAN_SPEED FAN=chamber_fan SPEED=") + QString().number(m_chamberFan),
        QString().number(m_chamberFan));
    if (m_chamberFan > 0.0f) {
        FanRunInfo::getInstance()->getFanInfo().isChamberFanOpen = true;
    } else {
        FanRunInfo::getInstance()->getFanInfo().isChamberFanOpen = false;
    }
    update();
}

// ADDRESS: FIRMWAREEXE 0x0013b2f8
// SYMBOL: _ZN5Print28saveExcludeObjectsToRecoveryEv
void Print::saveExcludeObjectsToRecovery()
{
    if (!m_serial) {
        return;
    }
    QStringList names;
    for (int i = 0; i < m_exclude.size(); ++i) {
        if (!m_exclude.at(i).b_10) {
            continue;
        }
        QString name = QString().fromStdString(m_exclude.at(i).s_0).trimmed();
        if (name.isEmpty() || name.contains(",") || name.contains("\r") || name.contains("\n")) {
#line 3567 "../source/UI/print.cpp"
            qWarning() << __FUNCTION__ << __LINE__ << " invalid exclude object name: " << name;
            continue;
        }
        names.append(name);
    }
    m_serial->setRecoveryExcludeObjects(names.join(","));
#line 3573 "../source/UI/print.cpp"
    qDebug() << __FUNCTION__ << __LINE__ << " dumpExcludeObjects: " << names.join(",");
}

// ADDRESS: FIRMWAREEXE 0x0013b74c
// SYMBOL: _ZN5Print29restoreRecoveryExcludeObjectsEv
void Print::restoreRecoveryExcludeObjects()
{
    if (!m_serial) {
        return;
    }
    QString raw = m_serial->getRecoveryExcludeObjects();
    if (raw.trimmed().isEmpty()) {
#line 3584 "../source/UI/print.cpp"
        qDebug() << __FUNCTION__ << __LINE__ << " no exclude object record";
        return;
    }
    QStringList names = raw.split(",", QString::KeepEmptyParts, Qt::CaseSensitive);
    int restoreCount = 0;
    for (int i = 0; i < names.size(); ++i) {
        QString name = names.at(i).trimmed();
        if (name.isEmpty()) {
            continue;
        }
        bool found = false;
        for (int j = 0; j < m_exclude.size(); ++j) {
            if (QString().fromStdString(m_exclude.at(j).s_0).trimmed() == name) {
                EXCLUDE_OBJECT obj = m_exclude.at(j);
                obj.b_04 = true;
                m_exclude[j] = obj;
                ++restoreCount;
                found = true;
                break;
            }
        }
        if (!found) {
#line 3607 "../source/UI/print.cpp"
            qWarning() << __FUNCTION__ << __LINE__ << " exclude object not found: " << name;
        }
    }
    if (restoreCount > 0) {
        m_hasExclude = true;
    }
#line 3614 "../source/UI/print.cpp"
    qDebug() << __FUNCTION__ << __LINE__ << " restoreCount: " << restoreCount;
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
            QString cancelMsg = tr("Cancel printing...");
            if (OneLableDialog::instOneLableDialog) {
                OneLableDialog::instOneLableDialog->setLabelText(cancelMsg);
            } else {
                OneLableDialog::instOneLableDialog = new OneLableDialog(cancelMsg, 0);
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
