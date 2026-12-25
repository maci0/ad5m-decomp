#include <stdint.h>
#include <stddef.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __func__ pools via ldr [pc].
static const char *__attribute__((used)) s_nim_push_w39_rodata_anchor() { return __func__; }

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

    void doNimSubscribeCB(std::string event_info_json);
};

// ADDRESS: FIRMWAREEXE 0x0025ba4c
// SYMBOL: _Z22NimSubscribeBathPushCBiPKcS0_PKv
void NimSubscribeBathPushCB(int res_code, const char *event_info_json, const char *json_extension, const void *user_data) {
    qDebug() << __func__ << "res_code: " << res_code;
    qDebug() << __func__ << "event_info_json: " << QString(event_info_json);
    qDebug() << __func__ << "json_extension: " << QString(json_extension);
    if (res_code == 200) {
        NimManager *mgr = (NimManager *)user_data;
        mgr->doNimSubscribeCB(std::string(event_info_json));
    }
}

// ADDRESS: FIRMWAREEXE 0x0025bfe8
// SYMBOL: _Z18NimSubscribePushCBiPKcS0_PKv
void NimSubscribePushCB(int res_code, const char *event_info_json, const char *json_extension, const void *user_data) {
    qDebug() << __func__ << "res_code: " << res_code;
    qDebug() << __func__ << "event_info_json: " << QString(event_info_json);
    qDebug() << __func__ << "json_extension: " << QString(json_extension);
    if (res_code == 200) {
        NimManager *mgr = (NimManager *)user_data;
        mgr->doNimSubscribeCB(std::string(event_info_json));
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
