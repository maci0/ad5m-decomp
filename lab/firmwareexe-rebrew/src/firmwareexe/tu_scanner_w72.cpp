#include <errno.h>
#include <fcntl.h>
#include <linux/input.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>
#include <iostream>
#include <map>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QIODevice>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

class Config {
public:
    void setPrinterSerialNumber(const std::string &sn);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class Ui_Scanner {
public:
    QWidget *widget;
    QLabel *label;
    QLabel *tip;
    QToolButton *clear;
    QToolButton *ok;
    QToolButton *lineEdit;
    QToolButton *showMACAddress;

    void setupUi(QDialog *Scanner);
    void retranslateUi(QDialog *Scanner) {
        Scanner->setWindowTitle(QString());
        label->setText(QApplication::translate("Scanner", "Serial No", 0, QApplication::UnicodeUTF8));
        tip->setText(QApplication::translate("Scanner", "Successful", 0, QApplication::UnicodeUTF8));
        clear->setText(QApplication::translate("Scanner", "X", 0, QApplication::UnicodeUTF8));
        ok->setText(QApplication::translate("Scanner", "OK", 0, QApplication::UnicodeUTF8));
        lineEdit->setText(QString());
        showMACAddress->setText(QString());
    }
};

namespace Ui {
class Scanner : public Ui_Scanner {};
}

void *inputEventMonitor(void *arg);

class Scanner : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static Scanner *instScanner;

    Ui::Scanner *ui;
    QString m_text;
    int m_fd;
    struct input_event m_event;
    std::map<signed char, char> m_keymap;
    pthread_t m_monitorThread;

    Scanner(QString text, QWidget *parent = 0);
    ~Scanner();
    void sig_showScanStr(QString str);
    int start();
    int stop();
    void init_keymap();
    void on_ok_pressed();
    void on_clear_pressed();
    void on_lineEdit_pressed();
    void emitInputEvent(const QString &scanStr);
    void showScanStr(QString scanStr);
};

Scanner *Scanner::instScanner = 0;

// CONTEXT-ONLY
Scanner::Scanner(QString text, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Scanner)
    , m_text(text)
    , m_fd(-1)
    , m_monitorThread(0)
{
    qCritical() << "../source/UI/scanner.cpp" << __FUNCTION__ << "dev: " << text;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    ui->tip->hide();
    move(0, 0);

    if (access("/etc/MAC", 0) >= 0) {
        QFile macFile("/etc/MAC");
        macFile.open(QIODevice::ReadOnly);
        QString mac(macFile.readLine().trimmed());
        macFile.close();
        ui->showMACAddress->setText("MAC: " + mac);
    } else {
        ui->showMACAddress->setText("No ethernet mac found");
    }

    memset(&m_event, 0, sizeof(m_event));
    connect(this, SIGNAL(sig_showScanStr(QString)), this, SLOT(showScanStr(QString)));
    init_keymap();
    start();
}

// ADDRESS: FIRMWAREEXE 0x00187ba4
// SYMBOL: _ZN7Scanner5startEv
int Scanner::start() {
    qCritical() << "../source/UI/scanner.cpp" << __FUNCTION__;
    if (m_monitorThread != 0) {
        return 1;
    }

    if (access(m_text.toStdString().c_str(), R_OK) != 0) {
        qWarning() << "device " << m_text.toStdString().c_str() << " not exist";
        return -errno;
    }

    m_fd = ::open(m_text.toStdString().c_str(), O_RDWR, 0);
    if (m_fd < 0) {
        qWarning() << "open device failed: " << strerror(errno);
        return -errno;
    }

    unsigned char evbit[4];
    ioctl(m_fd, EVIOCGBIT(0, sizeof(evbit)), evbit);
    if (!(evbit[0] & (1 << EV_KEY))) {
        qWarning() << "open device failed: " << strerror(errno);
        ::close(m_fd);
        return -EINVAL;
    }

    for (int i = 0; i < 15; ++i) {
        m_event.time.tv_sec = time(NULL);
        m_event.time.tv_usec = 0;
        m_event.type = EV_LED;
        m_event.code = i;
        m_event.value = 0;
        if (write(m_fd, &m_event, sizeof(m_event)) < 0) {
            qWarning() << "set device failed: " << strerror(errno);
            ::close(m_fd);
            return -errno;
        }
    }

    if (pthread_create(&m_monitorThread, NULL, inputEventMonitor, this) != 0) {
        qWarning("start input event monitor thread failed: %s\n", strerror(errno));
        return 0;
    }

    pthread_detach(m_monitorThread);
    qDebug("start input event monitor thread successfully\n");
    return 1;
}

