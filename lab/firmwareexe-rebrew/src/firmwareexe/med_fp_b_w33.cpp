#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/time.h>
#include <termios.h>
#include <unistd.h>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QFile>
#include <QtCore/QIODevice>
#include <QtCore/QObject>
#include <QtCore/QPoint>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QAbstractButton>
#include <QtGui/QDialog>
#include <QtGui/QImage>
#include <QtGui/QLineEdit>
#include <QtGui/QTabWidget>
#include <QtGui/QTextEdit>
#include <QtGui/QWidget>

static const char _rodata_anchor_med_fp_b_w33[] = "x";
extern "C" const char *_get_rodata_anchor_med_fp_b_w33() { return _rodata_anchor_med_fp_b_w33; }

#include <QtCore/QDebug>

enum APIType {
    API_TYPE_0 = 0,
    API_TYPE_1 = 1,
    API_TYPE_2 = 2,
    API_TYPE_3 = 3
};

class Config {
public:
    void setPrinterLocalName(const std::string &name);
    void setPrinterSerialNumber(const std::string &sn);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class MainWindow {
public:
    bool getHomeCompleted();
};

extern MainWindow *g_mainWindow;

class SerialObject : public QObject {
public:
    static SerialObject *getInstance(const QString &port, int baud);
    QString sendGcodeCmd(QString cmd, bool wait, APIType type, bool b1, bool b2);
    void homeManager(bool x, bool y, bool z);
    int hostHeartCheckTemperature();

    char _pad[0x74 - sizeof(QObject)];
    bool m_isG28;        // +0x74
    bool m_isSaveConfig; // +0x75
};

class MachineInfo : public QDialog {
public:
    void initWidget();
    void receiveLocal(QString text);
};

namespace Ui {
class MoreInfo {
public:
    QTabWidget *tabWidget; // +0x00
    void *_pad04;          // +0x04
    QTextEdit *textEdit;   // +0x08
    char _pad0c[0x1b0 - 0x0c];
    QWidget *envBtn;       // +0x1b0
    QLineEdit *tempEdit;   // +0x1b4
    char _pad1b8[0x208 - 0x1b8];

    void setupUi(QDialog *dlg);
};

class Scanner {
public:
    char _pad00[0x14];
    QAbstractButton *snButton; // +0x14
};
} // namespace Ui

// 16-byte .bss preamble so MoreInfo::instClass lands at section-anchor offset +16
static int _bss_preamble_med_fp_b_w33[4];
class MoreInfo : public QDialog {
public:
    static MoreInfo *instClass;

    explicit MoreInfo(QWidget *parent = 0);
    virtual ~MoreInfo();
    void updateEnvButtonText();
    void updateEnvLockButtonText();
    void on_zOffset_clicked();

    Ui::MoreInfo *ui;       // +0x14
    SerialObject *m_serial; // +0x18
    bool m_b1c;             // +0x1c
    bool m_b1d;             // +0x1d
    bool m_b1e;             // +0x1e
    bool m_b1f;             // +0x1f
    bool m_b20;             // +0x20
    bool m_b21;             // +0x21
    bool m_b22;             // +0x22
    bool m_b23;             // +0x23
    bool m_b24;             // +0x24
    char _pad25[3];
    int m_val28;            // +0x28
};
MoreInfo *MoreInfo::instClass = 0;

class Scanner : public QDialog {
public:
    void on_ok_pressed();

    Ui::Scanner *ui; // +0x14
    int _pad18;      // +0x18
    int m_fd;        // +0x1c
};

class Serial {
public:
    int recvLine(char *buf, int len);

