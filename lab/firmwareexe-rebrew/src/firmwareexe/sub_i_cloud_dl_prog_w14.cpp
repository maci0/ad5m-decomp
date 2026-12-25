#include <QtCore/QString>

static int s_dummy;
static const QString ICON_PATH = ":/res/icon/";

class CloudDownLoadProgress {
public:
    static CloudDownLoadProgress *instCloudDownLoadProgress;
};

CloudDownLoadProgress *CloudDownLoadProgress::instCloudDownLoadProgress = 0;

// ADDRESS: FIRMWAREEXE 0x000377d8
// SYMBOL: _GLOBAL__sub_I__ZN21CloudDownLoadProgress25instCloudDownLoadProgressE
static __attribute__((used)) void *keep_dummy() { return &s_dummy; }
