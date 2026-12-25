#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QMutex>
#include <QtCore/QRect>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <string>

namespace mqtt {
static const std::string VERSION = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
}

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

struct EXCLUDE_OBJECT {
    std::string s_0;
    bool b_04;
    uint32_t pair_08[2];
    bool b_10;
    uint8_t reserved_11[3];
    std::string s_1;
};

class Print : public QDialog {
public:
    static Print *instPrint;
    void updateExcludeList(QList<EXCLUDE_OBJECT> list);
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    explicit ConfirmDialog(Icon_Type icon, QString text, QString okText, QWidget *parent = 0);
private:
    uint8_t pad[0x18 - sizeof(QDialog)];
};

class Ui_DrawWidget {
public:
    QWidget *widget;
    QPushButton *xDec;
    QPushButton *xInc;
    QPushButton *xLeft;
    QPushButton *xRight;
    QPushButton *yDown;
    QPushButton *yUp;
    QToolButton *close;
    QToolButton *set;

    void setupUi(QDialog *DrawWidget);
    void retranslateUi(QDialog *DrawWidget) {
        DrawWidget->setWindowTitle(QApplication::translate("DrawWidget", "Dialog", 0, QApplication::UnicodeUTF8));
        xDec->setText(QString());
        xInc->setText(QString());
        xLeft->setText(QString());
        xRight->setText(QString());
        yDown->setText(QString());
        yUp->setText(QString());
        close->setText(QString());
        set->setText(QString());
    }
};

class DrawWidget : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static DrawWidget *instDrawWidget;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    Ui_DrawWidget *ui;
    float m_scaleX;
    float m_scaleY;
    float m_x;
    float m_y;
    QList<EXCLUDE_OBJECT> m_exclude;
    QMutex m_mutex;

    ~DrawWidget();
    void on_set_clicked();
    void on_close_clicked();
    void on_xInc_clicked();
    void on_xDec_clicked();
};

DrawWidget *DrawWidget::instDrawWidget = 0;

// ADDRESS: FIRMWAREEXE 0x00039060
// SYMBOL: _GLOBAL__sub_I__ZN10DrawWidget14instDrawWidgetE
void _draw_widget_init_anchor() {}

// ADDRESS: FIRMWAREEXE 0x00246ea8
// SYMBOL: _ZN13Ui_DrawWidget7setupUiEP7QDialog
void Ui_DrawWidget::setupUi(QDialog *DrawWidget) {
    if (DrawWidget->objectName().isEmpty())
        DrawWidget->setObjectName(QString::fromUtf8("DrawWidget"));
    DrawWidget->resize(800, 480);
    DrawWidget->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E"));
    widget = new QWidget(DrawWidget);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(610, 0, 191, 480));
    xDec = new QPushButton(widget);
    xDec->setObjectName(QString::fromUtf8("xDec"));
    xDec->setGeometry(QRect(92, 20, 84, 124));
    xDec->setStyleSheet(QString::fromUtf8(
        "QPushButton{\n"
        "background-image: url(:/res/icon/dump/dec.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:pressed{\n"
        "background-image: url(:/res/icon/dump/dec_c.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:released{\n"
        "background-image: url(:/res/icon/dump/dec.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:focus{\n"
        "\toutline:none;\n"
        "}"));
    xInc = new QPushButton(widget);
    xInc->setObjectName(QString::fromUtf8("xInc"));
    xInc->setGeometry(QRect(2, 20, 84, 124));
    xInc->setStyleSheet(QString::fromUtf8(
        "QPushButton{\n"
        "background-image: url(:/res/icon/dump/inc.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:pressed{\n"
        "background-image: url(:/res/icon/dump/inc_c.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:released{\n"
        "background-image: url(:/res/icon/dump/inc.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:focus{\n"
        "\toutline:none;\n"
        "}"));
    xLeft = new QPushButton(widget);
    xLeft->setObjectName(QString::fromUtf8("xLeft"));
    xLeft->setGeometry(QRect(0, 220, 60, 60));
    xLeft->setStyleSheet(QString::fromUtf8(
        "QPushButton{\n"
        "background-image: url(:/res/icon/dump/left.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:focus{\n"
        "\toutline:none;\n"
        "}"));
    xRight = new QPushButton(widget);
    xRight->setObjectName(QString::fromUtf8("xRight"));
    xRight->setGeometry(QRect(125, 220, 60, 60));
    xRight->setStyleSheet(QString::fromUtf8(
        "QPushButton{\n"
        "background-image: url(:/res/icon/dump/right.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:focus{\n"
        "\toutline:none;\n"
        "}"));
    yDown = new QPushButton(widget);
    yDown->setObjectName(QString::fromUtf8("yDown"));
    yDown->setGeometry(QRect(63, 251, 60, 60));
    yDown->setStyleSheet(QString::fromUtf8(
        "QPushButton{\n"
        "background-image: url(:/res/icon/dump/down.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:focus{\n"
        "\toutline:none;\n"
        "}"));
    yUp = new QPushButton(widget);
    yUp->setObjectName(QString::fromUtf8("yUp"));
    yUp->setGeometry(QRect(63, 189, 60, 60));
    yUp->setStyleSheet(QString::fromUtf8(
        "QPushButton{\n"
        "background-image: url(:/res/icon/dump/up.png);\n"
        "border:none;\n"
        "}\n"
        "QPushButton:focus{\n"
        "\toutline:none;\n"
        "}"));
    close = new QToolButton(widget);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(98, 350, 84, 124));
    close->setStyleSheet(QString::fromUtf8(
        "QToolButton{\n"
        "background-image: url(:/res/icon/dump/back.png);\n"
        "border:none;\n"
        "}\n"
        "QToolButton:pressed{\n"
        "background-image: url(:/res/icon/dump/back_c.png);\n"
        "border:none;\n"
        "}\n"
        "QToolButton:released{\n"
        "background-image: url(:/res/icon/dump/back.png);\n"
        "border:none;\n"
        "}"));
    close->setIconSize(QSize(72, 72));
    set = new QToolButton(widget);
    set->setObjectName(QString::fromUtf8("set"));
    set->setGeometry(QRect(-1, 350, 84, 124));
    set->setStyleSheet(QString::fromUtf8(
        "QToolButton{\n"
        "background-image: url(:/res/icon/dump/dump.png);\n"
        "border:none;\n"
        "}\n"
        "QToolButton:pressed{\n"
        "background-image: url(:/res/icon/dump/dump_c.png);\n"
        "border:none;\n"
        "}\n"
        "QToolButton:released{\n"
        "background-image: url(:/res/icon/dump/dump.png);\n"
        "border:none;\n"
        "}"));
    set->setIconSize(QSize(72, 72));

    retranslateUi(DrawWidget);

    QMetaObject::connectSlotsByName(DrawWidget);
}

