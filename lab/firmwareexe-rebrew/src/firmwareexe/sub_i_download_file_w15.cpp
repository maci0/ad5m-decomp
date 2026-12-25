#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>

class DownLoadFile {
public:
    DownLoadFile(long a, long b);
};

// ADDRESS: FIRMWAREEXE 0x00037ae8
// SYMBOL: _GLOBAL__sub_I__ZN12DownLoadFileC2Ell
DownLoadFile::DownLoadFile(long a, long b) {
    (void)a; (void)b;
}
