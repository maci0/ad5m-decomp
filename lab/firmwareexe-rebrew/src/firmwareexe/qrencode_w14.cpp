#include <stdint.h>
#include <string>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

extern "C" {
struct bio_st;
typedef struct bio_st BIO;
struct bio_method_st;
typedef struct bio_method_st BIO_METHOD;
BIO_METHOD *BIO_f_base64(void);
BIO_METHOD *BIO_s_mem(void);
BIO *BIO_new(BIO_METHOD *type);
void BIO_set_flags(BIO *b, int flags);
BIO *BIO_push(BIO *b, BIO *append);
int BIO_write(BIO *b, const void *data, int len);
long BIO_ctrl(BIO *bp, int cmd, long larg, void *parg);
void BIO_free_all(BIO *a);
}

#define BIO_FLAGS_BASE64_NO_NL 0x100
#define BIO_CTRL_INFO          3
#define BIO_CTRL_FLUSH         11

enum Icon_Type {};

class GlobalDomainManager {
public:
    void setKeepAlive(bool keepAlive);
    void requestRefreshNow();
};

class CloudManager {
public:
    char pad[0x2fc];
    GlobalDomainManager *m_domainManager;
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    char pad[0x144];
    CloudManager *m_cloudManager;
    void mainAppCloseFromQrencode();
};

class Print {
public:
    static Print *instPrint;
};

class AutoCloseDialog : public QDialog {
public:
    static AutoCloseDialog *instAutoCloseDialog;
    char pad[0x1c - sizeof(QDialog)];
    AutoCloseDialog(QString text, int timeout, QWidget *parent = 0);
};

class SelectDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static SelectDialog *instSelectDialog;
    char pad[0x18 - sizeof(QDialog)];
    SelectDialog(Icon_Type type, QString text, QString okText, QString cancelText, QWidget *parent = 0);
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    char pad[0x28 - sizeof(QDialog)];
    WaitMovieDialog(QString text, QWidget *parent = 0);
};

template <typename T>
class WeakPtrLike {
public:
    T *ptr;
    void operator=(T *p);
};

// Minimal QrencodeApp layout matching target offsets:
// +0x1c (28): QPointer<GlobalDomainManager> m_domainManager
class QrencodeApp : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    char pad[0x1c - sizeof(QWidget)];
    void *m_domainManager; // QPointer<GlobalDomainManager>

    void setDomainKeepAlive(bool keepAlive);
    void on_out_clicked();
    std::string base64Encode(const unsigned char *bytes_to_encode, unsigned int in_len);
};

// UNPROMOTED: FIRMWAREEXE 0x001aac98
// UNPROMOTED_SYMBOL: _ZN11QrencodeApp18setDomainKeepAliveEb
void QrencodeApp::setDomainKeepAlive(bool keepAlive) {
    if (keepAlive) {
        if (!MainWindow::instMainWindow || !MainWindow::instMainWindow->m_cloudManager) {
            return;
        }
        GlobalDomainManager *dm = MainWindow::instMainWindow->m_cloudManager->m_domainManager;
        if (!dm) {
            return;
        }
        if (dm != static_cast<GlobalDomainManager *>(m_domainManager)) {
            reinterpret_cast<WeakPtrLike<GlobalDomainManager> *>(&m_domainManager)->operator=(dm);
        }
        dm->setKeepAlive(true);
        dm->requestRefreshNow();
    } else if (m_domainManager) {
        static_cast<GlobalDomainManager *>(m_domainManager)->setKeepAlive(false);
        if (m_domainManager) {
            reinterpret_cast<WeakPtrLike<GlobalDomainManager> *>(&m_domainManager)->operator=(0);
        }
    } else {
        return;
    }
    qDebug() << __FUNCTION__ << 131 << "domain keepAlive=" << (keepAlive ? "true" : "false");
}

// ADDRESS: FIRMWAREEXE 0x001aa5bc
// SYMBOL: _ZN11QrencodeApp14on_out_clickedEv
void QrencodeApp::on_out_clicked() {
    if (Print::instPrint != 0) {
        QString msg = staticMetaObject.tr("Printing now.\nPlease try again later.", 0);
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    SelectDialog::instSelectDialog = new SelectDialog(
        (Icon_Type)1,
        staticMetaObject.tr("Are you sure you want to unbind\nthe device from this account ?", 0),
        SelectDialog::staticMetaObject.tr("Yes", 0),
        SelectDialog::staticMetaObject.tr("No", 0),
        0);
    if (SelectDialog::instSelectDialog->exec() == 1) {
        if (WaitMovieDialog::instWaitMovieDialog == 0) {
            WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(
                staticMetaObject.tr("Please wait...", 0),
                0);
            WaitMovieDialog::instWaitMovieDialog->show();
            repaint();
            QCoreApplication::processEvents();
        }
        MainWindow::instMainWindow->mainAppCloseFromQrencode();
    }
}

// UNPROMOTED: FIRMWAREEXE 0x001ab0ac
// UNPROMOTED_SYMBOL: _ZN11QrencodeApp12base64EncodeEPKhj
std::string QrencodeApp::base64Encode(const unsigned char *bytes_to_encode, unsigned int in_len) {
    char *buffer = 0;
    std::string encoded("");

    if (in_len == 0 || bytes_to_encode == 0) {
        qCritical() << "../source/UI/qrencodeApp.cpp" << __FUNCTION__ << "base64 empty";
        return encoded;
    }

    BIO *bio = BIO_new(BIO_f_base64());
    BIO_set_flags(bio, BIO_FLAGS_BASE64_NO_NL);
    BIO *bmem = BIO_new(BIO_s_mem());
    bio = BIO_push(bio, bmem);

    BIO_write(bio, bytes_to_encode, in_len);
    BIO_ctrl(bio, BIO_CTRL_FLUSH, 0, 0);

    int encoded_len = BIO_ctrl(bio, BIO_CTRL_INFO, 0, &buffer);
    if (encoded_len > 0) {
        buffer[encoded_len] = '\0';
        encoded = buffer;
    } else {
        encoded = "";
    }

    BIO_free_all(bio);
    return encoded;
}
