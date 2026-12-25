#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>
#include <string>
#include <vector>
#include <iostream>
#include <unistd.h>

#include <QtCore/QByteArray>
#include <QtCore/QCoreApplication>
#include <QtCore/QCryptographicHash>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QPair>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QCheckBox>
#include <QtGui/QDialog>
#include <QtGui/QFontMetrics>
#include <QtGui/QGroupBox>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPixmap>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

class QDebug {
    struct Stream {
        Stream(QtMsgType t) : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    inline QDebug &operator<<(const char *t) { stream->ts << QString::fromAscii(t); return maybeSpace(); }
    inline QDebug &operator<<(char t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(unsigned int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << '"' << t << '"'; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }
inline QDebug qWarning() { return QDebug(QtWarningMsg); }
inline QDebug qCritical() { return QDebug(QtCriticalMsg); }

static const QString ICON_PATH = ":/res/icon/";
static uint32_t s_p0, s_p1, s_p2;

namespace mqtt {
static const std::string VERSION_STR = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
}

extern void *pthreadUncompress(void *);
extern QPixmap readFileGetPixmap(const QString &path, int width, int height, bool flag);

namespace ffsdk {
enum FileType {
    TYPE_NONE = 0,
    TYPE_FILE = 1,
    TYPE_DIR = 2
};

struct FileInfo {
    FileType type;      // +0x00
    unsigned int size;  // +0x04
    long mtime;         // +0x08
    std::string name;   // +0x0c
    std::string user;   // +0x10
};

class FileManager {
public:
    static std::string fileName(const std::string &path);
    static int remove(const std::string &path);
    static int removeDir(const std::string &path, bool keepRoot);
};
} // namespace ffsdk

enum ShowFilesFromWhere {
    SHOW_FILES_USB = 0,
    SHOW_FILES_LOCAL = 1,
    SHOW_FILES_QUEUE = 2
};

enum Icon_Type {
    ICON_TYPE_0 = 0,
    ICON_TYPE_1 = 1,
    ICON_TYPE_2 = 2
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    void *ui; // +0x14 (sizeof(ConfirmDialog) = 0x18 = 24)
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
};

class SelectDialog : public QDialog {
public:
    static SelectDialog *instSelectDialog;
    void *ui; // +0x14 (sizeof(SelectDialog) = 0x18 = 24)
    SelectDialog(Icon_Type icon, QString msg, QString yesText, QString noText, QWidget *parent = 0);
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    uint8_t pad[0x28 - sizeof(QDialog)];
    WaitMovieDialog(QString msg, QWidget *parent = 0);
};

class UncompressDialog : public QDialog {
public:
    static UncompressDialog *instUncompressDialog;
    uint8_t pad[0x28 - sizeof(QDialog)];
    UncompressDialog(QString msg, QWidget *parent = 0);
    void setLabelText(QString msg);
};

class ProgressDialog : public QDialog {
public:
    static ProgressDialog *instProgressDialog;
    void setValue(int val);
};

class PreBuild : public QDialog {
public:
    static PreBuild *instPreBuild;
    uint8_t pad[0x80 - sizeof(QDialog)];
    PreBuild(ShowFilesFromWhere fromWhere, QString fileName, QWidget *parent = 0);
};

class Print : public QDialog {
public:
    static Print *instPrint;
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad[0x1a9 - sizeof(QWidget)];
    bool m_bUsbExist; // +0x1a9

    void mainUploadFileList();
    void showPrintWidget(QString fileName, bool flag1, bool flag2, int type);
    QString getPrintFileName();
};

class Ui_ShowFileList {
public:
    QWidget *widget;
    QWidget *widgetFile;
    QLabel *label2;
    QCheckBox *box2;
    QToolButton *tbtn2;
    QCheckBox *box5;
    QToolButton *back;
    QToolButton *tbtn3;
    QToolButton *tbtn4;
    QToolButton *tbtn5;
    QCheckBox *printed2;
    QLabel *label3;
    QLabel *label6;
    QCheckBox *box3;
    QCheckBox *printed4;
    QToolButton *tbtn1;
    QCheckBox *printed3;
    QCheckBox *box6;
    QLabel *label4;
    QLabel *label5;
    QCheckBox *printed6;
    QLabel *label1;
    QCheckBox *box1;
    QCheckBox *box4;
    QToolButton *tbtn6;
    QCheckBox *printed1;
    QCheckBox *printed5;
    QWidget *pageWidget;
    QToolButton *label;
    QToolButton *up;
    QToolButton *down;
    QGroupBox *groupBox;
    QToolButton *select;
    QToolButton *listChara;
    QToolButton *listTime;
    QGroupBox *groupBox2;
    QToolButton *selectCancel;
    QToolButton *deleteBtn;
    QToolButton *copyBtn;
    QToolButton *selectAllBtn;
    QWidget *widget_2;
    QToolButton *local;
    QToolButton *usb;
    void setupUi(QDialog *ShowFileList);
};

class ShowFileList : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ShowFileList *instShowFileList;

    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    ShowFileList(ShowFilesFromWhere fromWhere, QWidget *parent = 0);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~ShowFileList();

    QList<QString> m_selectedList;              // +0x14
    QList<QPair<QString, QString> > m_pairList; // +0x18
    QStringList m_printedList;                  // +0x1c
    std::vector<ffsdk::FileInfo> m_queue;       // +0x20
    ShowFilesFromWhere m_fromWhere;             // +0x2c
    bool m_bUsbRemoving;                        // +0x30
    bool m_flag31;                              // +0x31
    bool m_bSubDir;                             // +0x32
    bool m_bPreBuildCopy;                       // +0x33
    int m_printType;                            // +0x34
    QString m_curPath;                          // +0x38
    bool m_flag3c;                              // +0x3c
    bool m_flag3d;                              // +0x3d
    uint8_t pad_3e[2];                          // +0x3e
    Ui_ShowFileList *ui;                        // +0x40
    QToolButton *m_clickBtns[6];                // +0x44
    QLabel *m_bgFrames[6];                      // +0x5c
    QCheckBox *m_checkBox[6];                   // +0x74
    QCheckBox *m_printedBox[6];                 // +0x8c
    std::vector<ffsdk::FileInfo> m_queueA;      // +0xa4
    std::vector<ffsdk::FileInfo> m_queueB;      // +0xb0
    int m_sortType;                             // +0xbc
    QString m_diskPath;                         // +0xc0
    int m_totalFiles;                           // +0xc4
    int m_curPage;                              // +0xc8
    int m_totalPages;                           // +0xcc
    int m_copyTotalSize;                        // +0xd0
    int m_copyFinishSize;                       // +0xd4
    bool m_bSelectMode;                         // +0xd8
    bool m_bSelectAll;                          // +0xd9
    uint8_t pad_da[2];                          // +0xda

    void disableBox();
    void visibleBox(bool visible);
    void selectBox(bool checked);
    void visibleBtn(bool visible);
    void slot_click_btn_pressed();
    void slot_click_btn_released();
    void showFileBusyDialog();
    void showWidget();
    QString DatetimeToString(long datetime);
    QString currentRootPath();
    QString copyDestRoot();
    void oneButtonDialogShow(QString msg, QString btnText);
    void on_listTime_pressed();
    void on_listTime_released();
    void on_listChara_pressed();
    void on_listChara_released();
    void on_select_clicked();
    void slot_copyFail();
    void on_selectCancel_clicked();
    void refreshCheckBox(int index, const QString &name);
    void on_selectAllBtn_clicked();
    void getQueueListFile(std::vector<ffsdk::FileInfo> &out);
    void initRecord();
    void slot_usbRemove();
    void startPthreadUncompress();
    void endUncompress();
    void preBuildCopy(QString file);
    void preBuildPrint(QString fileName, bool flag, int type);
    void copyFail();
    void copySuccessful();
    void slot_copySuccessful();
    void copyProcess(int cur, int total);
    void startUncompress();
    void prepareShowWidget();
    void initSearchFileList();
    void initLocalFileWidget();
    void delayClose();
    void on_local_clicked();
    void initUsbFileWidget();
    void flashUDiskFileList(bool);
    void on_usb_clicked();
    void initReview(ShowFilesFromWhere fromWhere);
    void resetView();
    void on_back_clicked();
    void refreshAfterDelete();
    void preBuildRemove(QString file);
    void on_listTime_clicked();
    void on_listChara_clicked();
    void doEndUncompress();
    QString getMd5(QString filePath);

    void showFileMsgToWidget();
    void sig_endUncompress();
    void sig_copyFail();
    void sig_copySuccessful();
    void getDiskFileList(QString path);
    void on_copyBtn_clicked();
    void on_deleteBtn_clicked();
    int removeSelectItem(const QString &path);
    void slot_click_btn_clicked();
    void on_up_pressed();
};

ShowFileList *ShowFileList::instShowFileList = 0;

static const char *__attribute__((used)) s_rodata_anchor() { if (ICON_PATH.size()) { s_p0 = 1; s_p1 = 2; s_p2 = 3; } return __func__; }

// CONTEXT-ONLY (0x00067904 _ZN12ShowFileList10disableBoxEv)
void ShowFileList::disableBox()
{
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setEnabled(false);
    }
}

// CONTEXT-ONLY (0x00067920 _ZN12ShowFileList10visibleBoxEb)
void ShowFileList::visibleBox(bool visible)
{
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setVisible(visible);
    }
}

