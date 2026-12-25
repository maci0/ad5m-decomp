#include <QtCore/QByteArray>
#include <QtCore/QChar>
#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtGui/QImage>
#include <QtGui/QPixmap>
#include <QtGui/QWidget>

#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <sys/mount.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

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
    inline QDebug &operator<<(bool t) { stream->ts << (t ? "true" : "false"); return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << t; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }
inline QDebug qCritical() { return QDebug(QtCriticalMsg); }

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

class SerialObject {
public:
    static SerialObject *getInstance(const QString &portName, int baud);
};

class Print {
public:
    static Print *instPrint;
};

class MainWindow {
public:
    void checkEthHotPlug();
    void memInfo();
    void dropCaches();
};

class QtLog {
public:
    static QtMsgType logType;
    int saveLog(QtMsgType type, const QString &msg);
};

extern QtLog *logFlag;

bool getMountPoint(const QString &dev, QString &mountPoint);

class ShowFileList {
public:
    void startUncompress();
    void endUncompress();
};

class UpdateManager {
public:
    char _pad0[0x6c];
    int m_status;
    pthread_mutex_t m_statusMutex;
    char _pad1[0xa0 - 0x70 - sizeof(pthread_mutex_t)];
    pthread_mutex_t m_checkMutex;
    char _pad2[0xd4 - 0xa0 - sizeof(pthread_mutex_t)];
    bool m_needCheck;

    int checkUpdateFromUpdateSever();
};

class AppClient {
public:
    char _pad0[0x198];
    std::string m_jobId;
    char _pad1[0x238 - 0x198 - sizeof(std::string)];
    ffsdk::Mutex m_uploadMutex;
    char _pad2[0x2d4 - 0x238 - sizeof(ffsdk::Mutex)];
    int m_progress;
    time_t m_lastReportTime;
    bool m_isQuick;
    char _pad3[0x334 - 0x2dc - sizeof(bool)];
    pthread_mutex_t m_quickMutex;
    char _pad4[0x380 - 0x334 - sizeof(pthread_mutex_t)];
    pthread_mutex_t m_mutex;
    char _pad5[0x404 - 0x380 - sizeof(pthread_mutex_t)];
    bool m_stopPost;
    char _pad6[0x408 - 0x404 - sizeof(bool)];
    ffsdk::Mutex m_exitMutex;

    void sig_cloudDownloadProgressValue(int val);
    void reportJobDownload(const std::string &jobId, const std::string &status,
                           int progress, const std::string &err);
    void fileUploadList(int count);
    int appStartPostStatus();
    void initStr();
};

// ADDRESS: FIRMWAREEXE 0x0003b324
// SYMBOL: _Z10openSerialv
void openSerial()
{
    SerialObject::getInstance("/tmp/printer", 202);
}

// ADDRESS: FIRMWAREEXE 0x0003b20c
// SYMBOL: _Z9onShowMsg9QtMsgTypePKc
void onShowMsg(QtMsgType type, const char *msg)
{
    if (type < QtLog::logType) {
        return;
    }
    if (!logFlag) {
        fprintf(stderr, "log not open\n");
        return;
    }
    int ret = logFlag->saveLog(type, QString(msg).toLocal8Bit().constData());
    if (ret < 0) {
        fprintf(stderr, "write log error: %s\n", strerror(ret));
    }
}

// ADDRESS: FIRMWAREEXE 0x000cd974
// SYMBOL: _Z10unmountDevRK7QString
bool unmountDev(const QString &dev)
{
    QString mountPoint;
    if (dev.isEmpty() || !getMountPoint(dev, mountPoint) || mountPoint.isEmpty()) {
        return true;
    }
    int ret = umount(mountPoint.toStdString().c_str());
    return ret == 0;
}

// UNPROMOTED: FIRMWAREEXE 0x001cc77c
// UNPROMOTED_SYMBOL: _Z20uploadFileListThreadPv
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

// UNPROMOTED: FIRMWAREEXE 0x0006bd7c
// UNPROMOTED_SYMBOL: _Z17pthreadUncompressPv
void *pthreadUncompress(void *arg)
{
    ShowFileList *list = (ShowFileList *)arg;
    qCritical() << QString::fromAscii("../source/UI/showFileList.cpp") << QString::fromAscii(__FUNCTION__);
    list->startUncompress();
    list->endUncompress();
    return NULL;
}

