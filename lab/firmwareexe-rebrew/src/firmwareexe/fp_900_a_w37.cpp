#include <errno.h>
#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <list>
#include <map>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QDateTime>
#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_fp_900_a_w37_rodata_anchor() { return __func__; }

// ============================================================
// Config::setUpdateTestEnv(bool)
// ============================================================

namespace ffsdk {
class Mutex {
public:
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
    pthread_mutex_t m_mutex; // +0x00
};
} // namespace ffsdk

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
    } value_; // +0x00
    struct {
        unsigned int value_type_ : 8; // +0x08
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_; // +0x0c
    ptrdiff_t start_;       // +0x10
    ptrdiff_t limit_;       // +0x14 (sizeof == 0x18)

    Value(ValueType type = nullValue);
    Value(bool v);
    Value(const std::string &v);
    ~Value();
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
};
} // namespace Json

class Config {
public:
    static std::string DEFAULT_PLATFORM_APP_URL; // 0x6a1f8c
    static std::string TEST_PLATFORM_APP_URL;    // 0x6a1f94

    void savePlatformConfig();
    void saveUpdateConfig();
    void setUpdateTestEnv(bool testEnv);

    uint8_t pad_000[0x268];
    std::string m_platformAppUrl;  // +0x268
    uint8_t pad_26c[0x270 - 0x26c];
    std::string m_bootstrapUrl;    // +0x270
    std::string m_appUrl;          // +0x274
    uint8_t pad_278[0x290 - 0x278];
    Json::Value m_platformConfig;  // +0x290
    bool m_updateTestEnv;          // +0x2a8
    uint8_t pad_2a9[0x2c0 - 0x2a9];
    Json::Value m_updateConfig;    // +0x2c0
    uint8_t pad_2d8[0x2f0 - 0x2d8];
    ffsdk::Mutex m_mutex;          // +0x2f0
};

// UNPROMOTED: FIRMWAREEXE 0x000f6238
// UNPROMOTED_SYMBOL: _ZN6Config16setUpdateTestEnvEb
void Config::setUpdateTestEnv(bool testEnv)
{
    m_mutex.lock();
    m_updateTestEnv = testEnv;
    m_updateConfig["testEnv"] = Json::Value(testEnv);
    saveUpdateConfig();

    m_platformAppUrl = testEnv ? TEST_PLATFORM_APP_URL : DEFAULT_PLATFORM_APP_URL;
    m_appUrl = m_platformAppUrl;
    m_platformConfig["appUrl"] = Json::Value(m_platformAppUrl);
    savePlatformConfig();

    std::string bootstrapUrl(m_bootstrapUrl);
    std::string appUrl(m_platformAppUrl);
    m_mutex.unlock();

    qDebug() << __FUNCTION__ << 2559 << "testEnv =" << testEnv
             << ", bootstrapUrl =" << bootstrapUrl.c_str()
             << ", appUrl =" << appUrl.c_str();
}

// ============================================================
// HotPlug::emitUsbNotifyEvent(QString, dev_action_t)
// ============================================================

enum dev_action_t {
    DEV_ADD = 0,
    DEV_REMOVE = 1,
    DEV_ACTION_2 = 2
};

int mountDev(const QString &dev, QString &mountPoint);
int unmountDev(const QString &dev);

class HotPlug : public QObject {
public:
    static const QMetaObject staticMetaObject;
    pthread_t m_thread; // +0x08
    QString m_devName;  // +0x0c

    void usbNotifyEvent(QString dev, dev_action_t action, QString mountPoint);
    void emitUsbNotifyEvent(QString dev, dev_action_t action);
};

// ADDRESS: FIRMWAREEXE 0x000ce6b0
// SYMBOL: _ZN7HotPlug18emitUsbNotifyEventE7QString12dev_action_t
void HotPlug::emitUsbNotifyEvent(QString dev, dev_action_t action)
{
    qDebug() << __FUNCTION__ << "dev_action_t: " << action;
    if (action == DEV_ADD) {
        m_devName = "";
        if (mountDev(dev, m_devName) == 0) {
            emit usbNotifyEvent(dev, DEV_ACTION_2, "/media");
        } else {
            emit usbNotifyEvent(dev, DEV_ADD, m_devName);
        }
    } else if (action == DEV_REMOVE) {
        unmountDev(dev);
        m_devName = "";
        emit usbNotifyEvent(dev, DEV_REMOVE, m_devName);
    }
}

// ============================================================
// NetworkWifi::~NetworkWifi()
// ============================================================

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
};

namespace WIFINAMESPACE {
struct wifi_ap_t {
    uint8_t pad[4];
};

class WifiInfo {
public:
    WifiInfo();
    ~WifiInfo();
    uint8_t pad[0x24];
};
} // namespace WIFINAMESPACE

