#include <pthread.h>
#include <stdint.h>
#include <unistd.h>
#include <memory>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QMovie>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

extern QString ICON_PATH;

enum APIType {
    API_TYPE_0 = 0
};

enum Icon_Type {
    Icon_Type_1 = 1
};

enum Enum_Print_State {
    PRINT_STATE_0 = 0
};

namespace ffsdk {
class Mutex {
public:
    Mutex();
    ~Mutex();
    uint8_t pad00[0x18];
};

class MutexLocker {
public:
    explicit MutexLocker(Mutex *m);
    ~MutexLocker();
    Mutex *m_mutex;
};
} // namespace ffsdk

struct FanInfo {
    uint8_t pad00[3];
    bool isFanOpen;                 // +0x03
    bool isLedOpen;                 // +0x04
    bool isTvocFanOpen;             // +0x05
};

class FanRunInfo {
public:
    static ffsdk::Mutex m_mutex;
    static std::unique_ptr<FanRunInfo> m_instance;
    uint8_t pad00[0x24];
    FanRunInfo();
    ~FanRunInfo();
    static FanRunInfo *getInstance() {
        if (!m_instance) {
            ffsdk::MutexLocker locker(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new FanRunInfo());
            }
        }
        return m_instance.get();
    }
    FanInfo &getFanInfo();
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    uint8_t pad14[0x18 - 0x14];
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    float getTvocValue();
};

class SerialObject {
public:
    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_TYPE_0, bool b2 = false, bool b3 = false);
};

class ProgressDialog : public QDialog {
public:
    static ProgressDialog *instProgressDialog;
};

struct PrintSetInfo {
    std::string s00;                // +0x00
    uint8_t pad04[0x14 - 0x04];
    int f14;                        // +0x14
    uint8_t pad18[0x30 - 0x18];
    std::string s30;                // +0x30
    std::string s34;                // +0x34
};

QString ParseXYZEFField(QString str, QString key);
void *autoCalibrationThread(void *arg);
void *startPrintThread(void *arg);

namespace Ui {
class Print {
public:
    uint8_t pad00[0xb0];
    QPushButton *btn_pause;         // +0xb0
    QPushButton *btn_stop;          // +0xb4
    uint8_t padb8[0xc4 - 0xb8];
    QLabel *label_state;            // +0xc4
    uint8_t padc8[0xf0 - 0xc8];
    QWidget *w_f0;                  // +0xf0
    QWidget *w_f4;                  // +0xf4
    uint8_t padf8[0x108 - 0xf8];
    QWidget *w108;                  // +0x108
    uint8_t pad10c[0x114 - 0x10c];
    QPushButton *btn_led;           // +0x114
    uint8_t pad118[0x11c - 0x118];
    QLabel *label_tvoc;             // +0x11c
    uint8_t pad120[0x128 - 0x120];
    QWidget *w128;                  // +0x128
    uint8_t pad12c[0x148 - 0x12c];
    QPushButton *btn_detail;        // +0x148
    uint8_t pad14c[0x150 - 0x14c];
    QLabel *l150;                   // +0x150
    uint8_t pad154[0x158 - 0x154];
    QWidget *w158;                  // +0x158
    uint8_t pad15c[0x16c - 0x15c];
    QWidget *w16c;                  // +0x16c
    QWidget *w170;                  // +0x170
    uint8_t pad174[0x178 - 0x174];
    QLabel *l178;                   // +0x178
    QWidget *w17c;                  // +0x17c
    QLabel *label_speed;            // +0x180
    uint8_t pad184[0x190 - 0x184];
    QWidget *w190;                  // +0x190
    QWidget *w194;                  // +0x194
    uint8_t pad198[0x19c - 0x198];
    QLabel *l19c;                   // +0x19c
    QWidget *w1a0;                  // +0x1a0
    QWidget *w1a4;                  // +0x1a4
    QWidget *w1a8;                  // +0x1a8
    QLabel *l1ac;                   // +0x1ac
};
} // namespace Ui

