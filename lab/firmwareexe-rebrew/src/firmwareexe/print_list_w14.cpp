#include <pthread.h>
#include <stdint.h>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QReadWriteLock>
#include <QtCore/QString>
#include <QtCore/QWriteLocker>

namespace Json {
enum ValueType { nullValue = 0 };
class Value {
public:
    char pad[0x18];
    Value(ValueType type = nullValue);
    Value(const Value &other);
    ~Value();
    Value &operator=(Value &&other);
    bool isObject() const;
    bool isMember(const char *key) const;
    unsigned int size() const;
    Value &operator[](const char *key);
    Value &operator[](int index);
    std::string asString() const;
    bool asBool() const;
    int asInt() const;
};
}

namespace ffsdk {
class FileManager {
public:
    static std::string fileName(const std::string &path);
};
}

static void *fileScanThread(void *);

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

    Json::Value parseFile();
    void startFileScan();
    bool getFileIfsEnable(QString filePath);
};

// ADDRESS: FIRMWAREEXE 0x000ad09c
// SYMBOL: _ZN9PrintList13startFileScanEv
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

// UNPROMOTED: FIRMWAREEXE 0x000abde8
// UNPROMOTED_SYMBOL: _ZN9PrintList16getFileIfsEnableE7QString
bool PrintList::getFileIfsEnable(QString filePath) {
    Json::Value root;
    root = parseFile();
    if (root.isObject() && root.isMember("FileSoltId")) {
        Json::Value arr = root["FileSoltId"];
        QFileInfo info(filePath);
        for (unsigned int i = 0; i < arr.size(); ++i) {
            std::string name = arr[(int)i]["name"].asString();
            if (QString::fromStdString(name) == info.fileName()) {
                return arr[(int)i]["IFSEnable"].asBool();
            }
        }
    }
    return true;
}

static void *fileScanThread(void *) {
    return 0;
}
