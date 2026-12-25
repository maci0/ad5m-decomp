
#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QLabel>
#include <QtGui/QMovie>
#include <QtGui/QPalette>
#include <QtGui/QProgressBar>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

#include <unistd.h>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>

namespace mqtt {
static const std::string VERSION = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
}

namespace ffupserver {
enum PackageType {
    PackageType_0 = 0
};

struct PackageInfo {
    PackageType type;
    int forceUpdate;
    time_t buildTime;
    std::string ver;
    std::string md5;
    std::string url;
    std::string changelistZhCN;
    std::string changelistEn;
};

struct PackageUpdateInfo {
    int code;
    std::string msg;
    std::string sessionId;
    std::vector<PackageInfo> pkgs;
};
}

class Config {
public:
    std::string getPrinterLanguage();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class UpdateManager : public QObject {
public:
    void getPackageUpdateInfo(ffupserver::PackageUpdateInfo &info);
    static QString buildUpdateDescription(const ffupserver::PackageUpdateInfo &info, bool isChinese);
    void startInstallUpdatePackets();
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad[0x2e4 - sizeof(QWidget)];
    UpdateManager *m_updateManager;
};

class SerialObject {
public:
    static SerialObject *getInstance(const QString &port = QString(), int baud = 0);
};

class LcdProtect : public QDialog {
public:
    static LcdProtect *instLcdProtect;
};

class ShowFirmwareLogs : public QDialog {
public:
    static ShowFirmwareLogs *instShowFirmwareLogs;
    explicit ShowFirmwareLogs(QWidget *parent = 0);
    void setDescription(QString desc);
private:
    uint8_t pad[0x1c - sizeof(QDialog)];
};

class Ui_UpdateMainDialog {
public:
    QWidget *widgetMain;
    QLabel *labelMessage;
    QProgressBar *progressBar;
    QToolButton *btnRecord;
    QToolButton *btnNo;
    QToolButton *btnUpdate;
    QToolButton *btnUpdateForce;
    QToolButton *btnLogs;
    QWidget *widgetComplete;
    QLabel *title;
    QToolButton *restart;
    QLabel *completeTip;
    QLabel *icon;
    QWidget *widgetSearch;
    QLabel *labelWait;
    QLabel *searchTip;