// UNPROMOTED: FIRMWAREEXE 0x00154c50
// UNPROMOTED_SYMBOL: _Z18checkUpdatePthreadPv
void *checkUpdatePthread(void *arg)
{
    UpdateManager *mgr = (UpdateManager *)arg;
    qDebug() << "../source/common/UpdateManager.cpp" << __FUNCTION__;
    int count = 43200;
    while (true) {
        pthread_testcancel();
        pthread_mutex_lock(&mgr->m_checkMutex);
        bool check = mgr->m_needCheck;
        pthread_mutex_unlock(&mgr->m_checkMutex);
        if (check) {
            if (mgr->checkUpdateFromUpdateSever() == 0) {
                pthread_mutex_lock(&mgr->m_checkMutex);
                mgr->m_needCheck = false;
                pthread_mutex_unlock(&mgr->m_checkMutex);
                count = 43199;
                sleep(3);
            } else {
                sleep(2);
            }
        } else {
            count--;
            if (count <= 0) {
                pthread_mutex_lock(&mgr->m_statusMutex);
                int status = mgr->m_status;
                pthread_mutex_unlock(&mgr->m_statusMutex);
                if (status == 4 || status == 8) {
                    pthread_mutex_lock(&mgr->m_checkMutex);
                    mgr->m_needCheck = true;
                    pthread_mutex_unlock(&mgr->m_checkMutex);
                }
                count = 43200;
            }
            sleep(3);
        }
    }
}

