#include <stdint.h>
#include <stddef.h>
#include <deque>
#include <stack>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_nim_manager_w9_rodata_anchor() { return __func__; }

namespace Json {
enum ValueType { nullValue = 0 };

class Value {
public:
    Value(ValueType type = nullValue);
    ~Value();
    Value &operator[](const char *key);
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
    bool features_[4];
    bool collectComments_;
};
} // namespace Json

class NimManager : public QObject {
public:
    uint8_t m_pad08[0x29 - 0x08];
    bool m_b29;             // +0x29
    uint8_t m_pad2a[0x30 - 0x2a];
    bool m_b30;             // +0x30

    void nimLoginSucess();
    void doRelogin(std::string msg);
};

// ADDRESS: FIRMWAREEXE 0x00256820
// SYMBOL: _ZN10NimManager9doReloginESs
void NimManager::doRelogin(std::string msg) {
    Json::Reader reader;
    Json::Value root;
    if (!reader.parse(msg, root, true)) {
        return;
    }
    if (root["relogin"].asBool() && root["err_code"].asInt() == 200) {
        m_b30 = false;
        m_b29 = false;
        nimLoginSucess();
    }
}