    // ADDRESS: FIRMWAREEXE 0x00183844
    // SYMBOL: _ZN19Ui_UpdateMainDialog7setupUiEP7QDialog
    void setupUi(QDialog *UpdateMainDialog) {
        if (UpdateMainDialog->objectName().isEmpty())
            UpdateMainDialog->setObjectName(QString::fromUtf8("UpdateMainDialog"));
        UpdateMainDialog->resize(800, 480);
        UpdateMainDialog->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
        widgetMain = new QWidget(UpdateMainDialog);
        widgetMain->setObjectName(QString::fromUtf8("widgetMain"));
        widgetMain->setGeometry(QRect(290, 130, 500, 300));
        widgetMain->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
        labelMessage = new QLabel(widgetMain);
        labelMessage->setObjectName(QString::fromUtf8("labelMessage"));
        labelMessage->setGeometry(QRect(30, 20, 441, 131));
        labelMessage->setStyleSheet(QString::fromUtf8("font: 22px;\ncolor:#000000;"));
        labelMessage->setAlignment(Qt::AlignCenter);
        progressBar = new QProgressBar(widgetMain);
        progressBar->setObjectName(QString::fromUtf8("progressBar"));
        progressBar->setGeometry(QRect(41, 170, 411, 5));
        QFont font;
        font.setBold(false);
        font.setStyle(QFont::StyleNormal);
        font.setWeight(50);
        progressBar->setFont(font);
        progressBar->setStyleSheet(QString::fromUtf8("QProgressBar{\nfont: 20px;\ncolor: rgb(255, 255, 255);\nbackground-color: #37373D;\nborder:0px solid rgb(0,0,0);\nborder-radius:2px;\n} \nQProgressBar::chunk{\nbackground-color: #17E6B3;\nborder-radius:2px\n}"));
        progressBar->setValue(2);
        progressBar->setAlignment(Qt::AlignLeading | Qt::AlignLeft | Qt::AlignVCenter);
        progressBar->setTextVisible(false);
        btnRecord = new QToolButton(widgetMain);
        btnRecord->setObjectName(QString::fromUtf8("btnRecord"));
        btnRecord->setGeometry(QRect(0, 223, 162, 75));
        btnRecord->setFont(font);
        btnRecord->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
        btnNo = new QToolButton(widgetMain);
        btnNo->setObjectName(QString::fromUtf8("btnNo"));
        btnNo->setGeometry(QRect(330, 223, 168, 75));
        btnNo->setFont(font);
        btnNo->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
        btnUpdate = new QToolButton(widgetMain);
        btnUpdate->setObjectName(QString::fromUtf8("btnUpdate"));
        btnUpdate->setGeometry(QRect(162, 223, 168, 75));
        btnUpdate->setFont(font);
        btnUpdate->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:1px solid #EEEEEE;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:1px solid #EEEEEE;\nborder-right:1px solid #EEEEEE;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
        btnUpdateForce = new QToolButton(widgetMain);
        btnUpdateForce->setObjectName(QString::fromUtf8("btnUpdateForce"));
        btnUpdateForce->setGeometry(QRect(250, 223, 250, 75));
        btnUpdateForce->setFont(font);
        btnUpdateForce->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
        btnLogs = new QToolButton(widgetMain);
        btnLogs->setObjectName(QString::fromUtf8("btnLogs"));
        btnLogs->setGeometry(QRect(0, 223, 250, 75));
        btnLogs->setFont(font);
        btnLogs->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
        widgetComplete = new QWidget(UpdateMainDialog);
        widgetComplete->setObjectName(QString::fromUtf8("widgetComplete"));
        widgetComplete->setGeometry(QRect(10, 160, 500, 300));
        widgetComplete->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
        title = new QLabel(widgetComplete);
        title->setObjectName(QString::fromUtf8("title"));
        title->setGeometry(QRect(11, 2, 0, 0));
        title->setFont(font);
        title->setAutoFillBackground(false);
        title->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:rgb(0,0,0);font: 14px;"));
        title->setAlignment(Qt::AlignCenter);
        restart = new QToolButton(widgetComplete);
        restart->setObjectName(QString::fromUtf8("restart"));
        restart->setGeometry(QRect(1, 210, 501, 91));
        restart->setFont(font);
        restart->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor: #328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor: #328DFB;\nfont: 24px;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nbackground-color:#E5E5E5;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}"));
        completeTip = new QLabel(widgetComplete);
        completeTip->setObjectName(QString::fromUtf8("completeTip"));
        completeTip->setGeometry(QRect(8, 90, 481, 91));
        QPalette palette;
        QBrush brush(QColor(0, 0, 0, 255));
        brush.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
        QBrush brush1(QColor(0, 0, 0, 0));
        brush1.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Button, brush1);
        palette.setBrush(QPalette::Active, QPalette::Text, brush);
        palette.setBrush(QPalette::Active, QPalette::ButtonText, brush);
        palette.setBrush(QPalette::Active, QPalette::Base, brush1);
        palette.setBrush(QPalette::Active, QPalette::Window, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
        palette.setBrush(QPalette::Inactive, QPalette::Button, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::Text, brush);
        palette.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
        palette.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::Window, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
        palette.setBrush(QPalette::Disabled, QPalette::Button, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::Text, brush);
        palette.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
        palette.setBrush(QPalette::Disabled, QPalette::Base, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::Window, brush1);
        completeTip->setPalette(palette);
        completeTip->setFont(font);
        completeTip->setAutoFillBackground(false);
        completeTip->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:#000000;\nfont: 22px;"));
        completeTip->setAlignment(Qt::AlignCenter);
        icon = new QLabel(widgetComplete);
        icon->setObjectName(QString::fromUtf8("icon"));
        icon->setGeometry(QRect(210, 20, 81, 61));
        QPalette palette1;
        QBrush brush2(QColor(255, 255, 255, 255));
        brush2.setStyle(Qt::SolidPattern);
        palette1.setBrush(QPalette::Active, QPalette::WindowText, brush2);
        palette1.setBrush(QPalette::Active, QPalette::Button, brush2);
        palette1.setBrush(QPalette::Active, QPalette::Text, brush2);
        palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush2);
        palette1.setBrush(QPalette::Active, QPalette::Base, brush2);
        palette1.setBrush(QPalette::Active, QPalette::Window, brush2);
        palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush2);
        palette1.setBrush(QPalette::Inactive, QPalette::Button, brush2);
        palette1.setBrush(QPalette::Inactive, QPalette::Text, brush2);
        palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush2);
        palette1.setBrush(QPalette::Inactive, QPalette::Base, brush2);
        palette1.setBrush(QPalette::Inactive, QPalette::Window, brush2);
        palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush2);
        palette1.setBrush(QPalette::Disabled, QPalette::Button, brush2);
        palette1.setBrush(QPalette::Disabled, QPalette::Text, brush2);
        palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush2);
        palette1.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        palette1.setBrush(QPalette::Disabled, QPalette::Window, brush2);
        icon->setPalette(palette1);
        icon->setFont(font);
        icon->setAutoFillBackground(false);
        icon->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/dialog/success.png);\nbackground-repeat: no-repeat;\nbackground-position: center;"));
        icon->setAlignment(Qt::AlignCenter);
        widgetSearch = new QWidget(UpdateMainDialog);
        widgetSearch->setObjectName(QString::fromUtf8("widgetSearch"));
        widgetSearch->setGeometry(QRect(10, 20, 500, 210));
        widgetSearch->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
        labelWait = new QLabel(widgetSearch);
        labelWait->setObjectName(QString::fromUtf8("labelWait"));
        labelWait->setGeometry(QRect(230, 30, 40, 40));
        labelWait->setStyleSheet(QString::fromUtf8("color:rgb(0,0,0);\nfont:20px;\nborder:0px;"));
        searchTip = new QLabel(widgetSearch);
        searchTip->setObjectName(QString::fromUtf8("searchTip"));
        searchTip->setGeometry(QRect(20, 84, 461, 81));
        searchTip->setStyleSheet(QString::fromUtf8("border:0px;\nfont:22px;\ncolor:#000000;"));
        searchTip->setAlignment(Qt::AlignCenter);

        retranslateUi(UpdateMainDialog);

        QMetaObject::connectSlotsByName(UpdateMainDialog);
    }

    void retranslateUi(QDialog *UpdateMainDialog) {
        UpdateMainDialog->setWindowTitle(QApplication::translate("UpdateMainDialog", "Dialog", 0, QApplication::UnicodeUTF8));
        labelMessage->setText(QApplication::translate("UpdateMainDialog", "Checking new version\nof firmware...", 0, QApplication::UnicodeUTF8));
        progressBar->setFormat(QApplication::translate("UpdateMainDialog", "%p%", 0, QApplication::UnicodeUTF8));
        btnRecord->setText(QApplication::translate("UpdateMainDialog", "Logs", 0, QApplication::UnicodeUTF8));
        btnNo->setText(QApplication::translate("UpdateMainDialog", "No", 0, QApplication::UnicodeUTF8));
        btnUpdate->setText(QApplication::translate("UpdateMainDialog", "Yes", 0, QApplication::UnicodeUTF8));
        btnUpdateForce->setText(QApplication::translate("UpdateMainDialog", "Yes", 0, QApplication::UnicodeUTF8));
        btnLogs->setText(QApplication::translate("UpdateMainDialog", "Logs", 0, QApplication::UnicodeUTF8));
        title->setText(QString());
        restart->setText(QApplication::translate("UpdateMainDialog", "Ok", 0, QApplication::UnicodeUTF8));
        completeTip->setText(QApplication::translate("UpdateMainDialog", "Update completed. \nV1.1", 0, QApplication::UnicodeUTF8));
        icon->setText(QString());
        labelWait->setText(QString());
        searchTip->setText(QApplication::translate("UpdateMainDialog", "waiting", 0, QApplication::UnicodeUTF8));
    }
};

