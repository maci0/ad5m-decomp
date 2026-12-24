#include <string>
#include <vector>

#include <QtCore/QString>
#include <QtCore/QStringList>

namespace ffupserver {

enum PackageType {
    PKG_KERNEL = 0,
    PKG_CONTROL = 1,
    PKG_LIBRARY = 2,
    PKG_SOFTWARE = 3
};

struct PackageInfo {
    PackageType type;
    int forceUpdate;
    long buildTime;
    std::string ver;
    std::string md5;
    std::string url;
    std::string changelistZhCN;
    std::string changelistEn;
};

struct PackageUpdateInfo {
    int code;
    std::string msg;
    std::string sessionId;
    std::vector<PackageInfo> pkgs;
};

} // namespace ffupserver

class UpdateManager {
public:
    static QString buildUpdateDescription(const ffupserver::PackageUpdateInfo &info, bool isChinese);
};

// ADDRESS: FIRMWAREEXE 0x00154554
// SYMBOL: _ZN13UpdateManager22buildUpdateDescriptionERKN10ffupserver17PackageUpdateInfoEb
QString UpdateManager::buildUpdateDescription(const ffupserver::PackageUpdateInfo &info, bool isChinese)
{
    QString result = "";
    QStringList seen;
    for (size_t i = 0; i < info.pkgs.size(); ++i) {
        const ffupserver::PackageInfo &pkg = info.pkgs[i];
        QString desc = isChinese
            ? QString().fromStdString(pkg.changelistZhCN)
            : QString().fromStdString(pkg.changelistEn);
        if (desc.isEmpty() || seen.contains(desc)) {
            continue;
        }
        seen.append(desc);
        result += desc + "\n";
    }
    return result;
}
