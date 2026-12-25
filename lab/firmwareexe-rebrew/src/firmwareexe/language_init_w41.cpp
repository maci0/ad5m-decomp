#include <string>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QToolButton>

class Config {
public:
    std::string getPrinterLanguage();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

namespace Ui {
class Language {
public:
    QToolButton *btnPo;         // +0x00
    QToolButton *btnChinese;    // +0x04
    QToolButton *btnEnglish;    // +0x08
    QToolButton *btnJapanese;   // +0x0c
    QToolButton *btnGerman;     // +0x10
    QToolButton *btnFrence;     // +0x14
    QToolButton *btnSpanish;    // +0x18
    QToolButton *btnKorean;     // +0x1c
    QToolButton *btnItaliano;   // +0x20
    QToolButton *btnPortuguese; // +0x24
    QToolButton *btnTurkish;    // +0x28
    QToolButton *btnRussian;    // +0x2c
    QToolButton *btnChineseTra; // +0x30
    QToolButton *btnPolish;     // +0x34
    QToolButton *toolButton;    // +0x38
};
} // namespace Ui

class Language : public QDialog {
public:
    void initWidget();
private:
    Ui::Language *ui; // +0x14
};

// ADDRESS: FIRMWAREEXE 0x00124024
// SYMBOL: _ZN8Language10initWidgetEv
void Language::initWidget() {
    QString language = QString().fromStdString(getConfigFile()->configFile()->getPrinterLanguage());

    if (language == "chinese-cn") {
        ui->btnChinese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "english") {
        ui->btnEnglish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "german") {
        ui->btnGerman->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "spanish") {
        ui->btnSpanish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "french") {
        ui->btnFrence->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "japanese") {
        ui->btnJapanese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "korean") {
        ui->btnKorean->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "italiano") {
        ui->btnItaliano->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "portuguese") {
        ui->btnPortuguese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "turkish") {
        ui->btnTurkish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "russian") {
        ui->btnRussian->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "chinese-tra") {
        ui->btnChineseTra->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "polish") {
        ui->btnPolish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    }
}