// ADDRESS: FIRMWAREEXE 0x00244534
// SYMBOL: _ZN10DrawWidget14on_set_clickedEv
void DrawWidget::on_set_clicked() {
    int total = 0;
    int skipped = 0;
    for (int i = 0; i < m_exclude.size(); ++i) {
        if (!m_exclude.at(i).b_10) {
            total++;
            if (m_exclude.at(i).b_04) {
                skipped++;
            }
        }
    }
    if (skipped >= total && total > 0) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("Unable to skip the last model."), ConfirmDialog::tr("Ok"));
        if (ConfirmDialog::instConfirmDialog) {
            ConfirmDialog::instConfirmDialog->show();
        }
        return;
    }
    if (Print::instPrint) {
        Print::instPrint->updateExcludeList(m_exclude);
    }
    this->close();
}

// ADDRESS: FIRMWAREEXE 0x00244684
// SYMBOL: _ZN10DrawWidget16on_close_clickedEv
void DrawWidget::on_close_clicked() {
    qCritical() << "../source/dialog/drawWidget.cpp" << __FUNCTION__;
    this->close();
}

// ADDRESS: FIRMWAREEXE 0x00244820
// SYMBOL: _ZN10DrawWidgetD2Ev
DrawWidget::~DrawWidget() {
    qCritical() << "../source/dialog/drawWidget.cpp" << __FUNCTION__;
    instDrawWidget = NULL;
    delete ui;
}

// ADDRESS: FIRMWAREEXE 0x002449f4
// SYMBOL: _ZN10DrawWidget15on_xInc_clickedEv
void DrawWidget::on_xInc_clicked() {
    m_scaleX += 0.5f;
    m_scaleY += 0.5f;
    qDebug() << "../source/dialog/drawWidget.cpp" << __FUNCTION__ << "x/y scale: " << m_scaleX;
    this->update();
}

// ADDRESS: FIRMWAREEXE 0x00244c10
// SYMBOL: _ZN10DrawWidget15on_xDec_clickedEv
void DrawWidget::on_xDec_clicked() {
    m_scaleX -= 0.5f;
    m_scaleY -= 0.5f;
    if (m_scaleX <= 0.5f) {
        m_scaleX = 0.5f;
    }
    if (m_scaleY <= 0.5f) {
        m_scaleY = 0.5f;
    }
    qDebug() << "../source/dialog/drawWidget.cpp" << __FUNCTION__ << "x/y scale: " << m_scaleX;
    this->update();
}
