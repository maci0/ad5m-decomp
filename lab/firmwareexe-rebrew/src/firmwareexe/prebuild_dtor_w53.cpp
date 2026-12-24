#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFileInfo>
#include <QtCore/QMap>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QDialog>

static const char *__attribute__((used)) s_prebuild_dtor_w53_rodata_anchor() { return __func__; }

namespace ffsdk {
class FileManager {
public:
    static bool removeDir(const std::string &path, bool flag);
};
}

class Ui_PreBuild {
public:
    void *pad[27];
};

namespace Ui {
class PreBuild : public Ui_PreBuild {};
}

struct MFConfig {
    int id;
    QString a;
    QString b;
};

class PreBuild : public QDialog {
public:
    static PreBuild *instPreBuild;

    Ui::PreBuild *ui;
    int m_fromWhere;
    QString m_filePath;
    QString m_3mfFileName;
    QString m_3mfThumName;
    int m_count;
    QMap<int, MFConfig> m_map;
    uint8_t pad_30[0x64 - 0x30];
    int m_mfIndex;
    QString m_qstr68;
    QString m_qstr6c;
    QString m_qstr70;
    QString m_qstr74;

    virtual ~PreBuild();
};

static PreBuild *s_bss_pad[4];
PreBuild *PreBuild::instPreBuild = 0;

static void __attribute__((used)) ctx_touch_bss() {
    s_bss_pad[0] = PreBuild::instPreBuild;
}

// ADDRESS: FIRMWAREEXE 0x0009b48c
// SYMBOL: _ZN8PreBuildD2Ev
PreBuild::~PreBuild()
{
    qCritical() << "../source/dialog/preBuild.cpp" << __func__;
    QString suffix = m_filePath.split("/").last().split('.').last().trimmed();
    if (suffix == "3mf") {
        QString dir = QString("/data/3mf/model") + "/" + QFileInfo(m_filePath).completeBaseName();
        if (QDir(dir).exists()) {
            ffsdk::FileManager::removeDir(dir.toStdString(), false);
        }
    }
    instPreBuild = 0;
    delete ui;
}

static void __attribute__((used)) ctx_remove_dir_1(QString a) {
    ffsdk::FileManager::removeDir(a.toStdString(), false);
}

static void __attribute__((used)) ctx_remove_dir_2(QString a) {
    ffsdk::FileManager::removeDir(a.toStdString(), true);
}

static void __attribute__((used)) ctx_remove_dir_3(QString a, QString b) {
    ffsdk::FileManager::removeDir(a.toStdString(), false);
    ffsdk::FileManager::removeDir(b.toStdString(), false);
}
