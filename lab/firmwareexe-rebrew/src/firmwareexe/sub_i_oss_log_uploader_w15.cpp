#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";
static const QString OSS_KEY_A = "A7dK9xP2LmQ4sT8Z";
static const QString OSS_KEY_B = "s9Kf3Lx2Pq8Vn4TzA1mR6YwB";

class QObject;
class OssLogUploader {
public:
    OssLogUploader(QObject *parent);
};

// ADDRESS: FIRMWAREEXE 0x000393ec
// SYMBOL: _GLOBAL__sub_I__ZN14OssLogUploaderC2EP7QObject
OssLogUploader::OssLogUploader(QObject *parent) {
    (void)parent;
}
