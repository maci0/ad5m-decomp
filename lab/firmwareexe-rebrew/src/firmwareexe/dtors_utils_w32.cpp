// Wave 32 dtors-utils-w32
// UNPROMOTED-ONLY file; do not promote or modify rebrew-functions.toml.

#include <ctype.h>
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <string>
#include <vector>

#include <QtCore/QByteArray>
#include <QtCore/QChar>
#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QMap>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QUuid>
#include <QtGui/QAbstractButton>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>

extern "C" {
void curl_global_cleanup(void);
unsigned char *MD5(const unsigned char *d, size_t n, unsigned char *md);
}

// ============================================================================
// 1. QMap<int, MFConfig>::~QMap() @ 0x00060ac8 (128 B)
// ============================================================================
struct MFConfig {
    int f0;
    QString s1;
    QString s2;
};

template QMap<int, MFConfig>::~QMap();
// ADDRESS: FIRMWAREEXE 0x00060ac8
// SYMBOL: _ZN4QMapIi8MFConfigED2Ev
static void _anchor_00060ac8() {}

// ============================================================================
// 2. ffupserver::PackageUpdateInfo::~PackageUpdateInfo() @ 0x00060708 (490 B)
// ============================================================================
namespace ffupserver {
struct PackageInfo {
    int type;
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
    ~PackageUpdateInfo();
};
// ADDRESS: FIRMWAREEXE 0x00060708
// SYMBOL: _ZN10ffupserver17PackageUpdateInfoD2Ev
PackageUpdateInfo::~PackageUpdateInfo() {}
} // namespace ffupserver

// ============================================================================
// 3. UrlSaveBase64::base64Decode(std::string const&, std::string&) @ 0x0020f688 (490 B)
// ============================================================================
static const std::string base64_chars =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789-_";

static inline bool is_base64(unsigned char c) {
    return (isalnum(c) || (c == '+') || (c == '/'));
}

class UrlSaveBase64 {
public:
    static int base64Decode(const std::string &encoded_string, std::string &out);
};

// UNPROMOTED: FIRMWAREEXE 0x0020f688
// UNPROMOTED_SYMBOL: _ZN13UrlSaveBase6412base64DecodeERKSsRSs
int UrlSaveBase64::base64Decode(const std::string &encoded_string, std::string &out) {
    int in_len = encoded_string.size();
    int i = 0;
    int j = 0;
    int in_ = 0;
    unsigned char char_array_4[4], char_array_3[3];
    out = "";

    while (in_len-- && (encoded_string[in_] != '=') && is_base64(encoded_string[in_])) {
        char_array_4[i++] = encoded_string[in_];
        in_++;
        if (i == 4) {
            for (i = 0; i < 4; i++)
                char_array_4[i] = base64_chars.find(char_array_4[i]);

            char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
            char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
            char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

            for (i = 0; (i < 3); i++)
                out += char_array_3[i];
            i = 0;
        }
    }

    if (i) {
        for (j = i; j < 4; j++)
            char_array_4[j] = 0;

        for (j = 0; j < 4; j++)
            char_array_4[j] = base64_chars.find(char_array_4[j]);

        char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
        char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
        char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

        for (j = 0; (j < i - 1); j++)
            out += char_array_3[j];
    }

    return 0;
}

// ============================================================================
// 4. AesGcmUtil::generateSign(QString const&, long long, QString const&) @ 0x0025d334 (508 B)
// ============================================================================
class AesGcmUtil {
public:
    static QString generateSign(const QString &a, long long timestamp, const QString &b);
};

// UNPROMOTED: FIRMWAREEXE 0x0025d334
// UNPROMOTED_SYMBOL: _ZN10AesGcmUtil12generateSignERK7QStringxS2_
QString AesGcmUtil::generateSign(const QString &a, long long timestamp, const QString &b) {
    QString raw = a + QString::number(timestamp, 10) + b;
    QByteArray utf8 = raw.toUtf8();
    unsigned char digest[16];
    MD5(reinterpret_cast<const unsigned char *>(utf8.constData()), utf8.size(), digest);
    QString result;
    for (int i = 0; i < 16; ++i) {
        result += QString("%1").arg((long long)digest[i], 2, 16, QChar('0')).toLower();
    }
    return result;
}

// ============================================================================
// 5. MachineInfo::~MachineInfo() @ 0x001a0f10 (384 B)
// ============================================================================
namespace Ui {
class MachineInfo;
}
class MachineInfo : public QDialog {
public:
    static MachineInfo *instMachineInfo;
    Ui::MachineInfo *ui; // +0x14 (20)
    virtual ~MachineInfo();
};
MachineInfo *MachineInfo::instMachineInfo = 0;

