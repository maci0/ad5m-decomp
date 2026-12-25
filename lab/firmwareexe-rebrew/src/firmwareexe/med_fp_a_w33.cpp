#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QFile>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QPoint>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QLineEdit>
#include <QtGui/QMainWindow>
#include <QtGui/QWidget>

static const char _rodata_anchor_med_fp_a_w33[] = "x";
extern "C" const char *_get_rodata_anchor_med_fp_a_w33() { return _rodata_anchor_med_fp_a_w33; }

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
    inline QDebug &operator<<(const char *t) { stream->ts << QString::fromAscii(t); return maybeSpace(); }
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << '\"' << t << '\"'; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }
inline QDebug qCritical() { return QDebug(QtCriticalMsg); }

enum APIType {
    API_TYPE_0 = 0
};

namespace ffsdk {
class Mutex;
class MutexLocker {
public:
    MutexLocker(Mutex *m);
    ~MutexLocker();
private:
    Mutex *m_mutex;
};

template <typename T>
class Singleton {
public:
    static T *getInstance() {
        if (m_instance == 0) {
            MutexLocker lock(&m_mutex);
            if (m_instance == 0) {
                T *tmp = new T();
                T *old = m_instance;
                m_instance = tmp;
                if (old)
                    delete old;
            }
        }
        return m_instance;
    }
    static T *m_instance;
    static Mutex m_mutex;
};
} // namespace ffsdk

struct FanInfo {
    char pad[2];
    bool isRun; // +0x02
};

class FanRunInfo {
public:
    FanRunInfo();
    ~FanRunInfo();
    FanInfo *getFanInfo();
    char pad[0x24];
};

class SerialObject {
public:
    static SerialObject *getInstance(const QString &port, int baud);
    QString sendGcodeCmd(QString cmd, bool wait, APIType type, bool b1, bool b2);
    void setNozzleHeat(int val);
    void setPlatformHeat(int val);
    bool checkLevelPinStatus();

    char pad[0x7b];
    bool m_levelPinFlag; // +0x7b
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    float getBedRealTemp();
    float getBedTargetTemp();
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    void setPrinterName();
};

class Config {
public:
    void setPrinterName(const std::string &name);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

namespace Ui {
class WaitTempArrive {
public:
    char pad[0x0c];
    QLabel *label; // +0x0c
};

class MoreInfo {
public:
    char pad[0xf4];
    QLabel *bedCountLabel;       // +0xf4
    char pad2[0x104 - 0xf8];
    QLineEdit *bedLimitEdit;     // +0x104
    QLineEdit *bedHeatEdit;      // +0x108
    char pad3[0x120 - 0x10c];
    QLabel *nozzleCountLabel;    // +0x120
    char pad4[0x130 - 0x124];
    QLineEdit *nozzleLimitEdit;  // +0x130
    QLineEdit *nozzleHeatEdit;   // +0x134
};
} // namespace Ui

class Ui_SetFanDialog {
public:
    void setupUi(QDialog *dialog);
    char pad[0x20];
};

class WaitTempArrive : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    void slot_timer();

    Ui::WaitTempArrive *ui; // +0x14
    SerialObject *m_serial; // +0x18
};

class MoreInfo : public QDialog {
public:
    void slot_checkNozzleTemperature();
    void slot_checkBedTemperature();

    Ui::MoreInfo *ui;       // +0x14
    SerialObject *m_serial; // +0x18
};

class MachineInfo : public QDialog {
public:
    void receiveData(QString data);
    void initWidget();
};

class SetFanDialog : public QDialog {
public:
    SetFanDialog(QWidget *parent = 0);
    virtual ~SetFanDialog();

    Ui_SetFanDialog *ui;    // +0x14
    bool m_flag;            // +0x18
    int m_val;              // +0x1c
    SerialObject *m_serial; // +0x20
};

