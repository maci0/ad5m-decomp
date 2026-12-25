// Wave 43 sys-3100-w43
// Targets (3 unmatched functions, 9,086 B total):
//   0x00151b00 (2,740 B) _ZN9ClientAPI14clientRecvSyncERSs
//   0x000a7c60 (3,128 B) _Z20deleteLevelPrintDatav
//   0x000a91c4 (3,218 B) _Z13read3mfConfig7QStringR4QMapIi8MFConfigE

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <string>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QMap>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

class ClientAPI : public QObject {
public:
    int m_clientFd;            // +0x08
    char *m_buf;               // +0x0c
    unsigned int m_bufSize;    // +0x10
    unsigned int m_len;        // +0x14
    unsigned int m_pos;        // +0x18
    std::string m_str;         // +0x1c

    int clientRecvSync(std::string &data);
};

// ADDRESS: FIRMWAREEXE 0x00151b00
// SYMBOL: _ZN9ClientAPI14clientRecvSyncERSs
int ClientAPI::clientRecvSync(std::string &data) {
    std::string endTag("\x03");
    std::string tmp("");
    tmp.clear();
    data.clear();
    fd_set fds;
    while (data.size() == 0) {
        FD_ZERO(&fds);
        FD_SET(m_clientFd, &fds);
        struct timeval tv = {5, 0};

        int ret = select(m_clientFd + 1, &fds, NULL, NULL, &tv);
        if (ret < 0) {
            qWarning() << "../source/serial/clientAPI.cpp" << __FUNCTION__ << "select error";
        } else if (ret == 0) {
            qWarning() << "../source/serial/clientAPI.cpp" << __FUNCTION__ << "select timeout";
        } else if (FD_ISSET(m_clientFd, &fds)) {
            int n = recv(m_clientFd, m_buf + m_pos, m_bufSize - m_pos, MSG_DONTWAIT);
            if (n < 0) {
                qDebug() << "../source/serial/clientAPI.cpp" << __FUNCTION__ << "Serial: read fail: " << strerror(errno);
                return -1;
            }
            m_pos += n;
            char *p = strstr(m_buf + m_len, endTag.c_str());
            if (p != NULL) {
                *p = '3';
                data = m_buf + m_len;
                m_len += data.size() + endTag.size();
            }
            if (m_len >= m_pos) {
                if (m_pos >= m_bufSize) {
                    m_buf[m_bufSize - 1] = 0;
                    qDebug() << "../source/serial/clientAPI.cpp" << __FUNCTION__ << "Serial: too many invalid message";
                }
                m_len = 0;
                m_pos = 0;
            }
        }
    }
    return data.size();
}

// UNPROMOTED: FIRMWAREEXE 0x000a7c60
// UNPROMOTED_SYMBOL: _Z20deleteLevelPrintDatav
int deleteLevelPrintData() {
    QString cfgPath = "/opt/config/printer.cfg";
    QString tmpPath = QString("/opt/config/printer.cfg") + ".tmp";
    QFile cfgFile(cfgPath);
    QFile tmpFile(tmpPath);
    if (tmpFile.exists()) {
        tmpFile.remove();
        sync();
    }
    if (QFile::copy(cfgPath, tmpPath)) {
        QStringList list;
        QString line;
        tmpFile.open(QIODevice::ReadWrite);
        bool isBedMesh = false;
        while (!tmpFile.atEnd()) {
            line = tmpFile.readLine();
            if (line.contains("[bed_mesh default]")) {
                isBedMesh = true;
                continue;
            }
            if (isBedMesh) {
                if (line.contains("[")) {
                    isBedMesh = false;
                    list.append(line);
                }
            } else {
                list.append(line);
            }
        }
        sync();
        tmpFile.close();
        QString lastLine = list.at(list.length() - 1).trimmed();
        qCritical() << __func__ << "removeAt(list.length() - 1)" << lastLine;
        if (lastLine == "#*#") {
            list.removeAt(list.length() - 1);
        }
        bool hasOnlySaveConfig = false;
        for (int i = 0; i < list.size(); i++) {
            if (list.at(i).contains("SAVE_CONFIG")) {
                if (!list.at(i).contains("[")) {
                    hasOnlySaveConfig = true;
                } else {
                    hasOnlySaveConfig = false;
                    break;
                }
            }
        }
        if (hasOnlySaveConfig) {
            QStringList tmpList;
            for (int i = 0; i < list.size(); i++) {
                if (!list.at(i).contains("SAVE_CONFIG")) {
                    tmpList.append(list.at(i));
                }
            }
            list.clear();
            for (int i = 0; i < tmpList.size(); i++) {
                list.append(tmpList.at(i));
            }
        }
        tmpFile.open(QIODevice::ReadWrite | QIODevice::Truncate);
        for (int i = 0; i < list.size(); i++) {
            qCritical() << __func__ << list.at(i);
            tmpFile.write(list.at(i).toStdString().c_str());
        }
        sync();
        tmpFile.close();
        sync();
        if (cfgFile.exists()) {
            cfgFile.remove();
            sync();
        }
        for (int i = 0; i < 5; i++) {
            bool ret = QFile::rename(tmpPath, cfgPath);
            qDebug() << "rename ret: " << ret;
            sync();
            sleep(1);
            if (ret) {
                break;
            }
        }
    }
    if (tmpFile.exists()) {
        tmpFile.remove();
        sync();
    }
    return 0;
}

struct MFConfig {
    int platerId;          // +0x00
    QString gcodeFile;     // +0x04
    QString thumbnailFile; // +0x08
};

// UNPROMOTED: FIRMWAREEXE 0x000a91c4
// UNPROMOTED_SYMBOL: _Z13read3mfConfig7QStringR4QMapIi8MFConfigE
void read3mfConfig(QString filePath, QMap<int, MFConfig> &configMap) {
    configMap.clear();
    MFConfig cfg;
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    }
    bool inPlate = false;
    QString line;
    QString gcodeFile;
    QString thumbnailFile;
    while (!file.atEnd()) {
        line = file.readLine().trimmed();
        if (line.contains("<plate>")) {
            inPlate = true;
            continue;
        }
        if (inPlate) {
            if (line.contains("</plate>")) {
                inPlate = false;
                configMap.insert(cfg.platerId, cfg);
                qDebug() << " plater_id:" << cfg.platerId;
                qDebug() << " gcode_file:" << cfg.gcodeFile;
                qDebug() << " thumbnail_file:" << cfg.thumbnailFile;
                qDebug() << "\n";
            } else if (line.contains("key=\"plater_id\"")) {
                int start = line.indexOf("value=") + 7;
                cfg.platerId = line.mid(start, line.length() - start - 3).toInt();
            } else if (line.contains("key=\"gcode_file\"")) {
                int start = line.indexOf("value=") + 7;
                gcodeFile = line.mid(start, line.length() - start - 3);
                cfg.gcodeFile = gcodeFile;
            } else if (line.contains("key=\"thumbnail_file\"")) {
                int start = line.indexOf("value=") + 7;
                thumbnailFile = line.mid(start, line.length() - start - 3);
                cfg.thumbnailFile = thumbnailFile;
            }
        }
    }
    file.close();
}
