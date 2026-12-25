#include <fcntl.h>
#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <deque>
#include <string>
#include <vector>

#include <QtCore/QByteArray>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QPointer>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QAbstractButton>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

// ============================================================================
// Stock-faithful local QDebug stub (matches small_fp_a_w31.cpp)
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
    inline ~QDebug() {
        if (!--stream->ref) {
            if (stream->message_output) {
                qt_message_output(stream->type, stream->buffer.toLocal8Bit().data());
            }
            delete stream;
        }
    }
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    inline QDebug &operator<<(bool t) { stream->ts << (t ? "true" : "false"); return maybeSpace(); }
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(const char *t) { stream->ts << QString::fromAscii(t); return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << '\"' << t << '\"'; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }

// ============================================================================
// 1. VideoNetwork::get (0x0020f948, 310 B)
// 2. VideoNetwork::download (0x0020fc54, 410 B)
// ============================================================================
struct curl_slist;
typedef void CURL;

extern "C" {
    CURL *curl_easy_init(void);
    int curl_easy_setopt(CURL *curl, int option, ...);
    int curl_easy_perform(CURL *curl);
    void curl_easy_cleanup(CURL *curl);
    struct curl_slist *curl_slist_append(struct curl_slist *list, const char *string);
    void curl_global_cleanup(void);
    int curl_global_init(long flags);
}

struct VideoMemoryChunk {
    char *memory;
    size_t size;
};

class VideoNetwork {
public:
    long m_timeout;

    static size_t write_func_common(void *ptr, size_t size, size_t nmemb, void *userdata);
    static size_t write_func_download(void *ptr, size_t size, size_t nmemb, void *userdata);

    int get(const std::string &url, const std::vector<std::string> &headers, std::string &response);
    int download(const std::string &url, const std::string &filename,
                 int (*progress_cb)(void *, double, double, double, double), void *clientp);
};

// UNPROMOTED: FIRMWAREEXE 0x0020f948
// UNPROMOTED_SYMBOL: _ZN12VideoNetwork3getERKSsRKSt6vectorISsSaISsEERSs
int VideoNetwork::get(const std::string &url, const std::vector<std::string> &headers, std::string &response)
{
    VideoMemoryChunk chunk;
    chunk.memory = NULL;
    chunk.size = 0;

    CURL *curl = curl_easy_init();
    if (!curl) {
        return 0;
    }

    struct curl_slist *slist = NULL;
    for (std::vector<std::string>::const_iterator it = headers.begin(); it != headers.end(); ++it) {
        slist = curl_slist_append(slist, it->c_str());
    }
    if (slist) {
        curl_easy_setopt(curl, 10023, slist);
    }

    if (m_timeout > 0) {
        curl_easy_setopt(curl, 13, m_timeout);
    }
    curl_easy_setopt(curl, 64, 0L);
    curl_easy_setopt(curl, 81, 0L);
    curl_easy_setopt(curl, 10002, url.c_str());
    curl_easy_setopt(curl, 80, 1L);
    curl_easy_setopt(curl, 20011, VideoNetwork::write_func_common);
    curl_easy_setopt(curl, 10001, &chunk);

    int res = curl_easy_perform(curl);
    if (res == 0) {
        if (chunk.size != 0) {
            chunk.memory[chunk.size] = '\0';
            response = chunk.memory;
        } else {
            response = "";
        }
    } else if (res == 27) {
        curl_global_cleanup();
        curl_global_init(3);
        response = "";
        res = -1;
    } else {
        response = "";
        res = -1;
    }

    if (chunk.memory) {
        free(chunk.memory);
    }
    curl_easy_cleanup(curl);
    return res;
}

// UNPROMOTED: FIRMWAREEXE 0x0020fc54
// UNPROMOTED_SYMBOL: _ZN12VideoNetwork8downloadERKSsS1_PFiPvddddES2_
int VideoNetwork::download(const std::string &url, const std::string &filename,
                           int (*progress_cb)(void *, double, double, double, double), void *clientp)
{
    std::string tmpPath(filename);
    tmpPath.append(".part", 5);

    FILE *fp = fopen(tmpPath.c_str(), "ab");
    int retries = 50;
    CURL *curl = NULL;
    int ret = -1;

    if (!fp) {
        return -1;
    }

    while (true) {
        long long pos = ftell(fp);
        if (pos < 0) {
            ret = -1;
            break;
        }
        curl = curl_easy_init();
        if (!curl) {
            ret = -1;
            break;
        }
        curl_easy_setopt(curl, 10002, url.c_str());
        if (m_timeout > 0) {
            curl_easy_setopt(curl, 13, m_timeout);
        }
        curl_easy_setopt(curl, 64, 0L);
        curl_easy_setopt(curl, 81, 0L);
        curl_easy_setopt(curl, 20011, VideoNetwork::write_func_download);
        curl_easy_setopt(curl, 10001, fp);
        curl_easy_setopt(curl, 43, 0L);
        curl_easy_setopt(curl, 20056, progress_cb);
        curl_easy_setopt(curl, 10057, clientp);
        curl_easy_setopt(curl, 30116, pos);

        int res = curl_easy_perform(curl);
        if (res == 0) {
            ret = 0;
            break;
        }
        printf("download failed: %d, will try again\n", res);
        sleep(1);
        if (--retries == 0) {
            ret = -1;
            break;
        }
    }
    fclose(fp);
    if (curl) {
        curl_easy_cleanup(curl);
    }
    if (ret == 0) {
        unlink(filename.c_str());
        rename(tmpPath.c_str(), filename.c_str());
        return 0;
    }
    return -1;
}