// CONTEXT-ONLY (0x00067940 _ZN12ShowFileList9selectBoxEb)
void ShowFileList::selectBox(bool checked)
{
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setChecked(checked);
    }
}

// CONTEXT-ONLY (0x0006795c _ZN12ShowFileList10visibleBtnEb)
void ShowFileList::visibleBtn(bool visible)
{
    for (int i = 0; i < 6; ++i) {
        m_clickBtns[i]->setVisible(visible);
        m_bgFrames[i]->setVisible(visible);
    }
}

// CONTEXT-ONLY (0x00067988 _ZN12ShowFileList22slot_click_btn_pressedEv)
void ShowFileList::slot_click_btn_pressed()
{
    QToolButton *btn = (QToolButton *)sender();
    for (int i = 0; i < 6; ++i) {
        if (btn == m_clickBtns[i]) {
            btn->setStyleSheet("background-color: #343434;border:0px ;font: 20px;border-top-right-radius:5px;border-top-left-radius:5px;border-bottom-right-radius:0px;border-bottom-left-radius:0px;");
            m_bgFrames[i]->setStyleSheet("border:0px solid;background-color: #343434;color:#FFFFFF;font:16px;border-bottom-right-radius:5px;border-bottom-left-radius:5px;border-top-right-radius:0px;border-top-left-radius:0px;");
        }
    }
}

