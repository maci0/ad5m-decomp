#include <stdint.h>
#include <stddef.h>
#include <iostream>
#include <string>

#include <QtCore/QDateTime>
#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QUuid>

// 16-byte .bss preamble to match stock section anchor for NimManager::instNimManager
static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
} // namespace mqtt

// Prime .rodata .LANCHOR0+0 so __func__ pools via ldr [pc].
static const char *__attribute__((used)) s_nim_w27_rodata_anchor() { return __func__; }

namespace Json {
enum ValueType { nullValue = 0 };

class Value {
public:
    Value(ValueType type = nullValue);
    Value(int value);
    Value(long long value);
    Value(const char *value);
    Value(const std::string &value);
    ~Value();
    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    Value &operator[](int index);
    Value &append(Value &&value);
    bool isMember(const char *key) const;
    bool isArray() const;
    unsigned int size() const;
    std::string asString() const;

private:
    int64_t pad_[3];
};

class Writer {
public:
    virtual ~Writer();
    virtual std::string write(const Value &root) = 0;
};

class FastWriter : public Writer {
public:
    FastWriter();
    virtual std::string write(const Value &root);

private:
    std::string document_;
    bool yamlCompatibilityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
};
} // namespace Json

typedef void (*nim_client_login_cb_func)(const char *json_res, const void *user_data);

extern "C" void nim_client_login(const char *app_key, const char *account, const char *token, const char *json_extension, nim_client_login_cb_func cb, const void *user_data);
extern "C" void nim_talk_send_msg(const char *json_msg, const char *json_extension, void *pcb, const void *user_data);

void NimLoginCB(const char *json_res, const void *user_data);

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

    static NimManager *instNimManager;

    NimManager();
    void registerNimCallBack();
    void nimCleanup();
    void sigLogouted();
    void nimLogin();
    int nimP2PSendMessage(std::string msg, std::string toAccid);
};

NimManager *NimManager::instNimManager = 0;

#line 1 "../source/app/nimManager.cpp"
// ADDRESS: FIRMWAREEXE 0x00255cc0
// SYMBOL: _ZN10NimManagerC1Ev
NimManager::NimManager() : QObject(0) {
    qDebug() << __FILE__ << __func__;
    m_regInfo.c = "";
    m_regInfo.a = "";
    m_regInfo.b = "";
    m_regInfo.id = 0;
    m_regInfo.d = "";
    m_regInfo.e = "";
    m_connected = false;
    m_b29 = false;
    m_b30 = false;
    m_b31 = false;
    m_b32 = false;
    m_b33 = false;
    m_b34 = false;
    instNimManager = this;
    connect(this, SIGNAL(sigLogouted()), this, SLOT(nimCleanup()));
}

// ADDRESS: FIRMWAREEXE 0x0025820c
// SYMBOL: _ZN10NimManager8nimLoginEv
void NimManager::nimLogin() {
    if (m_connected) {
        qDebug() << __func__ << "nim has been login";
        return;
    }
    registerNimCallBack();
    qDebug() << __func__ << "nim start login";
    qDebug() << __func__ << "appKey : " << QString().fromStdString(m_regInfo.c);
    qDebug() << __func__ << "imAccount : " << QString().fromStdString(m_regInfo.a);
    qDebug() << __func__ << "imToken : " << QString().fromStdString(m_regInfo.b);
    nim_client_login(m_regInfo.c.c_str(), m_regInfo.a.c_str(), m_regInfo.b.c_str(), 0, NimLoginCB, this);
}

// ADDRESS: FIRMWAREEXE 0x00259500
// SYMBOL: _ZN10NimManager17nimP2PSendMessageESsSs
int NimManager::nimP2PSendMessage(std::string msg, std::string toAccid) {
    if (!m_connected) {
        qWarning() << __FILE__ << __func__ << "m_nim_is_connect: " << m_connected;
        return 0;
    }
    QString uuid = QUuid::createUuid().toString();
    uuid = uuid.remove('{');
    uuid = uuid.remove('}');
    Json::Value root;
    std::string msgBody(msg);
    root["client_msg_id"] = uuid.toStdString();
    root["to_accid"] = toAccid;
    root["to_type"] = 0;
    root["log_status"] = 7;
    root["log_sub_status"] = 0;
    root["msg_attach"] = "";
    root["msg_type"] = 0;
    root["resend_flag"] = 0;
    root["cloud_history"] = 0;
    root["roam_msg"] = 0;
    root["offline_msg"] = 0;
    root["time"] = (long long)QDateTime::currentMSecsSinceEpoch();
    root["msg_body"] = msgBody;
    Json::FastWriter writer;
    std::string jsonStr = writer.write(root);
    nim_talk_send_msg(jsonStr.c_str(), "", 0, "");
    qDebug() << __FILE__ << __func__ << "nim send msg: " << QString().fromStdString(jsonStr);
    if (m_b30) {
        m_msgId = uuid.toStdString();
    }
    return 0;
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
