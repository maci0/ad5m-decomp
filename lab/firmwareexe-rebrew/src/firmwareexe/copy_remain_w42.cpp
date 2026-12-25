// Wave 42 copy-remain-w42
// Targets (linaro-arm-4.9.4-g++):
//   0x00069128 (2392 B) _ZN12ShowFileList17buildCopyTaskListEv
//   0x0016e064 (2646 B) _ZN17ShowCameraPicture17buildCopyTaskListEv
//   0x00190c38 (2672 B) _ZN16GuiderLevelPrint12doRemainTimeEv

#include <stdint.h>
#include <unistd.h>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QObject>
#include <QtCore/QPair>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>

// Push __FUNCTION__ off .rodata+0x00 so GCC emits ldr r1, [pc, #imm] instead of movw/movt.
static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

namespace ffsdk {
struct FileInfo {
    int type;
    int field_04;
    int field_08;
    std::string path;
    std::string name;
};

class FileManager {
public:
    static bool exists(const std::string &path);
    static int mkdir(const std::string &path);
    static int entryList(std::vector<FileInfo> &out, const std::string &path,
                         bool a, bool b, bool c,
                         const std::string &d,
                         const std::vector<std::string> &suffix);
};
} // namespace ffsdk

enum ShowFilesFromWhere {
    SHOW_FILES_LOCAL = 1
};

class ShowFileList : public QDialog {
public:
    QList<QString> m_selectedList;          // +0x14
    QList<QPair<QString, QString> > m_pairList; // +0x18
    uint8_t pad_1c[0x2c - 0x1c];
    ShowFilesFromWhere m_fromWhere;         // +0x2c

    QString copyDestRoot();
    long long buildCopyTaskList();
};

class ShowCameraPicture : public QDialog {
public:
    uint8_t pad_14[0x18 - 0x14];
    QList<QString> m_selectedList;          // +0x18
    QList<QPair<QString, QString> > m_pairList; // +0x1c

    std::vector<std::string> currentSuffix();
    long long buildCopyTaskList();
};

class SerialObject {
public:
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
};

namespace Ui {
class GuiderLevelPrint {
public:
    uint8_t pad_00[0x24];
    QLabel *label_24; // +0x24
};
} // namespace Ui

class GuiderLevelPrint : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    Ui::GuiderLevelPrint *ui; // +0x14
    SerialObject *m_serial;   // +0x18
    uint8_t pad_1c[0x150 - 0x1c];
    QTimer *m_timer;          // +0x150
    int m_remainTime;         // +0x154
    uint8_t pad_158[0x164 - 0x158];
    bool m_bool_164;          // +0x164

    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    void doRemainTime();
};

// UNPROMOTED: FIRMWAREEXE 0x00069128
// UNPROMOTED_SYMBOL: _ZN12ShowFileList17buildCopyTaskListEv
long long ShowFileList::buildCopyTaskList() {
    m_pairList.clear();
    QString destRoot = copyDestRoot();
    if (destRoot.isEmpty()) {
        qCritical() << __FUNCTION__ << 1128 << "dest root empty, fromWhere:" << m_fromWhere;
        return -1;
    }
    std::vector<std::string> suffixs;
    suffixs.push_back(std::string(".g"));
    suffixs.push_back(std::string(".gx"));
    suffixs.push_back(std::string(".gcode"));
    suffixs.push_back(std::string(".3mf"));
    QList<QPair<QString, QString> > queue;
    for (int i = 0; i < m_selectedList.size(); ++i) {
        queue.append(qMakePair(m_selectedList.at(i), destRoot));
    }
    long long totalBytes = 0;
    while (!queue.isEmpty()) {
        QPair<QString, QString> item = queue.takeFirst();
        QString src = item.first;
        QString dstDir = item.second;
        if (src.isEmpty() || dstDir.isEmpty()) {
            continue;
        }
        QFileInfo fi(src);
        if (!fi.exists()) {
            qCritical() << __FUNCTION__ << 1156 << "src not exist, skip:" << src;
            continue;
        }
        if (!fi.isDir()) {
            if (m_pairList.size() >= 5000) {
                qCritical() << __FUNCTION__ << 1161 << "task count limit:" << 5000;
                return -1;
            }
            QString dstPath = dstDir + "/" + fi.fileName();
            m_pairList.append(qMakePair(src, dstPath));
            totalBytes += fi.size();
        } else {
            std::vector<ffsdk::FileInfo> children;
            if (ffsdk::FileManager::entryList(children, src.toStdString(), false, false, false, "", suffixs) != 0) {
                qCritical() << __FUNCTION__ << 1171 << "entryList fail:" << src;
                return -1;
            }
            for (size_t i = 0; i < children.size(); ++i) {
                queue.append(qMakePair(QString().fromStdString(children[i].path), dstDir));
            }
        }
    }
    qDebug() << __FUNCTION__ << 1178 << "task count:" << m_pairList.size() << "total bytes:" << totalBytes;
    return totalBytes;
}

