#include <string>

#include <QtCore/QString>
#include <QtCore/QUuid>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

class Config {
public:
    void setLanModeCode(const std::string &code);
};

class GetConfigFile {
public:
    Config &configFile();
};

GetConfigFile &getConfigFile();

namespace Ui {
class NetworkMode {
public:
    char _pad[0x18];
    QPushButton *printIdBtn;
};
}

class NetworkMode : public QWidget {
public:
    Ui::NetworkMode *ui;
    void createPrintId();
};

// Context helper so GCC 4.9.4 -O2 outlines std::string::_Rep::_M_dispose into .part.0
void _w62_force_str_dispose(std::string &a, const std::string &b) {
    a = a + b;
}

// ADDRESS: FIRMWAREEXE 0x001e63a0
// SYMBOL: _ZN11NetworkMode13createPrintIdEv
void NetworkMode::createPrintId()
{
    QString uuid = QUuid::createUuid().toString();
    ui->printIdBtn->setText(uuid.mid(1, 8));
    getConfigFile().configFile().setLanModeCode(ui->printIdBtn->text().trimmed().toStdString());
}
