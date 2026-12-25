#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPalette>
#include <QtGui/QPushButton>
#include <QtGui/QTableWidget>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

class Ui_GuiderWifi {
public:
    QWidget *heatWidget;
    QLabel *label_2;
    QTableWidget *tableWidget;
    QLabel *chooseTip;
    QLabel *showIp;
    QWidget *widgetPage;
    QToolButton *labelPage;
    QToolButton *up;
    QToolButton *down;
    QLabel *network_wifi_icon;
    QToolButton *network_wifi;
    QLabel *title_2;
    QPushButton *drop;
    QToolButton *switchWifi;

    void setupUi(QDialog *GuiderWifi);

    void retranslateUi(QDialog *GuiderWifi) {
        GuiderWifi->setWindowTitle(QApplication::translate("GuiderWifi", "Dialog", 0, QApplication::UnicodeUTF8));
        label_2->setText(QApplication::translate("GuiderWifi", "No connect wifi", 0, QApplication::UnicodeUTF8));
        chooseTip->setText(QApplication::translate("GuiderWifi", "Select a network", 0, QApplication::UnicodeUTF8));
        showIp->setText(QApplication::translate("GuiderWifi", "Ip: 10.33.23.222", 0, QApplication::UnicodeUTF8));
        labelPage->setText(QApplication::translate("GuiderWifi", "1 / 1", 0, QApplication::UnicodeUTF8));
        up->setText(QString());
        down->setText(QString());
        network_wifi_icon->setText(QString());
        network_wifi->setText(QApplication::translate("GuiderWifi", "  Wi-Fi", 0, QApplication::UnicodeUTF8));
        title_2->setText(QApplication::translate("GuiderWifi", "Network Settings", 0, QApplication::UnicodeUTF8));
        drop->setText(QApplication::translate("GuiderWifi", "Skip", 0, QApplication::UnicodeUTF8));
        switchWifi->setText(QString());
    }
};