// UNPROMOTED: FIRMWAREEXE 0x001a0f10
// UNPROMOTED_SYMBOL: _ZN11MachineInfoD2Ev
MachineInfo::~MachineInfo() {
    qCritical() << "../source/UI/machineInfo.cpp" << "~MachineInfo";
    instMachineInfo = 0;
    delete (char *)ui;
}

// ============================================================================
// 6. SerialObject::~SerialObject() @ 0x000b8968 (504 B)
// ============================================================================
class SerialObject : public QObject {
public:
    QMutex m_08;              // 0x08
    QList<QString> m_0c;      // 0x0c
    QList<QString> m_10;      // 0x10
    char pad_14[8];
    QString m_1c;             // 0x1c
    char pad_20[4];
    QMutex m_24;              // 0x24
    QMutex m_28;              // 0x28
    QMutex m_2c;              // 0x2c
    QMutex m_30;              // 0x30
    QMutex m_34;              // 0x34
    QMutex m_38;              // 0x38
    QMutex m_3c;              // 0x3c
    QMutex m_40;              // 0x40
    QString m_44;             // 0x44
    QString m_48;             // 0x48
    char pad_4c[12];
    QString m_58;             // 0x58
    char pad_5c[12];
    QMutex m_68;              // 0x68
    char pad_6c[24];
    QMutex m_84;              // 0x84
    char pad_88[4];
    QMutex m_8c;              // 0x8c
    char pad_90[28];
    QString m_ac;             // 0xac
    char pad_b0[4];
    struct SubB4 {
        QString m_b4;         // 0xb4
        QString m_b8;         // 0xb8
        QString m_bc;         // 0xbc
        QString m_c0;         // 0xc0
    } m_sub_b4;               // 0xb4
    char pad_c4[36];
    QString m_e8;             // 0xe8
    QString m_ec;             // 0xec
    QString m_f0;             // 0xf0
    QString m_f4;             // 0xf4
    QString m_f8;             // 0xf8
    QString m_fc;             // 0xfc
    char pad_100[4];
    QString m_104;            // 0x104
    QString m_108;            // 0x108
    QString m_10c;            // 0x10c
    QString m_110;            // 0x110
    char pad_114[8];
    QString m_11c;            // 0x11c
    QMutex m_120;             // 0x120
    QString m_124;            // 0x124
    char pad_128[52];
    QString m_15c;            // 0x15c
    QString m_160;            // 0x160
    QString m_164;            // 0x164
    QString m_168;            // 0x168
    QString m_16c;            // 0x16c
    QString m_170;            // 0x170
    char pad_174[8];
    QString m_17c;            // 0x17c
    QString m_180;            // 0x180
    QString m_184;            // 0x184
    QString m_188;            // 0x188
    QString m_18c;            // 0x18c
    QString m_190;            // 0x190
    char pad_194[36];
    std::string m_1b8;        // 0x1b8
    char pad_1bc[12];
    QMutex m_1c8;             // 0x1c8

    virtual ~SerialObject();
};

// ADDRESS: FIRMWAREEXE 0x000b8968
// SYMBOL: _ZN12SerialObjectD2Ev
SerialObject::~SerialObject() {}

// ============================================================================
// 7. MainWindow::~MainWindow() @ 0x00048ee8 (576 B)
// ============================================================================
namespace ffsdk {
class Mutex {
public:
    char data[24];
    ~Mutex();
};
} // namespace ffsdk

struct MainWindowBar {
    int f0;
};

class CameraRun {
public:
    char data[8];
    ~CameraRun();
};

class LcdDisplay {
public:
    char data[1];
    ~LcdDisplay();
};