// CONTEXT-ONLY
void Scanner::init_keymap() {
    qCritical() << "../source/UI/scanner.cpp" << __FUNCTION__;
    m_keymap[2] = '1';
    m_keymap[3] = '2';
    m_keymap[4] = '3';
    m_keymap[5] = '4';
    m_keymap[6] = '5';
    m_keymap[7] = '6';
    m_keymap[8] = '7';
    m_keymap[9] = '8';
    m_keymap[10] = '9';
    m_keymap[11] = '0';
    m_keymap[16] = 'Q';
    m_keymap[17] = 'W';
    m_keymap[18] = 'E';
    m_keymap[19] = 'R';
    m_keymap[20] = 'T';
    m_keymap[21] = 'Y';
    m_keymap[22] = 'U';
    m_keymap[23] = 'I';
    m_keymap[24] = 'O';
    m_keymap[25] = 'P';
    m_keymap[30] = 'A';
    m_keymap[31] = 'S';
    m_keymap[32] = 'D';
    m_keymap[33] = 'F';
    m_keymap[34] = 'G';
    m_keymap[35] = 'H';
    m_keymap[36] = 'J';
    m_keymap[37] = 'K';
    m_keymap[38] = 'L';
    m_keymap[44] = 'Z';
    m_keymap[45] = 'X';
    m_keymap[46] = 'C';
    m_keymap[47] = 'V';
    m_keymap[48] = 'B';
    m_keymap[49] = 'N';
    m_keymap[50] = 'M';
}

// CONTEXT-ONLY
void Scanner::on_ok_pressed() {
    qCritical() << "../source/UI/scanner.cpp" << __FUNCTION__;
    Config *cfg = getConfigFile()->configFile();
    cfg->setPrinterSerialNumber(ui->lineEdit->text().toAscii().constData());
    sync();
    if (m_fd > 0) {
        ::close(m_fd);
        m_fd = -1;
    }
    accept();
    close();
}

// CONTEXT-ONLY
void Scanner::showScanStr(QString scanStr) {
    qCritical() << "../source/UI/scanner.cpp" << __FUNCTION__ << "scanStr=" << scanStr;
    if (scanStr == "") {
        return;
    }
    ui->lineEdit->setText("");
    ui->lineEdit->setText(scanStr);
}

// CONTEXT-ONLY
void Scanner::emitInputEvent(const QString &scanStr) {
    qCritical() << "../source/UI/scanner.cpp" << __FUNCTION__ << "scanStr=" << scanStr;
    sig_showScanStr(scanStr);
}

// CONTEXT-ONLY
Scanner::~Scanner() {
    qCritical() << "../source/UI/scanner.cpp" << __FUNCTION__;
    stop();
    instScanner = NULL;
    delete ui;
}

// CONTEXT-ONLY
void Scanner::on_lineEdit_pressed() { on_clear_pressed(); }

// CONTEXT-ONLY
void Scanner::on_clear_pressed() {
    qCritical() << "../source/UI/scanner.cpp" << __FUNCTION__;
    ui->lineEdit->setText("");
}

// CONTEXT-ONLY
int Scanner::stop() {
    qCritical() << "../source/UI/scanner.cpp" << __FUNCTION__;
    if (m_monitorThread != 0) {
        pthread_cancel(m_monitorThread);
        pthread_join(m_monitorThread, NULL);
        m_monitorThread = 0;
        if (m_fd > 0) {
            ::close(m_fd);
            m_fd = -1;
        }
    }
    return 0;
}