// UNPROMOTED: FIRMWAREEXE 0x0016e064
// UNPROMOTED_SYMBOL: _ZN17ShowCameraPicture17buildCopyTaskListEv
long long ShowCameraPicture::buildCopyTaskList() {
    m_pairList.clear();
    std::vector<std::string> suffix = currentSuffix();
    QList<QPair<QString, QString> > queue;
    for (int i = 0; i < m_selectedList.size(); ++i) {
        queue.append(qMakePair(m_selectedList.at(i), QString("/media")));
    }
    long long totalBytes = 0;
    while (!queue.isEmpty()) {
        QPair<QString, QString> item = queue.takeFirst();
        QString src = item.first;
        QString dstDir = item.second;
        if (src.isEmpty() || dstDir.isEmpty()) {
            continue;
        }
        QFileInfo fi(src);
        if (!fi.exists()) {
            qCritical() << __FUNCTION__ << 776 << "src not exist, skip:" << src;
            continue;
        }
        if (!fi.isDir()) {
            if (m_pairList.size() >= 5000) {
                qCritical() << __FUNCTION__ << 781 << "task count limit:" << 5000;
                return -1;
            }
            QString dstPath = dstDir + "/" + fi.fileName();
            m_pairList.append(qMakePair(src, dstPath));
            totalBytes += fi.size();
        } else {
            QString subDstDir = dstDir + "/" + fi.fileName();
            if (!ffsdk::FileManager::exists(subDstDir.toStdString())) {
                if (ffsdk::FileManager::mkdir(subDstDir.toStdString()) != 0) {
                    qCritical() << __FUNCTION__ << 792 << "mkdir fail:" << subDstDir;
                    return -1;
                }
                sync();
            }
            std::vector<ffsdk::FileInfo> children;
            if (ffsdk::FileManager::entryList(children, src.toStdString(), false, false, false, "", suffix) != 0) {
                qCritical() << __FUNCTION__ << 799 << "entryList fail:" << src;
                return -1;
            }
            for (size_t i = 0; i < children.size(); ++i) {
                queue.append(qMakePair(QString().fromStdString(children[i].path), subDstDir));
            }
        }
    }
    qDebug() << __FUNCTION__ << 806 << "task count:" << m_pairList.size() << "total bytes:" << totalBytes;
    return totalBytes;
}

// ADDRESS: FIRMWAREEXE 0x00190c38
// SYMBOL: _ZN16GuiderLevelPrint12doRemainTimeEv
void GuiderLevelPrint::doRemainTime() {
    if (!m_bool_164) {
        m_remainTime--;
        if (m_remainTime == 0) {
            m_timer->stop();
        }
        int min = m_remainTime / 60;
        int sec = m_remainTime % 60;
        QString s = "";
        if (sec < 10) {
            s = "0" + QString().number(sec, 10);
        } else {
            s = QString().number(sec, 10);
        }
        ui->label_24->setText(QString().number(min, 10) + " : " + s);
        ui->label_24->setStyleSheet("color: #FFFFFF;font: 28px;font-weight:bold;");
        update();
    } else {
        float nozzleReal = m_serial->getNozzleRightRealTemp();
        int nozzleTarget = (int)m_serial->getNozzleRightTargetTemp();
        int bedReal = (int)m_serial->getBedRealTemp();
        int bedTarget = (int)m_serial->getBedTargetTemp();
        ui->label_24->setText(
            tr("Extruder: ") + QString().number((int)nozzleReal, 10) + "/" + QString().number(nozzleTarget, 10) + "\xe2\x84\x83" + "\n"
            + tr("Platform: ") + QString().number(bedReal, 10) + "/" + QString().number(bedTarget, 10) + "\xe2\x84\x83");
        ui->label_24->setStyleSheet("color: #FFFFFF;font: 23px;font-weight:bold;");
        update();
    }
}
