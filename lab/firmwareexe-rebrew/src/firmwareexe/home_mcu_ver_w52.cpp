#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QWidget>

#include <string>
#include <vector>

namespace ffsdk {
struct FileInfo {
    int type;
    int field_04;
    int field_08;
    std::string path;
    std::string name;
};

class FileManager {
public:
    static std::string fileName(const std::string &path);
    static int entryList(std::vector<FileInfo> &out, const std::string &path,
                         bool a, bool b, bool c, const std::string &d,
                         const std::vector<std::string> &suffix);
};
} // namespace ffsdk

class Home : public QWidget {
public:
    QString mcuVersion();
};

static const char _hmv_rodata_pad[4] = {1, 2, 3, 4};
const void *_use_hmv_rodata_pad() { return _hmv_rodata_pad; }

// ADDRESS: FIRMWAREEXE 0x000629a8
// SYMBOL: _ZN4Home10mcuVersionEv
QString Home::mcuVersion()
{
    std::vector<ffsdk::FileInfo> files;
    std::vector<std::string> suffix;
    suffix.push_back(".xz");

    QString ver("0.0.0");
    QString fileName;

    if (ffsdk::FileManager::entryList(files, "/opt/PROGRAM/control",
                                      false, false, false, "",
                                      std::vector<std::string>()) == 0) {
        for (size_t i = 0; i < files.size(); ++i) {
            fileName = QString().fromStdString(ffsdk::FileManager::fileName(files[i].path));
            qDebug() << __func__ << "fileName:" << fileName;
            if (files[i].type == 2) {
                ver = fileName;
            }
        }
    } else {
        ver = "0.0.0";
    }

    return ver;
}
