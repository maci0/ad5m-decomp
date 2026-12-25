#include <pthread.h>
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

class MainWindow {
public:
    static MainWindow *instMainWindow;
    QString getMainNetworkIp();
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    char pad[0x18 - sizeof(QDialog)];
    ConfirmDialog(Icon_Type type, QString text, QString okText, QWidget *parent = 0);
    void setLabelText(Icon_Type type, QString text);
};

class GuiderQrencode : public QWidget {
public:
    static GuiderQrencode *instGuiderQrencode;
    char pad[0x18 - sizeof(QWidget)];
    GuiderQrencode(QWidget *parent = 0);
    std::string base64Encode(const unsigned char *bytes_to_encode, unsigned int in_len);
};

class GuiderWifi : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    char pad[0x78 - sizeof(QWidget)];
    bool m_isConnecting;
    void slot_connected();
};

class Utils {
public:
    static int createThread(unsigned long *tid, void *(*func)(void *), void *arg, unsigned int stackSize);
};

// UNPROMOTED: FIRMWAREEXE 0x0023fcf8
// UNPROMOTED_SYMBOL: _ZN14GuiderQrencode12base64EncodeEPKhj
std::string GuiderQrencode::base64Encode(const unsigned char *bytes_to_encode, unsigned int in_len) {
    char *buffer = 0;
    std::string encoded("");

    if (in_len == 0 || bytes_to_encode == 0) {
        qCritical() << "../source/guider/guiderQrencode.cpp" << __FUNCTION__ << "base64 empty";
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

// UNPROMOTED: FIRMWAREEXE 0x00237848
// UNPROMOTED_SYMBOL: _ZN10GuiderWifi14slot_connectedEv
void GuiderWifi::slot_connected() {
    if (!m_isConnecting) {
        return;
    }
    m_isConnecting = false;
    QString ip = MainWindow::instMainWindow->getMainNetworkIp().trimmed();
    QString msg = tr("SSID has been connected") + "\n\n" + tr("IP: ") + ip;
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText((Icon_Type)2, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog((Icon_Type)2, msg, ConfirmDialog::tr("Ok"), 0);
    }
    int ret = ConfirmDialog::instConfirmDialog->exec();
    repaint();
    QCoreApplication::processEvents();
    if (ret == 1) {
        GuiderQrencode::instGuiderQrencode = new GuiderQrencode(0);
        GuiderQrencode::instGuiderQrencode->show();
        close();
    }
}

// ADDRESS: FIRMWAREEXE 0x002174e8
// SYMBOL: _ZN5Utils12createThreadEPmPFPvS1_ES1_j
int Utils::createThread(unsigned long *tid, void *(*func)(void *), void *arg, unsigned int stackSize) {
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    int ret = pthread_attr_setstacksize(&attr, stackSize);
    if (ret != 0) {
        qCritical() << "pthread_attr_setstacksize error : " << ret;
    } else {
        qDebug() << "pthread_attr_setstacksize: " << stackSize;
    }
    return pthread_create(tid, &attr, func, arg);
}
