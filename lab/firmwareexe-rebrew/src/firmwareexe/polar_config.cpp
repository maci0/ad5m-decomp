#include <stdint.h>
#include <unistd.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QEvent>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QPoint>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QAbstractButton>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPalette>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>

static const std::string PAHO_MQTT_LIB_NAME = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string PAHO_MQTT_COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

class Config {
public:
    bool getFlashCloudStatus();
    void setFlashCloudStatus(bool status);
    bool getPolarCloudStatus();
    void setPolarCloudStatus(bool status);
    void setPolarCloudAccount(const std::string &account);
    std::string getPolarCloudAccount();
    void setPolarCloudPINCode(const std::string &pin);
    std::string getPolarCloudPINCode();
    std::string getPrinterLanguage();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    WaitMovieDialog(QString text, QWidget *parent = 0);
    uint8_t pad[0x28 - sizeof(QDialog)];
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    static ConfirmDialog *instConfirmDialog;
    ConfirmDialog(Icon_Type type, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type type, QString msg);
    uint8_t pad[0x18 - sizeof(QDialog)];
};

class Keyboard : public QDialog {
public:
    static Keyboard *instKeyboard;
    Keyboard(bool a, QString b, QString c, bool d, bool e, int f, int g, QString h, QWidget *parent);
    uint8_t pad_14[0xc8 - sizeof(QDialog)];
};

class PolarClient : public QObject {
public:
    void polarCloudStart();
    void mustStopConnect();
    void polarCloudStop();
};

class FlashClient : public QObject {
public:
    void clouldStop();
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    bool getNetworkConnectStatus();
    int getNetworkType();
    uint8_t pad[0x2d8 - sizeof(QWidget)];
    PolarClient *m_polarClient;  // +0x2d8
    uint32_t pad_2dc;            // +0x2dc
    FlashClient *m_flashClient;  // +0x2e0
};

class Ui_PolarConfig {
public:
    QWidget *heatWidget;           // +0x00
    QLabel *label;                 // +0x04
    QPushButton *printeros;        // +0x08
    QToolButton *polarSelectShowBtn; // +0x0c
    QToolButton *save;             // +0x10
    QLabel *labelAccount;          // +0x14
    QLabel *polarPINInput;         // +0x18
    QLabel *polarAccountInput;     // +0x1c
    QLabel *labelPIN;              // +0x20
    QLabel *labelWebside;          // +0x24
    QLabel *labelWebside_2;        // +0x28