class Print : public QDialog {
    Q_OBJECT
public:
    uint8_t pad14[0x18 - 0x14];
    bool m_bedMeshDone;             // +0x18
    bool m_bedMeshFlag;             // +0x19
    uint8_t pad1a[0x1c - 0x1a];
    float m_bedZ;                   // +0x1c
    uint8_t pad20[0x2c - 0x20];
    Ui::Print *ui;                  // +0x2c
    bool m_isCancel;                // +0x30
    uint8_t pad31[0x60 - 0x31];
    SerialObject *m_serial;         // +0x60
    uint8_t pad64[0x9a - 0x64];
    bool m_isRecovery;              // +0x9a
    bool m_isLevelPrintRecovery;    // +0x9b
    uint8_t pad9c[0xa0 - 0x9c];
    int m_step;                     // +0xa0
    uint8_t pada4[0xb0 - 0xa4];
    QMovie *m_tvocMovie;            // +0xb0
    bool m_tvocGreenFlag;           // +0xb4
    bool m_tvocOrangeFlag;          // +0xb5
    uint8_t padb6[0x110 - 0xb6];
    int m_printState;               // +0x110
    int m_speedMode;                // +0x114
    uint8_t pad118[0x180 - 0x118];
    float m_bedMesh[25][3];         // +0x180 .. +0x2ac
    uint8_t pad2ac[0x3cc - 0x2ac];
    int m_bedRow;                   // +0x3cc
    int m_bedCol;                   // +0x3d0
    uint8_t pad3d4[0x3d8 - 0x3d4];
    float m_fan3d8;                 // +0x3d8
    float m_fan3dc;                 // +0x3dc
    bool m_fan3e0;                  // +0x3e0
    bool m_fan3e1;                  // +0x3e1
    uint8_t pad3e2[0x3e4 - 0x3e2];
    float m_fan3e4;                 // +0x3e4
    bool m_fan3e8;                  // +0x3e8
    bool m_fan3e9;                  // +0x3e9

    void checkTvocFan();
    std::string trim(const std::string &str);
    std::string removeCommentPrefix(const std::string &line);
    void showDetailWidget(bool show);
    void showPrintState(Enum_Print_State state);
    void doCancelPrint();
    void on_resume_clicked();
    void on_pause_clicked();
    void homePrintResume();
    void doAppPrintAction(std::string action);
    void getPrintSetInfo(PrintSetInfo &info);
    void setPrintSetInfo(PrintSetInfo &info);
    void homePrintRealSpeed(int speed);
    void getBedMeshMapValue();
    void endM114(QString res);
    void setM114(QString res);
    void resetZcheck(bool b1, bool b2, bool b3);
    void startAutoCalibrationThread();
    void preStartPrint();
    void showBedMeshInfo(QString bedInfo);
};

// UNPROMOTED: FIRMWAREEXE 0x0012f140
// UNPROMOTED_SYMBOL: _ZN5Print12checkTvocFanEv
void Print::checkTvocFan()
{
    int tvoc = (int)MainWindow::instMainWindow->getTvocValue();
    if (!FanRunInfo::getInstance()->getFanInfo().isTvocFanOpen) {
        m_tvocOrangeFlag = true;
        m_tvocGreenFlag = true;
        m_tvocMovie->stop();
        if (tvoc >= 30) {
            ui->label_tvoc->setStyleSheet("background-image: url(:/res/icon/home/tvoc_orange.png);background-color: #343434;border:none;border-bottom-left-radius:15px;border-bottom-right-radius:15px;border-top-left-radius:0px;border-top-right-radius:0px;");
        } else {
            ui->label_tvoc->setStyleSheet("background-image: url(:/res/icon/home/tvoc_green.png);background-color: #343434;border:none;border-bottom-left-radius:15px;border-bottom-right-radius:15px;border-top-left-radius:0px;border-top-right-radius:0px;");
        }
        return;
    }
    if (tvoc < 30) {
        if (!m_tvocGreenFlag) {
            return;
        }
        m_tvocMovie->stop();
        m_tvocMovie->setFileName(":/res/icon/home/tvoc_green.gif");
        if (m_tvocMovie->state() != QMovie::NotRunning) {
            return;
        }
        ui->label_tvoc->setMovie(m_tvocMovie);
        m_tvocMovie->start();
        ui->label_tvoc->setVisible(true);
        m_tvocGreenFlag = false;
        m_tvocOrangeFlag = true;
    } else {
        if (!m_tvocOrangeFlag) {
            return;
        }
        m_tvocMovie->stop();
        m_tvocMovie->setFileName(":/res/icon/home/tvoc_orange.gif");
        if (m_tvocMovie->state() != QMovie::NotRunning) {
            return;
        }
        ui->label_tvoc->setMovie(m_tvocMovie);
        m_tvocMovie->start();
        ui->label_tvoc->setVisible(true);
        m_tvocOrangeFlag = false;
        m_tvocGreenFlag = true;
    }
}

