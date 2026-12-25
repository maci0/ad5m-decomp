#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <string>
#include <memory>
#include <iostream>

#include <QObject>
#include <QString>
#include <QTextStream>
#include <QTimer>
#include <QMutex>

static const QString ICON_PATH = ":/res/icon/";

namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

class QDebug {
    struct Stream {
        Stream(QtMsgType t) : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    QDebug(QtMsgType t);
    inline QDebug(const QDebug &o) : stream(o.stream) { ++stream->ref; }
    inline QDebug &operator=(const QDebug &other);
    ~QDebug();
    inline QDebug &space() { stream->space = true; stream->ts << ' '; return *this; }
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    QDebug &operator<<(const char *t);
    inline QDebug &operator<<(const QString &t) { stream->ts << '\"' << t << '\"'; return maybeSpace(); }
    inline QDebug &operator<<(bool t) { stream->ts << (t ? "true" : "false"); return maybeSpace(); }
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(const std::string &t) { stream->ts << QString::fromStdString(t); return maybeSpace(); }
};
inline QDebug qCritical() { return QDebug(QtCriticalMsg); }

static const char *__attribute__((used)) s_polar_client_ctor_rodata_anchor() { return __func__; }

namespace ssio {
class socket {
public:
    ~socket();
};
class client {
public:
    void *m_impl;
    client();
    ~client();
};
} // namespace ssio

class DownLoadFile;

class PolarClient : public QObject {
    Q_OBJECT
public:
    DownLoadFile *m_downloadFile;     // +0x08
    bool m_downloadFileFlag;          // +0x0c
    std::string string_0x10;          // +0x10
    std::string string_0x14;          // +0x14
    std::string m_printerJobId;       // +0x18
    bool m_printingFlag;              // +0x1c
    uint8_t pad1d[0x03];              // +0x1d..+0x1f
    int m_currentJobState;            // +0x20
    bool m_stopFlag;                  // +0x24
    bool m_sendFlag;                  // +0x25
    bool m_cloudStarted;              // +0x26
    uint8_t pad27;                    // +0x27
    int m_downloadProgress;           // +0x28
    int m_currentPrintState;          // +0x2c
    std::string m_polarCloudAccount;  // +0x30
    std::string m_polarCloudPINCode;  // +0x34
    std::string m_polarCloudSerialNo; // +0x38
    int m_timerWord3c;                // +0x3c
    pthread_t m_statusThread;         // +0x40
    pthread_mutex_t m_videoMutex;     // +0x44
    pthread_mutex_t m_dlMutex;        // +0x5c
    pthread_mutex_t m_jobMutex;       // +0x74
    pthread_mutex_t m_mutex_8c;       // +0x8c
    std::string s_a4, s_a8, s_ac, s_b0, s_b4, s_b8; // +0xa4..+0xb8
    std::string s_bc, s_c0, s_c4, s_c8, s_cc, s_d0; // +0xbc..+0xd0
    std::string s_d4, s_d8, s_dc, s_e0, s_e4, s_e8; // +0xd4..+0xe8
    bool m_sendingVideoFlag;          // +0xec
    uint8_t pad_ed[0x03];             // +0xed..+0xef
    std::string string_0xf0;          // +0xf0
    bool m_sendingVideo;              // +0xf4
    uint8_t pad_f5[0x03];             // +0xf5..+0xf7
    QTimer *m_networkTimer;           // +0xf8
    int m_networkCheckCount;          // +0xfc
    QMutex m_clientMutex;             // +0x100
    std::shared_ptr<ssio::socket> m_socket; // +0x104/+0x108
    std::unique_ptr<ssio::client> m_clientObject; // +0x10c

    PolarClient();
    virtual ~PolarClient();

public slots:
    void polarCloudStart();
    void slot_checkNetwork();
    void slot_reconnect();
signals:
    void sig_Register_success();
    void sig_reconnect();
};

static_assert(offsetof(PolarClient, m_clientObject) == 0x10c, "m_clientObject");
static_assert(sizeof(PolarClient) == 0x110, "PolarClient size");

// ADDRESS: FIRMWAREEXE 0x0015f36c
// SYMBOL: _ZN11PolarClientC1Ev
PolarClient::PolarClient()
    : m_clientMutex(QMutex::NonRecursive), m_socket(), m_clientObject(new ssio::client())
{
    qCritical() << "../source/cloud/PolarClient.cpp" << __func__;
    pthread_mutex_init(&m_videoMutex, NULL);
    pthread_mutex_init(&m_jobMutex, NULL);
    pthread_mutex_init(&m_dlMutex, NULL);
    pthread_mutex_init(&m_mutex_8c, NULL);
    connect(this, SIGNAL(sig_Register_success()), this, SLOT(polarCloudStart()));
    m_printerJobId = "";
    m_sendFlag = true;
    m_stopFlag = false;
    m_currentJobState = 0;
    m_currentPrintState = 0;
    m_printingFlag = false;
    m_downloadFile = NULL;
    pthread_mutex_lock(&m_videoMutex);
    m_sendingVideo = false;
    pthread_mutex_unlock(&m_videoMutex);
    s_a4 = "";
    s_a8 = "";
    s_ac = "";
    s_b0 = "";
    s_b4 = "";
    s_b8 = "";
    s_bc = "";
    s_c0 = "";
    s_c4 = "";
    s_c8 = "";
    s_cc = "";
    s_d0 = "";
    s_d4 = "";
    s_d8 = "";
    s_dc = "";
    s_e0 = "";
    s_e4 = "";
    s_e8 = "";
    m_sendingVideoFlag = false;
    string_0xf0 = "";
    m_downloadFileFlag = false;
    m_networkCheckCount = 0;
    m_networkTimer = new QTimer();
    m_networkTimer->setInterval(1000);
    connect(m_networkTimer, SIGNAL(timeout()), this, SLOT(slot_checkNetwork()));
    connect(this, SIGNAL(sig_reconnect()), this, SLOT(slot_reconnect()));
}
