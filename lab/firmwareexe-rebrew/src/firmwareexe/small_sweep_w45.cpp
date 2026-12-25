#include <cctype>
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unistd.h>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>

static const char kRodataAnchor[] = "small_sweep_w45";
const void *small_sweep_w45_anchor() { return kRodataAnchor; }

struct CURL;
struct curl_slist;
extern "C" {
CURL *curl_easy_init(void);
int curl_easy_setopt(CURL *curl, int option, ...);
int curl_easy_perform(CURL *curl);
void curl_easy_cleanup(CURL *curl);
struct curl_slist *curl_slist_append(struct curl_slist *list, const char *data);
void curl_global_cleanup(void);
int curl_global_init(long flags);
}
long open_max();

class Print {
public:
    static Print *instPrint;
};

class SerialObject {
public:
    void setNozzleHeat(int temp);
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void checkEthHotPlug();
    void memInfo();
    void dropCaches();
    void setOperationFilament(bool op);
    void setPrinterStatus(bool a, bool b);
};

// UNPROMOTED: 0x00056464
// UNPROMOTED_SYMBOL: _Z23pthreadUpdateMainwindowPv
void *pthreadUpdateMainwindow(void *arg) {
    MainWindow *mw = static_cast<MainWindow *>(arg);
    int count = 1;
    int cacheCount = 1;
    while (1) {
        mw->checkEthHotPlug();
        if (count % 10 == 0) {
            mw->memInfo();
        }
        if (count >= 300) {
            count = 1;
            mw->dropCaches();
        } else {
            count++;
        }
        if (cacheCount > 43200) {
            if (Print::instPrint == 0) {
                system("/opt/freecach.sh");
            }
            cacheCount = 1;
        } else {
            cacheCount++;
        }
        sleep(1);
    }
}

class Tool {
public:
    static QString strToUtf_8(const QString &str);
};

// UNPROMOTED: 0x0015bb94
// UNPROMOTED_SYMBOL: _ZN4Tool10strToUtf_8ERK7QString
QString Tool::strToUtf_8(const QString &str) {
    char buf[1024];
    memset(buf, 0, sizeof(buf));
    char *p = buf;
    int i = 0;
    while (i < str.size()) {
        if (str[i] == QChar('\\')) {
            *p = str.mid(i + 2, 2).toUShort(0, 16);
            i += 4;
        } else {
            *p = str[i].toLatin1();
            i++;
        }
        p++;
    }
    return QString(buf);
}

struct OpenMaxState { // stock: three adjacent statics, openmax/childpid/maxfd
    int openmax; // used by open_max() only
    pid_t *childpid;
    int maxfd;
};
static OpenMaxState openmax;

// ADDRESS: FIRMWAREEXE 0x0015bd2c
// SYMBOL: _Z6vpopenPKcS0_
FILE *vpopen(const char *cmdstring, const char *type) {
    int pfd[2];
    pid_t pid;
    FILE *fp;

    if ((type[0] != 'r' && type[0] != 'w') || type[1] != 0) {
        errno = EINVAL;
        return 0;
    }

    if (openmax.childpid == 0) {
        openmax.maxfd = open_max();
        if ((openmax.childpid = static_cast<pid_t *>(calloc(openmax.maxfd, sizeof(pid_t)))) == 0) {
            return 0;
        }
    }

    if (pipe(pfd) != 0) {
        return 0;
    }

    if ((pid = vfork()) < 0) {
        return 0;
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
        for (int i = 0; i < openmax.maxfd; i++) {
            if (openmax.childpid[i] > 0) {
                close(i);
            }
        }
        execl("/bin/sh", "sh", "-c", cmdstring, (char *)0);
        _exit(127);
    }

    if (*type == 'r') {
        close(pfd[1]);
        if ((fp = fdopen(pfd[0], type)) == 0) {
            return 0;
        }
    } else {
        close(pfd[0]);
        if ((fp = fdopen(pfd[1], type)) == 0) {
            return 0;
        }
    }

    openmax.childpid[fileno(fp)] = pid;
    return fp;
}

class VideoNetwork {
public:
    struct MemoryStruct {
        char *memory;
        size_t size;
        size_t cap;
    };
    long m_timeout;
    static size_t write_func_common(void *ptr, size_t size, size_t nmemb, void *stream);
    static size_t write_func_download(void *ptr, size_t size, size_t nmemb, void *stream);
    int get(const std::string &url, const std::vector<std::string> &headers, std::string &out);
    int download(const std::string &url, const std::string &filePath,
                 int (*progressCb)(void *, double, double, double, double), void *progressData);
};