namespace Ui {
    class UpdateMainDialog : public Ui_UpdateMainDialog {};
}

class UpdateMainDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static UpdateMainDialog *instUpdateMainDialog;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    explicit UpdateMainDialog(bool isInstall, bool isForce, QWidget *parent = 0);
    ~UpdateMainDialog();

    void findNewFirmware();
    void on_btnRecord_clicked();
    void updateBtn(bool show);

private:
    SerialObject *m_serial;       // +0x14
    QMovie *m_movie;              // +0x18
    bool m_isInstall;             // +0x1c
    bool m_isForce;               // +0x1d
    Ui::UpdateMainDialog *ui;     // +0x20
    bool m_showProgressBar;       // +0x24
    bool m_findNewFirmware;       // +0x25
    QTimer *m_timer;              // +0x28
    bool m_first;                 // +0x2c
};

// ADDRESS: FIRMWAREEXE 0x00181f84
// SYMBOL: _ZN16UpdateMainDialog20on_btnRecord_clickedEv
void UpdateMainDialog::on_btnRecord_clicked() {
    if (ShowFirmwareLogs::instShowFirmwareLogs != 0)
        return;
    ffupserver::PackageUpdateInfo info;
    MainWindow::instMainWindow->m_updateManager->getPackageUpdateInfo(info);
    QString desc = "";
    if (info.pkgs.size() == 0) {
        desc = tr("No update record found!");
    } else {
        bool isChinese = (getConfigFile()->configFile()->getPrinterLanguage() == "chinese-cn");
        desc = UpdateManager::buildUpdateDescription(info, isChinese);
    }
    ShowFirmwareLogs::instShowFirmwareLogs = new ShowFirmwareLogs();
    ShowFirmwareLogs::instShowFirmwareLogs->setDescription(desc);
    ShowFirmwareLogs::instShowFirmwareLogs->show();
    QCoreApplication::processEvents();
}

