#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include <iostream>
#include <string>

#include <QtCore/QCoreApplication>
#include <QtCore/QFile>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>
#include <QtGui/QWidget>

static const char _rodata_anchor_mw_w29[] = "x";
extern "C" const char *_get_rodata_anchor_mw_w29() { return _rodata_anchor_mw_w29; }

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
    inline QDebug &operator<<(char t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(unsigned int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(unsigned long t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << '"' << t << '"'; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }
inline QDebug qWarning() { return QDebug(QtWarningMsg); }
inline QDebug qCritical() { return QDebug(QtCriticalMsg); }

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
} // namespace ffsdk

class Config {
public:
    void updateFileModifyTime(const std::string &path);
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class AppClient : public QObject {
public:
    void uploadOssFileList();
};

class Print : public QWidget {
public:
    static Print *instPrint;
};

class ErrorDialog : public QDialog {
public:
    static ErrorDialog *instErrorDialog; static const QMetaObject staticMetaObject;
    uint8_t pad[0x18 - sizeof(QDialog)];
    ErrorDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
};

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    uint8_t pad[0x18 - sizeof(QDialog)];
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
};

class Scanner : public QWidget {
public:
    static Scanner *instScanner;
    uint8_t pad[0x4c - sizeof(QWidget)];
    Scanner(QString dev, QWidget *parent = 0);
};

typedef void CURL;
enum CURLoption {
    CURLOPT_WRITEDATA = 10001,
    CURLOPT_URL = 10002,
    CURLOPT_TIMEOUT = 13,
    CURLOPT_SSL_VERIFYPEER = 64,
    CURLOPT_CONNECTTIMEOUT = 78,
    CURLOPT_SSL_VERIFYHOST = 81,
    CURLOPT_WRITEFUNCTION = 20011
};
enum CURLcode {
    CURLE_OK = 0
};
extern "C" {
CURL *curl_easy_init();
CURLcode curl_easy_setopt(CURL *curl, CURLoption option, ...);
CURLcode curl_easy_perform(CURL *curl);
void curl_easy_cleanup(CURL *curl);
}

static size_t timezoneWriteCb(void *contents, size_t size, size_t nmemb, void *userp) {
    if (!userp) {
        return 0;
    }
    size_t total = size * nmemb;
    static_cast<std::string *>(userp)->append(static_cast<const char *>(contents), total);
    return total;
}

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    static const QMetaObject staticMetaObject;

    uint8_t pad_14[0x20 - 0x14];
    QString m_filePath;            // +0x20
    bool m_isLocalPrint;           // +0x24
    bool m_isPrint;                // +0x25
    bool m_isLevel;                // +0x26
    uint8_t pad_27[0x28 - 0x27];
    int m_machineStatus;           // +0x28
    uint8_t pad_2c[0x60 - 0x2c];
    ffsdk::Mutex m_statusMutex;    // +0x60
    uint8_t pad_78[0x144 - 0x78];
    AppClient *m_appClient;        // +0x144
    uint8_t pad_148[0x1a0 - 0x148];
    bool m_isError;                // +0x1a0
    uint8_t pad_1a1[0x1a4 - 0x1a1];
    int m_isErrorCount;            // +0x1a4

    int getMainMachineStatus() {
        m_statusMutex.lock();
        int status = m_machineStatus;
        m_statusMutex.unlock();
        return status;
    }

    void setErrorCode(QString code);
    void sig_errorCancelPrint();
    void startPthreadMainUncompress(bool isPrint);

    void doShowSerialError(QString msg, QString code, bool force);
    std::string getUrlTimezone();
    bool setSystemTimezone(const std::string &tz);
    void slot_ThreadM23(QString fileListPath, bool isLocalPrint, bool isPrint, bool isLevel);
    void showScanner();
};

// ADDRESS: FIRMWAREEXE 0x0004b484
// SYMBOL: _ZN10MainWindow17doShowSerialErrorE7QStringS0_b
void MainWindow::doShowSerialError(QString msg, QString code, bool force) {
    qDebug() << __FUNCTION__ << "error: " << msg << " m_isError: " << m_isError << " m_isErrorCount:" << m_isErrorCount;
    if (m_isError) {
        return;
    }
    if (code == "E0011" && !force) {
        m_isErrorCount++;
        if (__builtin_expect(m_isErrorCount <= 4, 1)) {
            return;
        }
    }
    m_isError = true;
    m_isErrorCount = 0;
    setErrorCode(code);
    QString text = msg;
    if (ErrorDialog::instErrorDialog == NULL) {
        ErrorDialog::instErrorDialog = new ErrorDialog(Icon_Type_1, QString(text), ErrorDialog::staticMetaObject.tr("Ok", 0));
    } else {
        ErrorDialog::instErrorDialog->setLabelText(Icon_Type_1, text);
    }
    ErrorDialog::instErrorDialog->setVisible(true);
    repaint();
    QCoreApplication::processEvents();
    if (Print::instPrint != NULL) {
        sig_errorCancelPrint();
    }
}

