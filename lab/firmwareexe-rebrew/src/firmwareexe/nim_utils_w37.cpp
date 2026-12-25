#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <deque>
#include <fstream>
#include <string>
#include <vector>

#include <QtCore/QByteArray>
#include <QtCore/QCryptographicHash>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QIODevice>
#include <QtCore/QObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QStringList>

// Prime .rodata .LANCHOR0+0 so __func__ pools via ldr [pc] for NimReceiveMsgCB / NimLoginCB.
static const char *__attribute__((used)) s_nim_utils_w37_rodata_anchor() { return __func__; }

namespace Json {
enum ValueType { nullValue = 0 };

class Value {
public:
    Value(ValueType type = nullValue);
    ~Value();
    Value &operator[](const char *key);
    bool isMember(const char *key) const;
    int asInt() const;

private:
    int64_t pad_[3];
};

class Reader {
public:
    struct ErrorInfo {
        uint8_t token_[0x0c];
        std::string message_;
        uint8_t extra_[0x04];
    };
    struct Features {
        bool allowComments_;
        bool strictRoot_;
        bool allowDroppedNullPlaceholders_;
        bool allowNumericKeys_;
    };
    typedef std::deque<Value *> Nodes;
    Nodes nodes_;
    std::deque<ErrorInfo> errors_;
    std::string document_;
    const char *begin_;
    const char *end_;
    const char *current_;
    const char *lastValueEnd_;
    Value *lastValue_;
    std::string commentsBefore_;
    Features features_;
    bool collectComments_;

    Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);
};
} // namespace Json

struct NimRegInfo {
    std::string a;  // +0x00 (NimManager+0x08)
    std::string b;  // +0x04 (NimManager+0x0c)
    int64_t id;     // +0x08 (NimManager+0x10)
    std::string c;  // +0x10 (NimManager+0x18)
    std::string d;  // +0x14 (NimManager+0x1c)
    std::string e;  // +0x18 (NimManager+0x20)
    ~NimRegInfo();
};

class NimManager : public QObject {
public:
    NimRegInfo m_regInfo;   // +0x08 (sizeof 0x20 due to int64_t alignment)
    bool m_connected;       // +0x28
    bool m_b29;             // +0x29
    uint8_t m_pad2a[2];     // +0x2a
    std::string m_msgId;    // +0x2c
    bool m_b30;             // +0x30
    bool m_b31;             // +0x31
    bool m_b32;             // +0x32
    bool m_b33;             // +0x33
    bool m_b34;             // +0x34

    void nimLoginSucess();
    void sigNimLoginFailed();
    void receiveMessage(std::string msg);
};

// ADDRESS: FIRMWAREEXE 0x0025a974
// SYMBOL: _Z15NimReceiveMsgCBPKcS0_PKv
void NimReceiveMsgCB(const char *msg, const char *json_exten, const void *user_data) {
    qDebug() << __func__ << "msg: " << QString(msg);
    qDebug() << __func__ << "json_exten: " << QString(json_exten);
    NimManager *mgr = (NimManager *)user_data;
    mgr->receiveMessage(std::string(msg));
}

// ADDRESS: FIRMWAREEXE 0x00257738
// SYMBOL: _Z10NimLoginCBPKcPKv
void NimLoginCB(const char *json_res, const void *user_data) {
    Json::Value root;
    Json::Reader reader;
    reader.parse(std::string(json_res), root, true);
    if (root.isMember("err_code") && root.isMember("login_step")) {
        int code = root["err_code"].asInt();
        int step = root["login_step"].asInt();
        qDebug() << __func__ << "login code: " << code << " step: " << step;
        NimManager *mgr = (NimManager *)user_data;
        if (code == 20002) {
            mgr->nimLoginSucess();
        } else if (code == 200) {
            if (step == 3) {
                mgr->nimLoginSucess();
            }
        } else {
            mgr->m_connected = false;
            mgr->sigNimLoginFailed();
        }
    }
}