    // ADDRESS: FIRMWAREEXE 0x0015e038
    // SYMBOL: _ZN14Ui_PolarConfig7setupUiEP7QDialog
    void setupUi(QDialog *PolarConfig) {
        if (PolarConfig->objectName().isEmpty())
            PolarConfig->setObjectName(QString::fromUtf8("PolarConfig"));
        PolarConfig->resize(443, 353);
        PolarConfig->setStyleSheet(QString::fromUtf8("background-color: #303030"));
        heatWidget = new QWidget(PolarConfig);
        heatWidget->setObjectName(QString::fromUtf8("heatWidget"));
        heatWidget->setGeometry(QRect(3, 3, 435, 353));
        heatWidget->setStyleSheet(QString::fromUtf8("background-color:#303030;\nborder:none;\nborder-radius:10px;"));
        label = new QLabel(heatWidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(20, 70, 400, 2));
        label->setStyleSheet(QString::fromUtf8("background-color: #4B4B4B;"));
        printeros = new QPushButton(heatWidget);
        printeros->setObjectName(QString::fromUtf8("printeros"));
        printeros->setGeometry(QRect(20, 11, 281, 51));
        printeros->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-color:#303030;\nborder:0px;\ncolor:#FFFFFF;\nfont:22px;\ntext-align:left;\nborder-radius:5px;\n}\nQPushButton:focus{outline:none;}"));
        polarSelectShowBtn = new QToolButton(heatWidget);
        polarSelectShowBtn->setObjectName(QString::fromUtf8("polarSelectShowBtn"));
        polarSelectShowBtn->setGeometry(QRect(300, 4, 120, 64));
        polarSelectShowBtn->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nborder-radius:0px;\n}"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/res/icon/ON.png"), QSize(), QIcon::Normal, QIcon::Off);
        polarSelectShowBtn->setIcon(icon);
        polarSelectShowBtn->setIconSize(QSize(120, 64));
        save = new QToolButton(heatWidget);
        save->setObjectName(QString::fromUtf8("save"));
        save->setGeometry(QRect(20, 290, 160, 48));
        QFont font;
        font.setWeight(50);
        font.setStyle(QFont::StyleNormal);
        save->setFont(font);
        save->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
        labelAccount = new QLabel(heatWidget);
        labelAccount->setObjectName(QString::fromUtf8("labelAccount"));
        labelAccount->setGeometry(QRect(20, 76, 151, 48));
        labelAccount->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\nfont: 24px;\ncolor: #FFFFFF;"));
        polarPINInput = new QLabel(heatWidget);
        polarPINInput->setObjectName(QString::fromUtf8("polarPINInput"));
        polarPINInput->setGeometry(QRect(190, 140, 230, 48));
        polarPINInput->setStyleSheet(QString::fromUtf8("border:2px solid #FFFFFF;\nbackground-color: #2E2E2E;\ncolor: #FFFFFF;\nfont: 22px;\nborder-radius:5px;"));
        polarAccountInput = new QLabel(heatWidget);
        polarAccountInput->setObjectName(QString::fromUtf8("polarAccountInput"));
        polarAccountInput->setGeometry(QRect(190, 80, 230, 48));
        polarAccountInput->setStyleSheet(QString::fromUtf8("border:2px solid #FFFFFF;\nbackground-color: #2E2E2E;\ncolor: #FFFFFF;\nfont: 22px;\nborder-radius:5px;"));
        labelPIN = new QLabel(heatWidget);
        labelPIN->setObjectName(QString::fromUtf8("labelPIN"));
        labelPIN->setGeometry(QRect(20, 140, 151, 48));
        labelPIN->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\nfont: 24px;\ncolor: #FFFFFF;"));
        labelWebside = new QLabel(heatWidget);
        labelWebside->setObjectName(QString::fromUtf8("labelWebside"));
        labelWebside->setGeometry(QRect(20, 190, 415, 51));
        QPalette palette;
        QBrush brush(QColor(255, 255, 255, 255));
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
        labelWebside->setPalette(palette);
        labelWebside->setFont(font);
        labelWebside->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\nfont: 22px;\ncolor:#FFFFFF;"));
        labelWebside_2 = new QLabel(heatWidget);
        labelWebside_2->setObjectName(QString::fromUtf8("labelWebside_2"));
        labelWebside_2->setGeometry(QRect(70, 230, 361, 41));
        QPalette palette1;
        palette1.setBrush(QPalette::Active, QPalette::WindowText, brush);
        palette1.setBrush(QPalette::Active, QPalette::Button, brush1);
        palette1.setBrush(QPalette::Active, QPalette::Text, brush);
        palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush);
        palette1.setBrush(QPalette::Active, QPalette::Base, brush1);
        palette1.setBrush(QPalette::Active, QPalette::Window, brush1);
        palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
        palette1.setBrush(QPalette::Inactive, QPalette::Button, brush1);
        palette1.setBrush(QPalette::Inactive, QPalette::Text, brush);
        palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
        palette1.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette1.setBrush(QPalette::Inactive, QPalette::Window, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
        palette1.setBrush(QPalette::Disabled, QPalette::Button, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::Text, brush);
        palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
        palette1.setBrush(QPalette::Disabled, QPalette::Base, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::Window, brush1);
        labelWebside_2->setPalette(palette1);
        labelWebside_2->setFont(font);
        labelWebside_2->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\nfont: 22px;\ncolor:#FFFFFF;"));

        retranslateUi(PolarConfig);

        QMetaObject::connectSlotsByName(PolarConfig);
    }

    void retranslateUi(QDialog *PolarConfig) {
        PolarConfig->setWindowTitle(QApplication::translate("PolarConfig", "Dialog", 0, QApplication::UnicodeUTF8));
        label->setText(QString());
        printeros->setText(QApplication::translate("PolarConfig", "Polar Cloud", 0, QApplication::UnicodeUTF8));
        polarSelectShowBtn->setText(QString());
        save->setText(QApplication::translate("PolarConfig", "Save", 0, QApplication::UnicodeUTF8));
        labelAccount->setText(QApplication::translate("PolarConfig", "Account:", 0, QApplication::UnicodeUTF8));
        polarPINInput->setText(QString());
        polarAccountInput->setText(QString());
        labelPIN->setText(QApplication::translate("PolarConfig", "PIN:", 0, QApplication::UnicodeUTF8));
        labelWebside->setText(QApplication::translate("PolarConfig", "Website:", 0, QApplication::UnicodeUTF8));
        labelWebside_2->setText(QApplication::translate("PolarConfig", "https://polar3d.com", 0, QApplication::UnicodeUTF8));
    }
};

