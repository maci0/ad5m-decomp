#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtCore/QStringList>

// ADDRESS: FIRMWAREEXE 0x0003bb84
// SYMBOL: _Z15softwareVersionv
QString softwareVersion() {
    std::string cmd = "/bin/ls /opt/PROGRAM/software/";
    FILE *fp = popen(cmd.c_str(), "r");
    if (!fp) {
        return QString("-1");
    }

    std::string res;
    char buf[512];
    while (!feof(fp)) {
        size_t n = fread(buf, 1, 512, fp);
        if (ferror(fp)) {
            return QString("-1");
        }
        buf[n] = '\0';
        res.append(buf, strlen(buf));
    }
    pclose(fp);

    QString ver("0.0.0");
    QStringList lines = QString().fromStdString(res).split("\n");
    QStringList matched;
    matched.clear();
    for (int i = 0; i < lines.size(); ++i) {
        if (lines.at(i).trimmed() != "" && lines.at(i).trimmed().indexOf("2B71") == -1) {
            matched.append(lines.at(i).trimmed());
        }
    }
    if (!matched.isEmpty()) {
        ver = matched.at(matched.size() - 1).trimmed();
    }
    qDebug() << "softwareVersion" << "mcu version" << QString().fromStdString(res) << " real version: " << ver;
    return ver;
}
