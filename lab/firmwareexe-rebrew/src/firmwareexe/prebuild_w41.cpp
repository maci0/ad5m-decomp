// Wave 41 prebuild-cloud-w41
// Targets (linaro-arm-4.9.4-g++):
//   Base cflags: -march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16
//                -mthumb -mtls-dialect=gnu -O2 -std=gnu++11 -ffunction-sections
//                -I../../build/upstream-libs/qt-4.8.6/include
//                --param large-unit-insns=100 --param inline-unit-growth=125
//   0x0009f4e8 (2196 B) _ZN8PreBuild15on_down_clickedEv
//   0x0009fd7c (2168 B) _ZN8PreBuild13on_up_clickedEv

#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QMap>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

struct MFConfig {
    int c;
    QString a;
    QString b;
};

class Ui_PreBuild {
public:
    void *pad00;        // +0x00
    QLabel *l04;        // +0x04
    QWidget *w08;       // +0x08
    QWidget *w0c;       // +0x0c
    QWidget *w10;       // +0x10
    void *pad14;        // +0x14
    QPushButton *b18;   // +0x18
    void *pad1c;        // +0x1c
    QWidget *w20;       // +0x20
    QWidget *w24;       // +0x24
    void *pad28[17];    // +0x28..0x6b
};

class PreBuild : public QDialog {
public:
    void on_down_clicked();
    void on_up_clicked();
    void getFileInfo();

private:
    Ui_PreBuild *ui;              // +0x14
    int m_where;                  // +0x18
    QString m_filePath;           // +0x1c
    QString m_3mfFileName;        // +0x20
    QString m_3mfThumName;        // +0x24
    void *m_28;                   // +0x28
    QMap<int, MFConfig> m_map;    // +0x2c
    uint8_t pad_30[0x64 - 0x30];  // +0x30..0x63
    int m_mfIndex;                // +0x64
};

// ADDRESS: FIRMWAREEXE 0x0009f4e8
// SYMBOL: _ZN8PreBuild15on_down_clickedEv
void PreBuild::on_down_clicked()
{
    ui->w20->setEnabled(true);
    QString dir = QString("/data/3mf/model") + "/" + QFileInfo(m_filePath).completeBaseName();
    for (int i = m_mfIndex + 1; i < m_map.size(); ++i) {
        MFConfig cfg = m_map.value(i);
        m_mfIndex = i;
        if (!cfg.a.isEmpty() && !cfg.b.isEmpty()) {
            m_3mfFileName = dir + "/" + cfg.a;
            m_3mfThumName = dir + "/" + cfg.b;
            break;
        }
    }
    qDebug() << "../source/dialog/preBuild.cpp" << __func__ << "m_3mfFileName: " << m_3mfFileName;
    qDebug() << "../source/dialog/preBuild.cpp" << __func__ << "m_3mfThumName: " << m_3mfThumName;
    qDebug() << "../source/dialog/preBuild.cpp" << __func__ << "m_mfIndex: " << m_mfIndex;
    getFileInfo();
    if (m_mfIndex == m_map.size() - 1) {
        ui->w24->setEnabled(false);
        ui->w20->setEnabled(true);
    }
}

// ADDRESS: FIRMWAREEXE 0x0009fd7c
// SYMBOL: _ZN8PreBuild13on_up_clickedEv
void PreBuild::on_up_clicked()
{
    ui->w24->setEnabled(true);
    QString dir = QString("/data/3mf/model") + "/" + QFileInfo(m_filePath).completeBaseName();
    for (int i = m_mfIndex - 1; i >= 0; --i) {
        MFConfig cfg = m_map.value(i);
        m_mfIndex = i;
        if (!cfg.a.isEmpty() && !cfg.b.isEmpty()) {
            m_3mfFileName = dir + "/" + cfg.a;
            m_3mfThumName = dir + "/" + cfg.b;
            break;
        }
    }
    qDebug() << "../source/dialog/preBuild.cpp" << __func__ << "m_3mfFileName: " << m_3mfFileName;
    qDebug() << "../source/dialog/preBuild.cpp" << __func__ << "m_3mfThumName: " << m_3mfThumName;
    qDebug() << "../source/dialog/preBuild.cpp" << __func__ << "m_mfIndex: " << m_mfIndex;
    if (!m_3mfFileName.isEmpty() && !m_3mfThumName.isEmpty()) {
        getFileInfo();
    }
    if (m_mfIndex == 0) {
        ui->w24->setEnabled(true);
        ui->w20->setEnabled(false);
    }
}