namespace Ui {
class PolarConfig : public Ui_PolarConfig {};
}

class PolarConfig : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    static PolarConfig *instPolarConfig;

    explicit PolarConfig(QWidget *parent = 0);
    virtual ~PolarConfig();

    virtual bool eventFilter(QObject *obj, QEvent *ev);

    void slot_disconnectDialog();
    void receiveData(QString data);
    void disconnectedPolarCloud();
    void connectedPolarCloud();
    void on_save_clicked();
    void polarSwitch();

private:
    Ui::PolarConfig *ui;        // +0x14
    int m_polarCloudStatus;     // +0x18
    int m_inputType;            // +0x1c
    QString m_account;          // +0x20
    QString m_pinCode;          // +0x24
};

PolarConfig *PolarConfig::instPolarConfig = 0;

// ADDRESS: FIRMWAREEXE 0x000379a0
// SYMBOL: _GLOBAL__sub_I__ZN11PolarConfig15instPolarConfigE
void _polar_config_init_anchor() {}

// ADDRESS: FIRMWAREEXE 0x0015c2c0
// SYMBOL: _ZN11PolarConfig21slot_disconnectDialogEv
void PolarConfig::slot_disconnectDialog() {
    qDebug() << "../source/UI/polarConfig.cpp" << __FUNCTION__;
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x0015c460
// SYMBOL: _ZN11PolarConfig11receiveDataE7QString
void PolarConfig::receiveData(QString data) {
    qCritical() << "../source/UI/polarConfig.cpp" << __FUNCTION__;
    if (m_inputType == 2) {
        m_account = data.trimmed();
        ui->polarAccountInput->setText(m_account);
    } else if (m_inputType == 3) {
        m_pinCode = data.trimmed();
        ui->polarPINInput->setText(m_pinCode);
    }
}

// ADDRESS: FIRMWAREEXE 0x0015c66c
// SYMBOL: _ZN11PolarConfig11eventFilterEP7QObjectP6QEvent
bool PolarConfig::eventFilter(QObject *obj, QEvent *ev) {
    qCritical() << "../source/UI/polarConfig.cpp" << __FUNCTION__;
    if (obj == ui->polarAccountInput) {
        if (ev->type() == QEvent::MouseButtonPress) {
            if (Keyboard::instKeyboard == 0) {
                m_inputType = 2;
                Keyboard::instKeyboard = new Keyboard(false, m_account, ui->labelAccount->text(), true, false, 0, 30, "", 0);
                connect(Keyboard::instKeyboard, SIGNAL(sendData(QString)), this, SLOT(receiveData(QString)));
                Keyboard::instKeyboard->show();
            }
            return true;
        }
        return false;
    } else if (obj == ui->polarPINInput) {
        if (ev->type() == QEvent::MouseButtonPress) {
            if (Keyboard::instKeyboard == 0) {
                m_inputType = 3;
                Keyboard::instKeyboard = new Keyboard(false, m_pinCode, ui->labelPIN->text(), true, false, 0, 30, "", 0);
                connect(Keyboard::instKeyboard, SIGNAL(sendData(QString)), this, SLOT(receiveData(QString)));
                Keyboard::instKeyboard->show();
            }
            return true;
        }
        return false;
    }
    return PolarConfig::eventFilter(obj, ev);
}

// ADDRESS: FIRMWAREEXE 0x0015ca28
// SYMBOL: _ZN11PolarConfigD1Ev
PolarConfig::~PolarConfig() {
    qCritical() << "../source/UI/polarConfig.cpp" << __FUNCTION__;
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->close();
        ConfirmDialog::instConfirmDialog = 0;
    }
    instPolarConfig = 0;
    delete ui;
}

