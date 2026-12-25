// Wave 39 ui-1400-w39
// Targets (4 unmatched functions, 1,386–1,576 B, 5,926 B total):
//   0x001766bc (1,386 B) _ZN14ShowBigPictureC1E7QStringP7QWidget
//   0x001a0960 (1,454 B) _ZN11MachineInfo14chooseLanguageE13Language_Type
//   0x0011fa30 (1,510 B) _ZN14UnloadFilament10initWidgetEv
//   0x000ce040 (1,576 B) _ZN7HotPlug16StartSearchUdiskEv

#include <QtCore/QByteArray>
#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QDirIterator>
#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QPoint>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTimer>
#include <QtCore/QTranslator>
#include <QtGui/QAbstractButton>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QFontMetrics>
#include <QtGui/QLabel>
#include <QtGui/QPixmap>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

#include <pthread.h>
#include <stdint.h>
#include <string>

#include "classes/MachineInfo.h"

enum dev_action_t {
    DEV_ADD = 0,
};

class HotPlug : public QObject {
    static const QMetaObject staticMetaObject;
public:
    pthread_t m_thread; // +0x08
    QString m_devName;  // +0x0c

    bool StartSearchUdisk();
    void usbNotifyEvent(QString _t1, dev_action_t _t2, QString _t3);
};

// External helpers
namespace ffsdk {
class FileManager {
public:
    FileManager(const std::string &path);
    ~FileManager();
    const std::string &fileName() const;
private:
    std::string m_fileName;
    pthread_t m_thread;
};
} // namespace ffsdk

enum Icon_Type {
    ICON_WARNING = 1,
};

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    ConfirmDialog(Icon_Type icon, QString text, QString btnText, QWidget *parent = 0);
};

class Config {
public:
    void setPrinterLanguage(const std::string &lang);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class LanguageDialog : public QObject {
public:
    static LanguageDialog *instLanguageDialog;
};

enum APIType {
    API_NONE = 0,
};

class SerialObject {
public:
    void setNozzleHeat(int temp);
    QString sendGcodeCmd(QString cmd, bool wait, APIType type, bool a, bool b);
};

bool mountDev(const QString &dev, QString &mountPath);

// Padding in .rodata so GCC emits ldr [pc] for __FUNCTION__ strings where stock does
static const char _w39_rodata_pad[4] = {1, 2, 3, 4};
const void *_use_w39_rodata_pad() { return _w39_rodata_pad; }

// Ui_ShowBigPicture (24 bytes; +0x10 receives setPixmap, +0x14 receives setText)
class Ui_ShowBigPicture {
public:
    QWidget *widget;        // +0x00
    QWidget *pad_04;        // +0x04
    QWidget *pad_08;        // +0x08
    QWidget *pad_0c;        // +0x0c
    QLabel *labelImage;     // +0x10
    QLabel *labelMessage;   // +0x14

    void setupUi(QDialog *parent);
};

class ShowBigPicture : public QDialog {
    static const QMetaObject staticMetaObject;
public:
    QString m_filePath;       // +0x14
    Ui_ShowBigPicture *ui;    // +0x18

    explicit ShowBigPicture(QString filePath, QWidget *parent = 0);
};

// UnloadFilament layout
namespace Ui {
class UnloadFilament {
public:
    QWidget *pad_00;              // +0x00
    QWidget *pad_04;              // +0x04
    QWidget *w_08;                // +0x08
    QLabel *tip;                  // +0x0c
    QToolButton *showFilamentType;// +0x10
    QWidget *w_14;                // +0x14
    QWidget *w_18;                // +0x18
    QWidget *w_1c;                // +0x1c
    QWidget *w_20;                // +0x20
    QToolButton *btn_24;          // +0x24
    QToolButton *btn_28;          // +0x28
    QToolButton *btn_2c;          // +0x2c
    QToolButton *btn_30;          // +0x30
    QToolButton *btn_34;          // +0x34
    QToolButton *btn_38;          // +0x38
    QToolButton *btn_3c;          // +0x3c
    QToolButton *btn_40;          // +0x40
    QToolButton *btn_44;          // +0x44
    QToolButton *btn_48;          // +0x48
    QWidget *w_4c;                // +0x4c
};
} // namespace Ui

class UnloadFilament : public QWidget {
    static const QMetaObject staticMetaObject;
public:
    Ui::UnloadFilament *ui; // +0x14
    QTimer *m_timer;        // +0x18
    SerialObject *m_serial; // +0x1c
    int m_temp;             // +0x20
    int m_step;             // +0x24
    int m_count;            // +0x28
    bool m_flag;            // +0x2c
    char pad_2d[3];         // +0x2d
    int m_pad30;            // +0x30
    int m_state;            // +0x34
    int m_progress;         // +0x38

    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    void initWidget();
};

// UNPROMOTED: FIRMWAREEXE 0x001766bc
// UNPROMOTED_SYMBOL: _ZN14ShowBigPictureC1E7QStringP7QWidget
ShowBigPicture::ShowBigPicture(QString filePath, QWidget *parent)
    : QDialog(parent)
    , m_filePath(filePath)
    , ui(new Ui_ShowBigPicture)
{
    qCritical() << "../source/dialog/showBigPicture.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);

    ui->labelImage->setPixmap(QPixmap(m_filePath).scaled(ui->labelImage->size()));

    QString path = m_filePath;
    ffsdk::FileManager fileManager(path.toStdString());
    QString fileName = QString(filePath).fromStdString(fileManager.fileName());
    QFont font;
    QFontMetrics fontMetrics(font);
    QFileInfo info(fileName);
    QString elided = fontMetrics.elidedText(info.fileName().trimmed(),
                                            Qt::ElideRight,
                                            ui->labelMessage->width());
    ui->labelMessage->setText(elided);
    update();

    connect(this, SIGNAL(sig_copyFailed()), this, SLOT(slot_copyFailed()));
    connect(this, SIGNAL(sig_copySuccessful()), this, SLOT(slot_copySuccessful()));
}

// UNPROMOTED: FIRMWAREEXE 0x001a0960
// UNPROMOTED_SYMBOL: _ZN11MachineInfo14chooseLanguageE13Language_Type
void MachineInfo::chooseLanguage(Language_Type type)
{
    QString lang;
    switch (type) {
    case LANG_ENGLISH:
        lang = "english";
        break;
    case LANG_CHINESE:
        lang = "chinese-cn";
        break;
    case LANG_GERMAN:
        lang = "german";
        break;
    case LANG_KOREAN:
        lang = "korean";
        break;
    case LANG_JAPANESE:
        lang = "japanese";
        break;
    case LANG_FRENCH:
        lang = "french";
        break;
    case LANG_SPANISH:
        lang = "spanish";
        break;
    case LANG_ITALIANO:
        lang = "italiano";
        break;
    case LANG_PORTUGUESE:
        lang = "portuguese";
        break;
    case LANG_TURKISH:
        lang = "turkish";
        break;
    case LANG_RUSSIAN:
        lang = "russian";
        break;
    case LANG_CHINESE_TRA:
        lang = "chinese-tra";
        break;
    case LANG_POLISH:
        lang = "polish";
        break;
    default:
        break;
    }

    getConfigFile()->configFile()->setPrinterLanguage(lang.toStdString());
    QString qmFilename = ":/res/language/firmware_" + lang + ".qm";
    qDebug() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "qmFilename=" << qmFilename;

    if (translator->load(qmFilename)) {
        QCoreApplication::installTranslator(translator);
        translationLabel();
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            ICON_WARNING,
            MachineInfo::tr("Language initialization failed.\nPlease try again!"),
            ConfirmDialog::tr("Ok"),
            0);
        ConfirmDialog::instConfirmDialog->setVisible(true);
    }