// ADDRESS: FIRMWAREEXE 0x0023e188
// SYMBOL: _ZN13Ui_GuiderWifi7setupUiEP7QDialog
void Ui_GuiderWifi::setupUi(QDialog *GuiderWifi) {
    if (GuiderWifi->objectName().isEmpty())
        GuiderWifi->setObjectName(QString::fromUtf8("GuiderWifi"));
    GuiderWifi->resize(800, 480);
    GuiderWifi->setStyleSheet(QString::fromUtf8("background-color: #303030;"));
    heatWidget = new QWidget(GuiderWifi);
    heatWidget->setObjectName(QString::fromUtf8("heatWidget"));
    heatWidget->setGeometry(QRect(310, 92, 451, 353));
    heatWidget->setStyleSheet(QString::fromUtf8("background-color:#303030;\nborder:none;\nborder-radius:10px;"));
    label_2 = new QLabel(heatWidget);
    label_2->setObjectName(QString::fromUtf8("label_2"));
    label_2->setGeometry(QRect(50, 130, 351, 31));
    label_2->setStyleSheet(QString::fromUtf8("color:#8EA2BF;\nfont: 24px;"));
    label_2->setAlignment(Qt::AlignLeading | Qt::AlignLeft | Qt::AlignVCenter);
    tableWidget = new QTableWidget(heatWidget);
    tableWidget->setObjectName(QString::fromUtf8("tableWidget"));
    tableWidget->setGeometry(QRect(10, 9, 331, 341));
    tableWidget->setStyleSheet(QString::fromUtf8("QTableWidget{\nfont: 24px;\nborder:0px;\ncolor:#FFFFFF;\n\tbackground-color: #303030;\n}\nQTableWidget::Item{\nborder:0px solid #000000;\nborder-bottom:0px solid #303030;\n}\nQTableWidget::item:selected{\ncolor:#3993FA;\nbackground:#303030;\n}\nQTableWidget::item:!selected{\ncolor:#FFFFFF;\nbackground:#303030;\n}"));
    tableWidget->setIconSize(QSize(0, 0));
    chooseTip = new QLabel(heatWidget);
    chooseTip->setObjectName(QString::fromUtf8("chooseTip"));
    chooseTip->setGeometry(QRect(30, 410, 221, 41));
    QPalette palette;
    QBrush brush(QColor(255, 255, 255, 255));
    brush.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
    QBrush brush1(QColor(48, 48, 48, 255));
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
    chooseTip->setPalette(palette);
    QFont font;
    font.setBold(false);
    font.setStyle(QFont::StyleNormal);
    font.setWeight(50);
    chooseTip->setFont(font);
    chooseTip->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 24px;border:0px"));
    showIp = new QLabel(heatWidget);
    showIp->setObjectName(QString::fromUtf8("showIp"));
    showIp->setGeometry(QRect(30, 310, 221, 31));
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
    showIp->setPalette(palette1);
    showIp->setFont(font);
    showIp->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 24px;border:0px"));
    widgetPage = new QWidget(heatWidget);
    widgetPage->setObjectName(QString::fromUtf8("widgetPage"));
    widgetPage->setGeometry(QRect(360, 30, 91, 251));
    widgetPage->setStyleSheet(QString::fromUtf8("background-color: #303030;"));
    labelPage = new QToolButton(widgetPage);
    labelPage->setObjectName(QString::fromUtf8("labelPage"));
    labelPage->setGeometry(QRect(10, 90, 81, 51));
    labelPage->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-color: #303030;\nborder: 0px;\ncolor:#FFFFFF;\nfont:22px;\nfont-weight:bold;\n}\n"));
    labelPage->setIconSize(QSize(60, 60));
    labelPage->setToolButtonStyle(Qt::ToolButtonTextOnly);
    up = new QToolButton(widgetPage);
    up->setObjectName(QString::fromUtf8("up"));
    up->setGeometry(QRect(10, -23, 71, 101));
    up->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color: #303030;\n\tbackground-image: url(:/res/icon/build/previous.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color: #303030;\nbackground-image: url(:/res/icon/build/previous_c.png);\n}\nQToolButton:released{\nborder:0px;\nbackground-color: #303030;\nbackground-image: url(:/res/icon/build/previous.png);\n}\nQToolButton:disabled{\nborder:0px;\nbackground-color:#303030;\nbackground-image: url(:/res/icon/build/previous_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nbackground-color: #303030;\nbackground-image: url(:/res/icon/build/previous.png);\n}"));
    up->setIconSize(QSize(60, 60));
    up->setToolButtonStyle(Qt::ToolButtonIconOnly);
    down = new QToolButton(widgetPage);
    down->setObjectName(QString::fromUtf8("down"));
    down->setGeometry(QRect(10, 150, 71, 101));
    down->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color: #303030;\n\tbackground-image: url(:/res/icon/build/next.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color: #303030;\nbackground-image: url(:/res/icon/build/next_c.png);\n}\nQToolButton:released{\nborder:0px;\nbackground-color: #303030;\nbackground-image: url(:/res/icon/build/next.png);\n}\nQToolButton:disabled{\nborder:0px;\nbackground-color: #303030;\nbackground-image: url(:/res/icon/build/next_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nbackground-color: #303030;\nbackground-image: url(:/res/icon/build/next.png);\n}\n"));
    down->setIconSize(QSize(60, 60));
    down->setToolButtonStyle(Qt::ToolButtonIconOnly);
    label_2->raise();
    chooseTip->raise();
    showIp->raise();
    widgetPage->raise();
    tableWidget->raise();
    network_wifi_icon = new QLabel(GuiderWifi);
    network_wifi_icon->setObjectName(QString::fromUtf8("network_wifi_icon"));
    network_wifi_icon->setGeometry(QRect(20, 110, 4, 20));
    network_wifi_icon->setStyleSheet(QString::fromUtf8("background-color: #328DFB;\nborder-radius:2px;"));
    network_wifi = new QToolButton(GuiderWifi);
    network_wifi->setObjectName(QString::fromUtf8("network_wifi"));
    network_wifi->setGeometry(QRect(40, 90, 161, 60));
    network_wifi->setStyleSheet(QString::fromUtf8("border-top:1px solid;\nborder-bottom:1px solid;\nborder-color:#343434;\ncolor:#BBBBBB;\nfont:18px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/settings/network/wifi.png"), QSize(), QIcon::Normal, QIcon::Off);
    network_wifi->setIcon(icon);
    network_wifi->setIconSize(QSize(28, 28));
    network_wifi->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    title_2 = new QLabel(GuiderWifi);
    title_2->setObjectName(QString::fromUtf8("title_2"));
    title_2->setGeometry(QRect(20, 10, 561, 51));
    title_2->setFont(font);
    title_2->setStyleSheet(QString::fromUtf8("font:25px;\nborder:0px;\ncolor:#FFFFFF;"));
    drop = new QPushButton(GuiderWifi);
    drop->setObjectName(QString::fromUtf8("drop"));
    drop->setGeometry(QRect(580, 10, 200, 51));
    drop->setStyleSheet(QString::fromUtf8("QPushButton{color:#3993FA;\nfont:25px;\nbackground-color:#303030;\nborder-radius:0px;\nborder:0px;\ntext-align:right;\n}\nQPushButton:focus{outline:none;}\n"));
    switchWifi = new QToolButton(GuiderWifi);
    switchWifi->setObjectName(QString::fromUtf8("switchWifi"));
    switchWifi->setGeometry(QRect(180, 86, 111, 64));
    switchWifi->setStyleSheet(QString::fromUtf8("border:0px;\nborder-radius:0px;"));
    QIcon icon1;
    icon1.addFile(QString::fromUtf8(":/res/icon/settings/network/on.png"), QSize(), QIcon::Normal, QIcon::Off);
    switchWifi->setIcon(icon1);
    switchWifi->setIconSize(QSize(120, 64));
    heatWidget->raise();
    network_wifi_icon->raise();
    title_2->raise();
    drop->raise();
    switchWifi->raise();
    network_wifi->raise();

    retranslateUi(GuiderWifi);

    QMetaObject::connectSlotsByName(GuiderWifi);
}
