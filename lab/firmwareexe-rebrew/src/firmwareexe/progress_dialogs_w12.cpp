#include <stdint.h>

#include <QtCore/QDebug>
#include <QtGui/QDialog>

class CloudDownLoadProgress : public QDialog {
public:
    uint8_t pad14[0x20 - 0x14];
    int m_max;                      // +0x20

    void setMax(int max);
};

class RecoveryProgressDialog : public QDialog {
public:
    uint8_t pad14[0x18 - 0x14];
    int m_max;                      // +0x18

    void setMax(int max);
};

// ADDRESS: FIRMWAREEXE 0x0012df98
// SYMBOL: _ZN21CloudDownLoadProgress6setMaxEi
void CloudDownLoadProgress::setMax(int max)
{
    qCritical() << "../source/dialog/clouddownloadProgress.cpp" << __FUNCTION__;
    if (max <= 0) {
        max = 100;
    }
    m_max = max;
}

// ADDRESS: FIRMWAREEXE 0x00253094
// SYMBOL: _ZN22RecoveryProgressDialog6setMaxEi
// CFLAGS-EXTRA: -fno-section-anchors
void RecoveryProgressDialog::setMax(int max)
{
    qCritical() << "../source/dialog/recoveryProgressDialog.cpp" << __FUNCTION__ << max;
    m_max = max;
}