// ADDRESS: FIRMWAREEXE 0x0015cc3c
// SYMBOL: _ZN11PolarConfig22disconnectedPolarCloudEv
void PolarConfig::disconnectedPolarCloud() {
    qCritical() << "../source/UI/polarConfig.cpp" << __FUNCTION__;
    m_polarCloudStatus = 1;
    ui->polarSelectShowBtn->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
}

// ADDRESS: FIRMWAREEXE 0x0015ce78
// SYMBOL: _ZN11PolarConfig19connectedPolarCloudEv
void PolarConfig::connectedPolarCloud() {
    qCritical() << "../source/UI/polarConfig.cpp" << __FUNCTION__;
    m_polarCloudStatus = 0;
    ui->polarSelectShowBtn->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
}

// ADDRESS: FIRMWAREEXE 0x0015d0b4
// SYMBOL: _ZN11PolarConfig15on_save_clickedEv
void PolarConfig::on_save_clicked() {
    qCritical() << "../source/UI/polarConfig.cpp" << __FUNCTION__;
    getConfigFile()->configFile()->setPolarCloudAccount(m_account.toStdString());
    getConfigFile()->configFile()->setPolarCloudPINCode(m_pinCode.toStdString());
    sync();
}

// ADDRESS: FIRMWAREEXE 0x0015da38
// SYMBOL: _ZN11PolarConfigC1EP7QWidget
PolarConfig::PolarConfig(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::PolarConfig)
{
    qCritical() << "../source/UI/polarConfig.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::FramelessWindowHint);
    instPolarConfig = this;
    move(250, 2);

    if (getConfigFile()->configFile()->getPolarCloudStatus()) {
        m_polarCloudStatus = 0;
        ui->polarSelectShowBtn->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        m_polarCloudStatus = 1;
        ui->polarSelectShowBtn->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }

    m_account = QString::fromStdString(getConfigFile()->configFile()->getPolarCloudAccount());
    m_pinCode = QString::fromStdString(getConfigFile()->configFile()->getPolarCloudPINCode());
    ui->polarAccountInput->setText(m_account);
    ui->polarPINInput->setText(m_pinCode);
    ui->polarAccountInput->installEventFilter(this);
    ui->polarPINInput->installEventFilter(this);

    if (getConfigFile()->configFile()->getPrinterLanguage() == "arabic") {
        ui->labelAccount->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        ui->labelPIN->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    } else {
        ui->labelAccount->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        ui->labelPIN->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    }

    connect(MainWindow::instMainWindow->m_polarClient, SIGNAL(sig_error_close_polarcloud()), this, SLOT(disconnectedPolarCloud()));
    connect(MainWindow::instMainWindow->m_polarClient, SIGNAL(sig_conneted_polarcloud()), this, SLOT(connectedPolarCloud()));
}
