#include <atomic>
#include <errno.h>
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <string>
#include <unistd.h>
#include <stdio.h>

#include <QtCore/QByteArray>
#include <QtCore/QChar>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtGui/QTextEdit>

// ============================================================================
// Stock-faithful local QDebug stub (matches other_w29.cpp / mw_w30.cpp)
// ============================================================================
class QDebug {
public:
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

    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    inline QDebug &operator<<(const char *t) { stream->ts << QString::fromAscii(t); return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }
inline QDebug qCritical() { return QDebug(QtCriticalMsg); }

// ============================================================================
// 1. QDebug::~QDebug() (0x0003d128, 156 B)
// ============================================================================

// ADDRESS: FIRMWAREEXE 0x0003d128
// SYMBOL: _ZN6QDebugD2Ev
QDebug::~QDebug()
{
    if (!--stream->ref) {
        if (stream->message_output) {
            qt_message_output(stream->type, stream->buffer.toLocal8Bit().data());
        }
        delete stream;
    }
}

// ============================================================================
// 2. Tool::isDigitStr (0x0015bc40, 166 B)
// 3. Tool::strToUtf_8 (0x0015bb94, 172 B)
// ============================================================================
class Tool {
public:
    static bool isDigitStr(QString src);
    static QString strToUtf_8(const QString &str);
};

// UNPROMOTED: FIRMWAREEXE 0x0015bc40
// UNPROMOTED_SYMBOL: _ZN4Tool10isDigitStrE7QString
bool Tool::isDigitStr(QString src)
{
    QByteArray ba = src.toLatin1();
    const char *s = ba.data();
    while (*s && ((*s >= '0' && *s <= '9') || *s == '.')) {
        ++s;
    }
    return (*s == '\0');
}

// UNPROMOTED: FIRMWAREEXE 0x0015bb94
// UNPROMOTED_SYMBOL: _ZN4Tool10strToUtf_8ERK7QString
QString Tool::strToUtf_8(const QString &str)
{
    char buf[1024];
    memset(buf, 0, sizeof(buf));
    int j = 0;
    for (int i = 0; i < str.length(); ++i) {
        if (str.at(i) == '\\') {
            buf[j] = static_cast<char>(str.mid(i + 2, 2).toUShort(0, 16));
            i += 3;
        } else {
            buf[j] = str.at(i).toLatin1();
        }
        ++j;
    }
    return QString::fromAscii(buf);
}

// ============================================================================
// 4. vpopen (0x0015bd2c, 306 B)
// ============================================================================
static struct {
    long openmax;
    pid_t *childpid;
    int maxfd;
} s_vpopen = {0, 0, 0};

extern long open_max();

// UNPROMOTED: FIRMWAREEXE 0x0015bd2c
// UNPROMOTED_SYMBOL: _Z6vpopenPKcS0_
FILE *vpopen(const char *cmdstring, const char *type)
{
    int i, pfd[2];
    pid_t pid;
    FILE *fp;

    if ((type[0] != 'r' && type[0] != 'w') || type[1] != 0) {
        errno = EINVAL;
        return NULL;
    }

    if (s_vpopen.childpid == NULL) {
        s_vpopen.maxfd = open_max();
        if ((s_vpopen.childpid = (pid_t *)calloc(s_vpopen.maxfd, sizeof(pid_t))) == NULL) {
            return NULL;
        }
    }

    if (pipe(pfd) != 0) {
        return NULL;
    }

    if ((pid = vfork()) < 0) {
        return NULL;
    } else if (pid == 0) {
        if (*type == 'r') {
            close(pfd[0]);
            if (pfd[1] != STDOUT_FILENO) {
                dup2(pfd[1], STDOUT_FILENO);
                close(pfd[1]);
            }
        } else {
            close(pfd[1]);
            if (pfd[0] != STDIN_FILENO) {
                dup2(pfd[0], STDIN_FILENO);
                close(pfd[0]);
            }
        }

        for (i = 0; i < s_vpopen.maxfd; i++) {
            if (s_vpopen.childpid[i] > 0) {
                close(i);
            }
        }

        execl("/bin/sh", "sh", "-c", cmdstring, (char *)0);
        _exit(127);
    }

    if (*type == 'r') {
        close(pfd[1]);
        if ((fp = fdopen(pfd[0], type)) == NULL) {
            return NULL;
        }
    } else {
        close(pfd[0]);
        if ((fp = fdopen(pfd[1], type)) == NULL) {
            return NULL;
        }
    }

    s_vpopen.childpid[fileno(fp)] = pid;
    return fp;
}

// ============================================================================
// 5. pthreadUpdateMainwindow (0x00056464, 134 B)
// ============================================================================
extern int g_isPrint;

class MainWindow {
public:
    void checkEthHotPlug();
    void memInfo();
    void dropCaches();
};

// UNPROMOTED: FIRMWAREEXE 0x00056464
// UNPROMOTED_SYMBOL: _Z23pthreadUpdateMainwindowPv
void *pthreadUpdateMainwindow(void *arg)
{
    MainWindow *mw = static_cast<MainWindow *>(arg);
    int count = 1;
    int freeCount = 1;

    mw->checkEthHotPlug();
    while (true) {
        int rem;
        if (count >= 300) {
            count = 1;
            mw->dropCaches();
            rem = 1;
        } else {
            count++;
            rem = count % 10;
        }
        if (freeCount > 43200) {
            freeCount = 1;
            if (g_isPrint == 0) {
                system("/opt/freecach.sh");
            }
        } else {
            freeCount++;
        }
        sleep(1);
        mw->checkEthHotPlug();
        if (rem == 0) {
            mw->memInfo();
        }
    }
}

// ============================================================================
// 6. CameraRun::startCameraCmd (0x000f8418, 260 B)
// ============================================================================
class CameraRun {
public:
    bool startCameraCmd();
};

// UNPROMOTED: FIRMWAREEXE 0x000f8418
// UNPROMOTED_SYMBOL: _ZN9CameraRun14startCameraCmdEv
bool CameraRun::startCameraCmd()
{
    QString cmd = "/opt/mjpg-streamer/bin/mjpg_streamer -i \"input_uvc.so -r 1280x720 -f 30\" -o \"output_file.so -f /data/camera -d 3000 -s 2\" -o \"output_http.so -w /opt/mjpg-streamer/www --port 8080\" &";
    system(cmd.toStdString().c_str());
    return true;
}

// ============================================================================
// 7. MoreInfo::on_servo_clicked (0x000902f0, 268 B)
// ============================================================================
enum APIType {
    APIType_0 = 0
};

class SerialObject {
public:
    QString sendGcodeCmd(QString cmd, bool wait, APIType type, bool b1, bool b2);
};

namespace Ui {
struct MoreInfo {
    uint8_t pad[8];
    QTextEdit *textEdit;
};
} // namespace Ui

class MoreInfo {
public:
    void on_servo_clicked();
private:
    uint8_t pad[20];
    Ui::MoreInfo *ui;
    SerialObject *serial;
    uint8_t pad2[12];
    int angle;
};

// UNPROMOTED: FIRMWAREEXE 0x000902f0
// UNPROMOTED_SYMBOL: _ZN8MoreInfo16on_servo_clickedEv
void MoreInfo::on_servo_clicked()
{
    if (angle > 270) {
        angle = 10;
    }
    QString cmd = QString("SET_SERVO SERVO=my_servo ANGLE=") + QString::number(angle);
    QString ret = serial->sendGcodeCmd(cmd, true, APIType_0, false, false);
    ui->textEdit->append(QString("PCB Fan ->") + ret);
    angle += 10;
}

// ============================================================================
// 8. pthreadUncompress (0x0006bd7c, 272 B)
// ============================================================================
class ShowFileList {
public:
    void startUncompress();
    void endUncompress();
};

// ADDRESS: FIRMWAREEXE 0x0006bd7c
// SYMBOL: _Z17pthreadUncompressPv
void *pthreadUncompress(void *arg)
{
    ShowFileList *s = static_cast<ShowFileList *>(arg);
    qCritical() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    s->startUncompress();
    s->endUncompress();
    return NULL;
}

// ============================================================================
// 9. checkUpdatePthread (0x00154c50, 276 B)
// ============================================================================
class UpdateManager {
public:
    bool checkUpdateFromUpdateSever();
    uint8_t pad[108];
    int m_status;
    pthread_mutex_t m_statusMutex;
    uint8_t pad2[24];
    pthread_mutex_t m_flagMutex;
    uint8_t pad3[28];
    bool m_checkFlag;
};

// UNPROMOTED: FIRMWAREEXE 0x00154c50
// UNPROMOTED_SYMBOL: _Z18checkUpdatePthreadPv
void *checkUpdatePthread(void *arg)
{
    UpdateManager *mgr = static_cast<UpdateManager *>(arg);
    qDebug() << "../source/common/UpdateManager.cpp" << __FUNCTION__;
    int count = 43200;

    while (true) {
        pthread_testcancel();
        pthread_mutex_lock(&mgr->m_flagMutex);
        bool flag = mgr->m_checkFlag;
        pthread_mutex_unlock(&mgr->m_flagMutex);

        if (flag) {
            if (mgr->checkUpdateFromUpdateSever()) {
                sleep(2);
                continue;
            } else {
                pthread_mutex_lock(&mgr->m_flagMutex);
                mgr->m_checkFlag = false;
                pthread_mutex_unlock(&mgr->m_flagMutex);
                count = 43199;
            }
        } else {
            if (count-- <= 0) {
                pthread_mutex_lock(&mgr->m_statusMutex);
                int st = mgr->m_status;
                pthread_mutex_unlock(&mgr->m_statusMutex);
                if (st == 4 || st == 8) {
                    pthread_mutex_lock(&mgr->m_flagMutex);
                    mgr->m_checkFlag = true;
                    pthread_mutex_unlock(&mgr->m_flagMutex);
                }
                count = 43200;
            }
        }
        sleep(3);
    }
}

// ============================================================================
// 10. appRegThread (0x001bbd94, 296 B)
// ============================================================================
namespace WIFINAMESPACE {
class Wifi {
public:
    void checkAndSetWifiCountry();
};
} // namespace WIFINAMESPACE

struct MainWindowRef {
    uint8_t pad[432];
    WIFINAMESPACE::Wifi *m_wifi;
};

extern MainWindowRef *g_mainWindow;

class AppClient {
public:
    int appRegisterPrinter();
    void registerTimeOut();
    uint8_t pad[620];
    std::atomic<bool> m_stop;
    std::atomic<bool> m_reset;
};

// UNPROMOTED: FIRMWAREEXE 0x001bbd94
// UNPROMOTED_SYMBOL: _Z12appRegThreadPv
void *appRegThread(void *arg)
{
    AppClient *client = static_cast<AppClient *>(arg);
    qDebug() << __FUNCTION__ << "\xe6\xb3\xa8\xe5\x86\x8c\xe7\xba\xbf\xe7\xa8\x8b\xe5\x90\xaf\xe5\x8a\xa8";
    int retry = 0;
    bool timedOut = false;

    while (!client->m_stop) {
        if (client->appRegisterPrinter() >= 0) {
            qDebug() << __FUNCTION__ << "\xe6\xb3\xa8\xe5\x86\x8c\xe6\x88\x90\xe5\x8a\x9f\xef\xbc\x8c\xe7\xba\xbf\xe7\xa8\x8b\xe9\x80\x80\xe5\x87\xba";
            if (g_mainWindow && g_mainWindow->m_wifi) {
                g_mainWindow->m_wifi->checkAndSetWifiCountry();
            }
            break;
        }
        retry++;
        int waitCnt = (retry <= 31) ? 50 : 600;
        if (!timedOut && retry > 30) {
            timedOut = true;
            client->registerTimeOut();
        }
        for (int i = 0; i < waitCnt && !client->m_stop; ++i) {
            usleep(100000);
            if (client->m_reset) {
                retry = 0;
                timedOut = false;
                client->m_reset = false;
            }
        }
    }

    client->m_reset = false;
    client->m_stop = false;
    return NULL;
}