// ============================================================================
// 3. PlayerThreadHandler (0x001a95bc, 570 B)
// ============================================================================
namespace buzzerPlay {
enum TuneId { TUNE_0 = 0 };
struct Note {
    int freq;
    int duration;
};
extern Note *voiceList[];
}

struct BuzzerPlayer {
    const char *exportPath;
    const char *enablePath;
    const char *periodPath;
    const char *dutyPath;
    bool running;
    std::deque<buzzerPlay::TuneId> queue;
    pthread_mutex_t mutex;
};

// UNPROMOTED: FIRMWAREEXE 0x001a95bc
// UNPROMOTED_SYMBOL: _Z19PlayerThreadHandlerPv
void *PlayerThreadHandler(void *arg)
{
    BuzzerPlayer *player = static_cast<BuzzerPlayer *>(arg);
    char buf[100];

    int fd = open(player->exportPath, O_WRONLY);
    write(fd, "6", 1);
    close(fd);

    int enableFd = open(player->enablePath, O_RDWR);
    int periodFd;
    int dutyFd;
    if (enableFd < 0) {
        fprintf(stderr, "enable fd open failed\n");
        periodFd = -1;
        dutyFd = -1;
        goto fail;
    }
    periodFd = open(player->periodPath, O_RDWR);
    if (periodFd < 0) {
        fprintf(stderr, "period  fd open failed\n");
        dutyFd = -1;
        goto fail;
    }
    dutyFd = open(player->dutyPath, O_RDWR);
    if (dutyFd < 0) {
        fprintf(stderr, "Duty fd open failed\n");
        goto fail;
    }

    while (true) {
        pthread_testcancel();
        usleep(200000);
        pthread_mutex_lock(&player->mutex);
        if (!player->running) {
            pthread_mutex_unlock(&player->mutex);
            close(dutyFd);
            close(periodFd);
            close(enableFd);
            return NULL;
        }
        if (player->queue.empty()) {
            pthread_mutex_unlock(&player->mutex);
            continue;
        }
        buzzerPlay::TuneId id = player->queue.front();
        player->queue.pop_front();
        pthread_mutex_unlock(&player->mutex);

        buzzerPlay::Note *notes = buzzerPlay::voiceList[id];
        if (!notes) {
            continue;
        }
        while (notes->freq != 0 || notes->duration != 0) {
            if (notes->freq > 0) {
                int period = 1000000000 / notes->freq;
                sprintf(buf, "%d", period);
                write(periodFd, buf, strlen(buf));
                sprintf(buf, "%d", period / 2);
                write(dutyFd, buf, strlen(buf));
                write(enableFd, "1", 1);
                usleep(notes->duration * 1000);
                write(enableFd, "0", 1);
            } else {
                usleep(notes->duration * 1000);
            }
            ++notes;
        }
    }

fail:
    close(dutyFd);
    pthread_mutex_lock(&player->mutex);
    player->running = false;
    close(dutyFd);
    close(periodFd);
    close(enableFd);
    pthread_mutex_unlock(&player->mutex);
    return reinterpret_cast<void *>(-1);
}

// ============================================================================
// 8. NimAutoReloginCB (0x00256a80, 600 B)
// ============================================================================
class NimManager {
public:
    void doRelogin(std::string msg);
};

// ADDRESS: FIRMWAREEXE 0x00256a80
// SYMBOL: _Z16NimAutoReloginCBPKcPKv
void NimAutoReloginCB(const char *msg, const void *userData)
{
    qDebug() << __func__ << "msg: " << QString(msg);
    static_cast<NimManager *>(const_cast<void *>(userData))->doRelogin(std::string(msg));
}

// ============================================================================
// 4. QrencodeApp::setDomainKeepAlive (0x001aac98, 572 B)
// ============================================================================
class GlobalDomainManager : public QObject {
public:
    void setKeepAlive(bool keepAlive);
    void requestRefreshNow();
};

class MainWindowPage {
public:
    char pad[0x2fc];
    GlobalDomainManager *m_domainMgr;
};

class MainWindow : public QObject {
public:
    static MainWindow *instMainWindow;
    char pad[0x144 - sizeof(QObject)];
    MainWindowPage *m_page;
};

class QrencodeApp : public QWidget {
public:
    char pad[0x1c - sizeof(QWidget)];
    QPointer<GlobalDomainManager> m_domainMgr;

