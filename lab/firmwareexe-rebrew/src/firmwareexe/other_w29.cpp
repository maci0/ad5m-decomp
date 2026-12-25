#include <functional>
#include <string>
#include <vector>

#include <QtCore/QList>
#include <QtCore/QObject>
#include <QtCore/QReadWriteLock>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtCore/QWriteLocker>
#include <QtGui/QCheckBox>
#include <QtGui/QDialog>
#include <QtGui/QGroupBox>
#include <QtGui/QLabel>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>
#include <stdint.h>

// Stock-faithful local QDebug stub: firmwareExe calls _ZN6QDebugD1Ev
// out-of-line after the streamed operands and inlines operator<<(const char*).
class QDebug {
    struct Stream {
        Stream(QtMsgType t)
            : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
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
    inline QDebug &operator<<(const QString &t) { stream->ts << '\"' << t << '\"'; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }

static const char *__attribute__((used)) s_other_w29_rodata_anchor() { return __func__; }

// ============================================================================
// UpdateManager
// ============================================================================
class UpdateManager {
public:
    void onProgress(int code, const std::string &msg);
    void registerProgressCb(std::function<void(int, const std::string &)> cb);
    void anchor_bind();
};

template std::function<void(int, const std::string &)>::function(
    std::_Bind<std::_Mem_fn<void (UpdateManager::*)(int, const std::string &)>(
        UpdateManager *, std::_Placeholder<1>, std::_Placeholder<2>)>);
// ADDRESS: FIRMWAREEXE 0x0015afa0
// SYMBOL: _ZNSt8functionIFviRKSsEEC1ISt5_BindIFSt7_Mem_fnIM13UpdateManagerFviS1_EEPS7_St12_PlaceholderILi1EESC_ILi2EEEEvEET_
void UpdateManager::anchor_bind() {
    registerProgressCb(std::bind(&UpdateManager::onProgress, this, std::placeholders::_1, std::placeholders::_2));
}

// ============================================================================
// OrcaServer
// ============================================================================
class ErrorDialog {
public:
    static ErrorDialog *instErrorDialog;
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    int getMainMachineStatus();
};

class OrcaServer {
public:
    std::string getStatusString();
};

// UNPROMOTED: FIRMWAREEXE 0x001e82d8
// UNPROMOTED_SYMBOL: _ZN10OrcaServer15getStatusStringEv
std::string OrcaServer::getStatusString() {
    if (ErrorDialog::instErrorDialog) {
        return "error";
    }
    std::string status;
    switch (MainWindow::instMainWindow->getMainMachineStatus()) {
    case 0:
    case 11:
    case 12:
    default:
        status = "ready";
        break;
    case 1:
        status = "busy";
        break;
    case 2:
        status = "pause";
        break;
    case 3:
        status = "pausing";
        break;
    case 4:
        status = "canceling";
        break;
    case 5:
    case 7:
        status = "printing";
        break;
    case 6:
        status = "heating";
        break;
    case 8:
        status = "error";
        break;
    case 9:
        status = "cancel";
        break;
    case 10:
        status = "calibrate_doing";
        break;
    case 13:
        status = "completed";
        break;
    case 14:
        status = "downloading";
        break;
    case 15:
        status = "cloud_slicing";
        break;
    case 16:
        status = "sending";
        break;
    case 17:
        status = "unzipping";
        break;
    }
    return status;
}

// ============================================================================
// PrintList
// ============================================================================
struct GcodeFileInfo {
    int f00;
    int f04;
    int f08;
    int arr1[4];
    float arr2[4];
    float f2c;
    QString s30;
    QString s34;
    QString s38;
};

class PrintList : public QObject {
public:
    QReadWriteLock m_lock;
    std::vector<GcodeFileInfo> m_vec;

    GcodeFileInfo getGcodeFileInfo(const QString &filePath);
    void addFront(QString filePath);
};

// UNPROMOTED: FIRMWAREEXE 0x000b0694
// UNPROMOTED_SYMBOL: _ZN9PrintList8addFrontE7QString
void PrintList::addFront(QString filePath) {
    QWriteLocker locker(&m_lock);
    GcodeFileInfo info;
    info = getGcodeFileInfo(filePath);
    m_vec.insert(m_vec.begin(), info);
}

// ============================================================================
// ShowFileList
// ============================================================================
enum ShowFilesFromWhere {
    SHOW_FILES_USB = 0,
    SHOW_FILES_LOCAL = 1,
    SHOW_FILES_QUEUE = 2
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
};

class ShowFileList : public QDialog {
public:
    QList<QString> m_selectedList;           // +0x14
    QList<void *> m_pairList;                // +0x18
    QStringList m_printedList;               // +0x1c
    uint8_t m_queue[12];                     // +0x20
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
    uint8_t m_queueA[12];                    // +0xa4
    uint8_t m_queueB[12];                    // +0xb0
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

    void getDiskFileList(QString path);
    void on_select_clicked();
    void resetView();
};

// UNPROMOTED: FIRMWAREEXE 0x000681e4
// UNPROMOTED_SYMBOL: _ZN12ShowFileList17on_select_clickedEv
void ShowFileList::on_select_clicked() {
    ui->selectAllBtn->setStyleSheet("border:0px;background-image: url(:/res/icon/build/select.png);background-repeat: no-repeat;background-position: center;");
    m_bSelectMode = !m_bSelectMode;
    if (m_bSelectMode) {
        for (int i = 0; i < 6; ++i) {
            m_checkBox[i]->setChecked(false);
        }
        ui->groupBox->setVisible(false);
        ui->groupBox2->setVisible(true);
        int count = m_totalFiles - m_curPage * 6;
        if (count > 6) {
            count = 6;
        }
        for (int i = 0; i < count; ++i) {
            m_checkBox[i]->setVisible(m_clickBtns[i]->isVisible());
        }
    } else {
        ui->groupBox->setVisible(true);
        ui->groupBox2->setVisible(false);
    }
}

// UNPROMOTED: FIRMWAREEXE 0x0006e98c
// UNPROMOTED_SYMBOL: _ZN12ShowFileList9resetViewEv
void ShowFileList::resetView() {
    qDebug() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    m_bSelectMode = false;
    m_selectedList.clear();
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setVisible(false);
    }
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setChecked(false);
    }
    m_diskPath = (m_fromWhere == SHOW_FILES_LOCAL) ? "/data"
               : (m_fromWhere == SHOW_FILES_QUEUE) ? "/data/queue"
               : "/media";
    getDiskFileList(m_diskPath);
}
