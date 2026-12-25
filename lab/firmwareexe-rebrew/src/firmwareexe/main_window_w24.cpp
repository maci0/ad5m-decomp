#include <stdint.h>
#include <stdlib.h>
#include <string>
#include <memory>

#include <QtCore/QCoreApplication>
#include <QtCore/QDir>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>
#include <QtGui/QWidget>

static const char _rodata_anchor_mw_w24[] = "x";
extern "C" const char *_get_rodata_anchor_mw_w24() { return _rodata_anchor_mw_w24; }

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
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(unsigned int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << '"' << t << '"'; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }

enum Icon_Type {
    Icon_Type_2 = 2,
    Icon_Type_4 = 4
};

enum Machine_Status {
    Machine_Status_0 = 0,
    Machine_Status_5 = 5
};

namespace ffsdk {
class Mutex {
public:
    uint8_t pad[0x18];
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
} // namespace ffsdk

class Config {
public:
    std::string getPrinterOsCode();
    bool getLanModeStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    static const QMetaObject staticMetaObject;
    uint8_t pad[0x18 - sizeof(QDialog)];
    ConfirmDialog(Icon_Type type, QString text, QString okText, QWidget *parent = 0);
    void setLabelText(Icon_Type type, QString text);
};

class UncompressDialog : public QDialog {
public:
    static UncompressDialog *instUncompressDialog;
};

class GlobalDomainManager {
public:
    void requestRefreshNow();
};

class AppClient : public QObject {
public:
    bool m_isCnt;                         // +0x08
    uint8_t pad_9[0x2fc - 0x9];
    GlobalDomainManager *m_domainManager; // +0x2fc
    uint32_t m_tid;                       // +0x300
};

class OrcaServer : public QObject {
public:
    uint8_t pad_8[0x234 - 0x8];
    OrcaServer();
    void setLanMode(bool lan);
    void initIPAddress(QString ip);
    void startOrcaServer();
};

class Print : public QDialog {
public:
    static Print *instPrint;
    void connectOrcaServer(bool enable);
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    uint8_t pad_14[0xe4 - 0x14];
    ffsdk::Mutex m_orcaMutex;          // +0xe4
    uint8_t pad_fc[0x140 - 0xfc];
    bool m_lanModePending;             // +0x140
    uint8_t pad_141[0x144 - 0x141];
    AppClient *m_appClient;            // +0x144
    OrcaServer *m_orcaServer;          // +0x148

    QString getMainNetworkIp();
    void setMainMachineStatus(Machine_Status status);
    void emitUncompressFinishedPrint(QString filePath, bool isLocalPrint, bool isLevel, int flag);
    void slotEndUncompress(QString filePath, bool isLocalPrint, bool isPrintNow, bool isLevel);
    QString getLatestVersionNumber(QString &dirPath);
    void doStartOrcaServer();
    void doNotifyWanBind();
    void printerOSAllocRegCodeSuccessful();
};

// ADDRESS: FIRMWAREEXE 0x00045ec4
// SYMBOL: _ZN10MainWindow31printerOSAllocRegCodeSuccessfulEv
void MainWindow::printerOSAllocRegCodeSuccessful() {
    std::string code = getConfigFile()->configFile()->getPrinterOsCode();
    QString text = tr("Please re-register the printer\nwith the registration code:") + "\n" + QString().fromStdString(code);
    if (ConfirmDialog::instConfirmDialog == NULL) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_2, text, ConfirmDialog::staticMetaObject.tr("Ok", 0), NULL);
    } else {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_2, text);
    }
    ConfirmDialog::instConfirmDialog->show();
}

// UNPROMOTED: 0x00048ba4 size 836
// UNPROMOTED_SYMBOL: _ZN10MainWindow22getLatestVersionNumberER7QString
QString MainWindow::getLatestVersionNumber(QString &dirPath) {
    QString latest("1.0.0");
    QDir dir(dirPath);
    if (!dir.exists()) {
        return latest;
    }
    QDir::Filters filters = QDir::Dirs | QDir::NoDotAndDotDot;
    dir.setFilter(filters);
    QStringList list = dir.entryList(QDir::NoFilter, QDir::NoSort);
    int count = list.size();
    for (int i = 0; i < count; ++i) {
        QString name = list.at(i);
        if (name.count(".") == 2) {
            int latestNum = latest.section(".", 0, 0).toInt() * 100
                          + latest.section(".", 1, 1).toInt() * 10
                          + latest.section(".", 2, 2).toInt();
            int fileNum = name.section(".", 0, 0).toInt() * 100
                        + name.section(".", 1, 1).toInt() * 10
                        + name.section(".", 2, 2).toInt();
            if (fileNum > latestNum) {
                latest = name;
            }
        }
    }
    return latest;
}