// CONTEXT-ONLY (0x00067a34 _ZN12ShowFileList23slot_click_btn_releasedEv)
void ShowFileList::slot_click_btn_released()
{
    for (int i = 0; i < 6; ++i) {
        m_clickBtns[i]->setStyleSheet("background-color: #3E3E3E;border:0px ;font: 20px;border-top-right-radius:5px;border-top-left-radius:5px;border-bottom-right-radius:0px;border-bottom-left-radius:0px;");
        m_bgFrames[i]->setStyleSheet("border:0px solid;background-color: #3E3E3E;color:#FFFFFF;font:16px;border-bottom-right-radius:5px;border-bottom-left-radius:5px;border-top-right-radius:0px;border-top-left-radius:0px;");
    }
}

// CONTEXT-ONLY (0x00067acc _ZN12ShowFileList18showFileBusyDialogEv)
void ShowFileList::showFileBusyDialog() {
    QString msg = tr("Printing,operation not allowed.");
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText(ICON_TYPE_1, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_1, QString(msg), ConfirmDialog::tr("Ok"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
}

// CONTEXT-ONLY (0x00067be4 _ZN12ShowFileList10showWidgetEv)
void ShowFileList::showWidget()
{
    setVisible(true);
}

// CONTEXT-ONLY (0x00067bec _ZN12ShowFileList16DatetimeToStringEl)
QString ShowFileList::DatetimeToString(long datetime)
{
    time_t tt = (time_t)datetime;
    char month[4];
    char day[4];
    char hour[4];
    char minute[4];
    char second[4];
    char year[8];
    char result[20];
    tm *t = localtime(&tt);
    int y = t->tm_year + 1900;
    int mo = t->tm_mon + 1;
    int d = t->tm_mday;
    int h = t->tm_hour;
    int mi = t->tm_min;
    int s = t->tm_sec;
    sprintf(year, "%d", y);
    sprintf(month, "%d", mo);
    sprintf(day, "%d", d);
    sprintf(hour, "%d", h);
    sprintf(minute, "%d", mi);
    if (minute[1] == '\0') {
        char c = minute[0];
        minute[2] = minute[1];
        minute[0] = '0';
        minute[1] = c;
    }
    sprintf(second, "%d", s);
    if (second[1] == '\0') {
        char c = second[0];
        second[2] = second[1];
        second[0] = '0';
        second[1] = c;
    }
    sprintf(result, "%s-%s-%s %s:%s:%s", year, month, day, hour, minute, second);
    return QString(result);
}

// CONTEXT-ONLY (0x00067ce0 _ZN12ShowFileList15currentRootPathEv)
QString ShowFileList::currentRootPath()
{
    if (m_fromWhere == 2)
        return QString("/data");
    if (m_fromWhere == 0)
        return QString("/mnt");
    return QString("/usr/data");
}

// CONTEXT-ONLY (0x00067d2c _ZN12ShowFileList12copyDestRootEv)
QString ShowFileList::copyDestRoot()
{
    if (m_fromWhere == 1)
        return QString("/mnt");
    if (m_fromWhere == 0)
        return QString("/usr/data");
    return QString("");
}

// CONTEXT-ONLY (0x00067d78 _ZN12ShowFileList19oneButtonDialogShowE7QStringS0_)
void ShowFileList::oneButtonDialogShow(QString msg, QString btnText)
{
    if (ConfirmDialog::instConfirmDialog == 0) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_1, msg, btnText, 0);
    } else {
        ConfirmDialog::instConfirmDialog->setLabelText(ICON_TYPE_1, msg);
    }
    ConfirmDialog::instConfirmDialog->show();
    repaint();
    QCoreApplication::processEvents();
}

// CONTEXT-ONLY (0x00067e68 _ZN12ShowFileList19on_listTime_pressedEv)
void ShowFileList::on_listTime_pressed()
{
    if (m_sortType == 2) {
        ui->listTime->setIcon(QIcon(ICON_PATH + "build/timeA_c.png"));
    } else if (m_sortType == 3) {
        ui->listTime->setIcon(QIcon(ICON_PATH + "build/timeD_c.png"));
    } else {
        ui->listTime->setIcon(QIcon(ICON_PATH + "build/timeD_c.png"));
    }
}

// CONTEXT-ONLY (0x00068020 _ZN12ShowFileList20on_listTime_releasedEv)
void ShowFileList::on_listTime_released()
{
}

// CONTEXT-ONLY (0x00068024 _ZN12ShowFileList20on_listChara_pressedEv)
void ShowFileList::on_listChara_pressed()
{
    if (m_sortType == 0) {
        ui->listChara->setIcon(QIcon(ICON_PATH + "build/charA_c.png"));
    } else if (m_sortType == 1) {
        ui->listChara->setIcon(QIcon(ICON_PATH + "build/charD_c.png"));
    } else {
        ui->listChara->setIcon(QIcon(ICON_PATH + "build/charD_c.png"));
    }
}

