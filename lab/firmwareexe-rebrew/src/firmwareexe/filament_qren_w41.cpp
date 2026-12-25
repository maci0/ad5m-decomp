#include <cstddef>
#include <stdint.h>
#include <string>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QAbstractButton>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QMainWindow>
#include <QtGui/QPixmap>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

enum APIType {
    API_TYPE_0 = 0
};

class SerialObject {
public:
    QString sendGcodeCmd(QString cmd, bool wait = true, APIType type = API_TYPE_0, bool a = false, bool b = false);
    void setNozzleHeat(int temp);
};

class Config {
public:
    std::string getPrinterSerialNumber();
    std::string getPrinterName();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();
unsigned long long getDeviceCapability();
QPixmap createQrenCode(QString text, int size);

class Print {
public:
    static Print *instPrint;
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;

    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    void setPrinterStatus(bool a, bool b);
};

namespace Json {
enum ValueType {
    nullValue = 0,
    intValue,
    uintValue,
    realValue,
    stringValue,
    booleanValue,
    arrayValue,
    objectValue
};

class Value {
public:
    struct ObjectValues;
    struct CommentInfo {
        char *comment_;
        CommentInfo();
        ~CommentInfo();
    };
    union {
        int64_t int_;
        uint64_t uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_;
    } value_;
    struct {
        unsigned int value_type_ : 8;
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_;
    ptrdiff_t start_;
    ptrdiff_t limit_;

    Value(ValueType type = nullValue);
    Value(unsigned long long value);
    Value(const char *value);
    Value(const std::string &value);
    ~Value();

    Value &operator=(Value &&other);
    Value &operator[](const char *key);
};

class Writer {
public:
    virtual ~Writer() = 0;
    virtual std::string write(const Value &value) = 0;
};

class FastWriter : public Writer {
public:
    std::string document_;
    bool yamlCompatibilityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
    FastWriter();
    virtual ~FastWriter() {}
    std::string write(const Value &root);
};
} // namespace Json

struct Ui_GuiderFilament {
    QLabel *label00;      // +0x00
    char _pad04[0x04];    // +0x04..+0x07
    QPushButton *btn08;   // +0x08
    QPushButton *btn0c;   // +0x0c
    QLabel *tipLabel;     // +0x10
    char _pad14[0x1c];    // +0x14..+0x2f
    QPushButton *btn30;   // +0x30
};

class GuiderFilament : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    Ui_GuiderFilament *ui;  // +0x14
    QTimer *m_timer;        // +0x18
    SerialObject *m_serial; // +0x1c
    char _pad20[0x04];      // +0x20..+0x23
    int m_highTempCount;    // +0x24
    int m_totalTicks;       // +0x28
    bool m_closed;          // +0x2c
    char _pad2d[0x07];      // +0x2d..+0x33
    int m_state;            // +0x34
    int m_stateCountdown;   // +0x38
    int m_extrudeAmount;    // +0x3c

    void doLoadProgress();
};

struct Ui_UnloadFilament {
    char _pad00[0x08];      // +0x00..+0x07
    QPushButton *okBtn;     // +0x08
    QLabel *tipLabel;       // +0x0c
    char _pad10[0x04];      // +0x10..+0x13
    QPushButton *cancelBtn; // +0x14
    QPushButton *backBtn;   // +0x18
    char _pad1c[0x30];      // +0x1c..+0x4b
    QPushButton *homeBtn;   // +0x4c
};

class UnloadFilament : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    Ui_UnloadFilament *ui;  // +0x14
    QTimer *m_timer;        // +0x18
    SerialObject *m_serial; // +0x1c
    char _pad20[0x04];      // +0x20..+0x23
    int m_highTempCount;    // +0x24
    int m_totalTicks;       // +0x28
    bool m_closed;          // +0x2c
    char _pad2d[0x07];      // +0x2d..+0x33
    int m_state;            // +0x34
    int m_stateCountdown;   // +0x38

    void doLoadProgress();
};

