#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

#include <iostream>
#include <string>

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

class Ui_GuiderComplete {
public:
    QWidget *successWidget;
    QToolButton *home;
    QLabel *title_2;
    QLabel *label;
    QLabel *showMessage;
    void setupUi(QDialog *GuiderComplete);
};

class GuiderComplete : public QDialog {
public:
    static GuiderComplete *instGuiderComplete;
    explicit GuiderComplete(QWidget *parent = 0);
    virtual ~GuiderComplete();
private:
    Ui_GuiderComplete *ui;
};

GuiderComplete *GuiderComplete::instGuiderComplete = 0;

// ADDRESS: FIRMWAREEXE 0x001982c4
// SYMBOL: _ZN14GuiderCompleteC2EP7QWidget
GuiderComplete::GuiderComplete(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_GuiderComplete)
{
    qCritical() << "../source/guider/guiderComplete.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    instGuiderComplete = this;
}

class Ui_Language {
public:
    void *pad[15];
    void setupUi(QDialog *Language);
};

class Language : public QDialog {
public:
    explicit Language(QWidget *parent = 0);
    virtual ~Language();
    void initWidget();
private:
    Ui_Language *ui;
};

// ADDRESS: FIRMWAREEXE 0x00127154
// SYMBOL: _ZN8LanguageC2EP7QWidget
Language::Language(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_Language)
{
    qCritical() << "../source/dialog/language.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    initWidget();
}

class Ui_ExtruderTypeInfo {
public:
    void *pad[6];
    void setupUi(QDialog *ExtruderTypeInfo);
};

class ExtruderTypeInfo : public QDialog {
public:
    explicit ExtruderTypeInfo(QWidget *parent = 0);
    virtual ~ExtruderTypeInfo();
    void initWidget();
private:
    Ui_ExtruderTypeInfo *ui;
};

// ADDRESS: FIRMWAREEXE 0x001e5b1c
// SYMBOL: _ZN16ExtruderTypeInfoC2EP7QWidget
ExtruderTypeInfo::ExtruderTypeInfo(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_ExtruderTypeInfo)
{
    qCritical() << "../source/dialog/extruderTypeInfo.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    move(0, 0);
    initWidget();
}
