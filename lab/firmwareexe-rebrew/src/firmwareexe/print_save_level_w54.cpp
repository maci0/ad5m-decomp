#include <stdint.h>
#include <unistd.h>

#include <QtCore/QFile>
#include <QtCore/QIODevice>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QDialog>

class Print : public QDialog {
public:
    uint8_t pad_14[0x180 - sizeof(QDialog)];
    float m_levelData[25][3]; // +0x180

    void saveLevelPrintData();
};

// ADDRESS: FIRMWAREEXE 0x0013eb80
// SYMBOL: _ZN5Print18saveLevelPrintDataEv
void Print::saveLevelPrintData() {
    QString points[25];
    for (int i = 0; i < 25; i++) {
        float avg = (m_levelData[i][0] + m_levelData[i][1] + m_levelData[i][2]) / 3.0 + 0.25;
        points[i] = QString().number(avg, 'f', 6);
    }

    QFile file("/opt/config/levelPrint.cfg");
    if (file.exists()) {
        file.remove();
        sync();
    }

    QStringList list;
    list.append("#*#\n");
    list.append("#*# [bed_mesh default]\n");
    list.append("#*# version = 1\n");
    list.append("#*# points =\n");
    list.append("#*#       " + points[0] + ", " + points[1] + ", " + points[2] + ", " + points[3] + ", " + points[4] + "\n");
    list.append("#*#       " + points[9] + ", " + points[8] + ", " + points[7] + ", " + points[6] + ", " + points[5] + "\n");
    list.append("#*#       " + points[10] + ", " + points[11] + ", " + points[12] + ", " + points[13] + ", " + points[14] + "\n");
    list.append("#*#       " + points[19] + ", " + points[18] + ", " + points[17] + ", " + points[16] + ", " + points[15] + "\n");
    list.append("#*#       " + points[20] + ", " + points[21] + ", " + points[22] + ", " + points[23] + ", " + points[24] + "\n");
    list.append("#*# x_count = 5\n");
    list.append("#*# y_count = 5\n");
    list.append("#*# mesh_x_pps = 3\n");
    list.append("#*# mesh_y_pps = 3\n");
    list.append("#*# algo = bicubic\n");
    list.append("#*# tension = 0.20000000000000001\n");
    list.append("#*# min_x = -105.0\n");
    list.append("#*# max_x = 105.0\n");
    list.append("#*# min_y = -105.0\n");
    list.append("#*# max_y = 105.0\n");
    list.append("#*#\n");

    file.open(QIODevice::ReadWrite | QIODevice::Truncate);
    for (int i = 0; i < list.size(); i++) {
        file.write(list.at(i).toStdString().c_str());
    }
    sync();
    file.close();
}
