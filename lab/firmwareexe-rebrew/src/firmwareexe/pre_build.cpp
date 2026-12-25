#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFileInfo>
#include <QtCore/QMap>
#include <QtCore/QMetaObject>
#include <QtCore/QRect>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTimer>
#include <QtGui/QApplication>
#include <QtGui/QCheckBox>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QGroupBox>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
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

enum ShowFilesFromWhere {
    SHOW_FILES_USB = 0,
    SHOW_FILES_LOCAL = 1
};

namespace ffsdk {
class FileManager {
public:
    static bool removeDir(const std::string &path, bool flag);
};
}

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad[0x1a9 - sizeof(QWidget)];
    bool m_bUsbMounted;
    float getBedRealTemp();
    float getNozzleRightRealTemp();
};

class Print : public QDialog {
public:
    static Print *instPrint;
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    explicit ConfirmDialog(Icon_Type icon, QString text, QString okText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString text);
private:
    uint8_t pad[0x18 - sizeof(QDialog)];
};

class Ui_PreBuild {
public:
    QWidget *dataWidget;
    QLabel *picture;
    QToolButton *copy;
    QToolButton *print;
    QToolButton *remove;
    QToolButton *close;
    QToolButton *boxLevel;
    QPushButton *btnBoxLevel;
    QToolButton *up;
    QToolButton *down;
    QWidget *onePagewidget;
    QLabel *showTatleTime;
    QLabel *labelUsedMaterial;
    QLabel *showUsedMaterial;
    QLabel *showFilamentType;
    QLabel *labelTatleTime;
    QLabel *labelLayerHight;
    QLabel *labelLayerTotal;
    QLabel *showLayerTotal;
    QLabel *showLayerHight;
    QLabel *labelFill;
    QLabel *showFill;
    QLabel *labelFilamentType;
    QLabel *showTatleTime_2;
    QLabel *labelPlateTemp;
    QLabel *showTatleTime_3;
    QLabel *labelNozzleTemp;

    void setupUi(QDialog *PreBuild);
    void retranslateUi(QDialog *PreBuild);
};


namespace Ui {
class PreBuild : public Ui_PreBuild {};
}

struct MFConfig {
    int id;
    QString a;
    QString b;
};

class PreBuild : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static PreBuild *instPreBuild;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    Ui::PreBuild *ui;
    ShowFilesFromWhere m_fromWhere;
    QString m_filePath;
    QString m_qstr20;
    QString m_qstr24;
    int m_count;
    QMap<int, MFConfig> m_map;
    uint8_t pad_30[0x64 - 0x30];
    int m_field64;
    QString m_qstr68;
    QString m_qstr6c;
    QString m_qstr70;
    QString m_qstr74;
    uint8_t pad_78[0x7c - 0x78];
    bool m_bLevel;

    PreBuild(ShowFilesFromWhere fromWhere, QString filePath, QWidget *parent = 0);
    virtual ~PreBuild();
    void sig_print(QString file, bool bLevel, int idx);
    void on_print_clicked();
    void slot_usbRemove();
    void initWidget();
    void startPthreadUncompress();
    void getFileInfo();
};

PreBuild *PreBuild::instPreBuild = 0;

// ADDRESS: FIRMWAREEXE 0x00035edc
// SYMBOL: _GLOBAL__sub_I__ZN8PreBuild12instPreBuildE
void _pre_build_init_anchor() {}

// ADDRESS: FIRMWAREEXE 0x00099ad8
// SYMBOL: _ZN8PreBuild16on_print_clickedEv
void PreBuild::on_print_clicked() {
    float bedTemp = MainWindow::instMainWindow->getBedRealTemp();
    float nozzleTemp = MainWindow::instMainWindow->getNozzleRightRealTemp();
    int nTemp = (int)nozzleTemp;
    QString errMsg = "";
    if ((int)bedTemp < -10) {
        errMsg = tr("Platform temperature error !") + "\n";
    }
    if (nTemp < -10) {
        errMsg += tr("Extruder temperature error !");
    }
    if (!errMsg.isEmpty()) {
        if (ConfirmDialog::instConfirmDialog == 0) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, errMsg, ConfirmDialog::tr("Ok"), 0);
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, errMsg);
        }
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (Print::instPrint != 0) {
        QString msg = tr("The printer is printing.");
        if (ConfirmDialog::instConfirmDialog == 0) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, msg, ConfirmDialog::tr("Ok"), 0);
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
        }
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    hide();
    int idx = -1;
    if (m_field64 != -1) {
        idx = m_map.value(m_field64).id;
    }
    sig_print(m_filePath, m_bLevel, idx);
    close();
}

// ADDRESS: FIRMWAREEXE 0x0009f310
// SYMBOL: _ZN8PreBuild10initWidgetEv
void PreBuild::initWidget() {
    QString suffix = m_filePath.split("/").last().split('.').last().trimmed();
    if (suffix == "3mf") {
        startPthreadUncompress();
        return;
    }
    getFileInfo();
}