// UNPROMOTED: 0x0004de84 size 456
// UNPROMOTED_SYMBOL: _ZN10MainWindow15doNotifyWanBindEv
void MainWindow::doNotifyWanBind() {
#line 1740 "../source/mainWindow.cpp"
    qDebug() << __FUNCTION__ << __LINE__;
    m_lanModePending = false;
    bool lanMode = getConfigFile()->configFile()->getLanModeStatus();
    if (lanMode) {
        return;
    }
    m_lanModePending = true;
    if (m_orcaServer != NULL) {
        m_orcaServer->setLanMode(false);
    }
    if (m_appClient != NULL && m_appClient->m_domainManager != NULL) {
        m_appClient->m_domainManager->requestRefreshNow();
    }
    unsigned int tid = m_appClient->m_tid;
    bool isCnt = m_appClient->m_isCnt;
#line 1755 "../source/mainWindow.cpp"
    qDebug() << __FUNCTION__ << __LINE__ << "get tid: " << tid << " isCnt: " << isCnt;
    if (tid == 0 && !isCnt) {
        QTimer::singleShot(2000, this, "1delayNotifyWanBind()");
    }
}

// UNPROMOTED-CTX: 0x0004e2b0 (already matched in main_window_w23.cpp)
void MainWindow::doStartOrcaServer() {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__;
    m_orcaMutex.lock();
    QString ip = getMainNetworkIp();
    if (!ip.isEmpty()) {
        m_orcaServer = new OrcaServer();
        bool lanMode = getConfigFile()->configFile()->getLanModeStatus();
        m_orcaServer->setLanMode(lanMode);
        m_orcaServer->initIPAddress(ip);
        m_orcaServer->startOrcaServer();
        QObject::connect(m_orcaServer,
                         "2sig_cloudDownloadProgressShow(QString,QString,bool)",
                         this,
                         "1orcaStartDownload(QString,QString,bool)");
        QObject::connect(m_orcaServer,
                         "2sig_cloudDownloadProgressClose()",
                         this,
                         "1cloudProgressClose()");
        QObject::connect(m_orcaServer,
                         "2sig_cloudDownloadErrorDialogShow(Icon_Type,QString)",
                         this,
                         "1dialogOneButtonShow(Icon_Type,QString)");
        QObject::connect(m_orcaServer,
                         "2sig_cloudstartprint(QString,bool,bool,bool)",
                         this,
                         "1slot_ThreadM23(QString,bool,bool,bool)");
        QObject::connect(m_orcaServer,
                         "2sig_notifyWanBind()",
                         this,
                         "1doNotifyWanBind()");
        if (Print::instPrint != NULL) {
            Print::instPrint->connectOrcaServer(true);
        }
    }
    m_orcaMutex.unlock();
}

// UNPROMOTED: 0x00054f38 size 876
// UNPROMOTED_SYMBOL: _ZN10MainWindow17slotEndUncompressE7QStringbbb
void MainWindow::slotEndUncompress(QString filePath, bool isLocalPrint, bool isPrintNow, bool isLevel) {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "filePath: " << filePath;
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "isLocalPrint: " << isLocalPrint;
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "isPrintNow: " << isPrintNow;
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "isLevel: " << isLevel;
    if (UncompressDialog::instUncompressDialog) {
        qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "UncompressDialog::instUncompressDialog will close";
        UncompressDialog::instUncompressDialog->setVisible(false);
        UncompressDialog::instUncompressDialog->close();
        UncompressDialog::instUncompressDialog = 0;
        update();
        QCoreApplication::processEvents();
    }
    if (isPrintNow) {
        setMainMachineStatus(Machine_Status_5);
        emitUncompressFinishedPrint(filePath, isLevel, isLocalPrint, -1);
    } else {
        setMainMachineStatus(Machine_Status_0);
    }
}
