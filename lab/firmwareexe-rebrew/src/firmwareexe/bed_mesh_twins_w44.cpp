#include <QtCore/QDebug>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QDialog>

static const char kRodataAnchor[] = "bed_mesh_twins_w44";
const void *bed_mesh_twins_w44_anchor() { return kRodataAnchor; }

class GuiderLevelPrint : public QDialog {
public:
    char pad_14[0x1c - 0x14];
    float m_mesh[25][3];    // +0x1c .. +0x147
    int m_row;              // +0x148
    int m_col;              // +0x14c
    char pad_150[0x15c - 0x150];
    bool m_hasZ;            // +0x15c
    bool m_singleZ;         // +0x15d
    char pad_15e[0x160 - 0x15e];
    float m_zVal;           // +0x160

    void sig_recommendX();
    void sig_recommendY();
    void showBedMeshInfo(QString info);
};

// ADDRESS: FIRMWAREEXE 0x00193f04
// SYMBOL: _ZN16GuiderLevelPrint15showBedMeshInfoE7QString
void GuiderLevelPrint::showBedMeshInfo(QString info) {
    qDebug() << "../source/guider/guiderLevelPrint.cpp" << __func__ << "bedInfo: " << info;
    if (info.contains("z=")) {
        float z = info.section(QRegExp("[=/]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();
        if (m_singleZ) {
            m_zVal = z;
            m_hasZ = true;
        } else {
            if (m_row >= 25) {
                return;
            }
            m_mesh[m_row][m_col] = z;
            m_col++;
            if (m_col >= 3) {
                m_col = 0;
                m_row++;
            }
        }
    }
    if (info.contains("Calculating the best", Qt::CaseInsensitive) && info.contains("for x axis", Qt::CaseInsensitive)) {
        sig_recommendX();
    }
    if (info.contains("Calculating the best", Qt::CaseInsensitive) && info.contains("for y axis", Qt::CaseInsensitive)) {
        sig_recommendY();
    }
    if (info.contains("Recommended", Qt::CaseInsensitive)) {
        QStringList parts = info.split(',');
        if (parts.size() >= 2) {
            QString type = parts.at(0).trimmed();
            type = type.mid(type.indexOf('=') + 1, type.length()).trimmed();
            qDebug() << "type: " << type;
            QString hz = parts.at(1).trimmed();
            hz = hz.mid(hz.indexOf('=') + 1, hz.length()).replace("Hz", "").trimmed();
            qDebug() << "Hz: " << hz;
            if (info.contains("shaper_type_y")) {
                QString cmd = "SHAPER_FREQ_Y=" + hz + " SHAPER_TYPE_Y=" + type;
            }
            if (info.contains("shaper_type_x")) {
                QString cmd = "SHAPER_FREQ_X=" + hz + " SHAPER_TYPE_X=" + type;
            }
        }
    }
}