extern FILE *vpopen(const char *cmd, const char *mode);
extern int vpclose(FILE *fp);

class Tool {
public:
    static int system(const char *cmd, std::vector<std::string> &resvec);
};

#line 152 "../source/common/Tool.cpp"
// UNPROMOTED: FIRMWAREEXE 0x0015beb8 _ZN4Tool6systemEPKcRSt6vectorISsSaISsEE
// UNPROMOTED_SYMBOL: _ZN4Tool6systemEPKcRSt6vectorISsSaISsEE
// Matches RELOC (81.67%) standalone with -DQT_NO_EXCEPTIONS and no .LANCHOR0 anchor.
int __attribute__((optimize("no-section-anchors"))) Tool::system(const char *cmd, std::vector<std::string> &resvec) {
    resvec.clear();
    FILE *pp = vpopen(cmd, "r");
    if (!pp) {
        qCritical() << "../source/common/Tool.cpp" << __func__ << 158 << "open: " << strerror(errno);
        return -1;
    }
    char tmp[1024];
    while (fgets(tmp, sizeof(tmp), pp) != NULL) {
        size_t len = strlen(tmp);
        if (tmp[len - 1] == '\n') {
            tmp[len - 1] = '\0';
        }
        resvec.push_back(tmp);
    }
    vpclose(pp);
    return resvec.size();
}

// UNPROMOTED: FIRMWAREEXE 0x00173d24 _ZL11calcFileMd5RK7QString
// UNPROMOTED_SYMBOL: _ZL11calcFileMd5RK7QString
// Stock emits out-of-line QDebug::operator<<(const char*) and QString::~QString() (66.67% with custom QDebug wrapper).
static QString calcFileMd5(const QString &filePath) {
    if (filePath.isEmpty()) {
        return QString();
    }
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        qCritical() << __func__ << 46 << "open fail:" << filePath << file.errorString();
        return QString();
    }
    QCryptographicHash hash(QCryptographicHash::Md5);
    while (!file.atEnd()) {
        QByteArray data = file.read(4096);
        if (data.isEmpty()) {
            qCritical() << __func__ << 53 << "read fail:" << filePath << file.errorString();
            file.close();
            return QString();
        }
        hash.addData(data);
    }
    file.close();
    return QString(hash.result().toHex());
}

QString (*volatile keep_calcFileMd5_w37)(const QString &) = calcFileMd5;

// UNPROMOTED: FIRMWAREEXE 0x000cd570 _Z13getMountPointRK7QStringRS_
// UNPROMOTED_SYMBOL: _Z13getMountPointRK7QStringRS_
// Close reconstruction (36.65% raw, 332/347 insns); remaining diff is libstdc++ getline/ifstream scheduling and ~QList merging.
bool getMountPoint(const QString &dev, QString &mountPoint) {
    if (access("/proc/mounts", R_OK) != 0) {
        return true;
    }
    std::ifstream ifs("/proc/mounts");
    std::string line;
    if (ifs) {
        while (std::getline(ifs, line)) {
            QStringList parts = QString(line.c_str()).split(QRegExp("\\s+"), QString::SkipEmptyParts);
            if (parts.size() > 2 && parts.at(0) == ("/dev/" + dev)) {
                mountPoint = parts.at(1);
                return true;
            }
        }
        ifs.close();
        return false;
    }
    return errno != 0;
}

// UNPROMOTED-CTX: trigger _ZNSs4_Rep10_M_disposeERKSaIcE.part.0 partial inlining
extern std::string _ctx_get_str();
static void __attribute__((used)) _ctx_dispose_part0() {
    std::string a = _ctx_get_str();
    std::string b = _ctx_get_str();
    std::string c = _ctx_get_str();
    std::string d = _ctx_get_str();
    (void)a; (void)b; (void)c; (void)d;
}