    disconnect(LanguageDialog::instLanguageDialog,
               SIGNAL(confirmLanguage(Language_Type)),
               this,
               SLOT(chooseLanguage(Language_Type)));
    initWidget();
}

// ADDRESS: FIRMWAREEXE 0x0011fa30
// SYMBOL: _ZN14UnloadFilament10initWidgetEv
void UnloadFilament::initWidget()
{
    qDebug() << "../source/UI/unloadFilament.cpp" << __FUNCTION__;
    ui->showFilamentType->setEnabled(true);
    m_flag = false;
    m_step = 0;
    m_count = 0;
    m_progress = 0;
    m_temp = 220;
    m_timer->stop();
    m_state = 0;

    ui->w_18->setStyleSheet("background-image: url(:/res/icon/filament/rightUnload.png);color:#FFFFFF");
    ui->showFilamentType->setText("PLA");
    ui->btn_34->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;}");
    ui->btn_44->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
    ui->btn_28->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
    ui->btn_24->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
    ui->btn_2c->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
    ui->btn_30->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
    ui->btn_40->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
    ui->btn_3c->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
    ui->btn_38->setStyleSheet("QToolButton{font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;}");
    ui->btn_48->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;background-image: url(:/res/icon/filament/custom.png);");

    ui->w_18->setVisible(false);
    ui->w_08->setVisible(false);
    ui->w_14->setVisible(true);
    ui->tip->setStyleSheet("color: #8EA2BF;font: 20px;");
    ui->tip->setText(tr("Select the filament, and then click [Start]."));
    ui->tip->setVisible(false);
    ui->w_1c->setVisible(true);
    ui->showFilamentType->setVisible(false);
    ui->w_20->setVisible(true);
    ui->w_4c->setVisible(false);

    m_serial->setNozzleHeat(0);
    m_serial->sendGcodeCmd("M82", true, API_NONE, false, false);
}

// UNPROMOTED: FIRMWAREEXE 0x000ce040
// UNPROMOTED_SYMBOL: _ZN7HotPlug16StartSearchUdiskEv
bool HotPlug::StartSearchUdisk()
{
    QRegExp rx("sd[a-z][1-9]");
    QDir dir("/dev");
    dir.setFilter(QDir::System);
    dir.setNameFilters(QStringList() << "sd*");

    QDirIterator it(dir);
    QString usbDev;
    QString mountPath;
    QString devPath;
    QString devName("");
    bool foundRaw = false;

    while (it.hasNext()) {
        it.next();
        devName = it.fileInfo().fileName();
        if (rx.indexIn(devName) != -1) {
            QString cap = rx.cap(0);
            if (!cap.isEmpty()) {
                if (mountDev(cap, mountPath)) {
                    QString path = QString("/dev/%1").arg(cap);
                    m_devName = mountPath;
                    emit usbNotifyEvent(path, dev_action_t(0), mountPath);
                }
            }
            foundRaw = false;
        } else {
            QRegExp rxRaw("(sd[a-z])");
            if (devName.indexOf(rxRaw) != -1) {
                foundRaw = true;
            }
        }
    }

    if (foundRaw) {
        if (!devName.isEmpty()) {
            if (mountDev(devName, mountPath)) {
                devPath = QString("/dev/%1").arg(devName);
                m_devName = mountPath;
                emit usbNotifyEvent(usbDev, dev_action_t(0), mountPath);
            }
        }
    }

    return true;
}
