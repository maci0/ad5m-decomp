#include <stdint.h>
#include <QtCore/QObject>
#include <QtCore/QString>

static const char *__attribute__((used)) s_serial_object_w8_rodata_anchor() { return __func__; }

class SerialObject : public QObject {
public:
    uint8_t pad08[0xb4 - 0x08];
    QString m_ps_state;       // +0xb4
    QString m_ps_file;        // +0xb8
    QString m_ps_file1;       // +0xbc
    QString m_ps_file2;       // +0xc0
    int m_ps_c4;              // +0xc4
    float m_ps_c8;             // +0xc8
    float m_ps_cc;             // +0xcc
    int m_ps_speed;           // +0xd0
    int m_ps_d4;              // +0xd4
    int m_ps_d8;              // +0xd8
    int m_ps_dc;              // +0xdc
    int m_ps_e0;              // +0xe0
    int m_ps_e4;              // +0xe4
    uint32_t pad_e8;          // +0xe8
    QString m_ps_x;           // +0xec
    QString m_ps_y;           // +0xf0
    QString m_ps_z;           // +0xf4
    QString m_ps_e;           // +0xf8
    QString m_ps_fc;          // +0xfc
    int m_ps_100;             // +0x100
    QString m_ps_104;         // +0x104
    QString m_ps_108;         // +0x108
    QString m_ps_m82;         // +0x10c
    QString m_ps_110;         // +0x110
    int m_ps_114;             // +0x114
    int m_ps_118;             // +0x118

    void loadPowerCfgFile();
    void savePowerCfgFile();
    void clearRecoveryExcludeObjects();
    void powerSavingParamClear();
};

// ADDRESS: FIRMWAREEXE 0x000b7fbc
// SYMBOL: _ZN12SerialObject21powerSavingParamClearEv
void SerialObject::powerSavingParamClear()
{
    loadPowerCfgFile();
    m_ps_state = "OFF";
    m_ps_file = "";
    m_ps_file1 = "";
    m_ps_file2 = "";
    m_ps_speed = 100;
    m_ps_c8 = 0.0f;
    m_ps_cc = 0.0f;
    m_ps_d4 = 0;
    m_ps_d8 = 0;
    m_ps_e0 = 0;
    m_ps_dc = 0;
    m_ps_e4 = 0;
    m_ps_c4 = 0;
    m_ps_118 = 0;
    m_ps_x = "0.0";
    m_ps_y = "0.0";
    m_ps_z = "0.0";
    m_ps_e = "0.0";
    m_ps_fc = "0.0";
    m_ps_104 = "";
    m_ps_108 = "";
    m_ps_m82 = "M82";
    m_ps_100 = 0;
    m_ps_110 = "OFF";
    m_ps_114 = -1;
    clearRecoveryExcludeObjects();
    savePowerCfgFile();
}
