#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>

#include <pthread.h>

static const char _rodata_anchor_uf[16] = "uploadFileList";
extern "C" const char *_get_rodata_anchor_uf() { return _rodata_anchor_uf; }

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
    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    QDebug &operator<<(const char *t);
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
}

class AppClient {
public:
    char _pad0[0x238];
    ffsdk::Mutex m_uploadMutex;
    void fileUploadList(int count);
};

// ADDRESS: FIRMWAREEXE 0x001cc77c
// SYMBOL: _Z20uploadFileListThreadPv
void *uploadFileListThread(void *arg)
{
    AppClient *client = (AppClient *)arg;
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "start";
    client->m_uploadMutex.lock();
    client->fileUploadList(10);
    client->m_uploadMutex.unlock();
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "end";
    return NULL;
}