class NetworkWifi : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static NetworkWifi *instNetworkWifi;

    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~NetworkWifi();

    struct Ui_NetworkWifi {
        uint8_t pad_00[0x14];
        QWidget *widgetPage;
    };

    Ui_NetworkWifi *ui;                                // +0x14
    QList<WIFINAMESPACE::WifiInfo *> m_wifiList;       // +0x18
    QList<WIFINAMESPACE::WifiInfo *> m_wifiInfoList1c; // +0x1c
    uint8_t pad_20[0x28 - 0x20];
    std::list<WIFINAMESPACE::wifi_ap_t> m_apList;      // +0x28
    QString m_str34;                                   // +0x34
    QString m_str38;                                   // +0x38
    WIFINAMESPACE::WifiInfo m_info;                    // +0x3c
    uint8_t pad_60[0x80 - 0x60];
    WIFINAMESPACE::WifiInfo *m_currentWifi;            // +0x80
};

// UNPROMOTED: FIRMWAREEXE 0x000e180c
// UNPROMOTED_SYMBOL: _ZN11NetworkWifiD2Ev
NetworkWifi::~NetworkWifi()
{
    qDebug() << "../source/UI/networkWifi.cpp" << __FUNCTION__
             << "m_wifiList.size(): " << m_wifiList.size();
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    for (int i = 0; i < m_wifiList.size(); ++i) {
        qDebug() << "../source/UI/networkWifi.cpp" << __FUNCTION__ << "i:" << i;
        if (m_wifiList.at(i) != 0) {
            delete m_wifiList.at(i);
        }
    }
    if (m_currentWifi != 0) {
        delete m_currentWifi;
        m_currentWifi = 0;
    }
    qDebug() << "../source/UI/networkWifi.cpp" << __FUNCTION__ << "end";
    instNetworkWifi = 0;
    delete ui;
}

// ============================================================
// Serial::recvWaitOk(std::string&)
// ============================================================

class Serial : public QObject {
public:
    int recv(std::string &data, bool flag);
    int recvWaitOk(std::string &data);
};

// ADDRESS: FIRMWAREEXE 0x000b4e9c
// SYMBOL: _ZN6Serial10recvWaitOkERSs
int Serial::recvWaitOk(std::string &data)
{
    data.clear();
    std::string line;
    QString str;
    int ret;
    do {
        ret = recv(line, false);
        if (ret < 0)
            return ret;
        data.append(line);
        str = QString().fromStdString(data);
    } while (!str.contains("ok"));

    str = str.trimmed();
    if (str != "ok") {
        str.replace("ok", "").trimmed();
    }
    data = str.toStdString();
    return ret;
}

// ============================================================
// QtLog::saveLog(QtMsgType, QString const&)
// ============================================================

class QtLog {
public:
    std::string m_dir;  // +0x00
    std::string m_name; // +0x04
    int m_maxSize;      // +0x08
    int m_maxFiles;     // +0x0c
    int m_fd;           // +0x10
    std::string m_path; // +0x14

    int openLog();
    int getFileSize();
    int shiftFiles();
    int saveLog(QtMsgType type, const QString &msg);
};

// ADDRESS: FIRMWAREEXE 0x000ccdd4
// SYMBOL: _ZN5QtLog7saveLogE9QtMsgTypeRK7QString
int QtLog::saveLog(QtMsgType type, const QString &msg)
{
    int ret;
    if (m_fd < 0) {
        ret = openLog();
        if (ret < 0)
            return ret;
    }

    int fileSize = getFileSize();
    if (fileSize < 0)
        return fileSize;

    if (fileSize >= m_maxSize) {
        if (m_fd >= 0) {
            close(m_fd);
            m_fd = -1;
        }
        ret = shiftFiles();
        if (ret < 0) {
            fprintf(stderr, "shiftFiles failed\n");
            return ret;
        }
        ret = openLog();
        if (ret < 0)
            return ret;
    }

    QDateTime now = QDateTime::currentDateTimeUtc();
    QString line;
    line.append(now.toString("yyyy.MM.dd hh:mm:ss.zzz"));
    switch (type) {
    case QtDebugMsg:
        line.append(" <DEBUG> ");
        break;
    case QtWarningMsg:
        line.append(" <WARNING> ");
        break;
    case QtCriticalMsg:
        line.append(" <CRITICAL> ");
        break;
    case QtFatalMsg:
        line.append(" <FATAL> ");
        break;
    default:
        line.append(" <UNKNOWN> ");
        break;
    }
    line.append(msg);
    line.append("\n");

    ret = write(m_fd, line.toStdString().c_str(), line.length());
    if (ret < 0) {
        fprintf(stderr, "write to log failed: %s\n", strerror(errno));
        return -errno;
    }
    return 0;
}
