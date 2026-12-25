#include <stddef.h>
#include <stdint.h>
#include <string>
#include <vector>

#include <QtCore/QList>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>

namespace ffupserver {
struct PackageItem {
    uint8_t pad_0[24];
    std::string descZh; // +24
    std::string descEn; // +28
};

struct PackageUpdateInfo {
    uint8_t pad_0[12];
    std::vector<PackageItem> packages; // +12
};

struct PkgVersionInfo {
    int type;   // +0x00
    int major;  // +0x04
    int minor;  // +0x08
    int patch;  // +0x0c
    int cfgA;   // +0x10
    int cfgB;   // +0x14
    int flag;   // +0x18
};
} // namespace ffupserver

struct current_version {
    std::string s00;
    std::string s04;
    std::string s08;
    std::string s0c;
    std::string s10;
};

struct UpdateConfig {
    uint32_t w00;
    uint32_t w04;
    uint32_t w08;
    uint32_t w0c;
    uint32_t w10;
    uint32_t w14;
};

class Config {
public:
    UpdateConfig *getUpdateConfig();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class UpdateManager : public QObject {
public:
    uint8_t pad_08[0x28];
    std::string m_curVer;                              // +0x30
    std::string m_vid;                                 // +0x34
    std::string m_pid;                                 // +0x38
    std::string m_model;                               // +0x3c
    std::string m_str40;                               // +0x40
    uint32_t pad_44;
    int m_major;                                       // +0x48
    int m_minor;                                       // +0x4c
    int m_patch;                                       // +0x50
    uint8_t pad_54[0x08];
    int m_int5c;                                       // +0x5c
    std::vector<ffupserver::PkgVersionInfo> m_pkgs;    // +0x60

    void versionDetail(const QString &ver, int &major, int &minor, int &patch);
    QString buildUpdateDescription(const ffupserver::PackageUpdateInfo &info, bool isZh);
    void checkUpdate(current_version &ver);
};

// UNPROMOTED: 0x154554 size 718
// UNPROMOTED_SYMBOL: _ZN13UpdateManager22buildUpdateDescriptionERKN10ffupserver17PackageUpdateInfoEb
QString UpdateManager::buildUpdateDescription(const ffupserver::PackageUpdateInfo &info, bool isZh)
{
    QString result("");
    QStringList seen;
    for (size_t i = 0; i < info.packages.size(); ++i) {
        QString desc;
        if (isZh) {
            desc = QString::fromStdString(info.packages[i].descZh);
        } else {
            desc = QString::fromStdString(info.packages[i].descEn);
        }
        if (!desc.isEmpty() && !seen.contains(desc)) {
            seen.append(desc);
            result += desc + "\n";
        }
    }
    return result;
}

// ADDRESS: FIRMWAREEXE 0x0015496c
// SYMBOL: _ZN13UpdateManager11checkUpdateER15current_version
void UpdateManager::checkUpdate(current_version &ver)
{
    UpdateConfig *cfg = getConfigFile()->configFile()->getUpdateConfig();
    m_pkgs.clear();
    m_curVer = ver.s00;
    m_vid = "2B71";
    m_pid = "0024";
    m_model = "Flashforge Adventurer 5M Pro";
    m_str40 = "";

    QString v("2.0.0");
    versionDetail(v, m_major, m_minor, m_patch);
    m_int5c = 0;

    ffupserver::PkgVersionInfo item;

    v = QString::fromStdString(ver.s04);
    item.type = 0;
    versionDetail(v, item.major, item.minor, item.patch);
    item.cfgA = cfg->w10;
    item.cfgB = cfg->w14;
    item.flag = 0;
    m_pkgs.push_back(item);

    v = QString::fromStdString(ver.s08);
    item.type = 1;
    versionDetail(v, item.major, item.minor, item.patch);
    item.cfgA = cfg->w0c;
    item.cfgB = cfg->w14;
    item.flag = 0;
    m_pkgs.push_back(item);

    v = QString::fromStdString(ver.s0c);
    item.type = 2;
    versionDetail(v, item.major, item.minor, item.patch);
    item.cfgA = cfg->w08;
    item.cfgB = cfg->w14;
    item.flag = 0;
    m_pkgs.push_back(item);

    v = QString::fromStdString(ver.s10);
    item.type = 3;
    versionDetail(v, item.major, item.minor, item.patch);
    item.cfgA = cfg->w04;
    item.cfgB = cfg->w14;
    item.flag = 0;
    m_pkgs.push_back(item);
}
