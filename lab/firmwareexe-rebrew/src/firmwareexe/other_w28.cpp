#include <functional>
#include <string>
#include <vector>

#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>

// Stock-faithful local QDebug stub: firmwareExe calls _ZN6QDebugD1Ev
// out-of-line after the streamed operands and inlines operator<<(const char*).
class QDebug {
    struct Stream {
        Stream(QtMsgType t)
            : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    inline QDebug &operator<<(const char *t) { stream->ts << QString::fromAscii(t); return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << '\"' << t << '\"'; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }

static const char *__attribute__((used)) s_other_w28_rodata_anchor() { return __func__; }

extern void sink_ptr(void *p);

// ============================================================================
// UpdateManager
// ============================================================================
class UpdateManager {
public:
    struct download_packet_info {
        int type;            // +0x00
        std::string s1;      // +0x04
        std::string s2;      // +0x08
        std::string s3;      // +0x0c
    };

    void anchor_helpers();
};

void UpdateManager::anchor_helpers() {
    std::vector<download_packet_info> vec;
    download_packet_info item;
    vec.push_back(item);
    sink_ptr(&vec);
}

// ADDRESS: FIRMWAREEXE 0x0015ae8c
// SYMBOL: _ZNSt6vectorIN13UpdateManager20download_packet_infoESaIS1_EED1Ev
// Size: 276B | Status: RELOC (8 relocations)

// ADDRESS: FIRMWAREEXE 0x0015b700
// SYMBOL: _ZNSt6vectorIN13UpdateManager20download_packet_infoESaIS1_EE19_M_emplace_back_auxIJRKS1_EEEvDpOT_
// Size: 584B | Status: RELOC (25 relocations)

// ============================================================================
// HttpCmdManager
// ============================================================================
class HttpCmdManager {
public:
    struct AckItem {
        std::string s0;      // +0x00
        std::string s1;      // +0x04
        std::string s2;      // +0x08
        std::string s3;      // +0x0c
        std::string s4;      // +0x10
    };

    void anchor_helpers();
};

void HttpCmdManager::anchor_helpers() {
    std::vector<AckItem> vec;
    AckItem item;
    vec.push_back(item);
    sink_ptr(&vec);
}

// ADDRESS: FIRMWAREEXE 0x001de110
// SYMBOL: _ZNSt6vectorIN14HttpCmdManager7AckItemESaIS1_EED1Ev
// Size: 432B | Status: RELOC (10 relocations)

// ADDRESS: FIRMWAREEXE 0x001de2c0
// SYMBOL: _ZNSt6vectorIN14HttpCmdManager7AckItemESaIS1_EE19_M_emplace_back_auxIJRKS1_EEEvDpOT_
// Size: 932B | Status: RELOC (35 relocations)

// ============================================================================
// MqttManager
// ============================================================================
class MqttManager : public QObject {
public:
    void registerReconnectCb(std::function<void(const std::string &)> cb);
    void mqttInit(const std::string &a, const std::string &b);
};

// ADDRESS: FIRMWAREEXE 0x0003fbe8
// SYMBOL: _ZNSt17_Function_handlerIFvRKSsEZN11MqttManager8mqttInitES1_S1_EUlS1_E_E9_M_invokeERKSt9_Any_dataS1_
// Size: 454B | Status: RELOC (25 relocations)
void MqttManager::mqttInit(const std::string &a, const std::string &b) {
    (void)a;
    (void)b;
    registerReconnectCb([this](const std::string &msg) {
        qDebug() << "MQTT Reconnected: " << QString::fromStdString(msg);
        QMetaObject::invokeMethod(this, "onReconnectedSuccess", Qt::QueuedConnection);
    });
}