    void setDomainKeepAlive(bool keepAlive);
};

// UNPROMOTED: FIRMWAREEXE 0x001aac98
// UNPROMOTED_SYMBOL: _ZN11QrencodeApp18setDomainKeepAliveEb
void QrencodeApp::setDomainKeepAlive(bool keepAlive)
{
    if (keepAlive) {
        if (!MainWindow::instMainWindow || !MainWindow::instMainWindow->m_page ||
            !MainWindow::instMainWindow->m_page->m_domainMgr) {
            return;
        }
        GlobalDomainManager *mgr = MainWindow::instMainWindow->m_page->m_domainMgr;
        m_domainMgr = mgr;
        mgr->setKeepAlive(true);
        mgr->requestRefreshNow();
    } else {
        if (m_domainMgr) {
            m_domainMgr->setKeepAlive(false);
            if (m_domainMgr) {
                m_domainMgr = 0;
            }
        }
    }
    qDebug() << __func__ << 131 << "domain keepAlive=" << keepAlive;
}

// ============================================================================
// 5. Print::homePrintRealSpeed (0x001307fc, 584 B)
// 9. Print::removeCommentPrefix (0x00131a08, 614 B)
// ============================================================================
struct PrintSetInfo {
    std::string f0;
    char pad1[0x14 - sizeof(std::string)];
    int realSpeed;
    char pad2[0x30 - 0x18];
    std::string f30;
    std::string f34;
};

class Ui_Print {
public:
    char pad[0x180];
    QLabel *labelRealSpeed;
};

class Print : public QWidget {
public:
    char pad1[0x2c - sizeof(QWidget)];
    Ui_Print *ui;
    char pad2[0x114 - 0x30];
    int m_state;

    void getPrintSetInfo(PrintSetInfo &info);
    void setPrintSetInfo(PrintSetInfo &info);
    void homePrintRealSpeed(int speed);
    std::string trim(const std::string &s);
    std::string removeCommentPrefix(const std::string &line);
};

// UNPROMOTED: FIRMWAREEXE 0x001307fc
// UNPROMOTED_SYMBOL: _ZN5Print18homePrintRealSpeedEi
void Print::homePrintRealSpeed(int speed)
{
    PrintSetInfo info;
    getPrintSetInfo(info);
    if (m_state == 2) {
        int realSpeed = speed / 60;
        ui->labelRealSpeed->setText(QString::number(realSpeed) + "mm/s");
        info.realSpeed = realSpeed;
    } else {
        info.realSpeed = 0;
        ui->labelRealSpeed->setText("0mm/s");
    }
    setPrintSetInfo(info);
    update();
}

// UNPROMOTED: FIRMWAREEXE 0x00131a08
// UNPROMOTED_SYMBOL: _ZN5Print19removeCommentPrefixERKSs
std::string Print::removeCommentPrefix(const std::string &line)
{
    std::string result(line);
    if (result.substr(0, 4) == "#*# ") {
        result = result.substr(4);
    } else if (result.substr(0, 3) == "#*#") {
        result = result.substr(3);
    }
    return trim(result);
}

// ============================================================================
// 6. DelayDialog::slot_delay (0x0018b8d0, 584 B)
// ============================================================================
class Ui_DelayDialog {
public:
    char pad[0x08];
    QPushButton *confirm;
};

class DelayDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }

    Ui_DelayDialog *ui;
    int m_countdown;

    void on_confirm_clicked();
    void slot_delay();
};

// UNPROMOTED: FIRMWAREEXE 0x0018b8d0
// UNPROMOTED_SYMBOL: _ZN11DelayDialog10slot_delayEv
void DelayDialog::slot_delay()
{
    m_countdown--;
    if (m_countdown <= 0) {
        m_countdown = 5;
        on_confirm_clicked();
    } else {
        ui->confirm->setText(tr("Continue") + " (" + QString::number(m_countdown) + ")");
        QTimer::singleShot(1000, this, "1slot_delay()");
    }
}

// ============================================================================
// 7. CameraControl::suspendForEncode (0x002302b4, 588 B)
// ============================================================================
namespace ffsdk {
class Mutex {
public:
    void lock();
    void unlock();
};
}

class CameraControl {
public:
    char pad[0xac];
    bool m_suspended;
    char pad2[3];
    ffsdk::Mutex m_mutex;

    void setRtmpStreamStatus(bool enabled);
    void suspendForEncode(bool suspend);
};

// UNPROMOTED: FIRMWAREEXE 0x002302b4
// UNPROMOTED_SYMBOL: _ZN13CameraControl16suspendForEncodeEb
void CameraControl::suspendForEncode(bool suspend)
{
    qDebug() << "../source/videoStreamer/CameraControl.cpp" << __func__
             << "suspend: " << suspend;
    if (suspend) {
        setRtmpStreamStatus(false);
        m_mutex.lock();
        m_suspended = true;
        m_mutex.unlock();
    } else {
        m_mutex.lock();
        m_suspended = false;
        m_mutex.unlock();
    }
}