// ADDRESS: FIRMWAREEXE 0x001824e0
// SYMBOL: _ZN16UpdateMainDialogD2Ev
UpdateMainDialog::~UpdateMainDialog() {
    qCritical() << "../source/dialog/updateMainDialog.cpp" << "~UpdateMainDialog";
    m_timer->stop();
    if (m_timer != 0) {
        delete m_timer;
        m_timer = 0;
    }
    m_movie->stop();
    if (m_movie != 0) {
        delete m_movie;
        m_movie = 0;
    }
    instUpdateMainDialog = 0;
    delete ui;
}

// ADDRESS: FIRMWAREEXE 0x00183300
// SYMBOL: _ZN16UpdateMainDialogC1EbbP7QWidget
UpdateMainDialog::UpdateMainDialog(bool isInstall, bool isForce, QWidget *parent) :
    QDialog(parent),
    m_isInstall(isInstall),
    m_isForce(isForce),
    ui(new Ui::UpdateMainDialog)
{
    qCritical() << "../source/dialog/updateMainDialog.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    m_findNewFirmware = false;
    m_showProgressBar = false;
    ui->progressBar->hide();
    m_serial = SerialObject::getInstance("", 202);
    ui->btnRecord->hide();
    ui->btnUpdate->hide();
    ui->btnNo->hide();
    ui->btnLogs->hide();
    ui->btnUpdateForce->hide();
    ui->widgetComplete->hide();
    ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
    m_first = true;
    m_timer = new QTimer();
    connect(this, SIGNAL(sig_updateProgress()), this, SLOT(updateProgress()));
    connect(this, SIGNAL(sig_showProgressBar()), this, SLOT(showProgressBar()));
    connect(this, SIGNAL(sig_hideProgressBar()), this, SLOT(hideProgressBar()));
    connect(this, SIGNAL(sig_findNewFirmware()), this, SLOT(findNewFirmware()));
    connect(m_timer, SIGNAL(timeout()), this, SLOT(showCheckProgress()));
    m_timer->start(1000);
    ui->searchTip->setText(tr("Checking new version\nof firmware..."));
    m_movie = new QMovie(":/res/icon/loading.gif");
    ui->labelWait->setMovie(m_movie);
    m_movie->start();
    ui->labelWait->show();
    ui->widgetComplete->move(150, 70);
    ui->widgetMain->move(150, 70);
    ui->widgetSearch->move(150, 100);
    ui->widgetComplete->hide();
    ui->widgetMain->hide();
    ui->widgetSearch->show();
    if (LcdProtect::instLcdProtect != 0) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents();
    }
}
