#include <string>
#include <vector>

#include <QtCore/QObject>
#include <QtCore/QReadWriteLock>
#include <QtCore/QString>
#include <QtCore/QWriteLocker>

namespace ffsdk {
class FileManager {
public:
    static std::string fileName(const std::string &path);
};
} // namespace ffsdk

struct GcodeFileInfo {
    int f00;
    int f04;
    int f08;
    int arr1[4];
    float arr2[4];
    float f2c;
    QString s30;
    QString s34;
    QString s38;
};

class PrintList : public QObject {
public:
    QReadWriteLock m_lock;
    std::vector<GcodeFileInfo> m_vec;

    GcodeFileInfo getGcodeFileInfo(const QString &filePath);
    void remove(QString fileName);
    void add(QString filePath);
    void addFront(QString filePath);
};

// Companion method to prevent single-caller inlining of std::vector<GcodeFileInfo>::insert
void PrintList::add(QString filePath) {
    remove(QString::fromStdString(ffsdk::FileManager::fileName(filePath.toStdString())));
    GcodeFileInfo info;
    info = getGcodeFileInfo(filePath);
    m_vec.insert(m_vec.begin(), info);
}

static void (QWriteLocker::*_ref_qwl_unlock)() = &QWriteLocker::unlock;

// ADDRESS: FIRMWAREEXE 0x000b0694
// SYMBOL: _ZN9PrintList8addFrontE7QString
void PrintList::addFront(QString filePath) {
    QWriteLocker locker(&m_lock);
    GcodeFileInfo info;
    info = getGcodeFileInfo(filePath);
    m_vec.insert(m_vec.begin(), info);
}
