#include <iostream>
#include <string>
#include <vector>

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
}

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

    PrintList();
    static PrintList *getInstance();
    virtual ~PrintList();
    std::vector<GcodeFileInfo> printList();
    GcodeFileInfo getFileInfo(QString filePath);
    void remove(QString fileName);
    void listClear();
    int timeSum(QString timeStr);
    GcodeFileInfo getGcodeFileInfo(const QString &filePath);
    void addFront(QString filePath);
};

// Keep _GLOBAL__sub_I__ZN9PrintList11getInstanceEv symbol name & 28B static BSS layout
PrintList *PrintList::getInstance() {
    static PrintList instance;
    return &instance;
}

// ADDRESS: FIRMWAREEXE 0x00035fc0
// SYMBOL: _GLOBAL__sub_I__ZN9PrintList11getInstanceEv
void _print_list_init_anchor() {}

// ADDRESS: FIRMWAREEXE 0x000aa510
// SYMBOL: _ZN9PrintListD1Ev
PrintList::~PrintList() {
}

// ADDRESS: FIRMWAREEXE 0x000aa804
// SYMBOL: _ZN9PrintList9printListEv
std::vector<GcodeFileInfo> PrintList::printList() {
    QReadLocker locker(&m_lock);
    return m_vec;
}

// ADDRESS: FIRMWAREEXE 0x000aa968
// SYMBOL: _ZN9PrintList11getFileInfoE7QString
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

// ADDRESS: FIRMWAREEXE 0x000aade8
// SYMBOL: _ZN9PrintList9listClearEv
void PrintList::listClear() {
    QWriteLocker locker(&m_lock);
    m_vec.clear();
}

// ADDRESS: FIRMWAREEXE 0x000aaea4
// SYMBOL: _ZN9PrintList7timeSumE7QString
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
