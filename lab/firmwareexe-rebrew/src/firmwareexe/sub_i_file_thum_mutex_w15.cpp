#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

namespace ffsdk {
class Mutex {
public:
    Mutex();
    ~Mutex();
};
}

ffsdk::Mutex g_file_thum_mutex;

// ADDRESS: FIRMWAREEXE 0x00035f70
// SYMBOL: _GLOBAL__sub_I_g_file_thum_mutex
static void _sub_i_anchor() {}
