#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <deque>
#include <fstream>
#include <iostream>
#include <list>
#include <map>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QReadLocker>
#include <QtCore/QReadWriteLock>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QWriteLocker>

static const QString ICON_PATH = ":/res/icon/";

namespace mqtt {
static const std::string VERSION = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
} // namespace mqtt

namespace Json {
enum ValueType {
    nullValue = 0
};

class Value {
public:
    class CZString {
    public:
        struct StringStorage {
            unsigned policy_ : 2;
            unsigned length_ : 30;
        };
        const char *cstr_;
        union {
            unsigned int index_;
            StringStorage storage_;
        };
        bool operator<(const CZString &other) const;
    };
    typedef std::map<CZString, Value> ObjectValues;
    struct CommentInfo {
        char *comment_;
        ~CommentInfo();
    };
    union ValueHolder {
        int64_t int_;
        uint64_t uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_;
    } value_;
    struct {
        unsigned int value_type_ : 8;
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_;
    ptrdiff_t start_;
    ptrdiff_t limit_;

    Value(ValueType type = nullValue);
    Value(const Value &other);
    ~Value();
    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](int index);
    Value &operator[](const char *key);
    unsigned int size() const;
    bool isObject() const;
    bool isMember(const char *key) const;
    bool removeIndex(unsigned int index, Value *removed);
    void clear();
    std::string asString() const;
    std::string toStyledString() const;
    bool asBool() const;
    int asInt() const;
};

class Reader {
public:
    struct ErrorInfo {
        uint8_t token_[0x0c];
        std::string message_;
        uint8_t extra_[0x04];
    };
    struct Features {
        bool allowComments_;
        bool strictRoot_;
        bool allowDroppedNullPlaceholders_;
        bool allowNumericKeys_;
    };
    typedef std::deque<Value *> Nodes;
    Nodes nodes_;
    std::deque<ErrorInfo> errors_;
    std::string document_;
    const char *begin_;
    const char *end_;
    const char *current_;
    const char *lastValueEnd_;
    Value *lastValue_;
    std::string commentsBefore_;
    Features features_;
    bool collectComments_;

    Reader();
    bool parse(std::istream &is, Value &root, bool collectComments = true);
};
} // namespace Json

namespace ffsdk {
enum FileType {
    FileType_None = 0,
    FileType_File = 1
};

struct FileInfo {
    FileType type;
    unsigned int size;
    long mtime;
    std::string name;
    std::string user;
};

class FileManager {
public:
    static std::string fileName(const std::string &path);
    static int entryList(std::vector<FileInfo> &out,
                         const std::string &dir,
                         bool b0,
                         bool b1,
                         bool b2,
                         const std::string &filter,
                         const std::vector<std::string> &exts);
};
} // namespace ffsdk

struct compare_time {
    bool operator()(const ffsdk::FileInfo &a, const ffsdk::FileInfo &b) const {
        return a.mtime < b.mtime;
    }
};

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

class SliceInfo {
public:
    int f00;
    int f04;
    int f08;
    float f0c;
    QString s10;
    QString s14;
    QString s18;
    ~SliceInfo() {}
};

class PrintList : public QObject {
public:
    QReadWriteLock m_lock;
    std::vector<GcodeFileInfo> m_vec;

    virtual ~PrintList();
    PrintList();
    static PrintList *getInstance();
    void initialize();
    std::vector<GcodeFileInfo> printList();
    GcodeFileInfo getFileInfo(QString filePath);
    void remove(QString fileName);
    void listClear();
    int timeSum(QString timeStr);
    void creatSoltIdFile();
    Json::Value parseFile();
    QString getFileSlotId(QString filePath);
    bool getFileIfsEnable(QString filePath);
    void deleteFileSlotId(QString fileName);
    void startFileScan();
    SliceInfo unZip3MfPrintFile(QString filePath);
    GcodeFileInfo getGcodeFileInfo(const QString &filePath);
    void add(QString filePath);
    void addFront(QString filePath);
    void doFileScan();
};

static void *fileScanThread(void *) {
    PrintList::getInstance()->doFileScan();
    return 0;
}

// CONTEXT-ONLY (0x000aa510 _ZN9PrintListD1Ev / D2Ev)
PrintList::~PrintList() {
}

// CONTEXT-ONLY (0x000aa764 _ZN9PrintListC1Ev / C2Ev)
PrintList::PrintList()
    : QObject(0) {
}

