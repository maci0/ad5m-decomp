#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QDialog>
#include <QtGui/QImage>
#include <QtGui/QLabel>
#include <QtGui/QPixmap>
#include <QtGui/QWidget>

class Config {
public:
    std::string getUserImage();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

struct Ui_GuiderQrencode {
    char _pad00[0x20]; // +0x00..+0x1f
    QLabel *userThum;  // +0x20
};

class GuiderQrencode : public QDialog {
public:
    Ui_GuiderQrencode *ui; // +0x14

    void showAccountPage();
    QImage convertToGrayImage(const QImage &src);
    void showUserThum(bool isColor);
};

struct Ui_QrencodeApp {
    char _pad00[0x04]; // +0x00..+0x03
    QWidget *w04;      // +0x04
    char _pad08[0x10]; // +0x08..+0x17
    QWidget *w18;      // +0x18
    char _pad1c[0x04]; // +0x1c..+0x1f
    QWidget *w20;      // +0x20
    char _pad24[0x08]; // +0x24..+0x2b
    QLabel *userThum;  // +0x2c
    QWidget *w30;      // +0x30
};

class QrencodeApp : public QDialog {
public:
    Ui_QrencodeApp *ui; // +0x14

    QImage loadAvatarImage(const QString &path, const QSize &targetSize);
    QImage convertToGrayImage(const QImage &src);
    void showUserThum(bool isColor);
};

// Keep __func__ string literals at a non-zero .rodata offset
static const char kRodataAnchor[] = "qren_thum_twins_w43";
const void *qren_thum_twins_w43_rodata_anchor() { return kRodataAnchor; }

// UNPROMOTED: FIRMWAREEXE 0x002407c8
// UNPROMOTED_SYMBOL: _ZN14GuiderQrencode12showUserThumEb
void GuiderQrencode::showUserThum(bool isColor) {
    qDebug() << "../source/guider/guiderQrencode.cpp" << __func__;
    showAccountPage();
    std::string thum = getConfigFile()->configFile()->getUserImage();
    if (thum.empty()) {
        qDebug() << __func__ << "info.UserImage \xe4\xb8\xba\xe7\xa9\xba";
        return;
    }
    std::string imgName = QString::fromStdString(thum).split("/").last().toStdString();
    qDebug() << "../source/guider/guiderQrencode.cpp" << __func__ << "thum: " << QString().fromStdString(imgName);
    if (!imgName.empty()) {
        QString path = QString("/root/") + QString().fromStdString(imgName);
        ui->userThum->setScaledContents(true);
        ui->userThum->setAlignment(Qt::AlignCenter);
        if (!isColor) {
            QPixmap pix(path);
            if (!pix.isNull()) {
                QImage gray = convertToGrayImage(pix.toImage());
                ui->userThum->setPixmap(QPixmap::fromImage(gray).scaled(ui->userThum->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
            }
        } else {
            QPixmap pix(path);
            ui->userThum->setPixmap(pix.scaled(ui->userThum->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        }
        qDebug() << "../source/guider/guiderQrencode.cpp" << __func__ << "path thum: " << path;
    }
}

// ADDRESS: FIRMWAREEXE 0x001ac760
// SYMBOL: _ZN11QrencodeApp12showUserThumEb
void QrencodeApp::showUserThum(bool isColor) {
    ui->w18->setVisible(false);
    ui->w20->setVisible(true);
    ui->w04->setVisible(false);
    ui->w30->setVisible(false);
    qDebug() << "../source/UI/qrencodeApp.cpp" << __func__;
    std::string thum = getConfigFile()->configFile()->getUserImage();
    if (thum.empty()) {
        qDebug() << __func__ << "info.UserImage \xe4\xb8\xba\xe7\xa9\xba";
        return;
    }
    std::string imgName = QString::fromStdString(thum).split("/").last().toStdString();
    qDebug() << "../source/UI/qrencodeApp.cpp" << __func__ << "thum: " << QString().fromStdString(imgName);
    if (!imgName.empty()) {
        QString path = QString("/root/") + QString().fromStdString(imgName);
        ui->userThum->setScaledContents(true);
        ui->userThum->setAlignment(Qt::AlignCenter);
        QImage img = loadAvatarImage(path, ui->userThum->size());
        if (img.isNull()) {
            qWarning() << __func__ << 285 << "load avatar failed: " << path;
            return;
        }
        if (!isColor) {
            QImage gray = convertToGrayImage(img);
            if (gray.isNull()) {
                return;
            }
            ui->userThum->setPixmap(QPixmap::fromImage(gray));
        } else {
            ui->userThum->setPixmap(QPixmap::fromImage(img));
        }
        qDebug() << "../source/UI/qrencodeApp.cpp" << __func__ << "path thum: " << path;
    }
}