// UNPROMOTED: 0x0020f948
// UNPROMOTED_SYMBOL: _ZN12VideoNetwork3getERKSsRKSt6vectorISsSaISsEERSs
int VideoNetwork::get(const std::string &url, const std::vector<std::string> &headers, std::string &out) {
    MemoryStruct mem;
    mem.memory = 0;
    mem.size = 0;
    int ret = 0;
    CURL *curl = curl_easy_init();
    if (curl) {
        struct curl_slist *chunk = 0;
        for (std::vector<std::string>::const_iterator it = headers.begin(); it != headers.end(); ++it) {
            chunk = curl_slist_append(chunk, it->c_str());
        }
        if (chunk) {
            curl_easy_setopt(curl, 10023, chunk);
        }
        if (m_timeout > 0) {
            curl_easy_setopt(curl, 13, m_timeout);
        }
        curl_easy_setopt(curl, 64, 0L);
        curl_easy_setopt(curl, 81, 0L);
        curl_easy_setopt(curl, 10002, url.c_str());
        curl_easy_setopt(curl, 80, 1L);
        curl_easy_setopt(curl, 20011, write_func_common);
        curl_easy_setopt(curl, 10001, &mem);
        int res = curl_easy_perform(curl);
        if (res == 0) {
            if (mem.size == 0) {
                out = "";
            } else {
                mem.memory[mem.size] = '\0';
                out = mem.memory;
            }
        } else if (res == 27) {
            curl_global_cleanup();
            curl_global_init(3);
            out = "";
            ret = -1;
        } else {
            out = "";
            ret = -1;
        }
        if (mem.memory) {
            free(mem.memory);
        }
        curl_easy_cleanup(curl);
    }
    return ret;
}

// UNPROMOTED: 0x0020fc54
// UNPROMOTED_SYMBOL: _ZN12VideoNetwork8downloadERKSsS1_PFiPvddddES2_
int VideoNetwork::download(const std::string &url, const std::string &filePath,
                           int (*progressCb)(void *, double, double, double, double), void *progressData) {
    std::string partFile = filePath;
    partFile += ".part";
    FILE *fp = fopen(partFile.c_str(), "ab");
    int retry = 50;
    int res = -1;
    CURL *curl = 0;
    if (fp) {
        while (retry > 0) {
            int64_t pos = ftell(fp);
            if (pos < 0) {
                res = -1;
                break;
            }
            curl = curl_easy_init();
            if (!curl) {
                res = -1;
                break;
            }
            curl_easy_setopt(curl, 10002, url.c_str());
            if (m_timeout > 0) {
                curl_easy_setopt(curl, 13, m_timeout);
            }
            curl_easy_setopt(curl, 64, 0L);
            curl_easy_setopt(curl, 81, 0L);
            curl_easy_setopt(curl, 20011, write_func_download);
            curl_easy_setopt(curl, 10001, fp);
            curl_easy_setopt(curl, 43, 0L);
            curl_easy_setopt(curl, 20056, progressCb);
            curl_easy_setopt(curl, 10057, progressData);
            curl_easy_setopt(curl, 30116, pos);
            int err = curl_easy_perform(curl);
            if (err == 0) {
                res = 0;
                break;
            }
            printf("download failed: %d, will try again\n", err);
            sleep(1);
            retry--;
            if (retry == 0) {
                res = -1;
                break;
            }
        }
        fclose(fp);
        if (curl) {
            curl_easy_cleanup(curl);
        }
        if (res == 0) {
            unlink(filePath.c_str());
            rename(partFile.c_str(), filePath.c_str());
        } else {
            res = -1;
        }
    }
    return res;
}

namespace UrlSaveBase64 {
extern const std::string g_Base64Chars;
int base64Decode(const std::string &encoded_string, std::string &ret);
}

static inline bool is_base64(unsigned char c) {
    return (isalnum(c) || (c == '+') || (c == '/'));
}

// ADDRESS: FIRMWAREEXE 0x0020f688
// SYMBOL: _ZN13UrlSaveBase6412base64DecodeERKSsRSs
int UrlSaveBase64::base64Decode(const std::string &encoded_string, std::string &ret) {
    int in_len = encoded_string.size();
    int i = 0;
    int j = 0;
    int in_ = 0;
    unsigned char char_array_4[4], char_array_3[3];
    ret = "";
    while (in_len-- && (encoded_string[in_] != '=') && is_base64(encoded_string[in_])) {
        char_array_4[i++] = encoded_string[in_];
        in_++;
        if (i == 4) {
            for (i = 0; i < 4; i++) {
                char_array_4[i] = g_Base64Chars.find(char_array_4[i]);
            }
            char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
            char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
            char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];
            for (i = 0; i < 3; i++) {
                ret += char_array_3[i];
            }
            i = 0;
        }
    }
    if (i) {
        for (j = i; j < 4; j++) {
            char_array_4[j] = 0;
        }
        for (j = 0; j < 4; j++) {
            char_array_4[j] = g_Base64Chars.find(char_array_4[j]);
        }
        char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
        char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
        char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];
        for (j = 0; j < i - 1; j++) {
            ret += char_array_3[j];
        }
    }
    return 0;
}