// ADDRESS: FIRMWAREEXE 0x0017f6e8
// SYMBOL: _ZN14WaitTempArrive10slot_timerEv
void WaitTempArrive::slot_timer() {
    int bedTemp = (int)MainWindow::instMainWindow->getBedRealTemp();
    QString text = tr("Please wait for the temperature to 32 \xe2\x84\x83. \n Bed: ") + QString().number(bedTemp);
    ui->label->setText(text);
    if (bedTemp <= 32) {
        accept();
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=0", true, API_TYPE_0, false, false);
        ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo()->isRun = false;
        close();
        return;
    }
    QTimer::singleShot(1000, this, SLOT(slot_timer()));
}

// UNPROMOTED: FIRMWAREEXE 0x00091bdc
// UNPROMOTED_SYMBOL: _ZN8MoreInfo27slot_checkNozzleTemperatureEv
void MoreInfo::slot_checkNozzleTemperature() {
    int realTemp = (int)MainWindow::instMainWindow->getNozzleRightRealTemp();
    int targetTemp = (int)MainWindow::instMainWindow->getNozzleRightTargetTemp();
    if (targetTemp < 1.0) {
        if (realTemp >= targetTemp) {
            m_serial->setNozzleHeat(0);
            sleep(5);
            int count = ui->nozzleCountLabel->text().toInt() + 1;
            qDebug() << "../source/UI/moreInfo.cpp" << __FUNCTION__ << "count: " << count;
            ui->nozzleCountLabel->setText(QString().number(count));
            update();
        }
    } else {
        int limit = ui->nozzleLimitEdit->text().toInt();
        if (realTemp <= limit) {
            m_serial->setNozzleHeat(ui->nozzleHeatEdit->text().toInt());
            sleep(1);
        }
    }
    QTimer::singleShot(1000, this, SLOT(slot_checkNozzleTemperature()));
}

// UNPROMOTED: FIRMWAREEXE 0x00091978
// UNPROMOTED_SYMBOL: _ZN8MoreInfo24slot_checkBedTemperatureEv
void MoreInfo::slot_checkBedTemperature() {
    float realTemp = MainWindow::instMainWindow->getBedRealTemp();
    float targetTemp = MainWindow::instMainWindow->getBedTargetTemp();
    if (targetTemp < 1.0f) {
        if (realTemp >= targetTemp) {
            m_serial->setPlatformHeat(0);
            sleep(5);
            int count = ui->bedCountLabel->text().toInt() + 1;
            qDebug() << "../source/UI/moreInfo.cpp" << __FUNCTION__ << "count: " << count;
            ui->bedCountLabel->setText(QString().number(count));
            update();
        }
    } else {
        int limit = ui->bedLimitEdit->text().toInt();
        if (realTemp <= limit) {
            m_serial->setPlatformHeat(ui->bedHeatEdit->text().toInt());
            sleep(1);
        }
    }
    QTimer::singleShot(1000, this, SLOT(slot_checkBedTemperature()));
}

// ADDRESS: FIRMWAREEXE 0x000a79fc
// SYMBOL: _Z14savePrinterCfgv
int savePrinterCfg() {
    QString src = "/opt/config/printer.base.cfg";
    QString dst = "/opt/config/printer.base.cfg.tmp";
    QFile srcFile(src);
    QFile dstFile(dst);
    if (dstFile.exists()) {
        dstFile.remove();
        sync();
    }
    if (QFile::copy(src, dst)) {
        QStringList lines;
        QString line;
        dstFile.open(QIODevice::ReadOnly);
        while (!dstFile.atEnd()) {
            line = dstFile.readLine();
            line.indexOf("#AutoCalibration");
            lines.append(line);
        }
        sync();
        dstFile.close();
    }
    if (dstFile.exists()) {
        dstFile.remove();
        sync();
    }
    sync();
    return 0;
}

