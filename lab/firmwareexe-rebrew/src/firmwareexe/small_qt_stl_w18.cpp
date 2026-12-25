#include <stdint.h>
#include <stdio.h>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <memory>
#include <functional>
#include <regex>
#include <QList>
#include <QMap>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QXmlStreamAttribute>

// --- Minimal domain types matching firmwareExe layouts ---

struct MainWindowBar {
    int f00;
};

struct MFConfig {
    int f00;
    QString s0;
    QString s1;
};

namespace WIFINAMESPACE {
struct wifi_ap_t {
    std::string ssid;
    int signalStrength;
    int frequency;
    std::string bssid;
    std::string auth;
};
} // namespace WIFINAMESPACE

struct Vec2d {
    double x;
    double y;
    Vec2d() : x(0.0), y(0.0) {}
    Vec2d(const Vec2d &o) : x(o.x), y(o.y) {}
};

namespace ssio {
struct message {};
} // namespace ssio

class QWidget {
public:
    void setEnabled(bool);
};

class UiSettings {
public:
    QWidget *tabWidget;
};

class SerialObject {
public:
    void setCanPoweroff(bool);
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setPrinterStatus(bool, bool);
};

class Settings {
public:
    char _pad[20];
    SerialObject *m_serial; // +20
    UiSettings *ui;         // +24
    void setMainWindowButtonEnable(bool, bool, bool, bool, bool, bool);
    void setCalibratonButtonEnable(bool enable, bool flag);
    void triggerCalibration(bool flag);
};

void Settings::setCalibratonButtonEnable(bool enable, bool flag) {
    if (enable) {
        setMainWindowButtonEnable(true, true, true, true, true, true);
        ui->tabWidget->setEnabled(true);
        m_serial->setCanPoweroff(true);
        MainWindow::instMainWindow->setPrinterStatus(false, flag);
    } else {
        setMainWindowButtonEnable(false, false, false, false, false, false);
        ui->tabWidget->setEnabled(false);
        m_serial->setCanPoweroff(false);
        MainWindow::instMainWindow->setPrinterStatus(true, flag);
    }
}

void Settings::triggerCalibration(bool flag) {
    setCalibratonButtonEnable(true, flag);
}

// --- OrcaServer chunk lambda (0x001e826c, 44B) ---

namespace httplib {
struct Request {};
struct Response {};
struct ContentReader {};
} // namespace httplib

class OrcaServer {
public:
    void setUploadProgress(int cur, int total);
    void request_upload_gcode(const httplib::Request &, httplib::Response &, const httplib::ContentReader &);
};

void OrcaServer::request_upload_gcode(const httplib::Request &, httplib::Response &, const httplib::ContentReader &) {
    bool hasErr = false;
    int curBytes = 0;
    int totalBytes = 0;
    FILE *fp = 0;
    std::function<bool(const char *, unsigned int)> f_first = [](const char *, unsigned int) { return true; };
    std::function<bool(const char *, unsigned int)> f_chunk =
        [&hasErr, &curBytes, fp, &totalBytes, this](const char *, unsigned int len) {
            if (!hasErr) {
                curBytes += (int)len;
                fflush(fp);
                this->setUploadProgress(curBytes, totalBytes);
            }
            return true;
        };
    (void)f_first;
    (void)f_chunk;
}

// --- Template / helper instantiations ---

// QStringList::~QStringList (0x000cf9f0, 36B)
void _emit_qstringlist_dtor(QStringList &sl) {
    sl.append(QString());
}

// QList<WIFINAMESPACE::wifi_ap_t>::~QList (0x000db9a4, 36B)
void _emit_wifi_ap_list_dtor(QList<WIFINAMESPACE::wifi_ap_t> &l, const WIFINAMESPACE::wifi_ap_t &ap) {
    l.append(ap);
}

// QList<MainWindowBar>::free.isra.49 (0x000448c8, 46B)
void _emit_mwb_free(QList<MainWindowBar> &l, const MainWindowBar &item) {
    l.append(item);
}

// QVector<QXmlStreamAttribute>::free.isra.39 (0x000aa4d8, 54B) & realloc (0x000b2c04, 344B)
void _emit_xmlattr_vec(QVector<QXmlStreamAttribute> &v, const QXmlStreamAttribute &a) {
    v.append(a);
}
template void QVector<QXmlStreamAttribute>::realloc(int, int);

// QMap<int, MFConfig>::freeData.isra.13 (0x000a212c, 94B) & ~QMap (0x00060ac8, 128B)
template QMap<int, MFConfig>::~QMap();
void _emit_mfconfig_map(QMap<int, MFConfig> &m, int k, const MFConfig &v) {
    m.insert(k, v);
}

// std::__detail::_Hashtable_alloc::_M_allocate_buckets.isra.684 (0x001e7d94, 34B)
void _emit_hashtable_alloc(std::unordered_map<std::string, std::string> &m, const std::string &k, const std::string &v) {
    m[k] = v;
}

// std::default_delete<std::vector<std::pair<long, std::vector<std::sub_match<...> > > > > (0x00032b10, 0x00032b44)
typedef std::vector<std::pair<long, std::vector<std::sub_match<const char *> > > > MatchVecPtr;
typedef std::vector<std::pair<long, std::vector<std::sub_match<std::string::const_iterator> > > > MatchVecIter;

