#include <stdint.h>
#include <stddef.h>
#include <deque>
#include <stack>
#include <string>

#include <QtCore/QDateTime>
#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QUuid>

// Prime .rodata .LANCHOR0+0 so __func__ pools via ldr [pc].
static const char *__attribute__((used)) s_nim_w26_rodata_anchor() { return __func__; }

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

class Reader {
public:
    struct Token {
        int type_;
        const char *start_;
        const char *end_;
    };
    struct ErrorInfo {
        Token token_;
        std::string message_;
        const char *extra_;
    };

    Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);

private:
    std::stack<Value *> nodes_;
    std::deque<ErrorInfo> errors_;
    std::string document_;
    const char *begin_;
    const char *end_;
    const char *current_;
    const char *lastValueEnd_;
    Value *lastValue_;
    std::string commentsBefore_;
    uint8_t features_[4];
    bool collectComments_;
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
extern "C" void nim_talk_send_msg(const char *json_msg, const char *json_extension, void *pcb, const void *user_data);

void NimSubscribeCB(int res_code, int event_type, const char *accid_json, const char *json_extension, const void *user_data);

class NimManager : public QObject {
public:
    uint8_t m_pad08[0x10 - 0x08];
    int64_t m_teamId;       // +0x10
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
    void sigNimRecvMsg(std::string msg);
    void nimLoginSucess();
    int nimInit();
    void dealSubscribeMsg(std::string msg);
    void doNimSubscribeCB(std::string msg);
    void receiveMessage(std::string msg);
    int nimTeamSendMessage(std::string msg);
    void sendTeamDataMsg(std::string msg, bool force);
};

#line 300 "../source/app/nimManager.cpp"
// UNPROMOTED-CTX: already matched in nim_w25.cpp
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

// ADDRESS: FIRMWAREEXE 0x00256cd8
// SYMBOL: _ZN10NimManager7nimInitEv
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

// ADDRESS: FIRMWAREEXE 0x0025a180
// SYMBOL: _ZN10NimManager14receiveMessageESs
void NimManager::receiveMessage(std::string msg) {
    Json::Reader reader;
    Json::Value root;
    std::string content;
    if (!reader.parse(msg, root, true)) {
        qDebug() << __FUNCTION__ << " jsonReader error";
        return;
    }
    if (root.isMember("content")) {
        content = root["content"]["msg_body"].asString();
        emit sigNimRecvMsg(content);
    } else {
        qDebug() << __FILE__ << __FUNCTION__ << " no msg_body";
    }
}

// ADDRESS: FIRMWAREEXE 0x0025b310
// SYMBOL: _ZN10NimManager16doNimSubscribeCBESs
void NimManager::doNimSubscribeCB(std::string msg) {
    Json::Reader reader;
    Json::Value root;
    Json::Value item;
    std::string str;
    Json::FastWriter writer;
    if (!reader.parse(msg, root, true)) {
        qWarning() << __FUNCTION__ << "parse error";
        return;
    }
    if (root.isArray()) {
        int size = root.size();
        for (int i = 0; i < size; ++i) {
            item = root[i];
            str = writer.write(item);
            dealSubscribeMsg(str);
        }
    } else {
        dealSubscribeMsg(msg);
    }
}

// ADDRESS: FIRMWAREEXE 0x00258c9c
// SYMBOL: _ZN10NimManager18nimTeamSendMessageESs
int NimManager::nimTeamSendMessage(std::string msg) {
    QString uuid = QUuid::createUuid().toString();
    uuid = uuid.remove('{');
    uuid = uuid.remove('}');
    Json::Value root;
    std::string msgBody(msg);
    std::string toAccid = QString().number(m_teamId, 10).toStdString();
    root["client_msg_id"] = uuid.toStdString();
    root["to_accid"] = toAccid;
    root["to_type"] = 1;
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
    qDebug() << __FILE__ << __FUNCTION__ << "nim send msg: " << QString().fromStdString(jsonStr);
    return 0;
}

// UNPROMOTED-CTX: already matched in nim_w25.cpp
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
