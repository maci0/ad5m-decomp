#include <dirent.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QString>

namespace Utils {
int killall(const std::string &name);
}

// ADDRESS: FIRMWAREEXE 0x002177d8
// SYMBOL: _ZN5Utils7killallERKSs
int Utils::killall(const std::string &name) {
    DIR *dir = opendir("/proc");
    if (dir == NULL) {
        qCritical() << "Utils: opendir '/proc' error : " << QString(strerror(errno));
        return -errno;
    }

    int ret = 0;
    struct dirent *entry;
    char path[256];
    char procName[256];
    char line[4096];
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_type != DT_DIR) {
            continue;
        }
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        snprintf(path, sizeof(path), "/proc/%s/status", entry->d_name);
        FILE *fp = fopen(path, "r");
        if (fp == NULL) {
            continue;
        }

        if (fgets(line, sizeof(line) - 1, fp) != NULL) {
            sscanf(line, "%*s%s", procName);
            if (strcmp(name.c_str(), procName) == 0) {
                qDebug() << "Utils: kill %s, PID : " << QString().fromStdString(name) << QString(entry->d_name);
                if (kill(atoi(entry->d_name), SIGKILL) != 0) {
                    qCritical() << "Utils: kill SIGKILL : " << QString().fromStdString(name) << "error:" << QString(strerror(errno));
                    ret = -errno;
                }
            }
        }
        fclose(fp);
    }

    closedir(dir);
    return ret;
}