// CONTEXT-ONLY (0x000aa794 _ZN9PrintList11getInstanceEv)
PrintList *PrintList::getInstance() {
    static PrintList instance;
    return &instance;
}

// CONTEXT-ONLY (0x000aa800 _ZN9PrintList10initializeEv)
void PrintList::initialize() {
}

// CONTEXT-ONLY (0x000aa804 _ZN9PrintList9printListEv)
std::vector<GcodeFileInfo> PrintList::printList() {
    QReadLocker locker(&m_lock);
    return m_vec;
}

// CONTEXT-ONLY (0x000aa968 _ZN9PrintList11getFileInfoE7QString)
GcodeFileInfo PrintList::getFileInfo(QString filePath) {
    GcodeFileInfo info;
    info.f00 = 0;
    info.s38 = "";
    info.s34 = "";
    info.f2c = 0;
    info.arr2[0] = 0;
    info.arr2[1] = 0;
    info.arr2[2] = 0;
    info.arr2[3] = 0;
    info.arr1[0] = 0;
    info.arr1[1] = 0;
    info.arr1[2] = 0;
    info.arr1[3] = 0;
    info.f04 = 1;
    QReadLocker locker(&m_lock);
    for (std::vector<GcodeFileInfo>::iterator it = m_vec.begin(); it != m_vec.end(); ++it) {
        if (it->s30 == filePath) {
            info = *it;
            break;
        }
    }
    return info;
}

// ADDRESS: FIRMWAREEXE 0x000aab3c
// SYMBOL: _ZN9PrintList6removeE7QString
void PrintList::remove(QString fileName) {
    QWriteLocker locker(&m_lock);
    for (std::vector<GcodeFileInfo>::iterator it = m_vec.begin(); it != m_vec.end(); ++it) {
        QString path = QString("/data") + "/" + fileName;
        if (it->s30 == path) {
            m_vec.erase(it);
            break;
        }
    }
}

// CONTEXT-ONLY (0x000aade8 _ZN9PrintList9listClearEv)
void PrintList::listClear() {
    QWriteLocker locker(&m_lock);
    m_vec.clear();
}

// CONTEXT-ONLY (0x000aaea4 _ZN9PrintList7timeSumE7QString)
int PrintList::timeSum(QString timeStr) {
    QStringList parts = timeStr.split(QRegExp("[hms\\s]+"), QString::SkipEmptyParts);
    int hours = 0, minutes = 0, seconds = 0;
    for (int i = 0; i < parts.size(); ++i) {
        bool ok;
        int val = parts[i].toInt(&ok);
        if (ok) {
            if (i == parts.size() - 1)
                seconds = val;
            else if (i == parts.size() - 2)
                minutes = val;
            else
                hours = val;
        }
    }
    return hours * 3600 + minutes * 60 + seconds;
}

// UNPROMOTED: FIRMWAREEXE 0x000ab648
// UNPROMOTED_SYMBOL: _ZN9PrintList9parseFileEv
Json::Value PrintList::parseFile() {
    Json::Reader reader;
    Json::Value root;
    root = Json::Value();
    std::fstream file("/usr/data/config/fileSlotId.json", std::ios::in);
    if (!file.is_open()) {
        creatSoltIdFile();
        file.close();
        return root;
    }
    if (reader.parse(file, root, true)) {
        file.close();
        qDebug() << QString::fromStdString(root.toStyledString());
        return root;
    }
    creatSoltIdFile();
    root.clear();
    file.close();
    return root;
}

// UNPROMOTED: FIRMWAREEXE 0x000abae4
// UNPROMOTED_SYMBOL: _ZN9PrintList13getFileSlotIdE7QString
QString PrintList::getFileSlotId(QString filePath) {
    Json::Value root;
    root = parseFile();
    QString slotId;
    slotId = QString();
    if (root.isObject() && root.isMember("FileSoltId")) {
        Json::Value arr = root["FileSoltId"];
        std::string name;
        QFileInfo fileInfo(filePath);
        for (unsigned int i = 0; i < arr.size(); i++) {
            name = arr[(int)i]["name"].asString();
            if (name == fileInfo.fileName().toStdString()) {
                slotId = QString::fromStdString(arr[(int)i]["slotId"].asString());
                break;
            }
        }
    }
    return slotId;
}

