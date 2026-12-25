// Wave 40 stl-nim-rtmp-w40
#include <stdint.h>
#include <stddef.h>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __func__ pools via ldr [pc].
static const char *__attribute__((used)) s_stl_nim_rtmp_w40_rodata_anchor() { return __func__; }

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
} // namespace ffupserver

// 1. std::vector<ffupserver::PackageInfo>::operator=(const std::vector<ffupserver::PackageInfo>&)
template std::vector<ffupserver::PackageInfo> &std::vector<ffupserver::PackageInfo>::operator=(
    const std::vector<ffupserver::PackageInfo> &);
// ADDRESS: FIRMWAREEXE 0x0015afe8
// SYMBOL: _ZNSt6vectorIN10ffupserver11PackageInfoESaIS1_EEaSERKS3_
static void _anchor_0015afe8() {}

// 2. NimSubscribeCB(int, int, const char*, const char*, const void*)
// ADDRESS: FIRMWAREEXE 0x00257b68
// SYMBOL: _Z14NimSubscribeCBiiPKcS0_PKv
void NimSubscribeCB(int res_code, int event_type, const char *faild_list_json, const char *json_extension, const void *user_data) {
    (void)user_data;
    qDebug() << __func__ << "res_code: " << res_code;
    qDebug() << __func__ << "event_type: " << event_type;
    qDebug() << __func__ << "faild_list_json: " << QString(faild_list_json);
    qDebug() << __func__ << "json_extension: " << QString(json_extension);
}