enum Icon_Type { ICON_INFO = 0, ICON_WARN = 1 };

class SelectDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject; static SelectDialog *instSelectDialog;
    static QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    char pad_14[4];
    SelectDialog(Icon_Type icon, QString msg, QString yes, QString no, QWidget *parent);
};
class LoadFilament : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    char pad_14[0x18 - 0x14];
    QTimer *m_timer;        // +0x18
    SerialObject *m_serial; // +0x1c
    char pad_20[0x2c - 0x20];
    bool m_flag2c;          // +0x2c
    char pad_2d[0x34 - 0x2d];
    int m_state;            // +0x34
    void initWidget();
    void closeWidget();
};

// ADDRESS: FIRMWAREEXE 0x0011b3e0
// SYMBOL: _ZN12LoadFilament11closeWidgetEv
void LoadFilament::closeWidget() {
    if (m_flag2c || m_state == 5) {
        m_timer->stop();
        m_serial->setNozzleHeat(0);
        if (!Print::instPrint) {
            MainWindow::instMainWindow->setPrinterStatus(false, false);
        }
        MainWindow::instMainWindow->setOperationFilament(false);
        initWidget();
    } else {
        SelectDialog::instSelectDialog = new SelectDialog(
            ICON_WARN,
            tr("Are you sure to\n cancel load?"),
            SelectDialog::tr("Yes"),
            SelectDialog::tr("No"),
            0);
        if (SelectDialog::instSelectDialog->exec() == 1) {
            m_timer->stop();
            m_serial->setNozzleHeat(0);
            MainWindow::instMainWindow->setOperationFilament(false);
            if (!Print::instPrint) {
                MainWindow::instMainWindow->setPrinterStatus(false, false);
            }
            initWidget();
        }
    }
}

class ChangeFilament : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    char pad_14[0x18 - 0x14];
    QTimer *m_timer;        // +0x18
    SerialObject *m_serial; // +0x1c
    char pad_20[0x2c - 0x20];
    bool m_flag2c;          // +0x2c
    char pad_2d[0x38 - 0x2d];
    int m_state;            // +0x38
    void initWidget();
    void closeWidget();
};

// ADDRESS: FIRMWAREEXE 0x001a6570
// SYMBOL: _ZN14ChangeFilament11closeWidgetEv
void ChangeFilament::closeWidget() {
    if (m_flag2c || m_state == 5) {
        m_timer->stop();
        m_serial->setNozzleHeat(0);
        if (!Print::instPrint) {
            MainWindow::instMainWindow->setPrinterStatus(false, false);
        }
        MainWindow::instMainWindow->setOperationFilament(false);
        initWidget();
    } else {
        SelectDialog::instSelectDialog = new SelectDialog(
            ICON_WARN,
            tr("Are you sure to\n cancel load?"),
            SelectDialog::tr("Yes"),
            SelectDialog::tr("No"),
            0);
        if (SelectDialog::instSelectDialog->exec() == 1) {
            m_timer->stop();
            m_serial->setNozzleHeat(0);
            MainWindow::instMainWindow->setOperationFilament(false);
            if (!Print::instPrint) {
                MainWindow::instMainWindow->setPrinterStatus(false, false);
            }
            initWidget();
        }
    }
}

class MachineInfo {
public:
    void deleteLogFile(QString path);
};

// ADDRESS: FIRMWAREEXE 0x0019ca58
// SYMBOL: _ZN11MachineInfo13deleteLogFileE7QString
void MachineInfo::deleteLogFile(QString path) {
    QFileInfo info(path);
    if (info.exists() && info.isFile()) {
        QString cmd = "rm " + path;
        system(cmd.toStdString().c_str());
        sync();
    }
}

namespace WIFINAMESPACE {
class Wifi {
public:
    char pad_00[0x11];
    bool m_wifiApRunning; // +0x11
    bool wifiApStop();
};
}

// UNPROMOTED: 0x000d4104
// UNPROMOTED_SYMBOL: _ZN13WIFINAMESPACE4Wifi10wifiApStopEv
bool WIFINAMESPACE::Wifi::wifiApStop() {
    qDebug() << "../source/common/Wifi.cpp" << __func__ << 239 << "WifiApRunning=" << m_wifiApRunning;
    if (m_wifiApRunning) {
        system("killall hostapd");
        system("killall udhcpd");
        system("ifconfig wlan0 down");
        sync();
        m_wifiApRunning = false;
    }
    return true;
}