    int _pad00;          // +0x00
    int _pad04;          // +0x04
    int m_fd;            // +0x08
    char _pad0c[0xa0 - 0x0c];
    struct timeval m_tv; // +0xa0
};

// Keep _bss_preamble_med_fp_b_w33 alive
extern "C" int *_get_bss_preamble_med_fp_b_w33() { return _bss_preamble_med_fp_b_w33; }

// UNPROMOTED: FIRMWAREEXE 0x001a10b4
// UNPROMOTED_SYMBOL: _ZN11MachineInfo12receiveLocalE7QString
void MachineInfo::receiveLocal(QString text) {
    qDebug() << "../source/UI/machineInfo.cpp" << __func__ << text;
    getConfigFile()->configFile()->setPrinterLocalName(text.trimmed().toStdString());
    initWidget();
}

// UNPROMOTED: FIRMWAREEXE 0x0003b5e8
// UNPROMOTED_SYMBOL: _Z23bootSerialMainEboardMcuv
int bootSerialMainEboardMcu() {
    int fd = open("/dev/ttyS1", O_RDWR);
    if (fd < 0) {
        printf("Serial: serial (%s) open fail, %s\n", "/dev/ttyS1", strerror(errno));
        return -1;
    }
    printf("Serial: serial fd: %d\n", fd);
    fcntl(fd, F_SETFL, 0);

    struct termios opt;
    if (tcgetattr(fd, &opt) < 0) {
        printf("Serial: tcgetattr error, %s\n", strerror(errno));
        return -1;
    }
    cfmakeraw(&opt);
    opt.c_cc[VTIME] = 1;
    opt.c_cc[VMIN] = 0;
    cfsetispeed(&opt, B115200);
    cfsetospeed(&opt, B115200);
    opt.c_cflag &= ~(CRTSCTS | PARODD | CSTOPB | CSIZE);
    opt.c_cflag |= (CLOCAL | CREAD | CS8);
    opt.c_iflag &= ~(ICRNL | IXON);
    opt.c_oflag &= ~OPOST;
    opt.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    if (tcsetattr(fd, TCSANOW, &opt) < 0) {
        printf("Serial: tcsetattr error, %s\n", strerror(errno));
        return -1;
    }

    char buf[50] = {0};
    bool ready = false;
    for (int i = 0; i < 20; i++) {
        int n = read(fd, buf, 50);
        printf("Serial: serial ready recv: %s , count: %d\n", buf, n);
        if (n != 0) {
            ready = true;
            if (QString(buf).contains("Ready")) {
                break;
            }
        }
    }

    printf("Serial: serial ready end: %d\n", ready);
    char sendChar = 'A';
    if (!ready) {
        close(fd);
        return -1;
    }

    int ackCount = 20;
    while (ackCount > 0) {
        int w = write(fd, &sendChar, 1);
        printf("Serial: serial ACK send: %c , count: %d\n", sendChar, w);
        char recvChar;
        int r = read(fd, &recvChar, 1);
        printf("Serial: serial ACK recv: %d , count: %d\n", recvChar, r);
        if (recvChar == 6) {
            break;
        }
        ackCount--;
    }

    close(fd);
    return 0;
}

// UNPROMOTED: FIRMWAREEXE 0x000930e8
// UNPROMOTED_SYMBOL: _ZN8MoreInfo18on_zOffset_clickedEv
void MoreInfo::on_zOffset_clicked() {
    if (!g_mainWindow->getHomeCompleted()) {
        m_serial->homeManager(true, true, true);
    }
    m_serial->sendGcodeCmd("G1 X0 Y0 F6000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 Z10 F3000", true, API_TYPE_0, false, false);
    QString ret = m_serial->sendGcodeCmd("PROBE_CALIBRATE", true, API_TYPE_0, false, false);
    qDebug() << __func__ << ret;
    ui->textEdit->append(QString::fromAscii("PROBE_CALIBRATE ->") + ret);
    m_serial->sendGcodeCmd("ABORT", true, API_TYPE_0, false, false);
}

// UNPROMOTED: FIRMWAREEXE 0x000a28d8
// UNPROMOTED_SYMBOL: _Z7gxImageRK7QStringiib
QImage gxImage(const QString &fileName, int width, int height, bool keepAspect) {
    QImage img;
    QFile file(fileName);
    file.open(QIODevice::ReadOnly);
    int headerSize = 60;
    char header[headerSize];
    int n = file.read(header, headerSize);
    if (n >= headerSize) {
        int bmpOff = *reinterpret_cast<int *>(header + 16);
        int gcodeOff = *reinterpret_cast<int *>(header + 20);
        int dataOff = *reinterpret_cast<int *>(header + 24);
        if (dataOff != gcodeOff) {
            int len = dataOff - gcodeOff;
            if (len > 0 && len < file.size()) {
                char buf[len];
                file.seek(gcodeOff);
                int n = file.read(buf, len);
                QByteArray ba(buf, n);
                img = QImage::fromData(ba);
                if (keepAspect) {
                    img.scaled(QSize(width, height), Qt::KeepAspectRatio);
                } else {
                    img.scaled(QSize(width, height), Qt::IgnoreAspectRatio);
                }
                file.close();
                sync();
            }
        } else {
            int len = dataOff - bmpOff;
            if (len > 0 && len < file.size()) {
                char buf[len + 1];
                memset(buf, 0, len + 1);
                file.seek(bmpOff);
                int n = file.read(buf, len);
                QByteArray ba(buf, n);
                img = QImage::fromData(ba);
                if (keepAspect) {
                    img.scaled(QSize(width, height), Qt::KeepAspectRatio);
                } else {
                    img.scaled(QSize(width, height), Qt::IgnoreAspectRatio);
                }
                file.close();
                sync();
            }
        }
    } else {
        file.close();
        sync();
    }
    return img;
}

// UNPROMOTED: FIRMWAREEXE 0x000b3844
// UNPROMOTED_SYMBOL: _ZN6Serial8recvLineEPci
int Serial::recvLine(char *buf, int len) {
    if (len <= 1) {
        return -2;
    }
    int total = 0;
    do {
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(m_fd, &fds);
        struct timeval tv = m_tv;
        int ret = select(m_fd + 1, &fds, NULL, NULL, &tv);
        if (ret == 0) {
            return -2;
        } else if (ret == -1) {
            if (errno == EINTR) {
                continue;
            }
            perror("recvLine error");
            return -2;
        } else if (ret == 1) {
            if (FD_ISSET(m_fd, &fds)) {
                int n = read(m_fd, buf + total, 1);
                qDebug() << "buf:" << buf;
                if (n > 0) {
                    total += n;
                    if (buf[total - n] == '\n') {
                        return total;
                    }
                }
            }
        }
    } while (total < len);
    return -2;
}

// ADDRESS: FIRMWAREEXE 0x001867e8
// SYMBOL: _ZN7Scanner13on_ok_pressedEv
void Scanner::on_ok_pressed() {
    qCritical() << "../source/UI/scanner.cpp" << __func__;
    getConfigFile()->configFile()->setPrinterSerialNumber(ui->snButton->text().toStdString());
    sync();
    if (m_fd > 0) {
        ::close(m_fd);
        m_fd = -1;
    }
    accept();
    close();
}

// UNPROMOTED: FIRMWAREEXE 0x000bd3f0
// UNPROMOTED_SYMBOL: _ZN12SerialObject25hostHeartCheckTemperatureEv
int SerialObject::hostHeartCheckTemperature() {
    if (m_isG28) {
        qWarning() << __func__ << " m_isG28 = " << m_isG28;
        return 0;
    }
    if (m_isSaveConfig) {
        qWarning() << __func__ << " m_isSaveConfig = " << m_isSaveConfig;
        return 0;
    }
    sendGcodeCmd("", true, API_TYPE_3, false, false);
    return 0;
}

// UNPROMOTED: FIRMWAREEXE 0x00092e30
// UNPROMOTED_SYMBOL: _ZN8MoreInfoC1EP7QWidget
MoreInfo::MoreInfo(QWidget *parent) : QDialog(parent), ui(new Ui::MoreInfo) {
    qCritical() << "../source/UI/moreInfo.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    m_b1c = true;
    m_b1d = true;
    m_b1e = true;
    m_b1f = false;
    m_b20 = false;
    m_b21 = false;
    m_b22 = false;
    m_b23 = false;
    m_b24 = false;
    m_val28 = 20;
    ui->tempEdit->setText("250");
    ui->envBtn->setVisible(false);
    updateEnvButtonText();
    updateEnvLockButtonText();
    MoreInfo::instClass = this;
    ui->tabWidget->setCurrentIndex(0);
    m_serial = SerialObject::getInstance(QString(""), 202);
    QTimer::singleShot(1000, this, SLOT(slot_temp()));
    connect(m_serial, SIGNAL(bedMeshInfo(QString)), this, SLOT(showInputShaperInfo(QString)));
    connect(this, SIGNAL(sig_pidComplete()), this, SLOT(slot_pidComplete()));
}