struct Ui_GuiderQrencode {
    QWidget *w00;      // +0x00
    char _pad04[0x08]; // +0x04..+0x0b
    QLabel *qrLabel;   // +0x0c
    QWidget *w10;      // +0x10
    QWidget *w14;      // +0x14
    char _pad18[0x04]; // +0x18..+0x1b
    QWidget *w1c;      // +0x1c
    char _pad20[0x14]; // +0x20..+0x33
    QWidget *w34;      // +0x34
};

class GuiderQrencode : public QDialog {
public:
    Ui_GuiderQrencode *ui; // +0x14

    int rsaEncrypt(std::string src, std::string &dst);
    void createQrencode();
};

// Keep __func__ string literals at a non-zero .rodata offset
static const char kRodataAnchor[] = "filament_qren_w41";
const void *filament_qren_w41_rodata_anchor() { return kRodataAnchor; }

// ADDRESS: FIRMWAREEXE 0x0018debc
// SYMBOL: _ZN14GuiderFilament14doLoadProgressEv
void GuiderFilament::doLoadProgress() {
    qDebug() << "../source/guider/guiderFilament.cpp" << __func__;
    int curTemp = (int)MainWindow::instMainWindow->getNozzleRightRealTemp();
    float targetTemp = MainWindow::instMainWindow->getNozzleRightTargetTemp();
    m_totalTicks++;
    if (curTemp > 400) {
        m_highTempCount++;
        if (m_highTempCount > 2) {
            m_timer->stop();
            m_closed = true;
            QTimer::singleShot(3000, this, "1on_cancel_clicked()");
        }
        return;
    }
    m_highTempCount = 0;
    if (m_totalTicks > 600) {
        m_timer->stop();
        m_closed = true;
        QTimer::singleShot(3000, this, "1on_cancel_clicked()");
    }
    switch (m_state) {
    case 1: {
        ui->tipLabel->setStyleSheet("color: #FFFFFF;font: 20px;");
        ui->tipLabel->setText(tr("Preheating...   ") + QString::number(curTemp) + "/" + QString::number((int)targetTemp) + "\xe2\x84\x83");
        int target = (int)targetTemp;
        if (curTemp >= target - 2 && curTemp <= target + 19 && target != 0) {
            m_state = 2;
        }
        break;
    }
    case 2:
        ui->btn0c->setVisible(false);
        ui->tipLabel->setStyleSheet("color: #FFFFFF;font: 20px;");
        ui->tipLabel->setText(tr("Heating completed. Loading..."));
        m_state = 3;
        break;
    case 3:
        m_serial->sendGcodeCmd("G92 E0", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 E200 F" + QString().number(m_extrudeAmount), true, API_TYPE_0, false, false);
        m_state = 4;
        break;
    case 4:
        m_stateCountdown--;
        if (m_stateCountdown <= 0) {
            m_stateCountdown = 0;
            m_state = 5;
        }
        break;
    case 5:
        ui->tipLabel->setStyleSheet("color: #FFFFFF;font: 20px;");
        ui->tipLabel->setText(tr("Load filament have been finished."));
        m_timer->stop();
        ui->btn30->setVisible(true);
        ui->btn08->setVisible(false);
        m_serial->setNozzleHeat(0);
        ui->label00->setText(tr("Printing preparation"));
        break;
    default:
        break;
    }
    update();
}

// ADDRESS: FIRMWAREEXE 0x0011e91c
// SYMBOL: _ZN14UnloadFilament14doLoadProgressEv
void UnloadFilament::doLoadProgress() {
    int curTemp = (int)MainWindow::instMainWindow->getNozzleRightRealTemp();
    float targetTemp = MainWindow::instMainWindow->getNozzleRightTargetTemp();
    m_totalTicks++;
    if (curTemp > 400) {
        m_highTempCount++;
        if (m_highTempCount > 2) {
            m_timer->stop();
            m_closed = true;
            QTimer::singleShot(3000, this, "1closeWidget()");
        }
        return;
    }
    m_highTempCount = 0;
    if (m_totalTicks > 600) {
        m_timer->stop();
        m_closed = true;
        QTimer::singleShot(3000, this, "1closeWidget()");
    }
    switch (m_state) {
    case 1: {
        ui->tipLabel->setStyleSheet("color: #ED516D;font: 20px;");
        ui->tipLabel->setText(tr("Preheating...   ") + QString::number(curTemp) + "/" + QString::number((int)targetTemp) + "\xe2\x84\x83");
        int target = (int)targetTemp;
        if (curTemp >= target - 2 && curTemp <= target + 19) {
            m_state = 2;
        }
        break;
    }
    case 2:
        ui->okBtn->setVisible(false);
        ui->cancelBtn->setVisible(false);
        ui->cancelBtn->setText(tr("Next"));
        ui->tipLabel->setStyleSheet("color: #FFFFFF;font: 20px;");
        ui->tipLabel->setText(tr("Heating completed. Unloading..."));
        m_state = 3;
        break;
    case 3:
        m_serial->sendGcodeCmd("G92 E0", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 E50 F300", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G92 E0", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 E-10 F1000", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
        m_serial->setNozzleHeat(0);
        sleep(15);
        m_serial->sendGcodeCmd("G92 E0", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 E-40 F1000", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
        m_state = 4;
        ui->backBtn->setVisible(true);
        ui->homeBtn->setVisible(true);
        break;
    case 4:
        m_stateCountdown++;
        if (m_stateCountdown > 19) {
            m_stateCountdown = 0;
            m_state = 5;
        }
        break;
    case 5:
        ui->tipLabel->setStyleSheet("color: #FFFFFF;font: 20px;");
        ui->tipLabel->setText(tr("UnLoad finished."));
        m_timer->stop();
        ui->backBtn->setVisible(true);
        ui->okBtn->setVisible(false);
        ui->cancelBtn->setVisible(false);
        ui->cancelBtn->setText(tr("Start"));
        m_serial->setNozzleHeat(0);
        ui->homeBtn->setVisible(true);
        if (!Print::instPrint) {
            MainWindow::instMainWindow->setPrinterStatus(false, false);
        }
        break;
    default:
        break;
    }
    update();
}

// ADDRESS: FIRMWAREEXE 0x00241ee4
// SYMBOL: _ZN14GuiderQrencode14createQrencodeEv
void GuiderQrencode::createQrencode() {
    ui->w10->setVisible(false);
    Json::Value root;
    std::string sn = getConfigFile()->configFile()->getPrinterSerialNumber();
    std::string encrypted("");
    int ret = rsaEncrypt(sn, encrypted);
    if (ret == 0 && !encrypted.empty()) {
        sn = encrypted;
    } else {
        qWarning() << __func__ << "rsa encrypt error";
    }
    root["sn"] = sn;
    root["name"] = getConfigFile()->configFile()->getPrinterName();
    root["capability"] = getDeviceCapability();
    root["version"] = QString("5.2.0 20261110").section(" ", 0, 0).toStdString();
    root["modelName"] = "Adventurer 5M Pro";
    Json::FastWriter writer;
    std::string str = writer.write(root);
    QPixmap pix = createQrenCode(QString().fromStdString(str), 200);
    ui->qrLabel->setPixmap(pix);
    ui->w14->setVisible(false);
    ui->w1c->setVisible(false);
    ui->w00->setVisible(true);
    ui->w34->setVisible(true);
}

// Force out-of-line QByteArray::~QByteArray() COMDAT emission (matching
// guiderQrencode.cpp, where earlier methods emit it so createQrencode's cold
// landing pad calls QByteArray::~QByteArray() instead of inlining).
extern void filament_qren_w41_qba_sink(QByteArray &);
void filament_qren_w41_qba_dtor_anchor() {
    QByteArray a, b, c, d, e;
    filament_qren_w41_qba_sink(a);
    filament_qren_w41_qba_sink(b);
    filament_qren_w41_qba_sink(c);
    filament_qren_w41_qba_sink(d);
    filament_qren_w41_qba_sink(e);
}