// UNPROMOTED: FIRMWAREEXE 0x00131a08
// UNPROMOTED_SYMBOL: _ZN5Print19removeCommentPrefixERKSs
std::string Print::removeCommentPrefix(const std::string &line)
{
    std::string result = line;
    if (result.substr(0, 4) == "#*# ") {
        result = result.substr(4);
    } else if (result.substr(0, 3) == "#*#") {
        result = result.substr(3);
    }
    return trim(result);
}

// ADDRESS: FIRMWAREEXE 0x0012f7fc
// SYMBOL: _ZN5Print16showDetailWidgetEb
void Print::showDetailWidget(bool show)
{
    if (show) {
        ui->w170->setVisible(true);
        ui->w17c->setVisible(true);
        ui->w16c->setVisible(true);
        ui->w158->setVisible(true);
        ui->w194->setVisible(true);
        ui->w190->setVisible(true);
        ui->l150->setAlignment(Qt::AlignCenter);
        ui->l178->setAlignment(Qt::AlignCenter);
        ui->l19c->setAlignment(Qt::AlignCenter);
        ui->btn_detail->setIcon(QIcon(ICON_PATH + "home/detail_ok.png"));
        ui->w1a4->setVisible(true);
        ui->w1a8->setVisible(true);
        ui->w1a0->setVisible(true);
        ui->l1ac->setVisible(true);
        ui->l1ac->setAlignment(Qt::AlignCenter);
        update();
    } else {
        ui->w170->setVisible(false);
        ui->w17c->setVisible(false);
        ui->w16c->setVisible(false);
        ui->w158->setVisible(false);
        ui->w1a4->setVisible(false);
        ui->w1a8->setVisible(false);
        ui->w194->setVisible(false);
        ui->w190->setVisible(false);
        ui->l150->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        ui->l178->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        ui->l1ac->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        ui->l19c->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        ui->btn_detail->setIcon(QIcon(ICON_PATH + "home/detail.png"));
        update();
    }
}

// UNPROMOTED: FIRMWAREEXE 0x001389f8
// UNPROMOTED_SYMBOL: _ZN5Print15homePrintResumeEv
void Print::homePrintResume()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    if (m_printState == 6 || m_isCancel) {
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << " has been cancel";
        return;
    }
    ui->label_state->setText(tr("- Pre-Heating -"));
}

// UNPROMOTED: FIRMWAREEXE 0x00142f6c
// UNPROMOTED_SYMBOL: _ZN5Print16doAppPrintActionESs
void Print::doAppPrintAction(std::string action)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "action: " << QString::fromStdString(action);
    showPrintState((Enum_Print_State)m_printState);
    if (m_isCancel) {
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "has cancel ignore command ";
        return;
    }
    if (action == "cancel") {
        if (m_printState != 6 && m_printState != 7) {
            m_isCancel = true;
            doCancelPrint();
        }
    } else if (action == "continue") {
        if (m_printState == 4) {
            on_resume_clicked();
        }
    } else if (action == "pause") {
        if (m_printState != 6 && m_printState != 7 && m_printState != 3 && m_printState != 4) {
            on_pause_clicked();
        }
    }
}