class MainWindow : public QMainWindow {
public:
    char pad_14[4];
    QString m_18;             // 0x18
    char pad_1c[4];
    QString m_20;             // 0x20
    char pad_24[8];
    ffsdk::Mutex m_2c;        // 0x2c
    ffsdk::Mutex m_44;        // 0x44
    QString m_5c;             // 0x5c
    ffsdk::Mutex m_60;        // 0x60
    ffsdk::Mutex m_78;        // 0x78
    char pad_90[4];
    ffsdk::Mutex m_94;        // 0x94
    pthread_mutex_t m_ac;     // 0xac
    QString m_c4;             // 0xc4
    QMutex m_c8;              // 0xc8
    ffsdk::Mutex m_cc;        // 0xcc
    ffsdk::Mutex m_e4;        // 0xe4
    char pad_fc[4];
    std::string m_100;        // 0x100
    std::string m_104;        // 0x104
    std::string m_108;        // 0x108
    std::string m_10c;        // 0x10c
    std::string m_110;        // 0x110
    std::string m_114;        // 0x114
    std::string m_118;        // 0x118
    std::string m_11c;        // 0x11c
    char pad_120[8];
    std::string m_128;        // 0x128
    std::string m_12c;        // 0x12c
    char pad_130[44];
    QString m_15c;            // 0x15c
    QString m_160;            // 0x160
    QString m_164;            // 0x164
    QMutex m_168;             // 0x168
    char pad_16c[4];
    QMutex m_170;             // 0x170
    pthread_mutex_t m_174;    // 0x174
    char pad_18c[12];
    void *ui;                 // 0x198
    char pad_19c[60];
    QString m_1d8;            // 0x1d8
    char pad_1dc[12];
    QString m_1e8;            // 0x1e8
    QString m_1ec;            // 0x1ec
    QString m_1f0;            // 0x1f0
    char pad_1f4[8];
    QMutex m_1fc;             // 0x1fc
    CameraRun m_200;          // 0x200
    char pad_208[1];
    LcdDisplay m_209;         // 0x209
    char pad_20a[2];
    pthread_mutex_t m_20c;    // 0x20c
    pthread_mutex_t m_224;    // 0x224
    pthread_mutex_t m_23c;    // 0x23c
    pthread_mutex_t m_254;    // 0x254
    pthread_mutex_t m_26c;    // 0x26c
    char pad_284[4];
    pthread_mutex_t m_288;    // 0x288
    pthread_mutex_t m_2a0;    // 0x2a0
    char pad_2b8[4];
    QList<MainWindowBar> m_2bc; // 0x2bc

    virtual ~MainWindow();
};

// UNPROMOTED: FIRMWAREEXE 0x00048ee8
// UNPROMOTED_SYMBOL: _ZN10MainWindowD1Ev
MainWindow::~MainWindow() {
    curl_global_cleanup();
    pthread_mutex_destroy(&m_20c);
    pthread_mutex_destroy(&m_224);
    pthread_mutex_destroy(&m_23c);
    pthread_mutex_destroy(&m_254);
    pthread_mutex_destroy(&m_288);
    pthread_mutex_destroy(&m_2a0);
    pthread_mutex_destroy(&m_ac);
    pthread_mutex_destroy(&m_174);
    pthread_mutex_destroy(&m_26c);
    operator delete(ui);
}

// ============================================================================
// 8. NetworkMode::createPrintId() @ 0x001e63a0 (414 B)
// ============================================================================
class Config {
public:
    void setLanModeCode(const std::string &code);
};
class GetConfigFile {
public:
    Config *configFile();
};
GetConfigFile *getConfigFile();

namespace Ui {
struct NetworkMode {
    char pad[24];
    QAbstractButton *label_printId; // +0x18 (24)
};
} // namespace Ui

class NetworkMode {
public:
    char pad[20];
    Ui::NetworkMode *ui; // +0x14 (20)
    void createPrintId();
};

// UNPROMOTED: FIRMWAREEXE 0x001e63a0
// UNPROMOTED_SYMBOL: _ZN11NetworkMode13createPrintIdEv
void NetworkMode::createPrintId() {
    QString str = QUuid::createUuid().toString();
    ui->label_printId->setText(str.mid(1, 8));
    getConfigFile()->configFile()->setLanModeCode(ui->label_printId->text().trimmed().toStdString());
}

// ============================================================================
// 9. CameraControl::destroyInputAndOutputClass() @ 0x0022f964 (432 B)
// ============================================================================
class InputCamera {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~InputCamera();
};

class OutputHttp {
public:
    ~OutputHttp();
};

class CameraControl {
public:
    char pad_00[0x1c];
    pthread_mutex_t m_1c;     // 0x1c (28)
    pthread_mutex_t m_34;     // 0x34 (52)
    char pad_4c[4];
    pthread_cond_t m_50;      // 0x50 (80)
    char pad_80[8];
    InputCamera *m_input;     // 0x88 (136)
    OutputHttp *m_output;     // 0x8c (140)
    void destroyInputAndOutputClass();
};

// UNPROMOTED: FIRMWAREEXE 0x0022f964
// UNPROMOTED_SYMBOL: _ZN13CameraControl26destroyInputAndOutputClassEv
void CameraControl::destroyInputAndOutputClass() {
    qCritical() << "destroyInputAndOutputClass" << 225;
    if (m_input) {
        delete m_input;
        m_input = 0;
    }
    if (m_output) {
        delete m_output;
        m_output = 0;
    }
    pthread_mutex_destroy(&m_34);
    pthread_cond_destroy(&m_50);
    pthread_mutex_destroy(&m_1c);
    system("echo 3 > /proc/sys/vm/drop_caches");
}