void _emit_default_delete_ptr(std::unique_ptr<MatchVecPtr> &p) {
    p.reset();
}
void _emit_default_delete_iter(std::unique_ptr<MatchVecIter> &p) {
    p.reset();
}

// std::map<std::string, std::shared_ptr<ssio::message>>::operator[](std::string&&) (0x0016bbf4, 148B)
template std::shared_ptr<ssio::message> &
std::map<std::string, std::shared_ptr<ssio::message> >::operator[](std::string &&);

// std::vector<Vec2d>::_M_emplace_back_aux<Vec2d>(Vec2d&&) (0x00247714, 160B)
template void std::vector<Vec2d>::_M_emplace_back_aux<Vec2d>(Vec2d &&);

// std::string::_Rep::_M_dispose.part.0 (0x0020fdf0, 68B) & .part.2 (0x00216ad4, 68B)
void _emit_str_dispose_helper(std::string &s) {
    s.clear();
}
void _emit_str_dispose_a(std::string a, std::string b) {
    if (a.size() > 10) {
        std::string c = a + b;
        _emit_str_dispose_helper(c);
    }
    if (b.size() > 20) {
        std::string d = b + a;
        _emit_str_dispose_helper(d);
    }
}

// --- Anchors ---
// UNPROMOTED: FIRMWAREEXE 0x000cf9f0
// UNPROMOTED_SYMBOL: _ZN11QStringListD1Ev
static void _anchor_000cf9f0() {}

// UNPROMOTED: FIRMWAREEXE 0x000db9a4
// UNPROMOTED_SYMBOL: _ZN5QListIN13WIFINAMESPACE9wifi_ap_tEED1Ev
static void _anchor_000db9a4() {}

// UNPROMOTED: FIRMWAREEXE 0x000448c8
// UNPROMOTED_SYMBOL: _ZN5QListI13MainWindowBarE4freeEPN9QListData4DataE.isra.49
static void _anchor_000448c8() {}

// UNPROMOTED: FIRMWAREEXE 0x000aa4d8
// UNPROMOTED_SYMBOL: _ZN7QVectorI19QXmlStreamAttributeE4freeEP16QVectorTypedDataIS0_E.isra.39
static void _anchor_000aa4d8() {}

// UNPROMOTED: FIRMWAREEXE 0x000b2c04
// UNPROMOTED_SYMBOL: _ZN7QVectorI19QXmlStreamAttributeE7reallocEii
static void _anchor_000b2c04() {}

// ADDRESS: FIRMWAREEXE 0x000a212c
// SYMBOL: _ZN4QMapIi8MFConfigE8freeDataEP8QMapData.isra.45
static void _anchor_000a212c() {}

// UNPROMOTED: FIRMWAREEXE 0x00060ac8
// UNPROMOTED_SYMBOL: _ZN4QMapIi8MFConfigED1Ev
static void _anchor_00060ac8() {}

// ADDRESS: FIRMWAREEXE 0x00075460
// SYMBOL: _ZN8Settings25setCalibratonButtonEnableEbb.part.19
static void _anchor_00075460() {}

// UNPROMOTED: FIRMWAREEXE 0x001e7d94
// UNPROMOTED_SYMBOL: _ZNSt8__detail16_Hashtable_allocISaINS_10_Hash_nodeISt4pairIKSsSsELb1EEEEE19_M_allocate_bucketsEj.isra.684
static void _anchor_001e7d94() {}

// UNPROMOTED: FIRMWAREEXE 0x00032b10
// UNPROMOTED_SYMBOL: _ZNKSt14default_deleteISt6vectorISt4pairIlS0_ISt9sub_matchIPKcESaIS5_EEESaIS8_EEEclEPSA_.isra.850
static void _anchor_00032b10() {}

// UNPROMOTED: FIRMWAREEXE 0x00032b44
// UNPROMOTED_SYMBOL: _ZNKSt14default_deleteISt6vectorISt4pairIlS0_ISt9sub_matchIN9__gnu_cxx17__normal_iteratorIPKcSsEEESaIS8_EEESaISB_EEEclEPSD_.isra.875
static void _anchor_00032b44() {}

// UNPROMOTED: FIRMWAREEXE 0x001e826c
// UNPROMOTED_SYMBOL: _ZNSt17_Function_handlerIFbPKcjEZN10OrcaServer20request_upload_gcodeERKN7httplib7RequestERNS4_8ResponseERKNS4_13ContentReaderEEUlS1_jE0_E9_M_invokeERKSt9_Any_dataS1_j
static void _anchor_001e826c() {}

// ADDRESS: FIRMWAREEXE 0x0016bbf4
// SYMBOL: _ZNSt3mapISsSt10shared_ptrIN4ssio7messageEESt4lessISsESaISt4pairIKSsS3_EEEixEOSs
static void _anchor_0016bbf4() {}

// UNPROMOTED: FIRMWAREEXE 0x00247714
// UNPROMOTED_SYMBOL: _ZNSt6vectorI5Vec2dSaIS0_EE19_M_emplace_back_auxIIS0_EEEvDpOT_
static void _anchor_00247714() {}

// UNPROMOTED: FIRMWAREEXE 0x0020fdf0
// UNPROMOTED_SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_0020fdf0() {}

// UNPROMOTED: FIRMWAREEXE 0x00216ad4
// UNPROMOTED_SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.2
static void _anchor_00216ad4() {}
