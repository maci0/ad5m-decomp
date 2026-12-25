#include <stdint.h>
#include <string>
#include <vector>

#include <QtCore/QString>

class GcodeFileInfo {
public:
    ~GcodeFileInfo();

private:
    uint32_t pad[12];
    QString m_s1;
    QString m_s2;
    QString m_s3;
};

// ADDRESS: FIRMWAREEXE 0x000b1818
// SYMBOL: _ZN13GcodeFileInfoD1Ev
GcodeFileInfo::~GcodeFileInfo()
{
}

class SliceInfo {
public:
    ~SliceInfo();

private:
    uint32_t pad[4];
    QString m_s1;
    QString m_s2;
    QString m_s3;
};

// ADDRESS: FIRMWAREEXE 0x000b1874
// SYMBOL: _ZN9SliceInfoD1Ev
SliceInfo::~SliceInfo()
{
}

class thumbnailMgr {
public:
    ~thumbnailMgr();

private:
    QString m_s0;
    QString m_s1;
    QString m_s2;
    QString m_s3;
};

// ADDRESS: FIRMWAREEXE 0x001d265c
// SYMBOL: _ZN12thumbnailMgrD1Ev
thumbnailMgr::~thumbnailMgr()
{
}

namespace ffupserver {

struct PackageElem {
    uint32_t pad[3];
    std::string s1;
    std::string s2;
    std::string s3;
    std::string s4;
    std::string s5;
};

class PackageUpdateInfo {
public:
    ~PackageUpdateInfo();

private:
    uint32_t m_pad;
    std::string m_s1;
    std::string m_s2;
    std::vector<PackageElem> m_items;
};

// UNPROMOTED: FIRMWAREEXE 0x00060708
// UNPROMOTED_SYMBOL: _ZN10ffupserver17PackageUpdateInfoD1Ev
PackageUpdateInfo::~PackageUpdateInfo()
{
}

} // namespace ffupserver
