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
#include <pthread.h>
#include <stdint.h>
#include <string>
#include <unistd.h>
#include <vector>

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

#include <iostream>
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

    QList<QString> m_selectedList;           // +0x14
    QList<QPair<QString, QString> > m_pairList; // +0x18
    QStringList m_printedList;               // +0x1c
    std::vector<ffsdk::FileInfo> m_queue;    // +0x20
    ShowFilesFromWhere m_fromWhere;          // +0x2c
    bool m_bUsbRemoving;                     // +0x30
    bool m_flag31;                           // +0x31
    bool m_bSubDir;                          // +0x32
    bool m_bPreBuildCopy;                    // +0x33
    int m_printType;                         // +0x34
    QString m_curPath;                       // +0x38
    bool m_flag3c;                           // +0x3c
    bool m_flag3d;                           // +0x3d
    uint8_t pad_3e[2];                       // +0x3e
    Ui_ShowFileList *ui;                     // +0x40
    QToolButton *m_clickBtns[6];             // +0x44
    QLabel *m_bgFrames[6];                   // +0x5c
    QCheckBox *m_checkBox[6];                // +0x74
    QCheckBox *m_printedBox[6];              // +0x8c
    std::vector<ffsdk::FileInfo> m_queueA;   // +0xa4
    std::vector<ffsdk::FileInfo> m_queueB;   // +0xb0
    int m_sortType;                          // +0xbc
    QString m_diskPath;                      // +0xc0
    int m_totalFiles;                        // +0xc4
    int m_curPage;                           // +0xc8
    int m_totalPages;                        // +0xcc
    int m_copyTotalSize;                     // +0xd0
    int m_copyFinishSize;                    // +0xd4
    bool m_bSelectMode;                      // +0xd8
    bool m_bSelectAll;                       // +0xd9
    uint8_t pad_da[2];                       // +0xda

    void visibleBtn(bool visible);
    void showFileMsgToWidget();
    void sig_endUncompress();
    void getDiskFileList(QString path);
    void on_copyBtn_clicked();
    void initLocalFileWidget();
    QString currentRootPath();
    void refreshCheckBox(int index, const QString &name);
    int removeSelectItem(const QString &path);

    void oneButtonDialogShow(QString msg, QString btnText);
    void on_select_clicked();
    void endUncompress();
    void doEndUncompress();
    void initRecord();
    void initUsbFileWidget();
    void showFileBusyDialog();
    void slot_usbRemove();
    void preBuildPrint(QString fileName, bool flag, int type);
    void slot_copyFail();
    void on_selectAllBtn_clicked();
    void initReview(ShowFilesFromWhere fromWhere);
    void refreshAfterDelete();
    void on_listTime_pressed();
    void on_listChara_pressed();
    void resetView();
    void copyProcess(int cur, int total);
    QString getMd5(QString filePath);
    void startPthreadUncompress();
    void initSearchFileList();
    void slot_copySuccessful();
    void prepareShowWidget();
    void on_back_clicked();
    void slot_click_btn_clicked();
    void on_deleteBtn_clicked();
    void on_up_pressed();
};

ShowFileList *ShowFileList::instShowFileList = 0;

static const char *__attribute__((used)) s_rodata_anchor() { if (ICON_PATH.size()) { s_p0 = 1; s_p1 = 2; s_p2 = 3; } return __func__; }

// ADDRESS: FIRMWAREEXE 0x00068694
// SYMBOL: _ZN12ShowFileListD1Ev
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

// ADDRESS: FIRMWAREEXE 0x00067d78
// SYMBOL: _ZN12ShowFileList19oneButtonDialogShowE7QStringS0_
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

// ADDRESS: FIRMWAREEXE 0x00068b08
// SYMBOL: _ZN12ShowFileList10initRecordEv
void ShowFileList::initRecord()
{
    qDebug() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    m_printedList.clear();
}

// ADDRESS: FIRMWAREEXE 0x00069020
// SYMBOL: _ZN12ShowFileList13endUncompressEv
void ShowFileList::endUncompress()
{
    qCritical() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    sig_endUncompress();
}

// ADDRESS: FIRMWAREEXE 0x0006fe74
// SYMBOL: _ZN12ShowFileList15doEndUncompressEv
void ShowFileList::doEndUncompress()
{
    qCritical() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    prepareShowWidget();
}

// ADDRESS: FIRMWAREEXE 0x0006e6c4
// SYMBOL: _ZN12ShowFileList17initUsbFileWidgetEv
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

// ADDRESS: FIRMWAREEXE 0x00068c14
// SYMBOL: _ZN12ShowFileList14slot_usbRemoveEv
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

// ADDRESS: FIRMWAREEXE 0x0006a374
// SYMBOL: _ZN12ShowFileList13preBuildPrintE7QStringbi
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

// ADDRESS: FIRMWAREEXE 0x000682dc
// SYMBOL: _ZN12ShowFileList13slot_copyFailEv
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

// ADDRESS: FIRMWAREEXE 0x00068508
// SYMBOL: _ZN12ShowFileList23on_selectAllBtn_clickedEv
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

// ADDRESS: FIRMWAREEXE 0x0006e804
// SYMBOL: _ZN12ShowFileList10initReviewE18ShowFilesFromWhere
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

// ADDRESS: FIRMWAREEXE 0x0006f484
// SYMBOL: _ZN12ShowFileList18refreshAfterDeleteEv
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

// ADDRESS: FIRMWAREEXE 0x00067e68
// SYMBOL: _ZN12ShowFileList19on_listTime_pressedEv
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

// ADDRESS: FIRMWAREEXE 0x00068024
// SYMBOL: _ZN12ShowFileList20on_listChara_pressedEv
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

// ADDRESS: FIRMWAREEXE 0x0006aa7c
// SYMBOL: _ZN12ShowFileList11copyProcessEii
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

// ADDRESS: FIRMWAREEXE 0x0006cb3c
// SYMBOL: _ZN12ShowFileList17prepareShowWidgetEv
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

// ADDRESS: FIRMWAREEXE 0x0006e24c
// SYMBOL: _ZN12ShowFileListC1E18ShowFilesFromWhereP7QWidget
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

