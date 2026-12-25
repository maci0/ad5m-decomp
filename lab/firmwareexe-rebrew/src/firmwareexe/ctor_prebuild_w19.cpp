#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QMap>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

enum ShowFilesFromWhere {
    FROM_WHERE_0 = 0
};

struct MFConfig {
    int c;
    QString a;
    QString b;
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_14[0x1a9 - 0x14];
    bool m_1a9; // +0x1a9
};

class Ui_PreBuild {
public:
    void *pad00;        // +0x00
    QLabel *l04;        // +0x04
    QWidget *w08;       // +0x08
    QWidget *w0c;       // +0x0c
    QWidget *w10;       // +0x10
    void *pad14;        // +0x14
    QPushButton *b18;   // +0x18
    void *pad1c;        // +0x1c
    QWidget *w20;       // +0x20
    QWidget *w24;       // +0x24
    void *pad28[17];    // +0x28..0x6b (total 0x6c = 108)

    void setupUi(QDialog *parent);
};

class PreBuild : public QDialog {
public:
    PreBuild(ShowFilesFromWhere where, QString filePath, QWidget *parent = 0);
    virtual ~PreBuild();

private:
    Ui_PreBuild *ui;              // +0x14
    ShowFilesFromWhere m_where;   // +0x18
    QString m_filePath;           // +0x1c
    QString m_s20;                // +0x20
    QString m_s24;                // +0x24
    void *m_28;                   // +0x28
    QMap<int, MFConfig> m_map;    // +0x2c
    uint8_t pad_30[0x64 - 0x30];  // +0x30..0x63
    int m_64;                     // +0x64
    QString m_68;                 // +0x68
    QString m_6c;                 // +0x6c
    QString m_70;                 // +0x70
    QString m_74;                 // +0x74
    uint8_t pad_78[4];            // +0x78..0x7b
    bool m_7c;                    // +0x7c
};

// ADDRESS: FIRMWAREEXE 0x0009affc
// SYMBOL: _ZN8PreBuildC2E18ShowFilesFromWhere7QStringP7QWidget
PreBuild::PreBuild(ShowFilesFromWhere where, QString filePath, QWidget *parent) :
    QDialog(parent),
    ui(new Ui_PreBuild),
    m_where(where),
    m_filePath(filePath)
{
    qCritical() << "../source/dialog/preBuild.cpp" << __func__;
    ui->setupUi(this);
    setWindowFlags(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_DeleteOnClose, true);
    move(80, 50);

    m_7c = false;
    m_28 = 0;
    m_64 = -1;
    m_map.clear();

    ui->b18->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
    ui->l04->setAlignment(Qt::AlignCenter);

    if (MainWindow::instMainWindow->m_1a9) {
        ui->w10->setVisible(true);
        ui->w08->setVisible(true);
    } else {
        ui->w10->setVisible(true);
        ui->w08->setVisible(false);
    }
    ui->w0c->setVisible(true);
    ui->w20->setVisible(false);
    ui->w24->setVisible(false);

    connect(MainWindow::instMainWindow, SIGNAL(sig_usbUnmount()), this, SLOT(slot_usbRemove()));
    connect(this, SIGNAL(sig_endUncompress()), this, SLOT(doEndUncompress()));
    QTimer::singleShot(20, this, SLOT(initWidget()));
}