// CONTEXT-ONLY (0x000681e0 _ZN12ShowFileList21on_listChara_releasedEv)
void ShowFileList::on_listChara_released()
{
}

// UNPROMOTED: FIRMWAREEXE 0x000681e4
// UNPROMOTED_SYMBOL: _ZN12ShowFileList17on_select_clickedEv
void ShowFileList::on_select_clicked()
{
    ui->selectAllBtn->setStyleSheet(
        "border:0px;background-image: url(:/res/icon/build/select.png);background-repeat: no-repeat;background-position: center;");
    m_bSelectMode = !m_bSelectMode;
    if (m_bSelectMode) {
        for (int i = 0; i < 6; ++i) {
            m_checkBox[i]->setChecked(false);
        }
        ui->groupBox->setVisible(false);
        ui->groupBox2->setVisible(true);
        int start = m_curPage * 6;
        int count = m_totalFiles - start;
        if (count > 6) {
            count = 6;
        } else if (count < 0) {
            return;
        } else if (count == 0) {
            return;
        }
        for (int i = 0; i < count; ++i) {
            m_checkBox[i]->setVisible(m_clickBtns[i]->isVisible());
        }
    } else {
        ui->groupBox->setVisible(true);
        ui->groupBox2->setVisible(false);
    }
}

// CONTEXT-ONLY (0x000682dc _ZN12ShowFileList13slot_copyFailEv)
void ShowFileList::slot_copyFail()
{
    m_selectedList.clear();
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->hide();
    }
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setChecked(false);
    }
    m_bSelectMode = false;
    ui->groupBox->show();
    ui->groupBox2->hide();
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    if (ConfirmDialog::instConfirmDialog == 0) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_1, tr("Copy failed, please try again."), tr("Ok"), 0);
    } else {
        ConfirmDialog::instConfirmDialog->setLabelText(ICON_TYPE_1, tr("Copy failed, please try again."));
    }
    ConfirmDialog::instConfirmDialog->show();
    QCoreApplication::processEvents();
    MainWindow::instMainWindow->mainUploadFileList();
    update();
}

// CONTEXT-ONLY (0x00068420 _ZN12ShowFileList23on_selectCancel_clickedEv)
void ShowFileList::on_selectCancel_clicked()
{
    ui->selectAllBtn->setStyleSheet("border:0px;background-image: url(:/res/icon/build/select.png);background-repeat: no-repeat;background-position: center;");
    ui->groupBox->show();
    ui->groupBox2->hide();
    m_bSelectMode = false;
    m_selectedList.clear();
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->hide();
    }
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setChecked(false);
    }
}

// CONTEXT-ONLY (0x000684c4 _ZN12ShowFileList15refreshCheckBoxEiRK7QString)
void ShowFileList::refreshCheckBox(int idx, const QString &name)
{
    if ((unsigned int)idx > 5)
        return;
    if (!m_bSelectMode) {
        m_checkBox[idx]->setVisible(false);
        return;
    }
    m_checkBox[idx]->setChecked(m_selectedList.indexOf(name) >= 0);
    m_checkBox[idx]->setVisible(true);
}

// CONTEXT-ONLY (0x00068508 _ZN12ShowFileList23on_selectAllBtn_clickedEv)
void ShowFileList::on_selectAllBtn_clicked()
{
    if (m_bSelectAll) {
        m_bSelectAll = false;
        for (int i = 0; i < 6; ++i) {
            m_checkBox[i]->setChecked(false);
        }
        m_selectedList.clear();
        ui->selectAllBtn->setStyleSheet("border:0px;background-image: url(:/res/icon/build/select.png);background-repeat: no-repeat;background-position: center;");
    } else {
        m_bSelectAll = true;
        m_selectedList.clear();
        for (unsigned int i = 0; i < m_queue.size(); ++i) {
            if (m_queue[i].type == ffsdk::TYPE_FILE || m_queue[i].type == ffsdk::TYPE_DIR) {
                QString tmp;
                m_selectedList.append(QString::fromStdString(m_queue[i].name));
            }
        }
        for (int i = 0; i < 6; ++i) {
            m_checkBox[i]->setChecked(true);
        }
        ui->selectAllBtn->setStyleSheet("border:0px;background-image: url(:/res/icon/build/select_c.png);background-repeat: no-repeat;background-position: center;");
    }
    update();
}

// CONTEXT-ONLY (0x00068688 _ZN12ShowFileList16getQueueListFileERSt6vectorIN5ffsdk8FileInfoESaIS2_EE)
void ShowFileList::getQueueListFile(std::vector<ffsdk::FileInfo> &out)
{
    out = m_queue;
}

// CONTEXT-ONLY (0x00068694 _ZN12ShowFileListD1Ev)
ShowFileList::~ShowFileList()
{
    qCritical() << "../source/UI/showFileList.cpp" << "~ShowFileList";
    m_queue.clear();
    m_selectedList.clear();
    for (int i = 0; i < 6; ++i) {
        delete m_checkBox[i];
        delete m_clickBtns[i];
        delete m_printedBox[i];
    }
    if (instShowFileList != 0) {
        instShowFileList = 0;
    }
    disconnect(MainWindow::instMainWindow, SIGNAL(sig_usbUnmount()), this, SLOT(slot_usbRemove()));
    delete ui;
}