// UNPROMOTED: FIRMWAREEXE 0x000abde8
// UNPROMOTED_SYMBOL: _ZN9PrintList16getFileIfsEnableE7QString
bool PrintList::getFileIfsEnable(QString filePath) {
    Json::Value root;
    root = parseFile();
    if (root.isObject() && root.isMember("FileSoltId")) {
        Json::Value arr = root["FileSoltId"];
        std::string name;
        QFileInfo info(filePath);
        for (unsigned int i = 0; i < arr.size(); ++i) {
            name = arr[(int)i]["name"].asString();
            if (name == info.fileName().toStdString()) {
                return arr[(int)i]["IFSEnable"].asBool();
            }
        }
    }
    return true;
}

// UNPROMOTED: FIRMWAREEXE 0x000ac03c
// UNPROMOTED_SYMBOL: _ZN9PrintList16deleteFileSlotIdE7QString
void PrintList::deleteFileSlotId(QString fileName) {
    std::ofstream out;
    Json::Value root;
    root = parseFile();
    if (root.isObject() && root.isMember("FileSoltId")) {
        Json::Value arr = root["FileSoltId"];
        std::string name;
        for (unsigned int i = 0; i < arr.size(); i++) {
            name = arr[(int)i]["name"].asString();
            if (name == fileName.toStdString()) {
                arr.removeIndex(i, NULL);
                break;
            }
        }
        root["FileSoltId"] = arr;
        out.open("/usr/data/config/fileSlotId.json", std::ios::out | std::ios::trunc);
        out << root.toStyledString();
        out.close();
    }
}

// CONTEXT-ONLY (0x000ad09c _ZN9PrintList13startFileScanEv)
void PrintList::startFileScan() {
    pthread_t tid;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    int ret = pthread_create(&tid, &attr, fileScanThread, 0);
    if (ret != 0) {
        pthread_attr_destroy(&attr);
        qCritical() << "../source/common/printList.cpp" << __FUNCTION__ << "create pthread error";
    } else {
        pthread_attr_destroy(&attr);
    }
}

// UNPROMOTED: FIRMWAREEXE 0x000ae968
// UNPROMOTED_SYMBOL: _ZN9PrintList16getGcodeFileInfoERK7QString
GcodeFileInfo PrintList::getGcodeFileInfo(const QString &filePath) {
    qDebug() << __FUNCTION__ << "filePathName: " << filePath;

    GcodeFileInfo info;
    info.f00 = 0;
    info.s38 = "";
    info.s34 = "";
    info.f2c = 0;
    info.arr2[0] = 0;
    info.arr2[1] = 0;
    info.arr2[2] = 0;
    info.arr2[3] = 0;
    info.arr1[0] = 0;
    info.arr1[1] = 0;
    info.arr1[2] = 0;
    info.arr1[3] = 0;
    info.f04 = 0;
    info.f08 = 0;
    info.s30 = filePath;

    QString suffix = filePath.split("/", QString::SkipEmptyParts).last().split('.', QString::SkipEmptyParts).last().trimmed();
    if (suffix == "3mf") {
        SliceInfo sliceInfo = unZip3MfPrintFile(filePath);
        info.f04 = sliceInfo.f04 >= 4 ? 4 : sliceInfo.f04;
        info.f00 = sliceInfo.f08;
        info.f2c = sliceInfo.f0c;
        info.f08 = sliceInfo.f00;
        info.s34 = sliceInfo.s14;
        info.s38 = sliceInfo.s10;

        QString slotIds = getFileSlotId(filePath);
        for (int i = 0; i < info.f04; ++i) {
            info.arr2[i] = sliceInfo.s18.section(QRegExp(";"), i, i).trimmed().toFloat();
            QString idStr = slotIds.section(QRegExp(";"), i, i).trimmed();
            if (!idStr.isEmpty()) {
                info.arr1[i] = idStr.toUInt();
            }
        }
        return info;
    }

    QString line("");
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return info;
    }

    if (suffix == "gx" || suffix == "g3drem") {
        char buf[60];
        if (file.read(buf, 60) >= 60) {
            info.f00 = *(int *)(buf + 28);
            file.seek(*(unsigned int *)(buf + 24));
        }
    }

    int maxLines = 501;
    bool isOrca = false;
    while (!file.atEnd() && maxLines > 0) {
        line = file.readLine().trimmed();
        if (line.contains("generated by OrcaSlicer") || line.contains("generated by PrusaSlicer")) {
            if (!isOrca) {
                file.seek(file.size() - 20000);
            }
            isOrca = true;
        }
        if (line.contains("; filament used [g]")) {
            QStringList weights = line.split("=", QString::SkipEmptyParts).last().split(QRegExp("[ ,]+"), QString::SkipEmptyParts);
            int n = weights.size() > 4 ? 4 : weights.size();
            if (n > 0) {
                for (int i = 0; i < n; ++i) {
                    info.arr2[i] = QString::number(weights.at(i).toFloat(), 'f', 2).toFloat();
                    info.f2c += info.arr2[i];
                }
            } else {
                info.f2c = line.section(QRegExp("[=]"), 1, 1).trimmed().toFloat();
            }
        }
        if (line.contains("estimated printing time") || line.contains("total estimated time")) {
            if (isOrca && line.contains("estimated printing time")) {
                QString timeStr = line.split("=", QString::SkipEmptyParts).last();
                info.f00 = timeSum(timeStr);
            } else if (line.contains("total estimated time")) {
                int start = line.indexOf("total", 0, Qt::CaseInsensitive);
                int len = line.length() - line.indexOf("total", 0, Qt::CaseInsensitive);
                QString timeStr = line.mid(start, len);
                timeStr = timeStr.section(QRegExp("[:]"), 1, 1).trimmed();
                QStringList parts = timeStr.split(" ", QString::SkipEmptyParts);
                int h = 0, m = 0, s = 0;
                for (int i = 0; i < parts.size(); ++i) {
                    if (parts.at(i).contains("h", Qt::CaseInsensitive)) {
                        h = QString(parts.at(i)).replace("h", "").trimmed().toInt();
                    }
                    if (parts.at(i).contains("m", Qt::CaseInsensitive)) {
                        m = QString(parts.at(i)).replace("m", "").trimmed().toInt();
                    }
                    if (parts.at(i).contains("s", Qt::CaseInsensitive)) {
                        s = QString(parts.at(i)).replace("s", "").trimmed().toInt();
                    }
                }
                info.f00 = h * 3600 + m * 60 + s;
            }
        }
        --maxLines;
    }

    file.close();
    return info;
}

