// Wave 38 ui-1100-a-w38
// Targets (5 unmatched functions, 1,116–1,300 B):
//   0x0010fbc0 (1,116 B) _ZN10NetworkHot11getSSIDNameEv
//   0x0011001c (1,116 B) _ZN10NetworkHot11getPasswordEv
//   0x00188634 (1,228 B) _ZN7ScannerC1E7QStringP7QWidget
//   0x0019971c (1,236 B) _ZN7License12showLicensesEv
//   0x001a1e6c (1,300 B) _Z21pthreadUploadLogfilesPv

#include <QtCore/QByteArray>
#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QPoint>
#include <QtCore/QProcess>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QPlainTextEdit>
#include <QtGui/QScrollBar>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <map>
#include <string>

#include "classes/License.h"
#include "classes/MachineInfo.h"
#include "classes/NetworkHot.h"
#include "classes/Scanner.h"

// Stock networkHot.cpp places getSSIDName/getPassword __FUNCTION__ strings at
// non-zero .rodata offsets (0x3af394 / 0x3af3a0), so GCC emits `ldr r1, [pc]`
// instead of `movw/movt .LANCHOR0` for both twins.
static const char _w38_rodata_pad[4] = {1, 2, 3, 4};
const void *_use_w38_rodata_pad() { return _w38_rodata_pad; }

namespace Ui {
class Scanner {
public:
    QWidget *widget;
    QLabel *label;
    QLabel *tip;
    QToolButton *clear;
    QToolButton *ok;
    QToolButton *lineEdit;
    QToolButton *showMACAddress;

    void setupUi(QDialog *parent);
};
} // namespace Ui

class Config {
public:
    std::string getPrinterSerialNumber();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class AppClient {
public:
    bool logFileUpload(QString path);
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    char pad_00[0x144];
    AppClient *m_appClient; // +0x144
};

// ADDRESS: FIRMWAREEXE 0x0010fbc0
// SYMBOL: _ZN10NetworkHot11getSSIDNameEv
QString NetworkHot::getSSIDName()
{
    QProcess p;
    QStringList args;
    args << "-c";
    args << "cat /etc/rtl_hostapd_2G.conf | grep ssid= | head -1";
    p.start("/bin/sh", args);
    p.waitForFinished();
    QByteArray out = p.readAllStandardOutput();
    QString str(out.trimmed());
    QString ssid = str.section('=', 1, 1).trimmed();
    qDebug() << "../source/UI/networkHot.cpp" << __FUNCTION__ << "ssid=" << ssid;
    return ssid;
}

// ADDRESS: FIRMWAREEXE 0x0011001c
// SYMBOL: _ZN10NetworkHot11getPasswordEv
QString NetworkHot::getPassword()
{
    QProcess p;
    QStringList args;
    args << "-c";
    args << "cat /etc/rtl_hostapd_2G.conf | grep wpa_passphrase= | head -1";
    p.start("/bin/sh", args);
    p.waitForFinished();
    QByteArray out = p.readAllStandardOutput();
    QString str(out.trimmed());
    QString password = str.section('=', 1, 1).trimmed();
    qDebug() << "../source/UI/networkHot.cpp" << __FUNCTION__ << "psword=" << password;
    return password;
}

// ADDRESS: FIRMWAREEXE 0x00188634
// SYMBOL: _ZN7ScannerC1E7QStringP7QWidget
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

// ADDRESS: FIRMWAREEXE 0x0019971c
// SYMBOL: _ZN7License12showLicensesEv
void License::showLicenses()
{
    qCritical() << "../source/dialog/license.cpp" << __FUNCTION__ << 74;
    m_canClose = false;
    int lineCount = 0;
    while (!m_file.atEnd()) {
        lineCount++;
        ui->plainTextEdit->appendPlainText(QString(m_file.readLine().trimmed()));
        QCoreApplication::processEvents();
        if (lineCount > 20 && m_flag) {
            m_flag = false;
            ui->plainTextEdit->verticalScrollBar()->setSliderPosition(0);
        }
        if (m_closed) {
            break;
        }
    }
    m_canClose = true;
    if (m_closed) {
        m_file.close();
        close();
    }
    qCritical() << "../source/dialog/license.cpp" << __FUNCTION__ << 96 << "the file end";
}

// UNPROMOTED: FIRMWAREEXE 0x001a1e6c
// UNPROMOTED_SYMBOL: _Z21pthreadUploadLogfilesPv
void *pthreadUploadLogfiles(void *arg)
{
    MachineInfo *info = static_cast<MachineInfo *>(arg);
    info->pingCheckNetwork(std::string("ping -c 5 8.8.8.8"));

    QString dmesgCmd("dmesg > /data/logFiles/dmesg.copyLog.log");
    system(dmesgCmd.toStdString().c_str());
    sync();

    QString sn;
    sn = QString::fromStdString(getConfigFile()->configFile()->getPrinterSerialNumber()).trimmed();
    QString model("Adventurer5MPro");
    QString zipPath = "/data/" + model + "-" + sn + "-log.zip";
    info->deleteLogFile(zipPath);

    QString zipCmd = "zip -r -P'FFP0286&*%root' /data/" + model + "-" + sn + "-log.zip /data/logFiles/*";
    int ret = system(zipCmd.toStdString().c_str());
    sync();
    sleep(1);

    if (MainWindow::instMainWindow->m_appClient != 0
        && MainWindow::instMainWindow->m_appClient->logFileUpload(zipPath)
        && ret != -1) {
        info->sig_uploadSuccessful();
    } else {
        info->sig_uploadFailed();
    }

    info->deleteLogFile(zipPath);
    return 0;
}