// CONTEXT-ONLY (0x00068b08 _ZN12ShowFileList10initRecordEv)
void ShowFileList::initRecord()
{
    qDebug() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    m_printedList.clear();
}

// CONTEXT-ONLY (0x00068c14 _ZN12ShowFileList14slot_usbRemoveEv)
void ShowFileList::slot_usbRemove()
{
    qCritical() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    if (m_fromWhere == SHOW_FILES_USB) {
        if (m_bUsbRemoving) {
            m_bUsbRemoving = false;
        } else {
            QTimer::singleShot(200, this, SLOT(delayClose()));
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x00068d3c
// SYMBOL: _ZN12ShowFileList22startPthreadUncompressEv
void ShowFileList::startPthreadUncompress()
{
    QString text = tr("Extracting file,please wait...");
    if (UncompressDialog::instUncompressDialog == NULL) {
        UncompressDialog::instUncompressDialog = new UncompressDialog(text, NULL);
    } else {
        UncompressDialog::instUncompressDialog->setLabelText(text);
    }
    UncompressDialog::instUncompressDialog->show();
    repaint();
    QCoreApplication::processEvents();
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x400000);
    if (pthread_create(&tid, &attr, pthreadUncompress, this) != 0) {
        qCritical() << "../source/UI/showFileList.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/showFileList.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// CONTEXT-ONLY (0x00069020 _ZN12ShowFileList13endUncompressEv)
void ShowFileList::endUncompress()
{
    qCritical() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    sig_endUncompress();
}

// CONTEXT-ONLY (0x0006a2fc _ZN12ShowFileList12preBuildCopyE7QString)
void ShowFileList::preBuildCopy(QString file)
{
    QObject::disconnect(PreBuild::instPreBuild, "2sig_print(QString,bool,int)", this, "1preBuildPrint(QString,bool,int)");
    QObject::disconnect(PreBuild::instPreBuild, "2sig_copy(QString)", this, "1preBuildCopy(QString)");
    QObject::disconnect(PreBuild::instPreBuild, "2sig_remove(QString)", this, "1preBuildRemove(QString)");
    m_bPreBuildCopy = true;
    m_selectedList.clear();
    m_selectedList.append(file);
    on_copyBtn_clicked();
}

// CONTEXT-ONLY (0x0006a374 _ZN12ShowFileList13preBuildPrintE7QStringbi)
void ShowFileList::preBuildPrint(QString fileName, bool flag, int type)
{
    m_flag3c = flag;
    disconnect(PreBuild::instPreBuild, SIGNAL(sig_print(QString,bool,int)), this, SLOT(preBuildPrint(QString,bool,int)));
    disconnect(PreBuild::instPreBuild, SIGNAL(sig_copy(QString)), this, SLOT(preBuildCopy(QString)));
    disconnect(PreBuild::instPreBuild, SIGNAL(sig_remove(QString)), this, SLOT(preBuildRemove(QString)));
    if (m_fromWhere == SHOW_FILES_USB) {
        m_bSubDir = true;
        m_bPreBuildCopy = true;
        m_printType = type;
        m_curPath = fileName;
        m_selectedList.clear();
        m_selectedList.append(fileName);
        on_copyBtn_clicked();
    } else {
        m_bSubDir = false;
        m_curPath = "";
        MainWindow::instMainWindow->showPrintWidget(fileName, m_flag3c, true, type);
    }
}

// CONTEXT-ONLY (0x0006a4a4 _ZN12ShowFileList8copyFailEv)
void ShowFileList::copyFail()
{
    qCritical() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    m_bSubDir = false;
    m_bPreBuildCopy = false;
    m_curPath = "";
    sig_copyFail();
}

// CONTEXT-ONLY (0x0006a5ec _ZN12ShowFileList14copySuccessfulEv)
void ShowFileList::copySuccessful()
{
    qCritical() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    m_bPreBuildCopy = false;
    sig_copySuccessful();
}

// UNPROMOTED: FIRMWAREEXE 0x0006a6fc
// UNPROMOTED_SYMBOL: _ZN12ShowFileList19slot_copySuccessfulEv
void ShowFileList::slot_copySuccessful()
{
    qCritical() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    m_selectedList.clear();
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setVisible(false);
    }
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setChecked(false);
    }
    m_bSelectMode = false;
    ui->groupBox->setVisible(true);
    ui->groupBox2->setVisible(false);
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    if (m_bSubDir) {
        m_bSubDir = false;
        QString dst = QString("/data") + "/" + QFileInfo(m_curPath).fileName();
        qDebug() << "Print from USB name: " << dst;
        MainWindow::instMainWindow->showPrintWidget(dst, m_flag3c, true, m_printType);
    } else {
        if (ConfirmDialog::instConfirmDialog != 0) {
            ConfirmDialog::instConfirmDialog->setLabelText(ICON_TYPE_2, tr("Copied"));
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_2, tr("Copied"), tr("Ok"), 0);
        }
        ConfirmDialog::instConfirmDialog->setVisible(true);
        QCoreApplication::processEvents();
    }
    MainWindow::instMainWindow->mainUploadFileList();
    update();
}

// CONTEXT-ONLY (0x0006aa7c _ZN12ShowFileList11copyProcessEii)
void ShowFileList::copyProcess(int cur, int total)
{
    if (cur == total) {
        m_copyFinishSize += cur;
        if (ProgressDialog::instProgressDialog != 0) {
            ProgressDialog::instProgressDialog->setValue(m_copyFinishSize);
        }
        qDebug() << "../source/UI/showFileList.cpp" << "Copy file finish: " << m_copyFinishSize << " totalSize:" << m_copyTotalSize;
    } else {
        if (ProgressDialog::instProgressDialog != 0) {
            ProgressDialog::instProgressDialog->setValue(m_copyFinishSize + cur);
        }
    }
}

// CONTEXT-ONLY (0x0006ac68 _Z20CopyProgressCBResultii)
void CopyProgressCBResult(int a, int b)
{
    ShowFileList::instShowFileList->copyProcess(a, b);
}

// CONTEXT-ONLY (0x0006bd7c _Z17pthreadUncompressPv)
void *pthreadUncompress(void *arg)
{
    ShowFileList *s = static_cast<ShowFileList *>(arg);
    qCritical() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    s->startUncompress();
    s->endUncompress();
    return NULL;
}

// CONTEXT-ONLY (0x0006cb3c _ZN12ShowFileList17prepareShowWidgetEv)
void ShowFileList::prepareShowWidget()
{
    if (m_fromWhere == SHOW_FILES_QUEUE) {
        for (unsigned int i = 0; i < m_queue.size(); ++i) {
            if (m_printedList.contains(QString().fromStdString(m_queue[i].name))) {
                m_queueA.push_back(m_queue[i]);
            } else {
                m_queueB.push_back(m_queue[i]);
            }
        }
        m_queue.clear();
        for (unsigned int i = 0; i < m_queueB.size(); ++i) {
            m_queue.push_back(m_queueB[i]);
        }
    }
    ui->pageWidget->show();
    m_totalFiles = m_queue.size();
    m_totalPages = (m_totalFiles - 1) / 6 + 1;
    ui->label->setText("1/" + QString::number(m_totalPages));
    if (m_totalPages == 1) {
        ui->up->setEnabled(false);
        ui->down->setEnabled(false);
    } else {
        ui->up->setEnabled(false);
        ui->down->setEnabled(true);
    }
    showFileMsgToWidget();
    if (UncompressDialog::instUncompressDialog != 0) {
        UncompressDialog::instUncompressDialog->hide();
        UncompressDialog::instUncompressDialog->close();
        UncompressDialog::instUncompressDialog = 0;
    }
}

// UNPROMOTED: FIRMWAREEXE 0x0006de54
// UNPROMOTED_SYMBOL: _ZN12ShowFileList18initSearchFileListEv
void ShowFileList::initSearchFileList()
{
    qDebug() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    m_sortType = 2;
    ui->back->setVisible(false);
    ui->listTime->setIcon(QIcon(ICON_PATH + "build/timeD_c.png"));
    ui->listChara->setIcon(QIcon(ICON_PATH + "build/charA.png"));
    m_curPage = 0;
    m_totalPages = 0;
    m_totalFiles = 0;
    m_copyTotalSize = 0;
    m_copyFinishSize = 0;
    m_bSelectMode = false;
    m_bSelectAll = false;
    m_bUsbRemoving = false;
    m_flag31 = false;
    m_pairList.clear();
    ui->selectAllBtn->setStyleSheet("border:0px;background-image: url(:/res/icon/build/select.png);background-repeat: no-repeat;background-position: center;");
    ui->groupBox->setVisible(true);
    ui->groupBox2->setVisible(false);
    m_bSelectMode = false;
    m_selectedList.clear();
    ui->up->setEnabled(false);
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setEnabled(false);
    }
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setVisible(false);
    }
    if (m_fromWhere == SHOW_FILES_LOCAL) {
        m_diskPath = "/data";
        ui->listChara->setVisible(true);
        ui->listTime->setVisible(true);
    } else if (m_fromWhere == SHOW_FILES_USB) {
        m_diskPath = "/media";
        ui->listChara->setVisible(true);
        ui->listTime->setVisible(true);
    } else {
        m_diskPath = "/data";
        ui->listChara->setVisible(true);
        ui->listTime->setVisible(true);
    }
    getDiskFileList(m_diskPath);
}

