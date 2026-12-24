#include <stdlib.h>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QIODevice>
#include <QtCore/QString>

class Config {
public:
    std::string getNetworkIp();
    std::string getNetworkGateway();
    std::string getNetworkNetmask();
    std::string getNetworkDns();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

static const char *__attribute__((used)) s_set_static_ip_rodata_anchor() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x000a6684
// SYMBOL: _Z18setNetworkStaticIp7QString
bool setNetworkStaticIp(QString netCardName)
{
    qCritical() << "../source/common/common.cpp" << __FUNCTION__;
    if (QString().fromStdString(getConfigFile()->configFile()->getNetworkDns()).size() == 0) {
        return false;
    }

    QString cmd = "ifconfig " + netCardName + " "
                  + QString().fromStdString(getConfigFile()->configFile()->getNetworkIp())
                  + " netmask "
                  + QString().fromStdString(getConfigFile()->configFile()->getNetworkNetmask());
    int ret = system(cmd.toStdString().c_str());
    qCritical() << "../source/common/common.cpp" << __FUNCTION__ << "ip/netmask/ret: " << ret;

    cmd = "route add default gw "
          + QString().fromStdString(getConfigFile()->configFile()->getNetworkGateway());
    ret = system(cmd.toStdString().c_str());
    qCritical() << "../source/common/common.cpp" << __FUNCTION__ << "gw ret: " << ret;

    QString dns = QString().fromStdString(getConfigFile()->configFile()->getNetworkDns());
    if (dns.size() != 0) {
        QString target = "nameserver " + dns;
        QFile file("/etc/resolv.conf");
        if (!file.open(QIODevice::ReadWrite)) {
            qCritical() << "../source/common/common.cpp" << __FUNCTION__ << "file open error";
        } else {
            QString line;
            bool found = false;
            while (!file.atEnd()) {
                line = file.readLine().trimmed();
                qDebug() << "  line after = " << line;
                if (line == target) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                file.write(target.toStdString().c_str());
            }
        }
        file.close();
    }

    return true;
}
