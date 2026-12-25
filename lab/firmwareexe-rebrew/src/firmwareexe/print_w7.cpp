#include <stdint.h>

#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_print_w7_rodata_anchor() { return __func__; }

enum APIType {
    API_TYPE_0 = 0
};

enum Move_Mode {
    MOVE_MODE_5 = 5
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setMoveMode(Move_Mode mode);
};

class SerialObject {
public:
    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_TYPE_0, bool b2 = false, bool b3 = false);
    void setPlatformHeat(int temp);
    float getBedRealTemp();
    float getBedTargetTemp();
};

struct Ui_Print {
    uint8_t pad00[0x10];
    QLabel *m_label10;              // +0x10
    uint8_t pad14[0xc4 - 0x14];
    QLabel *m_labelState;           // +0xc4
    uint8_t padc8[0xf0 - 0xc8];
    QLabel *m_labelF0;              // +0xf0
    QLabel *m_labelF4;              // +0xf4
    QLabel *m_labelF8;              // +0xf8
    QLabel *m_labelFC;              // +0xfc
};

class Print : public QDialog {
    Q_OBJECT
public:
    uint8_t pad14[0x2c - 0x14];
    Ui_Print *ui;                   // +0x2c
    uint8_t pad30[0x60 - 0x30];
    SerialObject *m_serial;         // +0x60
    uint8_t pad64[0x65 - 0x64];
    bool m_flag65;                  // +0x65
    uint8_t pad66[0x98 - 0x66];
    bool m_isHeatBed;               // +0x98
    uint8_t pad99[0xa8 - 0x99];
    bool m_flagA8;                  // +0xa8
    uint8_t pada9[0xaa - 0xa9];
    bool m_flagAA;                  // +0xaa
    bool m_isCanceled;              // +0xab
    uint8_t padac[0xad - 0xac];
    bool m_flagAD;                  // +0xad
    uint8_t padae[0xbc - 0xae];
    float m_totalTime;              // +0xbc
    float m_heatBedExtra;           // +0xc0
    uint8_t padc4[0xf0 - 0xc4];
    int m_bedTemp;                  // +0xf0
    uint8_t padf4[0x114 - 0xf4];
    int m_int114;                   // +0x114
    uint8_t pad118[0x180 - 0x118];
    float m_bedMeshMin;             // +0x180
    uint8_t pad184[0x1e0 - 0x184];
    float m_bedMeshMax;             // +0x1e0

    void homePrintCancel();
    void preHeatingPrint();
    void preHeatingPrintDo();
    void closeDataWidget();
    bool checkBedMeshMapValue();
};

// ADDRESS: FIRMWAREEXE 0x0012fdb0
// SYMBOL: _ZN5Print20checkBedMeshMapValueEv
bool Print::checkBedMeshMapValue()
{
    if (m_bedMeshMax - m_bedMeshMin > 1.5f) {
        ui->m_label10->setText(tr("The offset >1.5 may affect printing") + "\n" + tr("Please calibration again."));
        m_flagA8 = true;
    } else if (m_bedMeshMin > 5.0f) {
        ui->m_label10->setText(tr("The offset value is too bigger.") + "\n" + tr("Please calibration again."));
        m_flagA8 = true;
    } else {
        ui->m_label10->setText(tr("Calibration completed.\nStart printing in 5 seconds."));
        m_flagA8 = false;
    }
    return m_flagA8;
}

// ADDRESS: FIRMWAREEXE 0x0012ffc4
// SYMBOL: _ZN5Print15preHeatingPrintEv
void Print::preHeatingPrint()
{
    MainWindow::instMainWindow->setMoveMode(MOVE_MODE_5);
    ui->m_labelState->setText(tr("- Pre-Heating -"));
    if (m_isHeatBed) {
        ui->m_labelF0->setStyleSheet("font:18px;border:0px;color:#FFFFFF;");
        ui->m_labelF4->setStyleSheet("font:18px;border:0px;color:#FFFFFF;");
        ui->m_labelF8->setStyleSheet("font:18px;border:0px;color:#FFFFFF;font-weight:bold;");
    } else {
        ui->m_labelF0->setStyleSheet("font:18px;border:0px;color:#FFFFFF;");
        ui->m_labelF4->setStyleSheet("font:18px;border:0px;color:#FFFFFF;font-weight:bold;");
    }
    m_flagAD = false;
    m_serial->setPlatformHeat(m_bedTemp);
    m_totalTime -= m_heatBedExtra;
    if (m_bedTemp > 79) {
        m_heatBedExtra = 0.025f;
    } else {
        m_heatBedExtra = 0.0f;
    }
    m_totalTime += m_heatBedExtra;
    QTimer::singleShot(3000, this, SLOT(preHeatingPrintDo()));
}

// ADDRESS: FIRMWAREEXE 0x00142144
// SYMBOL: _ZN5Print17preHeatingPrintDoEv
void Print::preHeatingPrintDo()
{
    closeDataWidget();
    m_int114 = 1;
    if (m_isCanceled) {
        m_serial->sendGcodeCmd("G1 Z200 F2000", true, API_TYPE_0, false, false);
        homePrintCancel();
        return;
    }
    if (m_serial->getBedRealTemp() - m_serial->getBedTargetTemp() >= 10.0f) {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=1", true, API_TYPE_0, false, false);
        m_flagAA = true;
    }
    if (m_isHeatBed) {
        ui->m_labelF0->setStyleSheet("font:18px;border:0px;color:#FFFFFF;");
        ui->m_labelF4->setStyleSheet("font:18px;border:0px;color:#FFFFFF;");
        ui->m_labelF8->setStyleSheet("font:18px;border:0px;color:#FFFFFF;");
        ui->m_labelFC->setStyleSheet("font:18px;border:0px;color:#FFFFFF;font-weight:bold;");
    } else {
        ui->m_labelF0->setStyleSheet("font:18px;border:0px;color:#FFFFFF;");
        ui->m_labelF4->setStyleSheet("font:18px;border:0px;color:#FFFFFF;");
        ui->m_labelF8->setStyleSheet("font:18px;border:0px;color:#FFFFFF;font-weight:bold;");
    }
    m_flag65 = true;
}