// CONTEXT-ONLY (0x0006e174 _ZN12ShowFileList19initLocalFileWidgetEv)
void ShowFileList::initLocalFileWidget()
{
    ui->local->setStyleSheet("background-image: url(:/res/icon/build/local_c.png);border:0px;background-color: #3E3E3E;border-bottom:2px solid #328DF8;");
    ui->usb->setStyleSheet("background-image: url(:/res/icon/build/usb.png);background-color: #3E3E3E;border:0px;border-bottom:2px solid rgb(85, 87, 83);");
    m_fromWhere = SHOW_FILES_LOCAL;
    m_bSubDir = false;
    m_curPath = "";
    initSearchFileList();
}

// CONTEXT-ONLY (0x0006e24c _ZN12ShowFileListC1E18ShowFilesFromWhereP7QWidget)
ShowFileList::ShowFileList(ShowFilesFromWhere fromWhere, QWidget *parent)
    : QDialog(parent), m_fromWhere(fromWhere), ui(new Ui_ShowFileList)
{
    qCritical() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    m_bSubDir = false;
    m_flag3d = false;
    m_bPreBuildCopy = false;
    m_bSelectAll = false;
    instShowFileList = this;
    m_curPath = "";
    m_flag3c = false;
    m_clickBtns[0] = ui->tbtn1;
    m_clickBtns[1] = ui->tbtn2;
    m_clickBtns[2] = ui->tbtn3;
    m_clickBtns[3] = ui->tbtn4;
    m_clickBtns[4] = ui->tbtn5;
    m_clickBtns[5] = ui->tbtn6;
    m_checkBox[0] = ui->box1;
    m_checkBox[1] = ui->box2;
    m_checkBox[2] = ui->box3;
    m_checkBox[3] = ui->box4;
    m_checkBox[4] = ui->box5;
    m_checkBox[5] = ui->box6;
    m_printedBox[0] = ui->printed1;
    m_printedBox[1] = ui->printed2;
    m_printedBox[2] = ui->printed3;
    m_printedBox[3] = ui->printed4;
    m_printedBox[4] = ui->printed5;
    m_printedBox[5] = ui->printed6;
    m_bgFrames[0] = ui->label1;
    m_bgFrames[1] = ui->label2;
    m_bgFrames[2] = ui->label3;
    m_bgFrames[3] = ui->label4;
    m_bgFrames[4] = ui->label5;
    m_bgFrames[5] = ui->label6;
    for (int i = 0; i < 6; ++i) {
        m_printedBox[i]->hide();
        m_clickBtns[i]->setIconSize(QSize(140, 110));
        m_clickBtns[i]->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        m_clickBtns[i]->setStyleSheet("background-color: #3E3E3E;border:0px ;font: 20px;border-top-right-radius:5px;border-top-left-radius:5px;border-bottom-right-radius:0px;border-bottom-left-radius:0px;");
        m_bgFrames[i]->setStyleSheet("border:0px solid;background-color: #3E3E3E;color:#FFFFFF;font:16px;border-bottom-right-radius:5px;border-bottom-left-radius:5px;border-top-right-radius:0px;border-top-left-radius:0px;");
        connect(m_clickBtns[i], SIGNAL(pressed()), this, SLOT(slot_click_btn_pressed()));
        connect(m_clickBtns[i], SIGNAL(released()), this, SLOT(slot_click_btn_released()));
        connect(m_clickBtns[i], SIGNAL(clicked()), this, SLOT(slot_click_btn_clicked()));
    }
    ui->groupBox->move(420, -2);
    ui->groupBox2->move(420, -2);
    ui->groupBox->show();
    ui->groupBox2->hide();
    ui->pageWidget->hide();
    connect(MainWindow::instMainWindow, SIGNAL(sig_usbUnmount()), this, SLOT(slot_usbRemove()));
    connect(this, SIGNAL(sig_copySuccessful()), this, SLOT(slot_copySuccessful()));
    connect(this, SIGNAL(sig_copyFail()), this, SLOT(slot_copyFail()));
    connect(this, SIGNAL(sig_endUncompress()), this, SLOT(doEndUncompress()));
    initLocalFileWidget();
}

