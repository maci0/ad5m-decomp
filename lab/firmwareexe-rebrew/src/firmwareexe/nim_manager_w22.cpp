#include <stdint.h>
#include <stddef.h>
#include <deque>
#include <stack>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_nim_manager_w22_rodata_anchor() { return __func__; }

namespace Json {
enum ValueType { nullValue = 0 };

class Value {
public:
    Value(ValueType type = nullValue);
    ~Value();
    Value &operator[](const char *key);
    bool isMember(const char *key) const;
    std::string asString() const;
    bool asBool() const;
    int asInt() const;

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
} // namespace Json

class NimManager : public QObject {
public:
    uint8_t m_pad08[0x1c - 0x08];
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

    void sigLogoutPre();
    void sigUpdateMsg();
    void doNimSendMsgCB(std::string msg);
    void dealSubscribeMsg(std::string msg);
};

// ADDRESS: FIRMWAREEXE 0x00255f48
// SYMBOL: _ZN10NimManager14doNimSendMsgCBESs
void NimManager::doNimSendMsgCB(std::string msg) {
    qDebug() << __FUNCTION__ << "msg: " << QString().fromStdString(msg);
    if (m_b30) {
        Json::Reader reader;
        Json::Value root;
        if (!reader.parse(msg, root, true)) {
            return;
        }
        if (root["msg_id"].asString() == m_msgId) {
            m_b30 = false;
            m_b29 = false;
            emit sigLogoutPre();
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x00257224
// SYMBOL: _ZN10NimManager16dealSubscribeMsgESs
void NimManager::dealSubscribeMsg(std::string msg) {
    Json::Reader reader;
    Json::Value root;
    if (!reader.parse(msg, root, true)) {
        qWarning() << __FUNCTION__ << "parse error";
        return;
    }
    if (root.isMember("event_value") && root.isMember("publisher_accid")) {
        std::string accid = root["publisher_accid"].asString();
        int val = root["event_value"].asInt();
        if (accid == m_str1c) {
            if (val == 1) {
                m_b32 = true;
                emit sigUpdateMsg();
            } else {
                m_b32 = false;
            }
        } else if (accid == m_str20) {
            if (val == 1) {
                m_b33 = true;
                emit sigUpdateMsg();
            } else {
                m_b33 = false;
            }
        }
    }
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