// UNPROMOTED: FIRMWAREEXE 0x000bb9c0
// UNPROMOTED_SYMBOL: _ZN12SerialObject19checkLevelPinStatusEv
bool SerialObject::checkLevelPinStatus() {
    sendGcodeCmd("QUERY_BUTTON button=check_level_pin", true, API_TYPE_0, false, false);
    int retry = 10;
    while (retry--) {
        sendGcodeCmd("SET_PIN PIN=level_h1 VALUE=0", true, API_TYPE_0, false, false);
        usleep(500000);
        sendGcodeCmd("SET_PIN PIN=level_h1 VALUE=1", true, API_TYPE_0, false, false);
        usleep(500000);
        sendGcodeCmd("SET_PIN PIN=level_h1 VALUE=0", true, API_TYPE_0, false, false);
        usleep(500000);
        sendGcodeCmd("SET_PIN PIN=level_h1 VALUE=1", true, API_TYPE_0, false, false);
        usleep(500000);
        sendGcodeCmd("QUERY_BUTTON button=check_level_pin", true, API_TYPE_0, false, false).trimmed();
        if (m_levelPinFlag) {
            sendGcodeCmd("SET_PIN PIN=level_clear VALUE=0", true, API_TYPE_0, false, false);
            sendGcodeCmd("SET_PIN PIN=level_clear VALUE=1", true, API_TYPE_0, false, false);
            m_levelPinFlag = false;
            return true;
        }
        sleep(1);
    }
    return false;
}

// UNPROMOTED: FIRMWAREEXE 0x001a133c
// UNPROMOTED_SYMBOL: _ZN11MachineInfo11receiveDataE7QString
void MachineInfo::receiveData(QString data) {
    qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << data;
    getConfigFile()->configFile()->setPrinterName(data.trimmed().toStdString());
    MainWindow::instMainWindow->setPrinterName();
    initWidget();
}

// UNPROMOTED: FIRMWAREEXE 0x0019a9b0
// UNPROMOTED_SYMBOL: _ZN12SetFanDialogC1EP7QWidget
SetFanDialog::SetFanDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui_SetFanDialog) {
    qCritical() << "../source/dialog/setFanDialog.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    m_flag = false;
    m_val = 0;
    m_serial = SerialObject::getInstance("", 202);
}

// ADDRESS: FIRMWAREEXE 0x0003b370
// SYMBOL: _Z17bootSerialMainMcuv
int bootSerialMainMcu() {
    int fd = open("/dev/ttyS5", O_RDWR);
    if (fd < 0) {
        printf("Serial: serial (%s) open fail, %s\n", "/dev/ttyS5", strerror(errno));
        return -1;
    }
    printf("Serial: serial fd: %d\n", fd);
    fcntl(fd, F_SETFL, 0);

    struct termios opts;
    if (tcgetattr(fd, &opts) < 0) {
        printf("Serial: tcgetattr error, %s\n", strerror(errno));
        return -1;
    }
    cfmakeraw(&opts);
    opts.c_cc[VTIME] = 1;
    opts.c_cc[VMIN] = 0;
    cfsetispeed(&opts, B115200);
    cfsetospeed(&opts, B115200);
    opts.c_cflag &= ~CRTSCTS;
    opts.c_cflag &= ~CSIZE;
    opts.c_cflag |= CS8;
    opts.c_cflag &= ~CSTOPB;
    opts.c_cflag &= ~PARODD;
    opts.c_cflag |= (CLOCAL | CREAD);
    opts.c_iflag &= ~(ICRNL | IXON);
    opts.c_oflag &= ~OPOST;
    opts.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    if (tcsetattr(fd, TCSANOW, &opts) < 0) {
        printf("Serial: tcsetattr error, %s\n", strerror(errno));
        return -1;
    }

    char buf[50] = {0};
    int n = 0;
    bool ready = false;
    for (int i = 0; i < 20; i++) {
        n = read(fd, buf, 50);
        printf("Serial: serial ready recv: %s , count: %d\n", buf, n);
        if (n != 0) {
            QString s(buf);
            if (s.contains("Ready")) {
                ready = true;
                break;
            }
        }
    }
    printf("Serial: serial ready end: %d\n", ready);
    if (!ready) {
        close(fd);
        return -1;
    }

    unsigned char ch;
    for (int i = 0; i < 20; i++) {
        n = write(fd, "A\r\n", 4);
        printf("Serial: serial ACK send: %s , count: %d\n", "A\r\n", n);
        n = read(fd, &ch, 1);
        printf("Serial: serial ACK recv: %d , count: %d\n", ch, n);
        if (ch == 6)
            break;
    }
    close(fd);
    return 0;
}
