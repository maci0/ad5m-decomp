#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QTextEdit>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static QString ICON_PATH;

class Ui_ShowFirmwareLogs {
public:
    QWidget *widget;
    QLabel *title;
    QToolButton *back;
    QLabel *label;
    QLabel *records;
    QTextEdit *description;
    QLabel *title_3;
    void setupUi(QDialog *ShowFirmwareLogs);
};

class ShowFirmwareLogs : public QDialog {
public:
    static ShowFirmwareLogs *instShowFirmwareLogs;
    explicit ShowFirmwareLogs(QWidget *parent = 0);
    virtual ~ShowFirmwareLogs();
    void setDescription(QString description);
private:
    Ui_ShowFirmwareLogs *ui;
    QString m_desc;
};

ShowFirmwareLogs *ShowFirmwareLogs::instShowFirmwareLogs = 0;

// ADDRESS: FIRMWAREEXE 0x00184d8c
// SYMBOL: _ZN16ShowFirmwareLogsC2EP7QWidget
ShowFirmwareLogs::ShowFirmwareLogs(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_ShowFirmwareLogs)
{
    qCritical() << "../source/dialog/showFirmwareLogs.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    instShowFirmwareLogs = this;
    ui->description->setReadOnly(true);
}

// ADDRESS: FIRMWAREEXE 0x00184fb0
// SYMBOL: _ZN16ShowFirmwareLogs14setDescriptionE7QString
void ShowFirmwareLogs::setDescription(QString description)
{
    qDebug() << "../source/dialog/showFirmwareLogs.cpp" << __func__ << "logs: " << description;
    ui->description->setText(description);
}