// UNPROMOTED: FIRMWAREEXE 0x0004e6f0
// UNPROMOTED_SYMBOL: _ZN10MainWindow14getUrlTimezoneEv
std::string MainWindow::getUrlTimezone() {
    CURL *curl = curl_easy_init();
    if (!curl) {
#line 1947
        qDebug() << __FUNCTION__ << __LINE__ << "curl_easy_init failed";
        return "";
    }
    std::string resp;
    curl_easy_setopt(curl, CURLOPT_URL, "https://ipinfo.io/timezone");
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 3L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, timezoneWriteCb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &resp);
    CURLcode res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    if (res != CURLE_OK) {
#line 1963
        qDebug() << __FUNCTION__ << __LINE__ << "request ipinfo failed, res:" << res;
        return "";
    }
    while (!resp.empty() && (resp[resp.size() - 1] == '\n' || resp[resp.size() - 1] == '\r' || resp[resp.size() - 1] == ' ')) {
        resp.erase(resp.size() - 1, 1);
    }
    if (resp.empty()) {
        return "";
    }
    for (size_t i = 0; i < resp.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(resp[i]);
        bool ok = (c >= 'A' && c <= 'Z') ||
                  (c >= 'a' && c <= 'z') ||
                  (c >= '0' && c <= '9') ||
                  c == '/' || c == '_' || c == '-';
        if (!ok) {
#line 1980
            qDebug() << __FUNCTION__ << __LINE__ << "invalid timezone:" << QString::fromStdString(resp);
            return "";
        }
    }
#line 1985
    qDebug() << __FUNCTION__ << __LINE__ << "detected timezone:" << QString::fromStdString(resp);
    return resp;
}

// UNPROMOTED: FIRMWAREEXE 0x0004ea40
// UNPROMOTED_SYMBOL: _ZN10MainWindow17setSystemTimezoneERKSs
bool MainWindow::setSystemTimezone(const std::string &tz) {
    if (tz.empty()) {
        return false;
    }
    std::string zonePath = "/usr/share/zoneinfo/" + tz;
    if (!QFile::exists(QString::fromStdString(zonePath))) {
#line 2003
        qDebug() << __FUNCTION__ << __LINE__ << "zoneinfo not exist:" << QString::fromStdString(tz);
        return false;
    }
    std::string cmd = "ln -sf " + zonePath + " /etc/localtime";
    int ret = system(cmd.c_str());
    if (ret != 0) {
#line 2011
        qDebug() << __FUNCTION__ << __LINE__ << "set timezone failed, ret:" << ret;
        return false;
    }
    setenv("TZ", tz.c_str(), 1);
    tzset();
#line 2019
    qDebug() << __FUNCTION__ << __LINE__ << "timezone set success:" << QString::fromStdString(tz);
    return true;
}

// UNPROMOTED: FIRMWAREEXE 0x000541fc
// UNPROMOTED_SYMBOL: _ZN10MainWindow14slot_ThreadM23E7QStringbbb
void MainWindow::slot_ThreadM23(QString fileListPath, bool isLocalPrint, bool isPrint, bool isLevel) {
    qDebug() << __FUNCTION__ << "fileListPath: " << fileListPath;
    qDebug() << __FUNCTION__ << "isLocalPrint: " << isLocalPrint << "isPrint: " << isPrint << " isLevel: " << isLevel;
    QFile file(fileListPath);
    if (!file.exists()) {
        QString msg = MainWindow::staticMetaObject.tr("File does not exist", 0);
        if (ConfirmDialog::instConfirmDialog == NULL) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, msg, MainWindow::staticMetaObject.tr("Ok", 0));
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
        }
        ConfirmDialog::instConfirmDialog->setVisible(true);
        return;
    }
    getConfigFile()->configFile()->updateFileModifyTime(fileListPath.toStdString());
    m_filePath = fileListPath;
    m_isLocalPrint = isLocalPrint;
    m_isPrint = isPrint;
    m_isLevel = isLevel;
    system("echo 3 > /proc/sys/vm/drop_caches");
    if (!isPrint) {
        m_appClient->uploadOssFileList();
    }
    if (getMainMachineStatus() == 14 || getMainMachineStatus() == 0) {
        startPthreadMainUncompress(isPrint);
    }
}

// UNPROMOTED: FIRMWAREEXE 0x00056de8 (928 B) - NEAR_MATCHING (924/928 B at --param large-unit-insns=0 --param inline-unit-growth=2, exact stack frame offset -84 for buf[20]/cmd[64], target calls out-of-line QDebug::QDebug(QtMsgType) & QString::~QString())
// UNPROMOTED_SYMBOL: _ZN10MainWindow11showScannerEv
void MainWindow::showScanner() {
    QString eventPath;
    for (int i = 1; i < 8; ++i) {
        char cmd[64];
        sprintf(cmd, "cat /sys/class/input/event%d/device/name", i);
        FILE *fp = popen(cmd, "r");
        if (!fp) {
            qWarning() << "../source/mainWindow.cpp" << __FUNCTION__ << "popen file error";
            continue;
        }
        char buf[20] = {0};
        while (!feof(fp)) {
            size_t n = fread(buf, 1, 20, fp);
            if (ferror(fp)) {
                std::cout << "fread error: " << strerror(errno) << std::endl;
            }
            buf[n] = '\0';
        }
        pclose(fp);
        qDebug() << "input device name:" << QString(buf).trimmed();
        if (QString(buf).contains("Barcode Reader") || QString(buf).contains("HID")) {
            eventPath = "/dev/input/event" + QString("%1").arg(i);
            Scanner::instScanner = new Scanner(eventPath, 0);
            Scanner::instScanner->show();
            break;
        }
    }
    QTimer::singleShot(10, this, "1firstMainShow()");
}
