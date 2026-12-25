#include <stdint.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string>

#include <QtCore/QCoreApplication>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>
#include <QtGui/QWidget>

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
    inline QDebug &operator<<(const QString &t) { stream->ts << '"' << t << '"'; return maybeSpace(); }
    inline QDebug &operator<<(char t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(unsigned int t) { stream->ts << t; return maybeSpace(); }
};

class QDebugRef {
public:
    QDebugRef &operator<<(const char *t);
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }
inline QDebug qWarning() { return QDebug(QtWarningMsg); }
inline QDebug qCritical() { return QDebug(QtCriticalMsg); }

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2,
    Icon_Type_3 = 3,
    Icon_Type_4 = 4
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    void *ui; // +0x14 (sizeof(ConfirmDialog) = 0x18)
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    uint8_t pad[0x28 - sizeof(QDialog)];
    WaitMovieDialog(QString msg, QWidget *parent = 0);
    void setLabelText(QString msg);
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    uint8_t pad_14[0x1e4 - 0x14];
    bool m_wifi_disconnect; // +0x1e4

    void checkWifiDisconnect();
    void doShowOpenCameraError();
    void dialogOneButtonShow(Icon_Type icon, QString msg);
    void showDynamicWaitingDialog(QString tip);
};

// UNPROMOTED: candidate FIRMWAREEXE 0x0004ba48
void MainWindow::checkWifiDisconnect() {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "m_wifi_disconnect: " << (m_wifi_disconnect ? "true" : "false");
}

// ADDRESS: FIRMWAREEXE 0x0005219c
// SYMBOL: _ZN10MainWindow21doShowOpenCameraErrorEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=32
void MainWindow::doShowOpenCameraError() {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__;
    if (ConfirmDialog::instConfirmDialog != NULL) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, tr("Open camera error."));
        ConfirmDialog::instConfirmDialog->show();
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("Open camera error."), ConfirmDialog::tr("Ok"), NULL);
        ConfirmDialog::instConfirmDialog->show();
    }
    repaint();
    QCoreApplication::processEvents();
}

// ADDRESS: FIRMWAREEXE 0x00053dd4
// SYMBOL: _ZN10MainWindow19dialogOneButtonShowE9Icon_Type7QString
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=32
void MainWindow::dialogOneButtonShow(Icon_Type icon, QString msg) {
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__;
    if (ConfirmDialog::instConfirmDialog != NULL) {
        ConfirmDialog::instConfirmDialog->setLabelText(icon, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(icon, QString(msg), ConfirmDialog::tr("Ok"), NULL);
    }
    ConfirmDialog::instConfirmDialog->show();
}

// UNPROMOTED: candidate FIRMWAREEXE 0x00052710
void MainWindow::showDynamicWaitingDialog(QString tip) {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__;
    if (WaitMovieDialog::instWaitMovieDialog != NULL) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(tip);
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tip, NULL);
        WaitMovieDialog::instWaitMovieDialog->show();
    }
}