// CONTEXT-ONLY (0x0006e698 _ZN12ShowFileList10delayCloseEv)
void ShowFileList::delayClose()
{
    initLocalFileWidget();
}

// CONTEXT-ONLY (0x0006e69c _ZN12ShowFileList16on_local_clickedEv)
void ShowFileList::on_local_clicked()
{
    initLocalFileWidget();
    ui->groupBox->setVisible(true);
    ui->groupBox2->setVisible(false);
}

// CONTEXT-ONLY (0x0006e6c4 _ZN12ShowFileList17initUsbFileWidgetEv)
void ShowFileList::initUsbFileWidget()
{
    ui->local->setStyleSheet("background-image: url(:/res/icon/build/local.png);background-color: #3E3E3E;border:0px;border-bottom:2px solid rgb(85, 87, 83);");
    ui->usb->setStyleSheet("background-image: url(:/res/icon/build/usb_c.png);border:0px;background-color: #3E3E3E;border-bottom:2px solid #328DF8;");
    m_fromWhere = SHOW_FILES_USB;
    if (MainWindow::instMainWindow->m_bUsbExist) {
        m_bSubDir = false;
        m_curPath = "";
        ui->pageWidget->hide();
        initSearchFileList();
    } else {
        for (int i = 0; i < 6; ++i) {
            m_checkBox[i]->hide();
        }
        visibleBtn(false);
        ui->pageWidget->hide();
    }
}

// CONTEXT-ONLY (0x0006e7d0 _ZN12ShowFileList18flashUDiskFileListEb)
void ShowFileList::flashUDiskFileList(bool)
{
    if (m_fromWhere == 0) {
        initUsbFileWidget();
    }
}

// CONTEXT-ONLY (0x0006e7dc _ZN12ShowFileList14on_usb_clickedEv)
void ShowFileList::on_usb_clicked()
{
    initUsbFileWidget();
    ui->groupBox->setVisible(true);
    ui->groupBox2->setVisible(false);
}

