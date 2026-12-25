#include <stdint.h>

#include <QtCore/QDir>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTextStream>
#include <QtGui/QMainWindow>

static const char _rodata_anchor_mw_w20[] = "x";
extern "C" const char *_get_rodata_anchor_mw_w20() { return _rodata_anchor_mw_w20; }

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
    inline QDebug &operator<<(const QString &t) { stream->ts << '"' << t << '"'; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }

#include <memory>

namespace ffsdk {
class Mutex {
public:
    uint8_t pad[0x18];
    Mutex();
    ~Mutex();
};

class MutexLocker {
public:
    Mutex *m;
    MutexLocker(Mutex *mutex);
    ~MutexLocker();
};

template <typename T>
class Singleton {
public:
    static T *instance() {
        if (!m_instance.get()) {
            MutexLocker lock(&m_mutex);
            if (!m_instance.get()) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }
    static std::unique_ptr<T> m_instance;
    static Mutex m_mutex;
};
} // namespace ffsdk

class CameraFacade {
public:
    uint8_t pad[0x9c];
    CameraFacade();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~CameraFacade();
    bool getCameraRunning();
    int openCamera();
    void setRtmpStreamStatus(bool status);
};

class CameraRun {
public:
    uint8_t pad[8];
    int detectingCameraDevices();
};

#include <QtCore/QCoreApplication>
#include <QtGui/QDialog>

enum Machine_Status {
    Machine_Status_0 = 0,
    Machine_Status_5 = 5
};

class UncompressDialog : public QDialog {
public:
    static UncompressDialog *instUncompressDialog;
};

class MainWindow : public QMainWindow {
public:
    uint8_t pad14[0x14d - 0x14];
    bool m_cameraOpening;   // +0x14d
    uint8_t pad14e[0x158 - 0x14e];
    bool m_rtmpEnable;      // +0x158
    uint8_t pad159[0x16c - 0x159];
    void *m_rtmpObj;        // +0x16c
    uint8_t pad170[0x200 - 0x170];
    CameraRun m_cameraRun;  // +0x200

    void doSetCameraStatus(bool status);
    void emitOpenCameraError();
    void setMainMachineStatus(Machine_Status status);
    void emitUncompressFinishedPrint(QString filePath, bool isLocalPrint, bool isLevel, int flag);
    int doOpenCameraSync();
    void slotEndUncompress(QString filePath, bool isLocalPrint, bool isPrintNow, bool isLevel);
    QString getLatestVersionNumber(QString &dirPath);
};

// UNPROMOTED: 0x00048ba4 size 836
// UNPROMOTED_SYMBOL: _ZN10MainWindow22getLatestVersionNumberER7QString
QString MainWindow::getLatestVersionNumber(QString &dirPath)
{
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

// ADDRESS: FIRMWAREEXE 0x00051ef4
// SYMBOL: _ZN10MainWindow16doOpenCameraSyncEv
int MainWindow::doOpenCameraSync()
{
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "m_cameraOpening: " << m_cameraOpening;
    int ret = m_cameraRun.detectingCameraDevices();
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << " detectingCameraDevices: " << ret;
    if (ret < 0) {
        doSetCameraStatus(false);
        emitOpenCameraError();
        return 0;
    }
    bool running = ffsdk::Singleton<CameraFacade>::instance()->getCameraRunning();
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "running: " << running;
    if (running) {
        return 0;
    }
    int openRet = ffsdk::Singleton<CameraFacade>::instance()->openCamera();
    if (openRet >= 0 && m_rtmpEnable && m_rtmpObj) {
        ffsdk::Singleton<CameraFacade>::instance()->setRtmpStreamStatus(true);
    }
    return openRet;
}

// UNPROMOTED: 0x00054f38 size 876
// UNPROMOTED_SYMBOL: _ZN10MainWindow17slotEndUncompressE7QStringbbb
void MainWindow::slotEndUncompress(QString filePath, bool isLocalPrint, bool isPrintNow, bool isLevel)
{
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
