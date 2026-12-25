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

// UNPROMOTED: near-miss, not verified: FIRMWAREEXE 0x000681e4
// UNPROMOTED-SYMBOL: _ZN12ShowFileList17on_select_clickedEv
void ShowFileList::on_select_clicked()
{
    ui->selectAllBtn->setStyleSheet("border:0px;background-image: url(:/res/icon/build/select.png);background-repeat: no-repeat;background-position: center;");
    m_bSelectMode = !m_bSelectMode;
    if (m_bSelectMode) {
        for (int i = 0; i < 6; ++i) {
            m_checkBox[i]->setChecked(false);
        }
        ui->groupBox->setVisible(false);
        ui->groupBox2->setVisible(true);
        int off = m_curPage * 6;
        int n = m_totalFiles - off;
        if (n > 6) {
            n = 6;
        } else if (n < 0) {
            return;
        } else if (n == 0) {
            return;
        }
        for (int i = 0; i < n; ++i) {
            m_checkBox[i]->setVisible(m_clickBtns[i]->isVisible());
        }
    } else {
        ui->groupBox->setVisible(true);
        ui->groupBox2->setVisible(false);
    }
}

// UNPROMOTED: near-miss, not verified: FIRMWAREEXE 0x0007155c
// UNPROMOTED-SYMBOL: _ZN12ShowFileList6getMd5E7QString
QString ShowFileList::getMd5(QString filePath)
{
    QFile file(filePath);
    QCryptographicHash hash(QCryptographicHash::Md5);
    file.open(QIODevice::ReadOnly);
    QByteArray md5;
    hash.reset();
    do {
        hash.addData(file.read(4096));
        if (file.error() > 0) {
            qDebug() << "../source/UI/showFileList.cpp" << __func__ << "read dst file error:" << file.error();
            return QString("");
        }
    } while (!file.atEnd());
    md5 = hash.result();
    file.close();
    QString ret = QString(md5.toHex().constData());
    return ret;
}