// UNPROMOTED: FIRMWAREEXE 0x001307fc
// UNPROMOTED_SYMBOL: _ZN5Print18homePrintRealSpeedEi
void Print::homePrintRealSpeed(int speed)
{
    PrintSetInfo info;
    getPrintSetInfo(info);
    if (m_speedMode == 2) {
        QString str;
        int val = speed / 60;
        ui->label_speed->setText(str = QString::number(val) + "mm/s");
        info.f14 = val;
    } else {
        info.f14 = 0;
        ui->label_speed->setText("0mm/s");
    }
    setPrintSetInfo(info);
    update();
}

// UNPROMOTED: FIRMWAREEXE 0x001340c0
// UNPROMOTED_SYMBOL: _ZN5Print11resetZcheckEbbb
void Print::resetZcheck(bool b1, bool b2, bool b3)
{
    if (!b1) {
        if (ProgressDialog::instProgressDialog != 0) {
            ProgressDialog::instProgressDialog->close();
            ProgressDialog::instProgressDialog = 0;
        }
        QTimer::singleShot(10, this, SLOT(preHeatingPrint()));
        return;
    }
    sleep(1);
    getBedMeshMapValue();
    QString m114 = m_serial->sendGcodeCmd("M114", true, API_TYPE_0, false, false);
    endM114(m114);
    double z = ParseXYZEFField(m114, "Z:").toDouble();
    QString res = "";
    res = m_serial->sendGcodeCmd("G92 Z" + QString::number(z - 0.25, 'f', 2), true, API_TYPE_0, false, false);
    res = m_serial->sendGcodeCmd("M114", true, API_TYPE_0, false, false);
    setM114(res);
    m_step = 6;
    if (b3) {
        if (ProgressDialog::instProgressDialog != 0) {
            ProgressDialog::instProgressDialog->close();
            ProgressDialog::instProgressDialog = 0;
        }
        QTimer::singleShot(10, this, SLOT(preHeatingPrint()));
    }
    if (b2) {
        QTimer::singleShot(10, this, SLOT(hideDataWidget()));
    }
}

// UNPROMOTED: FIRMWAREEXE 0x001335bc
// UNPROMOTED_SYMBOL: _ZN5Print26startAutoCalibrationThreadEv
void Print::startAutoCalibrationThread()
{
    m_bedRow = 0;
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    ui->w_f0->setStyleSheet("font:18px;border:0px;color:#FFFFFF;");
    ui->w_f4->setStyleSheet("font:18px;border:0px;color:#FFFFFF;font-weight:bold;");
    pthread_attr_setstacksize(&attr, 1024 * 1024);
    if (pthread_create(&tid, &attr, autoCalibrationThread, this) != 0) {
        qCritical() << "../source/UI/print.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
}

// UNPROMOTED: FIRMWAREEXE 0x00133830
// UNPROMOTED_SYMBOL: _ZN5Print13preStartPrintEv
void Print::preStartPrint()
{
    ui->btn_stop->setStyleSheet("background-image: url(:/res/icon/home/stop.png);border:0px;");
    ui->btn_pause->setStyleSheet("background-image: url(:/res/icon/home/paused.png);border:0px;");
    ui->btn_stop->setEnabled(true);
    ui->btn_pause->setEnabled(true);
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 1024 * 1024);
    if (pthread_create(&tid, &attr, startPrintThread, this) != 0) {
        qCritical() << "../source/UI/print.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
}

// UNPROMOTED: FIRMWAREEXE 0x001353e4
// UNPROMOTED_SYMBOL: _ZN5Print15showBedMeshInfoE7QString
void Print::showBedMeshInfo(QString bedInfo)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "bedInfo: " << bedInfo;
    if (bedInfo.indexOf("z=") != -1) {
        float z = bedInfo.section(QRegExp("[=/]"), 1, 1).trimmed().toFloat();
        if (!m_bedMeshFlag) {
            if (m_bedRow <= 24) {
                m_bedMesh[m_bedRow][m_bedCol] = z;
                m_bedCol++;
                if (m_bedCol >= 3) {
                    m_bedCol = 0;
                    m_bedRow++;
                }
            }
        } else {
            m_bedZ = z;
            m_bedMeshDone = true;
        }
    }
}