// UNPROMOTED: FIRMWAREEXE 0x00056464
// UNPROMOTED_SYMBOL: _Z23pthreadUpdateMainwindowPv
void *pthreadUpdateMainwindow(void *arg)
{
    MainWindow *w = (MainWindow *)arg;
    int cacheCount = 1;
    int memCount = 1;
    w->checkEthHotPlug();
    while (true) {
        if (memCount >= 300) {
            w->dropCaches();
            memCount = 1;
        } else {
            memCount++;
        }
        if (cacheCount > 43200) {
            if (!Print::instPrint) {
                system("/opt/freecach.sh");
            }
            cacheCount = 1;
        } else {
            cacheCount++;
        }
        sleep(1);
        w->checkEthHotPlug();
        if (memCount % 10 == 0) {
            w->memInfo();
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x000a2360
// SYMBOL: _Z10strToUtf_8RK7QString
QString strToUtf_8(const QString &str)
{
    char buf[1024];
    memset(buf, 0, sizeof(buf));
    int i = 0;
    int j = 0;
    while (i < str.size()) {
        if (str.at(i) == QChar('\\')) {
            QString hex = str.mid(i + 2, 2);
            buf[j++] = (char)hex.toUShort(0, 16);
            i += 4;
        } else {
            buf[j++] = str.at(i).toLatin1();
            i++;
        }
    }
    return QString(buf);
}

// ADDRESS: FIRMWAREEXE 0x000a21ec
// SYMBOL: _Z16getEtcMacAddressv
QString getEtcMacAddress()
{
    QString mac("");
    if (access("/etc/MAC", R_OK) == 0) {
        int fd = open("/etc/MAC", O_RDONLY);
        if (fd >= 0) {
            char buf[32];
            int n = read(fd, buf, sizeof(buf));
            if (n > 16) {
                close(fd);
                buf[n] = '\0';
                mac = QString(buf).trimmed();
            } else {
                close(fd);
            }
        }
    }
    return mac;
}

// ADDRESS: FIRMWAREEXE 0x001b414c
// SYMBOL: _Z19appDownloadProgressPvdddd
int appDownloadProgress(void *clientp, double dltotal, double dlnow, double ultotal, double ulnow)
{
    (void)ultotal;
    (void)ulnow;
    AppClient *client = (AppClient *)clientp;
    if (dltotal > 1.0) {
        int progress = (int)((float)(dlnow / dltotal) * 100.0f);
        pthread_mutex_lock(&client->m_mutex);
        client->m_progress = progress;
        pthread_mutex_unlock(&client->m_mutex);
        client->sig_cloudDownloadProgressValue(progress);
        time_t now = time(NULL);
        time_t last = client->m_lastReportTime;
        if (now != last) {
            client->m_lastReportTime = now;
            client->reportJobDownload(client->m_jobId, std::string("downloading"), progress, std::string(""));
        }
    }
    return 0;
}

static int openmax = 0;
static pid_t *childpid = NULL;
static int maxfd = 0;
int open_max();

// UNPROMOTED: FIRMWAREEXE 0x0015bd2c
// UNPROMOTED_SYMBOL: _Z6vpopenPKcS0_
FILE *vpopen(const char *cmdstring, const char *type)
{
    int i;
    int pfd[2];
    pid_t pid;
    FILE *fp;

    if ((type[0] != 'r' && type[0] != 'w') || type[1] != 0) {
        errno = EINVAL;
        return NULL;
    }

    if (childpid == NULL) {
        maxfd = open_max();
        if ((childpid = (pid_t *)calloc(maxfd, sizeof(pid_t))) == NULL) {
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
        for (i = 0; i < maxfd; i++) {
            if (childpid[i] > 0) {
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
    childpid[fileno(fp)] = pid;
    return fp;
}

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

// ADDRESS: FIRMWAREEXE 0x000a2414
// SYMBOL: _Z10shellQuoteRK7QString
QString shellQuote(const QString &str)
{
    QString s(str);
    s.replace("'", "'\\''");
    return "'" + s + "'";
}

class ConfirmDialog : public QWidget {
public:
    int _pad;
    static ConfirmDialog *instConfirmDialog;
    static const QMetaObject staticMetaObject;
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    static QString tr(const char *s, const char *c = 0);
};

// UNPROMOTED: FIRMWAREEXE 0x000754a4
// UNPROMOTED_SYMBOL: _ZL23showMoveBoundaryWarningv
__attribute__((used))
static void showMoveBoundaryWarning()
{
    QString msg = QObject::tr("Axis limit reached, can't move any further.");
    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, QString(msg), ConfirmDialog::tr("Ok"));
    }
    ConfirmDialog::instConfirmDialog->show();
}

// ADDRESS: FIRMWAREEXE 0x001c0f8c
// SYMBOL: _Z18appPostStatuThreadPv
void *appPostStatuThread(void *arg)
{
    AppClient *client = (AppClient *)arg;
    while (true) {
        pthread_testcancel();
        int ret = client->appStartPostStatus();
        if (ret < 0) {
            break;
        } else if (ret == 1) {
            usleep(500000);
            continue;
        }
        for (int i = 0; i < 50; i++) {
            pthread_mutex_lock(&client->m_quickMutex);
            bool quick = client->m_isQuick;
            pthread_mutex_unlock(&client->m_quickMutex);
            if (quick) {
                qDebug() << __FUNCTION__ << " isQuick: " << quick;
                pthread_mutex_lock(&client->m_quickMutex);
                client->m_isQuick = false;
                pthread_mutex_unlock(&client->m_quickMutex);
                client->initStr();
                usleep(100000);
                break;
            }
            usleep(100000);
        }
        client->m_exitMutex.lock();
        bool stop = client->m_stopPost;
        client->m_exitMutex.unlock();
        if (stop) {
            break;
        }
    }
    client->m_exitMutex.lock();
    client->m_stopPost = false;
    client->m_exitMutex.unlock();
    pthread_exit(NULL);
}

extern ffsdk::Mutex g_file_thum_mutex;

QImage gxImage(const QString &filePath, int w, int h, bool keepAspect);
QImage gcodeImage(const QString &filePath, int w, int h, bool keepAspect);
QPixmap gxPixmap(const QString &filePath, int w, int h, bool keepAspect);
QPixmap gcodePixmap(const QString &filePath, int w, int h, bool keepAspect);

// UNPROMOTED: FIRMWAREEXE 0x000a58f4
// UNPROMOTED_SYMBOL: _Z16readFileGetImageRK7QStringiib
QImage readFileGetImage(const QString &filePath, int w, int h, bool keepAspect)
{
    g_file_thum_mutex.lock();
    QFileInfo info(filePath);
    QImage img;
    if (info.suffix() == "gx") {
        img = gxImage(filePath, w, h, keepAspect);
    } else if (info.suffix() == "gcode") {
        img = gcodeImage(filePath, w, h, keepAspect);
    } else {
        g_file_thum_mutex.unlock();
        return QImage("");
    }
    g_file_thum_mutex.unlock();
    return img;
}

// UNPROMOTED: FIRMWAREEXE 0x000a4b90
// UNPROMOTED_SYMBOL: _Z17readFileGetPixmapRK7QStringiib
QPixmap readFileGetPixmap(const QString &filePath, int w, int h, bool keepAspect)
{
    g_file_thum_mutex.lock();
    QFileInfo info(filePath);
    QPixmap pix;
    if (info.suffix() == "gx") {
        pix = gxPixmap(filePath, w, h, keepAspect);
    } else if (info.suffix() == "gcode") {
        pix = gcodePixmap(filePath, w, h, keepAspect);
    } else {
        g_file_thum_mutex.unlock();
        return QPixmap("");
    }
    g_file_thum_mutex.unlock();
    return pix;
}
