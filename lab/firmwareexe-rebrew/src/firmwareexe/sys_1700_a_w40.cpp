#include <dirent.h>
#include <errno.h>
#include <linux/netlink.h>
#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <string>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QList>
#include <QtCore/QObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTranslator>

static const char *__attribute__((used)) s_sys_1700_a_w40_rodata_anchor() { return __func__; }

// ============================================================================
// 1. hotPlugMonitor(void*) (0x000cea64, 1718 B)
// ============================================================================
enum dev_action_t {
    DEV_ADD = 0,
    DEV_REMOVE = 1,
    DEV_ACTION_2 = 2
};

class HotPlug : public QObject {
public:
    static const QMetaObject staticMetaObject;
    pthread_t m_thread; // +0x08
    QString m_devName;  // +0x0c

    void usbNotifyEvent(QString dev, dev_action_t action, QString mountPoint);
    void emitUsbNotifyEvent(QString dev, dev_action_t action);
};

// UNPROMOTED: FIRMWAREEXE 0x000cea64
// UNPROMOTED_SYMBOL: _Z14hotPlugMonitorPv
void *hotPlugMonitor(void *arg)
{
    HotPlug *self = (HotPlug *)arg;
    const int buflen = 128;
    QString msg = "";
    QString actionStr = "";
    QString devName = "";

    struct sockaddr_nl nls;
    nls.nl_family = AF_NETLINK;
    nls.nl_pad = 0;
    nls.nl_pid = getpid();
    nls.nl_groups = 1;

    int fd = socket(AF_NETLINK, SOCK_DGRAM, NETLINK_KOBJECT_UEVENT);
    setsockopt(fd, SOL_SOCKET, SO_RCVBUF, &buflen, sizeof(buflen));
    if (bind(fd, (struct sockaddr *)&nls, sizeof(nls)) < 0) {
        printf("bind to usb fd failed: %s\n", strerror(errno));
        return NULL;
    }

    struct pollfd pfd;
    char buf[128];
    sigset_t sigmask;
    memset(&pfd, 0, sizeof(pfd));
    sigfillset(&sigmask);

    bool bFindSd = false;
    dev_action_t sdAction;

    while (1) {
        pfd.fd = fd;
        pfd.events = POLLIN;
        pfd.revents = 0;
        int ret = ppoll(&pfd, 1, NULL, &sigmask);
        if (ret < 0) {
            printf("poll error: %s\n", strerror(errno));
            continue;
        }
        if (bFindSd) {
            qDebug("hotPlugMonitor---------->bFindSd!");
            self->emitUsbNotifyEvent(devName, sdAction);
        }
        if (pfd.revents & POLLIN) {
            bFindSd = false;
            int len = read(fd, buf, sizeof(buf));
            if (len < 0) {
                usleep(10000);
                continue;
            }
            buf[len] = '\0';
            msg = QString(buf);
            qDebug() << __FUNCTION__ << "hotplug usb msg : " << msg;

            QRegExp rxSd("(/block/sd[a-z])");
            QRegExp rxPart("(add|remove)@.+/block/sd[a-z]{1}/(sd[a-z]{1}[0-9]+)");
            if (rxPart.indexIn(msg) != -1) {
                QString act = rxPart.cap(1);
                QString dev = rxPart.cap(2);
                self->emitUsbNotifyEvent(dev, act == "add" ? DEV_ADD : DEV_REMOVE);
            } else if (msg.indexOf(rxSd) != -1) {
                devName = msg.split("/block/", QString::SkipEmptyParts).last();
                actionStr = msg.split("@", QString::SkipEmptyParts).first();
                sdAction = (actionStr == "add") ? DEV_ADD : DEV_REMOVE;
                bFindSd = true;
            }
        }
    }
    return NULL;
}

// ============================================================================
// 2. softwareVersion() (0x0003bb84, 1852 B)
// ============================================================================
extern template void QList<QString>::clear();
extern template void QList<QString>::append(const QString &);