// CONTEXT-ONLY (0x0006e804 _ZN12ShowFileList10initReviewE18ShowFilesFromWhere)
void ShowFileList::initReview(ShowFilesFromWhere fromWhere)
{
    qDebug() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    if (fromWhere == SHOW_FILES_QUEUE) {
        m_diskPath = "/data/queue";
        m_fromWhere = fromWhere;
        ui->listChara->hide();
        ui->listTime->hide();
        getDiskFileList(m_diskPath);
    }
}

// ADDRESS: FIRMWAREEXE 0x0006e98c
// SYMBOL: _ZN12ShowFileList9resetViewEv
void ShowFileList::resetView()
{
    qDebug() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    m_bSelectMode = false;
    m_selectedList.clear();
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setVisible(false);
    }
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setChecked(false);
    }
    if (m_fromWhere == SHOW_FILES_LOCAL) {
        m_diskPath = "/data";
    } else if (m_fromWhere == SHOW_FILES_QUEUE) {
        m_diskPath = "/data/queue";
    } else {
        m_diskPath = "/media";
    }
    getDiskFileList(m_diskPath);
}

// UNPROMOTED: FIRMWAREEXE 0x0006f078
// UNPROMOTED_SYMBOL: _ZN12ShowFileList15on_back_clickedEv
void ShowFileList::on_back_clicked()
{
    m_bSelectAll = false;
    if (m_bSelectMode) {
        if (m_selectedList.isEmpty() || m_diskPath == "/data" || m_diskPath.contains("/media")) {
            m_bSelectMode = false;
            m_selectedList.clear();
            for (int i = 0; i < 6; ++i) {
                m_checkBox[i]->setVisible(false);
            }
            for (int i = 0; i < 6; ++i) {
                m_checkBox[i]->setChecked(false);
            }
            update();
            return;
        }
    }
    if (m_diskPath == "/data" || m_diskPath == "/media") {
        ui->back->setVisible(false);
        return;
    }
    QDir dir(m_diskPath);
    dir.cdUp();
    m_diskPath = dir.absolutePath();
    qDebug() << "../source/UI/showFileList.cpp" << __FUNCTION__ << " search path: " << m_diskPath;
    getDiskFileList(m_diskPath);
    if (m_diskPath == "/data" || m_diskPath == "/media") {
        ui->back->setVisible(false);
    }
}

// CONTEXT-ONLY (0x0006f484 _ZN12ShowFileList18refreshAfterDeleteEv)
void ShowFileList::refreshAfterDelete()
{
    QString root = currentRootPath();
    QString path = QDir::cleanPath(m_diskPath);
    int depth = 0;
    while (!path.isEmpty() && path != root && !QFileInfo(path).exists() && depth < 16) {
        QString parent = QFileInfo(path).absolutePath();
        if (parent.isEmpty() || parent == path) {
            break;
        }
        path = QDir::cleanPath(parent);
        ++depth;
    }
    if (path.isEmpty() || !QFileInfo(path).exists()) {
        path = root;
    }
    ui->back->setVisible(path != root);
    getDiskFileList(path);
}

// CONTEXT-ONLY (0x0006fbd4 _ZN12ShowFileList14preBuildRemoveE7QString)
void ShowFileList::preBuildRemove(QString file)
{
    QObject::disconnect(PreBuild::instPreBuild, "2sig_print(QString,bool,int)", this, "1preBuildPrint(QString,bool,int)");
    QObject::disconnect(PreBuild::instPreBuild, "2sig_copy(QString)", this, "1preBuildCopy(QString)");
    QObject::disconnect(PreBuild::instPreBuild, "2sig_remove(QString)", this, "1preBuildRemove(QString)");
    m_selectedList.clear();
    m_selectedList.append(file);
    on_deleteBtn_clicked();
}

// CONTEXT-ONLY (0x0006fc48 _ZN12ShowFileList19on_listTime_clickedEv)
void ShowFileList::on_listTime_clicked()
{
    if (m_sortType == 2)
        m_sortType = 3;
    else
        m_sortType = 2;
    ui->listChara->setIcon(QIcon(ICON_PATH + "build/charD.png"));
    getDiskFileList(m_diskPath);
    update();
}

// CONTEXT-ONLY (0x0006fd5c _ZN12ShowFileList20on_listChara_clickedEv)
void ShowFileList::on_listChara_clicked()
{
    if (m_sortType == 0)
        m_sortType = 1;
    else
        m_sortType = 0;
    ui->listTime->setIcon(QIcon(ICON_PATH + "build/timeA.png"));
    getDiskFileList(m_diskPath);
    update();
}

// CONTEXT-ONLY (0x0006fe74 _ZN12ShowFileList15doEndUncompressEv)
void ShowFileList::doEndUncompress()
{
    qCritical() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    prepareShowWidget();
}

// CONTEXT-ONLY (0x0007155c _ZN12ShowFileList6getMd5E7QString)
QString ShowFileList::getMd5(QString filePath)
{
    QFile file(filePath);
    QCryptographicHash md5(QCryptographicHash::Md5);
    file.open(QIODevice::ReadOnly);
    QByteArray ba;
    md5.reset();
    do {
        md5.addData(file.read(4096));
        if (file.error() > 0) {
            qWarning() << "../source/UI/showFileList.cpp" << __FUNCTION__ << "read dst file error:" << file.error();
            return "";
        }
    } while (!file.atEnd());
    ba = md5.result();
    file.close();
    QString res(ba.toHex().constData());
    return res;
}

