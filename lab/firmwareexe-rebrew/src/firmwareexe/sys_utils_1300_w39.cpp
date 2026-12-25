#include <errno.h>
#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mount.h>
#include <unistd.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QIODevice>
#include <QtCore/QList>
#include <QtCore/QString>
#include <QtCore/QStringList>

static const char *__attribute__((used)) s_sys_utils_1300_w39_rodata_anchor() { return __func__; }

// ============================================================================
// 1. Serial::send(std::string const&) (0x000b3cb4, 1340 B)
// ============================================================================
class Serial {
public:
    uint8_t pad_00[0x08];
    int m_fd;             // +0x08
    uint8_t pad_0c[0x10 - 0x0c];
    std::string m_header; // +0x10
    std::string m_tail;   // +0x14

    static ssize_t write(int fd, const void *buf, size_t count);
    int send(const std::string &str);
};

// ADDRESS: FIRMWAREEXE 0x000b3cb4
// SYMBOL: _ZN6Serial4sendERKSs
int Serial::send(const std::string &str)
{
    if (str.size() > (4096 - m_header.size() - m_tail.size())) {
        qDebug() << "../source/serial/Serial.cpp" << __FUNCTION__ << "Serial: message size is too long";
        return -EINVAL;
    }

    char buf[4096];
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "%s%s", str.c_str(), m_tail.c_str());

    sigset_t set, oldset;
    sigemptyset(&set);
    sigaddset(&set, SIGALRM);
    sigprocmask(SIG_BLOCK, &set, &oldset);

    int ret = write(m_fd, buf, strlen(buf));
    if (ret < 0) {
        qDebug() << "../source/serial/Serial.cpp" << __FUNCTION__ << "Serial: write buf error : " << strerror(errno);
        printf("Serial: write buf error : %s\n", strerror(errno));
        ret = -errno;
    } else {
        ret = 0;
    }

    sigprocmask(SIG_SETMASK, &oldset, NULL);
    return ret;
}

// ============================================================================
// 2. ethInsertStatus() (0x000a36c8, 1378 B)
// ============================================================================
// ADDRESS: FIRMWAREEXE 0x000a36c8
// SYMBOL: _Z15ethInsertStatusv
bool ethInsertStatus()
{
    std::string cmd = "cat /sys/class/net/eth0/carrier";
    FILE *fp = popen(cmd.c_str(), "r");
    if (!fp) {
        qWarning() << "../source/common/common.cpp" << __FUNCTION__ << "popen file error";
        return false;
    }

    char buf[100];
    memset(buf, 0, sizeof(buf));
    fread(buf, 1, sizeof(buf), fp);
    pclose(fp);

    QString str = QString(buf).trimmed();
    qDebug() << "../source/common/common.cpp" << __FUNCTION__ << "str: " << str;
    return str == "1";
}

// ============================================================================
// 3. resetInitialAngle() (0x000a9e58, 1384 B)
// ============================================================================
// ADDRESS: FIRMWAREEXE 0x000a9e58
// SYMBOL: _Z17resetInitialAnglev
void resetInitialAngle()
{
    QString srcPath = "/opt/config/printer.base.cfg";
    QString tmpPath = "/opt/config/printer.base.cfg.tmp";
    QFile srcFile(srcPath);
    QFile tmpFile(tmpPath);

    if (tmpFile.exists()) {
        tmpFile.remove();
        sync();
    }

    if (QFile::copy(srcPath, tmpPath)) {
        QStringList lines;
        QString line;
        tmpFile.open(QIODevice::ReadOnly);
        bool modified = false;
        while (!tmpFile.atEnd()) {
            line = tmpFile.readLine();
            if (line.contains("initial_angle:90")) {
                lines.append("initial_angle:115\n");
                modified = true;
            } else {
                lines.append(line);
            }
        }
        sync();
        tmpFile.close();

        if (modified) {
            tmpFile.open(QIODevice::WriteOnly | QIODevice::Truncate);
            for (int i = 0; i < lines.size(); ++i) {
                tmpFile.write(lines.at(i).toStdString().c_str());
            }
            sync();
            tmpFile.close();
            sync();
            if (srcFile.exists()) {
                srcFile.remove();
                sync();
            }
            int retry = 5;
            while (retry > 0) {
                bool ret = QFile::rename(tmpPath, srcPath);
                qDebug() << "rename ret: " << ret;
                sync();
                sleep(1);
                if (ret) {
                    break;
                }
                retry--;
            }
        }
    }
    sync();
}

// ============================================================================
// 4. Utils::system(std::string const&) (0x00217f28, 1454 B)
// ============================================================================
class Utils {
public:
    static int system(const std::string &cmd);
};

// UNPROMOTED: FIRMWAREEXE 0x00217f28
// UNPROMOTED_SYMBOL: _ZN5Utils6systemERKSs
int Utils::system(const std::string &cmd)
{
    if (cmd.empty()) {
        return 0;
    }

    FILE *fp = popen(cmd.c_str(), "r");
    if (!fp) {
        qCritical() << "system: popen error : " << strerror(errno);
        return -1;
    }

    char buf[4096];
    while (fgets(buf, sizeof(buf), fp) != NULL) {
        qDebug() << "system: " << QString().fromStdString(std::string(buf));
    }

    int status = pclose(fp);
    if (status == -1) {
        qCritical() << "system: pclose error : " << strerror(errno);
        return -1;
    }

    if (status != 0) {
        qCritical() << "system: cmd (%s) return status (%d), return value(%d): "
                    << QString().fromStdString(cmd) << status << WEXITSTATUS(status);
        return -1;
    }

    return 0;
}

// ============================================================================
// 5. mountDev(QString const&, QString&) (0x000cda78, 1480 B)
// ============================================================================
extern bool getMountPoint(const QString &dev, QString &mountPoint);

// ADDRESS: FIRMWAREEXE 0x000cda78
// SYMBOL: _Z8mountDevRK7QStringRS_
bool mountDev(const QString &dev, QString &mountPoint)
{
    if (dev.isEmpty()) {
        return true;
    }

    QString tmp;
    getMountPoint(dev, tmp);
    if (!tmp.isEmpty()) {
        mountPoint = tmp;
        return true;
    }

    QString usb = QString("/dev/%1").arg(dev);
    QString mpt("/media");
    QDir dir;
    if (!dir.exists(mpt)) {
        if (!dir.mkpath(mpt)) {
            return false;
        }
    }

    qDebug() << __FUNCTION__ << "usb: " << usb;
    int ret = mount(usb.toStdString().c_str(), "/media", "vfat", MS_MGC_VAL, "codepage=936,iocharset=utf8");
    if (ret != 0) {
        qCritical("mount_user error");
        return false;
    }

    mountPoint = mpt;
    qDebug() << __FUNCTION__ << "mpt: " << mountPoint;
    return true;
}
