#include <stdint.h>

#include <QtCore/QString>

class PrintContinueConfig {
public:
    PrintContinueConfig();
    ~PrintContinueConfig();

private:
    QString m_s0;
    QString m_s1;
    QString m_s2;
    QString m_s3;
    uint32_t m_pad0[9];
    QString m_s4;
    QString m_s5;
    QString m_s6;
    QString m_s7;
    QString m_s8;
    QString m_s9;
    uint32_t m_pad1;
    QString m_s10;
    QString m_s11;
    QString m_s12;
    QString m_s13;
    uint32_t m_pad2[2];
    QString m_s14;
};

// ADDRESS: FIRMWAREEXE 0x0003cc60
// SYMBOL: _ZN19PrintContinueConfigC1Ev
PrintContinueConfig::PrintContinueConfig()
{
}

// ADDRESS: FIRMWAREEXE 0x0003cd9c
// SYMBOL: _ZN19PrintContinueConfigD1Ev
PrintContinueConfig::~PrintContinueConfig()
{
}