// CONTEXT-ONLY (0x000b03f8 _ZN9PrintList3addE7QString)
void PrintList::add(QString filePath) {
    remove(QString::fromStdString(ffsdk::FileManager::fileName(filePath.toStdString())));
    GcodeFileInfo info;
    info = getGcodeFileInfo(filePath);
    m_vec.insert(m_vec.begin(), info);
}

// CONTEXT-ONLY (0x000b0694 _ZN9PrintList8addFrontE7QString)
void PrintList::addFront(QString filePath) {
    QWriteLocker locker(&m_lock);
    GcodeFileInfo info;
    info = getGcodeFileInfo(filePath);
    m_vec.insert(m_vec.begin(), info);
}

// UNPROMOTED: FIRMWAREEXE 0x000b0830
// UNPROMOTED_SYMBOL: _ZN9PrintList10doFileScanEv
void PrintList::doFileScan() {
    std::vector<ffsdk::FileInfo> files;
    QString path("/data");
    std::vector<std::string> exts;
    exts.push_back(".g");
    exts.push_back(".gx");
    exts.push_back(".gcode");
    exts.push_back(".3mf");

    int ret = ffsdk::FileManager::entryList(files, path.toStdString(), false, true, true, "", exts);
    if (ret != 0) {
        qWarning() << "../source/common/printList.cpp" << __FUNCTION__ << "ffsdk::FileManager::entryList error";
        return;
    }

    std::list<ffsdk::FileInfo> sortList;
    for (unsigned int i = 0; i < files.size(); ++i) {
        sortList.push_back(files[i]);
    }
    files.clear();
    sortList.sort(compare_time());
    sortList.reverse();
    for (std::list<ffsdk::FileInfo>::iterator it = sortList.begin(); it != sortList.end(); ++it) {
        files.push_back(*it);
    }
    sortList.clear();

    GcodeFileInfo info;
    std::vector<GcodeFileInfo> tmpList;

    int size = files.size();
    qDebug() << "../source/common/printList.cpp" << __FUNCTION__ << "printList size: " << size;

    for (int i = 0; i < size && i < 20; ++i) {
        if (files[i].type == ffsdk::FileType_File) {
            info = getGcodeFileInfo(QString::fromStdString(files[i].name));
            tmpList.push_back(info);
        }
    }

    QWriteLocker locker(&m_lock);
    m_vec = tmpList;
}