// UNPROMOTED: FIRMWAREEXE 0x0003bb84
// UNPROMOTED_SYMBOL: _Z15softwareVersionv
QString softwareVersion()
{
    std::string cmd = "/bin/ls /opt/PROGRAM/software/";
    FILE *fp = popen(cmd.c_str(), "r");
    if (!fp) {
        return "-1";
    }

    char buf[512];
    std::string out;
    while (!feof(fp)) {
        size_t n = fread(buf, 1, sizeof(buf), fp);
        if (ferror(fp)) {
            return "-1";
        }
        buf[n] = '\0';
        out.append(buf, strlen(buf));
    }
    pclose(fp);

    QString version = "0.0.0";
    QStringList list = QString().fromStdString(out).split("\n");
    QStringList matched;
    matched.clear();
    for (int i = 0; i < list.size(); ++i) {
        if (list.at(i).trimmed() != "" && !list.at(i).trimmed().contains("2B71")) {
            matched.append(list.at(i).trimmed());
        }
    }
    if (!matched.isEmpty()) {
        version = matched.at(matched.size() - 1).trimmed();
    }
    qDebug() << __FUNCTION__ << "mcu version" << QString().fromStdString(out) << " real version: " << version;
    return version;
}

// ============================================================================
// 3. initTranslator() (0x0003c2c0, 1872 B)
// ============================================================================
extern QTranslator *g_translator;

class Config {
public:
    std::string getPrinterLanguage();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

// ADDRESS: FIRMWAREEXE 0x0003c2c0
// SYMBOL: _Z14initTranslatorv
void initTranslator()
{
    if (g_translator) {
        QCoreApplication::removeTranslator(g_translator);
        delete g_translator;
        g_translator = NULL;
    }

    g_translator = new QTranslator(NULL);
    QString language = QString::fromStdString(getConfigFile()->configFile()->getPrinterLanguage());
    if (language.isNull() || language.isEmpty()) {
        language = "english";
    }

    QString qmFileName = ":/res/language/firmware_" + language + ".qm";
    QFile file(qmFileName);
    if (!file.exists()) {
        qDebug() << "qmFileName: " << qmFileName << " not exists";
    } else {
        qDebug() << "qmFileName: " << qmFileName << " exists";
    }

    if (g_translator->load(qmFileName)) {
        QCoreApplication::installTranslator(g_translator);
    } else {
        if (language != "english") {
            throw QString("TRANSLATION FILE ERROR");
        }
    }
}

// ============================================================================
// 4. Utils::killall(std::string const&) (0x002177d8, 1872 B)
// ============================================================================
class Utils {
public:
    static int killall(const std::string &name);
};

// UNPROMOTED: FIRMWAREEXE 0x002177d8
// UNPROMOTED_SYMBOL: _ZN5Utils7killallERKSs
int Utils::killall(const std::string &name)
{
    int ret = 0;
    DIR *dir = opendir("/proc");
    if (!dir) {
        qCritical() << "Utils: opendir '/proc' error : " << strerror(errno);
        return -errno;
    }

    struct dirent *entry;
    char path[256];
    char procName[256];
    char buf[4096];

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_type != DT_DIR)
            continue;
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        snprintf(path, sizeof(path), "/proc/%s/status", entry->d_name);
        FILE *fp = fopen(path, "r");
        if (!fp)
            continue;

        if (fgets(buf, sizeof(buf) - 1, fp)) {
            sscanf(buf, "%*s%s", procName);
            if (strcmp(name.c_str(), procName) == 0) {
                qDebug() << "Utils: kill %s, PID : " << QString::fromStdString(name) << entry->d_name;
                if (kill(atoi(entry->d_name), SIGKILL) != 0) {
                    qCritical() << "Utils: kill SIGKILL : " << QString::fromStdString(name) << "error:" << strerror(errno);
                    ret = -errno;
                }
            }
        }
        fclose(fp);
    }

    closedir(dir);
    return ret;
}
