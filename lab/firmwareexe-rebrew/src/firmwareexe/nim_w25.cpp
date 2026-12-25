#include <stdint.h>
#include <stddef.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __func__ pools via ldr [pc].
static const char *__attribute__((used)) s_nim_w25_rodata_anchor() { return __func__; }

namespace Json {
enum ValueType { nullValue = 0 };

class Value {
public:
    Value(ValueType type = nullValue);
    Value(int value);
    Value(const char *value);
    Value(const std::string &value);
    ~Value();
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    Value &append(Value &&value);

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

namespace ffsdk {
class FileManager {
public:
    static bool exists(const std::string &path);
};
} // namespace ffsdk

typedef void (*nim_subscribe_event_cb_func)(int res_code, int event_type, const char *accid_json, const char *json_extension, const void *user_data);

extern "C" bool nim_client_init(const char *app_data_dir, const char *app_install_dir, const char *json_extension);
extern "C" void nim_subscribe_event(int event_type, int64_t ttl, int sync_type, const char *accid_list_json, const char *json_extension, nim_subscribe_event_cb_func cb, const void *user_data);

void NimSubscribeCB(int res_code, int event_type, const char *accid_json, const char *json_extension, const void *user_data);

class NimManager : public QObject {
public:
    uint8_t m_pad08[0x18 - 0x08];
    std::string m_appKey;   // +0x18
    std::string m_str1c;    // +0x1c
    std::string m_str20;    // +0x20
    uint8_t m_pad24[0x28 - 0x24];
    bool m_connected;       // +0x28
    bool m_b29;             // +0x29
    uint8_t m_pad2a[2];
    std::string m_msgId;    // +0x2c
    bool m_b30;             // +0x30
    bool m_b31;             // +0x31
    bool m_b32;             // +0x32
    bool m_b33;             // +0x33
    bool m_b34;             // +0x34

    void sigNimConnected();
    void nimLoginSucess();
    int nimInit();
    void nimTeamSendMessage(std::string msg);
    void sendTeamDataMsg(std::string msg, bool force);
};

#line 300 "../source/app/nimManager.cpp"
// ADDRESS: FIRMWAREEXE 0x002564c8
// SYMBOL: _ZN10NimManager14nimLoginSucessEv
void NimManager::nimLoginSucess() {
    qDebug() << __FILE__ << __func__ << "  login successful";
    m_connected = true;
    if (!m_b29) {
        emit sigNimConnected();
    }
    Json::Value root(Json::nullValue);
    root.append(Json::Value(m_str1c));
    root.append(Json::Value(m_str20));
    Json::FastWriter writer;
    std::string accidJson = writer.write(root);
    nim_subscribe_event(1, 15 * 24 * 3600, 1, accidJson.c_str(), 0, NimSubscribeCB, this);
    m_b29 = false;
}

// UNPROMOTED: FIRMWAREEXE 0x00256cd8
// UNPROMOTED_SYMBOL: _ZN10NimManager7nimInitEv
int NimManager::nimInit() {
    std::string caPath("/opt/cacert.pem");
    std::string appDataDir = QString("/data/logFiles").toStdString().append("/");
    Json::Value config;
    config["global_config"]["sdk_log_level"] = 6;
    config["global_config"]["development_framework"] = 7;
    if (ffsdk::FileManager::exists(caPath)) {
        config["global_config"]["client_ca_file_path"] = caPath.c_str();
    }
    config["app_key"] = m_appKey;
    std::string jsonStr = Json::FastWriter().write(config);
    if (!nim_client_init(appDataDir.c_str(), "", jsonStr.c_str())) {
        return -1;
    }
    qDebug() << __func__ << "init nim successful, reg receivecb";
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0025ad84
// SYMBOL: _ZN10NimManager15sendTeamDataMsgESsb
void NimManager::sendTeamDataMsg(std::string msg, bool force) {
    if (!m_connected) {
        qWarning() << __FILE__ << __func__ << "m_nim_is_connect: " << m_connected;
        return;
    }
    if (!force && !m_b32 && !m_b33) {
        qWarning() << __FILE__ << __func__ << "m_isHasApp: " << m_b32 << "  m_isHasSclier: " << m_b33;
        return;
    }
    nimTeamSendMessage(msg);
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
