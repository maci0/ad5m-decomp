#include <QtCore/QCoreApplication>
#include <QtCore/QCryptographicHash>
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QPair>
#include <QtCore/QRect>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtGui/QApplication>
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

static const QString ICON_PATH = ":/res/icon/";

#include <pthread.h>
#include <unistd.h>
#include <atomic>
#include <functional>
#include <iostream>
#include <list>
#include <string>
#include <vector>

static const std::string _mqtt_ver_pad = "";
static const std::string _mqtt_copy_pad = "";

extern long long check_free_space(const char *path);
extern void CameraCopyProgressCB(int copied, int total);
static QString calcFileMd5(const QString &filePath);
extern void *pthreadCopyCameraImage(void *arg);

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2
};

enum ShowCameraImageVideo {
    ShowCamera_Image = 0,
    ShowCamera_Video = 1
};

namespace ffsdk {
struct FileInfo {
    int type;
    int field_04;
    int field_08;
    std::string path;
    std::string name;
};

class FileManager {
public:
    static std::string fileName(const std::string &path);
    static int removeDir(const std::string &path, bool keepRoot);
    static int remove(const std::string &path);
    static bool exists(const std::string &path);
    static int mkdir(const std::string &path);
    static int entryList(std::vector<FileInfo> &out, const std::string &path, bool a, bool b, bool c, const std::string &d, const std::vector<std::string> &suffix);
    static int copy(const std::string &src, const std::string &dst, const std::function<void(int, int)> &cb);
};
}

struct compare_character_AZ {
    bool operator()(const ffsdk::FileInfo &a, const ffsdk::FileInfo &b) const {
        return a.name < b.name;
    }
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_14[0x1c - sizeof(QWidget)];
    std::atomic<bool> m_bDelayVideoGenerating;
    uint8_t pad_1d[0x1a9 - 0x1d];
    bool m_bUsbMounted;
};

class SelectDialog : public QDialog {
public:
    static SelectDialog *instSelectDialog;
    explicit SelectDialog(Icon_Type icon, QString text, QString yesText, QString noText, QWidget *parent = 0);
private:
    uint8_t pad[0x18 - sizeof(QDialog)];
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    explicit WaitMovieDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
private:
    uint8_t pad[0x28 - sizeof(QDialog)];
};

class PlayCameraVideo : public QDialog {
public:
    static PlayCameraVideo *instPlayCameraVideo;
    explicit PlayCameraVideo(QString path, QWidget *parent = 0);
private:
    uint8_t pad[0x1c - sizeof(QDialog)];
};

class ShowBigPicture : public QDialog {
public:
    static ShowBigPicture *instShowBigPicture;
    explicit ShowBigPicture(QString path, QWidget *parent = 0);
private:
    uint8_t pad[0x1c - sizeof(QDialog)];
};

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    explicit ConfirmDialog(Icon_Type icon, QString text, QString okText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString text);
private:
    uint8_t pad[0x18 - sizeof(QDialog)];
};

class ProgressDialog : public QDialog {
public:
    static ProgressDialog *instProgressDialog;
    void setValue(int value);
    void setLabelText(QString text);
    void setButtonText(QString text);
};

class Ui_ShowCameraPicture {
public:
    QWidget *dataWidget;
    QLabel *label_3;
    QWidget *widget;
    QToolButton *label;
    QToolButton *up;
    QToolButton *down;
    QToolButton *back;
    QToolButton *tbtn1;
    QLabel *label1;
    QToolButton *tbtn3;
    QToolButton *tbtn2;
    QLabel *label3;
    QCheckBox *box3;
    QCheckBox *box1;
    QCheckBox *box2;
    QLabel *label2;
    QLabel *label4;
    QToolButton *tbtn4;
    QCheckBox *box4;
    QPushButton *widgetTip;
    QGroupBox *groupBox2;
    QToolButton *selectCancel;
    QToolButton *deleteBtn;
    QToolButton *copyBtn;
    QToolButton *selectAllBtn;
    QGroupBox *groupBox;
    QToolButton *select;
    QToolButton *listChara;
    QToolButton *listTime;

    void setupUi(QDialog *ShowCameraPicture) {
        if (ShowCameraPicture->objectName().isEmpty())
            ShowCameraPicture->setObjectName(QString::fromUtf8("ShowCameraPicture"));
        ShowCameraPicture->resize(440, 353);
        ShowCameraPicture->setStyleSheet(QString::fromUtf8("background-color: #303030"));
        dataWidget = new QWidget(ShowCameraPicture);
        dataWidget->setObjectName(QString::fromUtf8("dataWidget"));
        dataWidget->setGeometry(QRect(3, 3, 435, 353));
        dataWidget->setStyleSheet(QString::fromUtf8("background-color:#303030;\nborder:none;\nborder-radius:10px;"));
        label_3 = new QLabel(dataWidget);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(20, 60, 400, 2));
        label_3->setStyleSheet(QString::fromUtf8("background-color: #4B4B4B;"));
        widget = new QWidget(dataWidget);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(335, 80, 81, 291));
        widget->setStyleSheet(QString::fromUtf8("background-color:#303030;"));
        label = new QToolButton(widget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(-6, 80, 101, 51));
        label->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-color:#303030;\nborder: 0px;\ncolor:#FFFFFF;\nfont:24px;\nfont-weight:bold;\n}\n"));
        label->setIconSize(QSize(60, 60));
        label->setToolButtonStyle(Qt::ToolButtonTextOnly);
        up = new QToolButton(widget);
        up->setObjectName(QString::fromUtf8("up"));
        up->setGeometry(QRect(4, -20, 80, 81));
        up->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color:#303030;\n\tbackground-image: url(:/res/icon/build/previous.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color:#303030;\nbackground-image: url(:/res/icon/build/previous_c.png);\n}\nQToolButton:released{\nborder:0px;\nbackground-color:#303030;\nbackground-image: url(:/res/icon/build/previous.png);\n}\nQToolButton:disabled{\nborder:0px;\nbackground-color:#303030;\nbackground-image: url(:/res/icon/build/previous_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nbackground-color:#303030;\nbackground-image: url(:/res/icon/build/previous.png);\n}"));
        up->setIconSize(QSize(60, 60));
        up->setToolButtonStyle(Qt::ToolButtonIconOnly);
        down = new QToolButton(widget);
        down->setObjectName(QString::fromUtf8("down"));
        down->setGeometry(QRect(5, 130, 80, 71));
        down->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color:#303030;\n\tbackground-image: url(:/res/icon/build/next.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color:#303030;\nbackground-image: url(:/res/icon/build/next_c.png);\n}\nQToolButton:released{\nborder:0px;\nbackground-color: #303030;\nbackground-image: url(:/res/icon/build/next.png);\n}\nQToolButton:disabled{\nborder:0px;\nbackground-color:#303030;\nbackground-image: url(:/res/icon/build/next_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nbackground-color:#303030;\nbackground-image: url(:/res/icon/build/next.png);\n}\n"));
        down->setIconSize(QSize(60, 60));
        down->setToolButtonStyle(Qt::ToolButtonIconOnly);
        back = new QToolButton(widget);
        back->setObjectName(QString::fromUtf8("back"));
        back->setGeometry(QRect(0, 214, 91, 61));
        back->setStyleSheet(QString::fromUtf8("border:0px;\nfont:18px;\ncolor:#FFFFFF;\n"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/res/icon/build/back.png"), QSize(), QIcon::Normal, QIcon::Off);
        back->setIcon(icon);
        back->setIconSize(QSize(64, 64));
        tbtn1 = new QToolButton(dataWidget);
        tbtn1->setObjectName(QString::fromUtf8("tbtn1"));
        tbtn1->setGeometry(QRect(20, 66, 150, 115));
        tbtn1->setStyleSheet(QString::fromUtf8("color:#000000;\nbackground-color: #FFFFFF;\nborder-top:1px solid;\nborder-left:1px solid;\nborder-right:1px solid;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/res/icon/Folder.png"), QSize(), QIcon::Normal, QIcon::Off);
        tbtn1->setIcon(icon1);
        tbtn1->setIconSize(QSize(150, 120));
        tbtn1->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        label1 = new QLabel(dataWidget);
        label1->setObjectName(QString::fromUtf8("label1"));
        label1->setGeometry(QRect(20, 180, 151, 31));
        label1->setStyleSheet(QString::fromUtf8("border:0px;\ncolor:#FFFFFF;\nfont:16px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
        label1->setAlignment(Qt::AlignCenter);
        tbtn3 = new QToolButton(dataWidget);
        tbtn3->setObjectName(QString::fromUtf8("tbtn3"));
        tbtn3->setGeometry(QRect(20, 210, 150, 115));
        tbtn3->setStyleSheet(QString::fromUtf8("color:#000000;\nbackground-color: #FFFFFF;\nborder-top:1px solid;\nborder-left:1px solid;\nborder-right:1px solid;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
        tbtn2 = new QToolButton(dataWidget);
        tbtn2->setObjectName(QString::fromUtf8("tbtn2"));
        tbtn2->setGeometry(QRect(180, 66, 150, 115));
        tbtn2->setStyleSheet(QString::fromUtf8("color:#000000;\nbackground-color: #FFFFFF;\nborder-top:1px solid;\nborder-left:1px solid;\nborder-right:1px solid;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/res/icon/print.jpg"), QSize(), QIcon::Normal, QIcon::Off);
        tbtn2->setIcon(icon2);
        tbtn2->setIconSize(QSize(150, 120));
        label3 = new QLabel(dataWidget);
        label3->setObjectName(QString::fromUtf8("label3"));
        label3->setGeometry(QRect(20, 320, 151, 31));
        label3->setStyleSheet(QString::fromUtf8("border:0px;\ncolor:#FFFFFF;\nfont:16px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
        label3->setAlignment(Qt::AlignCenter);
        box3 = new QCheckBox(dataWidget);
        box3->setObjectName(QString::fromUtf8("box3"));
        box3->setGeometry(QRect(22, 215, 28, 28));
        box3->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);  \n}  \nborder:0px;"));
        box3->setChecked(true);
        box1 = new QCheckBox(dataWidget);
        box1->setObjectName(QString::fromUtf8("box1"));
        box1->setGeometry(QRect(22, 71, 28, 28));
        box1->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);\n}  \n\n\n"));
        box1->setChecked(true);
        box2 = new QCheckBox(dataWidget);
        box2->setObjectName(QString::fromUtf8("box2"));
        box2->setGeometry(QRect(182, 71, 28, 28));
        box2->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);  \n}  \nborder:0px;"));
        box2->setChecked(true);
        label2 = new QLabel(dataWidget);
        label2->setObjectName(QString::fromUtf8("label2"));
        label2->setGeometry(QRect(180, 180, 151, 31));
        label2->setStyleSheet(QString::fromUtf8("border:0px;\ncolor:#FFFFFF;\nfont:16px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
        label2->setAlignment(Qt::AlignCenter);
        label4 = new QLabel(dataWidget);
        label4->setObjectName(QString::fromUtf8("label4"));
        label4->setGeometry(QRect(180, 320, 151, 31));
        label4->setStyleSheet(QString::fromUtf8("border:0px;\ncolor:#FFFFFF;\nfont:16px;\nborder-bottom-right-radius:5px;\nborder-bottom-left-radius:5px;\nborder-top-right-radius:0px;\nborder-top-left-radius:0px;"));
        label4->setAlignment(Qt::AlignCenter);
        tbtn4 = new QToolButton(dataWidget);
        tbtn4->setObjectName(QString::fromUtf8("tbtn4"));
        tbtn4->setGeometry(QRect(180, 210, 150, 115));
        tbtn4->setStyleSheet(QString::fromUtf8("color:#000000;\nbackground-color: #FFFFFF;\nborder-top:1px solid;\nborder-left:1px solid;\nborder-right:1px solid;\nfont: 20px;\nborder-top-right-radius:5px;\nborder-top-left-radius:5px;\nborder-bottom-right-radius:0px;\nborder-bottom-left-radius:0px;"));
        box4 = new QCheckBox(dataWidget);
        box4->setObjectName(QString::fromUtf8("box4"));
        box4->setGeometry(QRect(182, 216, 28, 28));
        box4->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:checked{  \n    image:url(:/res/icon/checked.png);  \n}  \nQCheckBox::indicator:unchecked{  \n    image:url(:/res/icon/unchecked.png);  \n}  \nborder:0px;"));
        box4->setChecked(true);
        widgetTip = new QPushButton(dataWidget);
        widgetTip->setObjectName(QString::fromUtf8("widgetTip"));
        widgetTip->setGeometry(QRect(20, 4, 151, 51));
        widgetTip->setStyleSheet(QString::fromUtf8("QPushButton{color:#FFFFFF;\nfont:20px;\nborder:none;\nbackground-color:#303030;\ntext-align:left;\n}\nQPushButton:focus{outline:none;}"));
        widgetTip->setIconSize(QSize(28, 28));
        groupBox2 = new QGroupBox(dataWidget);
        groupBox2->setObjectName(QString::fromUtf8("groupBox2"));
        groupBox2->setGeometry(QRect(140, 0, 290, 60));
        groupBox2->setStyleSheet(QString::fromUtf8("font:20px;\ncolor:#FFFFFF;\nborder:0px;\nbackground-color:#303030"));
        groupBox2->setAlignment(Qt::AlignCenter);
        selectCancel = new QToolButton(groupBox2);
        selectCancel->setObjectName(QString::fromUtf8("selectCancel"));
        selectCancel->setGeometry(QRect(230, 0, 60, 60));
        selectCancel->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/build/cancel.png);\nbackground-repeat: no-repeat;\nbackground-position: center;\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/build/cancel.png);\nbackground-repeat: no-repeat;\nbackground-position: center;\n}"));
        deleteBtn = new QToolButton(groupBox2);
        deleteBtn->setObjectName(QString::fromUtf8("deleteBtn"));
        deleteBtn->setGeometry(QRect(160, 0, 60, 60));
        deleteBtn->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/delete.png);\n}\nQToolButton:pressed{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/delete_c.png);\n}\nQToolButton:released{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/delete.png);\n}"));
        copyBtn = new QToolButton(groupBox2);
        copyBtn->setObjectName(QString::fromUtf8("copyBtn"));
        copyBtn->setGeometry(QRect(90, 0, 60, 60));
        copyBtn->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/copy.png);\n}\nQToolButton:pressed{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/copy_c.png);\n}\nQToolButton:released{\nborder:0px;\n\tbackground-image: url(:/res/icon/build/copy.png);\n}"));
        selectAllBtn = new QToolButton(groupBox2);
        selectAllBtn->setObjectName(QString::fromUtf8("selectAllBtn"));
        selectAllBtn->setGeometry(QRect(20, 0, 60, 60));
        selectAllBtn->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/build/select.png);\nbackground-repeat: no-repeat;\nbackground-position: center;"));
        groupBox = new QGroupBox(dataWidget);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        groupBox->setGeometry(QRect(132, 0, 290, 60));
        groupBox->setStyleSheet(QString::fromUtf8("font:20px;color:#FFFFFF;border:0px;\nbackground-color:#303030"));
        groupBox->setAlignment(Qt::AlignCenter);
        select = new QToolButton(groupBox);
        select->setObjectName(QString::fromUtf8("select"));
        select->setGeometry(QRect(230, 0, 60, 60));
        select->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/build/List_edit.png);\nbackground-repeat: no-repeat;\nbackground-position: center;\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/build/List_edit_c.png);\nbackground-repeat: no-repeat;\nbackground-position: center;\n}"));
        listChara = new QToolButton(groupBox);
        listChara->setObjectName(QString::fromUtf8("listChara"));
        listChara->setGeometry(QRect(90, 0, 60, 60));
        listChara->setStyleSheet(QString::fromUtf8("font:18px;\ncolor:#FFFFFF;\nborder:0px;"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/res/icon/build/charA.png"), QSize(), QIcon::Normal, QIcon::Off);
        listChara->setIcon(icon3);
        listChara->setIconSize(QSize(68, 68));
        listTime = new QToolButton(groupBox);
        listTime->setObjectName(QString::fromUtf8("listTime"));
        listTime->setGeometry(QRect(160, 0, 60, 60));
        listTime->setStyleSheet(QString::fromUtf8("font:18px;\ncolor:#FFFFFF;\nborder:0px;"));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/res/icon/build/timeD.png"), QSize(), QIcon::Normal, QIcon::Off);
        listTime->setIcon(icon4);
        listTime->setIconSize(QSize(68, 68));
        listChara->raise();
        listTime->raise();
        select->raise();
        widget->raise();
        tbtn1->raise();
        label1->raise();
        tbtn3->raise();
        tbtn2->raise();
        label3->raise();
        box3->raise();
        box1->raise();
        label2->raise();
        tbtn4->raise();
        box4->raise();
        label4->raise();
        box2->raise();
        groupBox->raise();
        groupBox2->raise();
        widgetTip->raise();
        label_3->raise();

        retranslateUi(ShowCameraPicture);

        QMetaObject::connectSlotsByName(ShowCameraPicture);
    }

    void retranslateUi(QDialog *ShowCameraPicture) {
        ShowCameraPicture->setWindowTitle(QApplication::translate("ShowCameraPicture", "Dialog", 0, QApplication::UnicodeUTF8));
        label_3->setText(QString());
        label->setText(QApplication::translate("ShowCameraPicture", "1 / 2", 0, QApplication::UnicodeUTF8));
        up->setText(QString());
        down->setText(QString());
        back->setText(QString());
        tbtn1->setText(QString());
        label1->setText(QApplication::translate("ShowCameraPicture", "TextLabel", 0, QApplication::UnicodeUTF8));
        tbtn3->setText(QString());
        tbtn2->setText(QString());
        label3->setText(QApplication::translate("ShowCameraPicture", "TextLabel", 0, QApplication::UnicodeUTF8));
        box3->setText(QApplication::translate("ShowCameraPicture", "CheckBox", 0, QApplication::UnicodeUTF8));
        box1->setText(QApplication::translate("ShowCameraPicture", "CheckBox", 0, QApplication::UnicodeUTF8));
        box2->setText(QApplication::translate("ShowCameraPicture", "CheckBox", 0, QApplication::UnicodeUTF8));
        label2->setText(QApplication::translate("ShowCameraPicture", "TextLabel", 0, QApplication::UnicodeUTF8));
        label4->setText(QApplication::translate("ShowCameraPicture", "TextLabel", 0, QApplication::UnicodeUTF8));
        tbtn4->setText(QString());
        box4->setText(QApplication::translate("ShowCameraPicture", "CheckBox", 0, QApplication::UnicodeUTF8));
        widgetTip->setText(QApplication::translate("ShowCameraPicture", "Pictures", 0, QApplication::UnicodeUTF8));
        groupBox2->setTitle(QString());
        selectCancel->setText(QString());
        deleteBtn->setText(QString());
        copyBtn->setText(QString());
        selectAllBtn->setText(QString());
        groupBox->setTitle(QString());
        select->setText(QString());
        listChara->setText(QApplication::translate("ShowCameraPicture", "Chara", 0, QApplication::UnicodeUTF8));
        listTime->setText(QApplication::translate("ShowCameraPicture", "Time", 0, QApplication::UnicodeUTF8));
    }
};

namespace Ui {
class ShowCameraPicture : public Ui_ShowCameraPicture {};
}

class ShowCameraPicture : public QDialog {
    Q_OBJECT
public:
    static ShowCameraPicture *instShowCameraPicture;

    bool m_bCopying;
    uint8_t pad_15[0x18 - sizeof(QDialog) - 1];
    QList<QString> m_selectedList;
    QList<QPair<QString, QString> > m_pairList;
    Ui::ShowCameraPicture *ui;
    std::vector<ffsdk::FileInfo> m_files;
    ShowCameraImageVideo m_mode;
    QString m_curPath;
    QToolButton *m_picBtns[4];
    QCheckBox *m_checkBoxes[4];
    QLabel *m_labels[4];
    int m_field68;
    int m_page;
    int m_field70;
    int m_totalSize;
    int m_copiedSize;
    bool m_bSelectMode;
    bool m_bSelectAll;

    explicit ShowCameraPicture(ShowCameraImageVideo mode, QWidget *parent = 0);
    ~ShowCameraPicture();

    QString currentRootPath();
    void visibleBtn(bool visible);
    void getDiskFileList(QString path, bool isSort);
    void showFileMsgToWidget();
    void showAlbumInfo();
    void showVideoInfo();
    void refreshCheckBox(int index, const QString &path);
    long long buildCopyTaskList();
    int removeSelectItem(const QString &path);

    void oneButtonDialogShow(QString text, QString okText);
    void refreshAfterDelete();
    void on_selectAllBtn_clicked();
    void slot_usbRemove();
    void copyProcess(int copied, int total);
    std::vector<std::string> currentSuffix();
    void slot_copyFailed();
    void slot_copySuccessful();
    void on_back_clicked();
    void slot_click_btn_clicked();
    void on_copyBtn_clicked();
    void on_deleteBtn_clicked();
    void on_up_pressed();
    void on_down_pressed();
    void sig_copyFailed();
    void sig_copySuccessful();
};

ShowCameraPicture *ShowCameraPicture::instShowCameraPicture = 0;

// UNPROMOTED-CTX: FIRMWAREEXE 0x0016ccac
// UNPROMOTED-SYM: _ZN17ShowCameraPicture19oneButtonDialogShowE7QStringS0_
void ShowCameraPicture::oneButtonDialogShow(QString text, QString okText) {
    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, text);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, text, okText, 0);
    }
    ConfirmDialog::instConfirmDialog->show();
    this->repaint();
    QCoreApplication::processEvents();
}

// UNPROMOTED-CTX: FIRMWAREEXE 0x0016d0f4
// UNPROMOTED-SYM: _ZN17ShowCameraPicture23on_selectAllBtn_clickedEv
void ShowCameraPicture::on_selectAllBtn_clicked() {
    if (m_bSelectAll) {
        m_bSelectAll = false;
        for (int i = 0; i < 4; ++i) {
            m_checkBoxes[i]->setChecked(false);
        }
        m_selectedList.clear();
        ui->selectAllBtn->setStyleSheet("border:0px;background-image: url(:/res/icon/build/select.png);background-repeat: no-repeat;background-position: center;");
    } else {
        m_bSelectAll = true;
        m_selectedList.clear();
        for (size_t i = 0; i < m_files.size(); ++i) {
            if (m_files[i].type == 1 || m_files[i].type == 2) {
                QString tmp;
                m_selectedList.append(QString::fromStdString(m_files[i].path));
            }
        }
        for (int i = 0; i < 4; ++i) {
            m_checkBoxes[i]->setChecked(true);
        }
        ui->selectAllBtn->setStyleSheet("border:0px;background-image: url(:/res/icon/build/select_c.png);background-repeat: no-repeat;background-position: center;");
    }
    this->update();
}

// UNPROMOTED-CTX: FIRMWAREEXE 0x0016d270
// UNPROMOTED-SYM: _ZN17ShowCameraPicture13currentSuffixEv
std::vector<std::string> ShowCameraPicture::currentSuffix() {
    std::vector<std::string> suffix;
    if (m_mode == ShowCamera_Video) {
        suffix.push_back(".mp4");
        suffix.push_back(".avi");
    } else {
        suffix.push_back(".jpeg");
        suffix.push_back(".bmp");
        suffix.push_back(".jpg");
    }
    return suffix;
}

// ADDRESS: FIRMWAREEXE 0x0016d458
// SYMBOL: _ZN17ShowCameraPictureD1Ev
ShowCameraPicture::~ShowCameraPicture() {
    qCritical() << "../source/UI/showCameraPicture.cpp" << __func__;
    m_files.clear();
    m_selectedList.clear();
    if (SelectDialog::instSelectDialog) {
        SelectDialog::instSelectDialog->close();
        SelectDialog::instSelectDialog = 0;
    }
    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->close();
        ConfirmDialog::instConfirmDialog = 0;
    }
    for (int i = 0; i < 4; ++i) {
        delete m_checkBoxes[i];
        delete m_picBtns[i];
    }
    disconnect(MainWindow::instMainWindow, SIGNAL(sig_usbUnmount()), this, SLOT(slot_usbRemove()));
    disconnect(this, SIGNAL(sig_copyFailed()), this, SLOT(slot_copyFailed()));
    disconnect(this, SIGNAL(sig_copySuccessful()), this, SLOT(slot_copySuccessful()));
    instShowCameraPicture = 0;
    delete ui;
}

// UNPROMOTED-CTX: FIRMWAREEXE 0x0016d7e0
// UNPROMOTED-SYM: _ZN17ShowCameraPicture16removeSelectItemERK7QString
int ShowCameraPicture::removeSelectItem(const QString &path) {
    if (path.isEmpty()) {
        qWarning() << __func__ << 314 << "empty path, skip";
        return -1;
    }
    QString root = currentRootPath();
    if (!path.startsWith(root + "/")) {
        qWarning() << __func__ << 320 << "path out of root, skip:" << path << "root:" << root;
        return -1;
    }
    QFileInfo fi(path);
    if (!fi.exists()) {
        qWarning() << __func__ << 325 << "path not exist, skip:" << path;
        return -1;
    }
    if (fi.isDir()) {
        int ret = ffsdk::FileManager::removeDir(path.toStdString(), false);
        qDebug() << __func__ << 331 << "removeDir:" << path << "ret:" << ret;
        return ret;
    }
    if (fi.suffix() == "mp4") {
        QString thumbPrefix = QString("/data/camera/video") + "/" + fi.completeBaseName().trimmed();
        ffsdk::FileManager::remove((thumbPrefix + ".png").toStdString());
        ffsdk::FileManager::remove((thumbPrefix + ".bmp").toStdString());
    }
    int ret = ffsdk::FileManager::remove(path.toStdString());
    qDebug() << __func__ << 341 << "remove:" << path << "ret:" << ret;
    return ret;
}

// UNPROMOTED: FIRMWAREEXE 0x0016e064 _ZN17ShowCameraPicture17buildCopyTaskListEv
long long ShowCameraPicture::buildCopyTaskList() {
    m_pairList.clear();
    std::vector<std::string> suffix = currentSuffix();
    QList<QPair<QString, QString> > queue;
    for (int i = 0; i < m_selectedList.size(); ++i) {
        queue.append(qMakePair(m_selectedList.at(i), QString("/media")));
    }
    long long totalBytes = 0;
    while (!queue.isEmpty()) {
        QPair<QString, QString> item = queue.takeFirst();
        QString src = item.first;
        QString dstDir = item.second;
        if (src.isEmpty() || dstDir.isEmpty()) {
            continue;
        }
        QFileInfo fi(src);
        if (!fi.exists()) {
            qWarning() << __func__ << 776 << "src not exist, skip:" << src;
            continue;
        }
        if (!fi.isDir()) {
            if (m_pairList.size() >= 5000) {
                qCritical() << __func__ << 781 << "task count limit:" << 5000;
                return -1;
            }
            QString dstPath = dstDir + "/" + fi.fileName();
            m_pairList.append(qMakePair(src, dstPath));
            totalBytes += fi.size();
        } else {
            QString subDstDir = dstDir + "/" + fi.fileName();
            if (!ffsdk::FileManager::exists(subDstDir.toStdString())) {
                if (ffsdk::FileManager::mkdir(subDstDir.toStdString()) != 0) {
                    qCritical() << __func__ << 792 << "mkdir fail:" << subDstDir;
                    return -1;
                }
                sync();
            }
            std::vector<ffsdk::FileInfo> children;
            if (ffsdk::FileManager::entryList(children, src.toStdString(), false, false, false, "", suffix) != 0) {
                qCritical() << __func__ << 799 << "entryList fail:" << src;
                return -1;
            }
            for (size_t i = 0; i < children.size(); ++i) {
                queue.append(qMakePair(QString().fromStdString(children[i].path), subDstDir));
            }
        }
    }
    qDebug() << __func__ << 806 << "task count:" << m_pairList.size() << "total bytes:" << totalBytes;
    return totalBytes;
}

// UNPROMOTED-CTX: FIRMWAREEXE 0x0016eabc
// UNPROMOTED-SYM: _ZN17ShowCameraPicture18on_copyBtn_clickedEv
void ShowCameraPicture::on_copyBtn_clicked() {
    if (m_selectedList.isEmpty()) {
        oneButtonDialogShow(tr("Not select file."), tr("Confirm"));
        return;
    }
    pthread_t pid = 0;
    m_totalSize = 0;
    m_copiedSize = 0;
    if (!MainWindow::instMainWindow->m_bUsbMounted) {
        oneButtonDialogShow(tr("Please insert USB Disk."), tr("Ok"));
        return;
    }
    long long totalSize = buildCopyTaskList();
    if (totalSize < 0) {
        oneButtonDialogShow(tr("Copy failed, please try again."), tr("Ok"));
        return;
    }
    if (m_pairList.isEmpty()) {
        oneButtonDialogShow(tr("Not select file."), tr("Confirm"));
        return;
    }
    m_totalSize = totalSize;
    if (check_free_space("/media") < (long long)m_totalSize) {
        oneButtonDialogShow(tr("Insufficient RAM."), tr("Ok"));
        return;
    }
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(tr("Copying file..."));
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Copying file..."), 0);
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    this->repaint();
    QCoreApplication::processEvents();

    pthread_attr_t attr;
    size_t stacksize;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 1024 * 1024);
    if (pthread_create(&pid, &attr, pthreadCopyCameraImage, this) != 0) {
        qCritical() << "../source/UI/showCameraPicture.cpp" << __func__ << "create pthread error";
    }
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/showCameraPicture.cpp" << __func__ << "pthread size: " << stacksize;
    pthread_detach(pid);
}

// UNPROMOTED-CTX: FIRMWAREEXE 0x0016ef88
// UNPROMOTED-SYM: _ZN17ShowCameraPicture15slot_copyFailedEv
void ShowCameraPicture::slot_copyFailed() {
    qCritical() << "../source/UI/showCameraPicture.cpp" << __func__;
    m_selectedList.clear();
    for (int i = 0; i < 4; ++i) {
        m_checkBoxes[i]->setVisible(false);
    }
    for (int i = 0; i < 4; ++i) {
        m_checkBoxes[i]->setChecked(false);
    }
    m_bSelectMode = false;
    ui->groupBox->setVisible(true);
    ui->groupBox2->setVisible(false);
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, tr("Copy failed, please try again."));
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("Copy failed, please try again."), tr("Ok"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
    QCoreApplication::processEvents();
    this->update();
}

// UNPROMOTED-CTX: FIRMWAREEXE 0x0016f1c8
// UNPROMOTED-SYM: _ZN17ShowCameraPicture19slot_copySuccessfulEv
void ShowCameraPicture::slot_copySuccessful() {
    qCritical() << "../source/UI/showCameraPicture.cpp" << __func__;
    m_selectedList.clear();
    for (int i = 0; i < 4; ++i) {
        m_checkBoxes[i]->setVisible(false);
    }
    for (int i = 0; i < 4; ++i) {
        m_checkBoxes[i]->setChecked(false);
    }
    m_bSelectMode = false;
    ui->groupBox->setVisible(true);
    ui->groupBox2->setVisible(false);
    for (int i = 0; i < 4; ++i) {
        if (m_mode != ShowCamera_Video) {
            m_picBtns[i]->setStyleSheet("QToolButton{border:0px;color:#FFFFFF;border-radius:20px;padding-top:5px;font:20px}QToolButton:pressed{border: 0px;color:#3993FA}");
        }
    }
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_2, tr("Copied"));
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_2, tr("Copied"), tr("Ok"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
    QCoreApplication::processEvents();
}

// UNPROMOTED-CTX: FIRMWAREEXE 0x0016f43c
// UNPROMOTED-SYM: _ZN17ShowCameraPicture11copyProcessEii
void ShowCameraPicture::copyProcess(int copied, int total) {
    if (copied == total) {
        m_copiedSize += copied;
        if (ProgressDialog::instProgressDialog) {
            ProgressDialog::instProgressDialog->setValue(m_copiedSize);
        }
        qDebug() << "../source/UI/showCameraPicture.cpp" << "Copy file finish: " << m_copiedSize << " totalSize:" << m_totalSize;
    } else {
        if (ProgressDialog::instProgressDialog) {
            ProgressDialog::instProgressDialog->setValue(m_copiedSize + copied);
        }
    }
}

// UNPROMOTED-CTX: FIRMWAREEXE 0x0016f630
// UNPROMOTED-SYM: _ZN17ShowCameraPicture14slot_usbRemoveEv
void ShowCameraPicture::slot_usbRemove() {
    qCritical() << "../source/UI/showCameraPicture.cpp" << __func__;
    if (m_bCopying) {
        m_bCopying = false;
    }
}

// UNPROMOTED: FIRMWAREEXE 0x0016f7c4 _ZN17ShowCameraPicture19showFileMsgToWidgetEv
void ShowCameraPicture::showFileMsgToWidget() {
    qDebug() << "../source/UI/showCameraPicture.cpp" << __func__;
    QString fileName;
    QString elided;
    QString fullPath;
    if (m_field68 == 0) {
        visibleBtn(false);
        for (int i = 0; i < 4; ++i) {
            m_checkBoxes[i]->setVisible(false);
        }
        return;
    }
    if (m_field68 > 3) {
        for (int i = 0; i < 4; ++i) {
            m_picBtns[i]->setVisible(true);
            m_labels[i]->setVisible(true);
        }
        for (int i = 0; i < 4; ++i) {
            fullPath = QString().fromStdString(m_files[i].path);
            fileName = QString().fromStdString(ffsdk::FileManager::fileName(m_files[i].path));
            qDebug() << "../source/UI/showCameraPicture.cpp" << "path: " << fullPath;
            if (m_files[i].type == 1) {
                if (m_mode == ShowCamera_Video) {
                    QFileInfo fi(fileName);
                    QString thumb = QString("/data/camera/video") + "/" + fi.completeBaseName().trimmed() + ".bmp";
                    QFile f(thumb);
                    m_picBtns[i]->setIconSize(QSize(182, 132));
                    if (f.exists()) {
                        m_picBtns[i]->setIcon(QIcon(thumb));
                    } else {
                        m_picBtns[i]->setIcon(QIcon(ICON_PATH + "G_File.png"));
                    }
                    QFontMetrics fm(m_picBtns[i]->font());
                    elided = fm.elidedText(fileName, Qt::ElideRight, m_picBtns[i]->width());
                    m_labels[i]->setText(elided);
                } else {
                    m_picBtns[i]->setIcon(QIcon(QPixmap(fullPath).scaled(m_picBtns[i]->size())));
                    QFontMetrics fm(m_picBtns[i]->font());
                    elided = fm.elidedText(fileName, Qt::ElideRight, m_picBtns[i]->width());
                    m_labels[i]->setText(elided);
                }
                refreshCheckBox(i, fullPath);
            } else if (m_files[i].type == 2) {
                m_picBtns[i]->setIconSize(QSize(150, 130));
                m_picBtns[i]->setIcon(QIcon(ICON_PATH + "Folder.png"));
                refreshCheckBox(i, fullPath);
                QFontMetrics fm(m_picBtns[i]->font());
                elided = fm.elidedText(fileName, Qt::ElideRight, m_picBtns[i]->width());
                m_labels[i]->setText(elided);
            }
            m_picBtns[i]->setVisible(true);
            m_labels[i]->setVisible(true);
        }
    } else {
        visibleBtn(false);
        for (int i = 0; i < 4; ++i) {
            m_checkBoxes[i]->setVisible(false);
        }
        for (size_t i = 0; i < m_files.size(); ++i) {
            fullPath = QString().fromStdString(m_files[i].path);
            fileName = QString().fromStdString(ffsdk::FileManager::fileName(m_files[i].path));
            qDebug() << "../source/UI/showCameraPicture.cpp" << "path: " << fullPath;
            if (m_files[i].type == 1) {
                if (m_mode == ShowCamera_Video) {
                    QFileInfo fi(fileName);
                    QString base = fi.completeBaseName().trimmed();
                    QString thumb = QString("/data/camera/video") + "/" + base + ".bmp";
                    QFileInfo thumbInfo(thumb);
                    QPixmap pix(thumb);
                    qDebug() << __func__ << 459 << "video path:" << fullPath << "file name:" << fileName << "complete base name:" << base << "icon path:" << thumb << "icon exists:" << thumbInfo.exists() << "icon size:" << thumbInfo.size() << "pixmap isNull:" << pix.isNull() << "pixmap size:" << pix.size();
                    m_picBtns[i]->setIconSize(QSize(182, 132));
                    if (thumbInfo.exists() && thumbInfo.size() > 0 && !pix.isNull()) {
                        m_picBtns[i]->setIcon(QIcon(pix));
                        qDebug() << __func__ << 471 << "use video bmp icon:" << thumb;
                    } else {
                        m_picBtns[i]->setIcon(QIcon(ICON_PATH + "G_File.png"));
                        qWarning() << __func__ << 474 << "use default video icon, bmp check failed:" << thumb;
                    }
                    QFontMetrics fm(m_picBtns[i]->font());
                    elided = fm.elidedText(fileName, Qt::ElideRight, m_picBtns[i]->width());
                    m_labels[i]->setText(elided);
                } else {
                    m_picBtns[i]->setIcon(QIcon(QPixmap(fullPath).scaled(m_picBtns[i]->size())));
                    QFontMetrics fm(m_picBtns[i]->font());
                    elided = fm.elidedText(fileName, Qt::ElideRight, m_picBtns[i]->width());
                    m_labels[i]->setText(elided);
                }
                refreshCheckBox(i, fullPath);
            } else if (m_files[i].type == 2) {
                m_picBtns[i]->setIconSize(QSize(150, 130));
                m_picBtns[i]->setIcon(QIcon(ICON_PATH + "Folder.png"));
                refreshCheckBox(i, fullPath);
                QFontMetrics fm(m_picBtns[i]->font());
                elided = fm.elidedText(fileName, Qt::ElideRight, m_picBtns[i]->width());
                m_labels[i]->setText(elided);
            }
            m_picBtns[i]->setVisible(true);
            m_labels[i]->setVisible(true);
        }
    }
}
// UNPROMOTED: FIRMWAREEXE 0x00170750 _ZN17ShowCameraPicture15getDiskFileListE7QStringb
void ShowCameraPicture::getDiskFileList(QString path, bool isSort) {
    qCritical() << "../source/UI/showCameraPicture.cpp" << __func__ << "search path" << path << "isSort: " << isSort;
    for (int i = 0; i < 4; ++i) {
        m_picBtns[i]->setStyleSheet("QToolButton{border:0px;color:#FFFFFF;border-radius:20px;padding-top:5px;font:20px}QToolButton:pressed{border: 0px;color:#3993FA}");
        if (m_mode == ShowCamera_Image) {
            m_picBtns[i]->setIconSize(QSize(150, 130));
        }
    }
    m_curPath = path;
    m_files.clear();
    std::vector<ffsdk::FileInfo> rawFiles;
    visibleBtn(false);
    m_page = 0;
    std::vector<std::string> suffix = currentSuffix();
    if (ffsdk::FileManager::entryList(rawFiles, path.toStdString(), false, false, isSort, "", suffix) != 0) {
        qDebug() << "../source/UI/showCameraPicture.cpp" << __func__ << "entrylist error";
        return;
    }
    if (!isSort) {
        std::list<ffsdk::FileInfo> tmpList;
        for (size_t i = 0; i < rawFiles.size(); ++i) {
            tmpList.push_back(rawFiles[i]);
        }
        rawFiles.clear();
        tmpList.sort(compare_character_AZ());
        for (std::list<ffsdk::FileInfo>::iterator it = tmpList.begin(); it != tmpList.end(); ++it) {
            rawFiles.push_back(*it);
        }
        tmpList.clear();
    }
    for (size_t i = 0; i < rawFiles.size(); ++i) {
        if (rawFiles[i].type == 2) {
            std::vector<ffsdk::FileInfo> subFiles;
            ffsdk::FileManager::entryList(subFiles, rawFiles[i].path, false, false, isSort, "", suffix);
            qDebug() << "../source/UI/showCameraPicture.cpp" << "Show Dir:" << QString().fromStdString(rawFiles[i].path);
            if (!subFiles.empty()) {
                m_files.push_back(rawFiles[i]);
            } else {
                ffsdk::FileManager::removeDir(rawFiles[i].path, false);
                sync();
            }
        }
    }
    for (size_t i = 0; i < rawFiles.size(); ++i) {
        if (rawFiles[i].type == 1) {
            QString filePath = QString().fromStdString(rawFiles[i].path);
            if (QFileInfo(filePath).fileName() == "timelapse_tmp.mp4") {
                if (MainWindow::instMainWindow && MainWindow::instMainWindow->m_bDelayVideoGenerating.load()) {
                    qDebug() << __func__ << 214 << "delay video generating, skip tmp:" << filePath;
                    continue;
                }
                qCritical() << __func__ << 217 << "remove delay video tmp residue:" << filePath;
                ffsdk::FileManager::remove(filePath.toStdString());
                sync();
                continue;
            }
            m_files.push_back(rawFiles[i]);
        }
    }
    m_field68 = m_files.size();
    m_field70 = (m_field68 - 1) / 4 + 1;
    ui->label->setText("1/" + QString::number(m_field70));
    if (m_field70 == 1) {
        ui->up->setEnabled(false);
        ui->down->setEnabled(false);
    } else {
        ui->up->setEnabled(false);
        ui->down->setEnabled(true);
    }
    qDebug() << "../source/UI/showCameraPicture.cpp" << __func__ << "vetor size:" << m_field68;
    showFileMsgToWidget();
}

// UNPROMOTED-CTX: FIRMWAREEXE 0x00171624
// UNPROMOTED-SYM: _ZN17ShowCameraPicture18refreshAfterDeleteEv
void ShowCameraPicture::refreshAfterDelete() {
    QString root = currentRootPath();
    QString cur = m_curPath;
    int depth = 0;
    while (!cur.isEmpty() && cur != root && !QFileInfo(cur).exists() && depth <= 15) {
        QDir dir(cur);
        dir.cdUp();
        cur = dir.absolutePath();
        ++depth;
    }
    if (cur.isEmpty() || !QFileInfo(cur).exists()) {
        cur = root;
    }
    ui->back->setVisible(cur != root);
    if (m_mode == ShowCamera_Image) {
        getDiskFileList(cur, false);
    } else {
        getDiskFileList(cur, true);
    }
}

// ADDRESS: FIRMWAREEXE 0x0017179c
// SYMBOL: _ZN17ShowCameraPicture20on_deleteBtn_clickedEv
void ShowCameraPicture::on_deleteBtn_clicked() {
    if (m_selectedList.size() == 0) {
        oneButtonDialogShow(tr("Not select file."), tr("Confirm"));
        return;
    }
    if (SelectDialog::instSelectDialog) {
        SelectDialog::instSelectDialog->close();
        SelectDialog::instSelectDialog = 0;
    }
    bool hasDir = false;
    for (int i = 0; i < m_selectedList.size(); ++i) {
        if (QFileInfo(m_selectedList.at(i)).isDir()) {
            hasDir = true;
            break;
        }
    }
    QString tip = hasDir ? tr("Delete folder and all files in it ?") : tr("Delete file ?");
    SelectDialog::instSelectDialog = new SelectDialog(Icon_Type_1, tip, tr("Yes"), tr("No"), 0);
    if (SelectDialog::instSelectDialog->exec() == QDialog::Accepted) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Waiting..."), 0);
        WaitMovieDialog::instWaitMovieDialog->show();
        this->repaint();
        QCoreApplication::processEvents();
        for (int i = 0; i < m_selectedList.size(); ++i) {
            int ret = removeSelectItem(m_selectedList.at(i));
            if (ret != 0) {
                qCritical() << __func__ << 1105 << "delete [Error]:" << m_selectedList.at(i) << "ret:" << ret;
            }
        }
        sync();
        WaitMovieDialog::instWaitMovieDialog->close();
        m_bSelectMode = false;
        m_bSelectAll = false;
        m_selectedList.clear();
        for (int i = 0; i < 4; ++i) {
            m_checkBoxes[i]->setVisible(false);
        }
        for (int i = 0; i < 4; ++i) {
            m_checkBoxes[i]->setChecked(false);
        }
        ui->groupBox->setVisible(true);
        ui->groupBox2->setVisible(false);
        ui->selectAllBtn->setStyleSheet("border:0px;background-image: url(:/res/icon/build/select.png);background-repeat: no-repeat;background-position: center;");
        for (int i = 0; i < 4; ++i) {
            if (m_mode != ShowCamera_Video) {
                m_picBtns[i]->setStyleSheet("QToolButton{border:0px;color:#FFFFFF;border-radius:20px;padding-top:5px;font:20px}QToolButton:pressed{border: 0px;color:#3993FA}");
            }
        }
        refreshAfterDelete();
        this->update();
    } else {
        m_bSelectMode = false;
        m_selectedList.clear();
        for (int i = 0; i < 4; ++i) {
            m_checkBoxes[i]->setVisible(false);
        }
        for (int i = 0; i < 4; ++i) {
            m_checkBoxes[i]->setChecked(false);
        }
        ui->groupBox->setVisible(true);
        ui->groupBox2->setVisible(false);
        for (int i = 0; i < 4; ++i) {
            if (m_mode != ShowCamera_Video) {
                m_picBtns[i]->setStyleSheet("QToolButton{border:0px;color:#FFFFFF;border-radius:20px;padding-top:5px;font:20px}QToolButton:pressed{border: 0px;color:#3993FA}");
            }
        }
        this->update();
    }
}

// UNPROMOTED: FIRMWAREEXE 0x00171d30 _ZN17ShowCameraPicture22slot_click_btn_clickedEv
void ShowCameraPicture::slot_click_btn_clicked() {
    QObject *btn = sender();
    int index = -1;
    for (int i = 0; i < 4; ++i) {
        if (btn == m_picBtns[i]) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        return;
    }
    int dex = index + m_page * 4;
    if (dex < 0 || (size_t)dex >= m_files.size()) {
        qWarning() << __func__ << 383 << "index out of range, dex:" << dex << "size:" << m_files.size();
        return;
    }
    QString fileName = QString().fromStdString(m_files[dex].path);
    qDebug() << "../source/UI/showCameraPicture.cpp" << __func__ << "select fileName:" << fileName;
    if (m_files[dex].type == 2) {
        if (m_bSelectMode) {
            if (m_selectedList.contains(fileName)) {
                m_selectedList.removeOne(fileName);
                m_checkBoxes[index]->setChecked(false);
            } else {
                m_selectedList.append(fileName);
                m_checkBoxes[index]->setChecked(true);
            }
        } else {
            if (m_mode == ShowCamera_Image) {
                getDiskFileList(fileName, false);
            } else {
                getDiskFileList(fileName, true);
            }
            ui->back->setVisible(true);
        }
    } else if (m_bSelectMode) {
        QString fullPath = QString().fromStdString(m_files[dex].path);
        if (m_selectedList.contains(fullPath)) {
            m_selectedList.removeOne(fullPath);
            m_checkBoxes[index]->setChecked(false);
        } else {
            m_selectedList.append(fullPath);
            m_checkBoxes[index]->setChecked(true);
        }
    } else {
        if (m_mode == ShowCamera_Video) {
            if (!PlayCameraVideo::instPlayCameraVideo) {
                PlayCameraVideo::instPlayCameraVideo = new PlayCameraVideo(fileName, 0);
                PlayCameraVideo::instPlayCameraVideo->show();
            }
        } else {
            if (!ShowBigPicture::instShowBigPicture) {
                ShowBigPicture::instShowBigPicture = new ShowBigPicture(fileName, 0);
                ShowBigPicture::instShowBigPicture->show();
            }
        }
    }
}

// UNPROMOTED: FIRMWAREEXE 0x00172168 _ZN17ShowCameraPicture15on_back_clickedEv
void ShowCameraPicture::on_back_clicked() {
    m_bSelectAll = false;
    if (m_bSelectMode) {
        if (m_selectedList.isEmpty()) {
            m_bSelectMode = false;
            m_selectedList.clear();
            for (int i = 0; i < 4; ++i) {
                m_checkBoxes[i]->setVisible(false);
            }
            for (int i = 0; i < 4; ++i) {
                m_checkBoxes[i]->setChecked(false);
            }
            this->update();
            return;
        }
        if (m_curPath == "/data/camera/jpeg" || m_curPath.contains("/data/camera/video")) {
            m_bSelectMode = false;
            m_selectedList.clear();
            for (int i = 0; i < 4; ++i) {
                m_checkBoxes[i]->setVisible(false);
            }
            for (int i = 0; i < 4; ++i) {
                m_checkBoxes[i]->setChecked(false);
            }
            this->update();
            return;
        }
    }
    if (m_curPath == "/data/camera/jpeg" || m_curPath == "/data/camera/video") {
        ui->back->setVisible(false);
        return;
    }
    QDir dir(m_curPath);
    dir.cdUp();
    m_curPath = dir.absolutePath();
    qDebug() << "../source/UI/showCameraPicture.cpp" << __func__ << " search path: " << m_curPath;
    getDiskFileList(m_curPath, true);
    if (m_curPath == "/data/camera/jpeg" || m_curPath == "/data/camera/video") {
        ui->back->setVisible(false);
    }
}

// UNPROMOTED-CTX: FIRMWAREEXE 0x001726ac
// UNPROMOTED-SYM: _ZN17ShowCameraPictureC2E20ShowCameraImageVideoP7QWidget
ShowCameraPicture::ShowCameraPicture(ShowCameraImageVideo mode, QWidget *parent)
    : QDialog(parent), ui(new Ui::ShowCameraPicture), m_mode(mode) {
    qCritical() << "../source/UI/showCameraPicture.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    instShowCameraPicture = this;
    move(250, 2);

    m_picBtns[0] = ui->tbtn1;
    m_picBtns[1] = ui->tbtn2;
    m_picBtns[2] = ui->tbtn3;
    m_picBtns[3] = ui->tbtn4;

    m_checkBoxes[0] = ui->box1;
    m_checkBoxes[1] = ui->box2;
    m_checkBoxes[2] = ui->box3;
    m_checkBoxes[3] = ui->box4;

    m_labels[0] = ui->label1;
    m_labels[1] = ui->label2;
    m_labels[2] = ui->label3;
    m_labels[3] = ui->label4;

    m_page = 0;
    m_field70 = 0;
    m_field68 = 0;
    m_totalSize = 0;
    m_copiedSize = 0;
    m_bSelectMode = false;
    m_bCopying = false;

    ui->up->setEnabled(false);
    ui->listChara->setVisible(false);
    ui->listTime->setVisible(false);

    for (int i = 0; i < 4; ++i) {
        m_picBtns[i]->setIconSize(QSize(150, 130));
        m_picBtns[i]->setToolButtonStyle(Qt::ToolButtonIconOnly);
        connect(m_picBtns[i], SIGNAL(pressed()), this, SLOT(slot_click_btn_clicked()));
    }
    for (int i = 0; i < 4; ++i) {
        m_checkBoxes[i]->setEnabled(false);
    }
    for (int i = 0; i < 4; ++i) {
        m_checkBoxes[i]->setVisible(false);
    }

    if (m_mode == ShowCamera_Image) {
        showAlbumInfo();
    } else {
        showVideoInfo();
    }

    ui->groupBox->move(140, 0);
    ui->groupBox2->move(140, 0);
    ui->groupBox->setVisible(true);
    ui->groupBox2->setVisible(false);

    connect(MainWindow::instMainWindow, SIGNAL(sig_usbUnmount()), this, SLOT(slot_usbRemove()));
    connect(this, SIGNAL(sig_copyFailed()), this, SLOT(slot_copyFailed()));
    connect(this, SIGNAL(sig_copySuccessful()), this, SLOT(slot_copySuccessful()));
}

// UNPROMOTED: FIRMWAREEXE 0x00172998 _ZN17ShowCameraPicture15on_down_pressedEv
void ShowCameraPicture::on_down_pressed() {
    QString fileName;
    QString elided;
    QString fullPath;
    if (m_field68 <= 3) {
        return;
    }
    m_page++;
    ui->up->setEnabled(true);
    if (m_page == m_field70) {
        ui->down->setEnabled(false);
    }
    int base = m_page * 4;
    if (base >= m_field68) {
        m_page--;
        return;
    }
    if (m_page + 1 == m_field70) {
        ui->down->setEnabled(false);
    }
    ui->label->setText(QString().number(m_page + 1) + "/" + QString().number(m_field70));
    if (base + 3 < m_field68) {
        if (m_bSelectMode) {
            for (int i = 0; i < 4; ++i) {
                m_checkBoxes[i]->setChecked(false);
            }
        }
        for (int i = 0; i < 4; ++i) {
            int idx = base + i;
            fullPath = QString().fromStdString(m_files[idx].path);
            fileName = QString().fromStdString(ffsdk::FileManager::fileName(m_files[idx].path));
            if (m_files[idx].type == 1) {
                if (m_mode == ShowCamera_Video) {
                    QFileInfo fi(fileName);
                    QString thumb = QString("/data/camera/video") + "/" + fi.completeBaseName().trimmed() + ".bmp";
                    QFile f(thumb);
                    m_picBtns[i]->setIconSize(QSize(182, 132));
                    if (f.exists()) {
                        m_picBtns[i]->setIcon(QIcon(thumb));
                    } else {
                        m_picBtns[i]->setIcon(QIcon(ICON_PATH + "G_File.png"));
                    }
                    QFontMetrics fm(m_picBtns[i]->font());
                    elided = fm.elidedText(fileName, Qt::ElideRight, m_picBtns[i]->width());
                    m_labels[i]->setText(elided);
                } else {
                    m_picBtns[i]->setIcon(QIcon(QPixmap(fullPath).scaled(m_picBtns[i]->size())));
                    QFontMetrics fm(m_picBtns[i]->font());
                    elided = fm.elidedText(fileName, Qt::ElideRight, m_picBtns[i]->width());
                    m_labels[i]->setText(elided);
                }
                refreshCheckBox(i, fullPath);
            } else if (m_files[idx].type == 2) {
                m_picBtns[i]->setIconSize(QSize(150, 130));
                m_picBtns[i]->setIcon(QIcon(ICON_PATH + "Folder.png"));
                refreshCheckBox(i, fullPath);
                QFontMetrics fm(m_picBtns[i]->font());
                elided = fm.elidedText(fileName, Qt::ElideRight, m_picBtns[i]->width());
                m_labels[i]->setText(elided);
            }
            m_picBtns[i]->setVisible(true);
            m_labels[i]->setVisible(true);
        }
    } else {
        for (int i = 0; i < 4; ++i) {
            m_picBtns[i]->setVisible(false);
            m_labels[i]->setVisible(false);
            m_checkBoxes[i]->setVisible(false);
            m_checkBoxes[i]->setChecked(false);
        }
        int rem = m_field68 - base;
        for (int i = 0; i < rem; ++i) {
            int idx = base + i;
            fullPath = QString().fromStdString(m_files[idx].path);
            fileName = QString().fromStdString(ffsdk::FileManager::fileName(m_files[idx].path));
            if (m_files[idx].type == 1) {
                if (m_mode == ShowCamera_Video) {
                    QFileInfo fi(fileName);
                    QString thumb = QString("/data/camera/video") + "/" + fi.completeBaseName().trimmed() + ".bmp";
                    QFile f(thumb);
                    m_picBtns[i]->setIconSize(QSize(182, 132));
                    if (f.exists()) {
                        m_picBtns[i]->setIcon(QIcon(thumb));
                    } else {
                        m_picBtns[i]->setIcon(QIcon(ICON_PATH + "G_File.png"));
                    }
                    QFontMetrics fm(m_picBtns[i]->font());
                    elided = fm.elidedText(fileName, Qt::ElideRight, m_picBtns[i]->width());
                    m_labels[i]->setText(elided);
                } else {
                    m_picBtns[i]->setIcon(QIcon(QPixmap(fullPath).scaled(m_picBtns[i]->size())));
                    QFontMetrics fm(m_picBtns[i]->font());
                    elided = fm.elidedText(fileName, Qt::ElideRight, m_picBtns[i]->width());
                    m_labels[i]->setText(elided);
                }
                refreshCheckBox(i, fullPath);
            } else if (m_files[idx].type == 2) {
                m_picBtns[i]->setIconSize(QSize(150, 130));
                m_picBtns[i]->setIcon(QIcon(ICON_PATH + "Folder.png"));
                refreshCheckBox(i, fullPath);
                QFontMetrics fm(m_picBtns[i]->font());
                elided = fm.elidedText(fileName, Qt::ElideRight, m_picBtns[i]->width());
                m_labels[i]->setText(elided);
            }
            m_picBtns[i]->setVisible(true);
            m_labels[i]->setVisible(true);
        }
    }
}

// UNPROMOTED-CTX: FIRMWAREEXE 0x001735cc
// UNPROMOTED-SYM: _ZN17ShowCameraPicture13on_up_pressedEv
void ShowCameraPicture::on_up_pressed() {
    QString fullPath;
    QString fileName;
    QString elided;
    ui->down->setEnabled(true);
    if (m_field68 <= 3 || m_page == 0) {
        return;
    }
    m_page--;
    if (m_page == 0) {
        ui->up->setEnabled(false);
    }
    int base = m_page * 4;
    ui->label->setText(QString().number(m_page + 1) + "/" + QString().number(m_field70));
    if (m_bSelectMode) {
        for (int i = 0; i < 4; ++i) {
            m_checkBoxes[i]->setChecked(false);
        }
    }
    for (int i = 0; i < 4; ++i) {
        int idx = base + i;
        fullPath = QString().fromStdString(m_files[idx].path);
        fileName = QString().fromStdString(ffsdk::FileManager::fileName(m_files[idx].path));
        if (m_files[idx].type == 1) {
            if (m_mode == ShowCamera_Video) {
                QFileInfo fi(fileName);
                QString thumb = QString("/data/camera/video") + "/" + fi.completeBaseName().trimmed() + ".bmp";
                QFile f(thumb);
                m_picBtns[i]->setIconSize(QSize(182, 132));
                if (f.exists()) {
                    m_picBtns[i]->setIcon(QIcon(thumb));
                } else {
                    m_picBtns[i]->setIcon(QIcon(ICON_PATH + "G_File.png"));
                }
                QFontMetrics fm(m_picBtns[i]->font());
                elided = fm.elidedText(fileName, Qt::ElideRight, m_picBtns[i]->width());
                m_labels[i]->setText(elided);
            } else {
                m_picBtns[i]->setIcon(QIcon(QPixmap(fullPath).scaled(m_picBtns[i]->size())));
                QFontMetrics fm(m_picBtns[i]->font());
                elided = fm.elidedText(fileName, Qt::ElideRight, m_picBtns[i]->width());
                m_labels[i]->setText(elided);
            }
            refreshCheckBox(i, fullPath);
        } else if (m_files[idx].type == 2) {
            m_picBtns[i]->setIconSize(QSize(150, 130));
            m_picBtns[i]->setIcon(QIcon(ICON_PATH + "Folder.png"));
            refreshCheckBox(i, fullPath);
            QFontMetrics fm(m_picBtns[i]->font());
            elided = fm.elidedText(fileName, Qt::ElideRight, m_picBtns[i]->width());
            m_labels[i]->setText(elided);
        }
        m_picBtns[i]->setVisible(true);
        m_labels[i]->setVisible(true);
    }
}


// UNPROMOTED: FIRMWAREEXE 0x00173d24 _ZL11calcFileMd5RK7QString
static QString calcFileMd5(const QString &filePath) {
    if (filePath.isEmpty()) {
        return QString();
    }
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        qCritical() << __func__ << 46 << "open fail:" << filePath << file.errorString();
        return QString();
    }
    QCryptographicHash hash(QCryptographicHash::Md5);
    while (!file.atEnd()) {
        QByteArray data = file.read(4096);
        if (data.isEmpty()) {
            qCritical() << __func__ << 53 << "read fail:" << filePath << file.errorString();
            file.close();
            return QString();
        }
        hash.addData(data);
    }
    file.close();
    return QString(hash.result().toHex());
}

// UNPROMOTED: FIRMWAREEXE 0x001740ac _Z22pthreadCopyCameraImagePv
void *pthreadCopyCameraImage(void *arg) {
    ShowCameraPicture *self = (ShowCameraPicture *)arg;
    qCritical() << "../source/UI/showCameraPicture.cpp" << __func__;
    QList<QPair<QString, QString> > tasks = self->m_pairList;
    self->m_bCopying = true;
    bool g_isFail = false;
    for (int i = 0; i < tasks.size(); ++i) {
        if (!MainWindow::instMainWindow->m_bUsbMounted) {
            self->sig_copyFailed();
            qCritical() << "copy fail , usb remove";
            g_isFail = true;
            break;
        }
        QString srcPath = tasks.at(i).first;
        QString targetPath = tasks.at(i).second;
        qDebug() << "ffsdk::FileManager::copy start targetPath:" << targetPath;
        int ret = ffsdk::FileManager::copy(srcPath.toStdString(), targetPath.toStdString(), std::bind(CameraCopyProgressCB, std::placeholders::_1, std::placeholders::_2));
        qDebug() << "ffsdk::FileManager::copy end";
        if (ret != 0) {
            qDebug() << "copy file fail, copy error";
            self->sig_copyFailed();
            g_isFail = true;
            break;
        }
        qDebug() << "copy file finished.";
        long long srcSize = QFileInfo(srcPath).size();
        long long dstSize = QFileInfo(targetPath).size();
        if (srcSize != dstSize) {
            QFile(targetPath).remove();
            sync();
            self->sig_copyFailed();
            qCritical() << __func__ << 902 << "size not same, src:" << srcSize << "dst:" << dstSize;
            g_isFail = true;
            break;
        }
        QString srcFileMd5Str = calcFileMd5(srcPath);
        QString dstFileMd5Str = calcFileMd5(targetPath);
        if (srcFileMd5Str.isEmpty() || dstFileMd5Str.isEmpty()) {
            qCritical() << __func__ << 911 << "md5 read fail, retry once";
            sync();
            srcFileMd5Str = calcFileMd5(srcPath);
            dstFileMd5Str = calcFileMd5(targetPath);
        }
        qDebug() << __func__ << "srcFileMd5Str=" << srcFileMd5Str << "dstFileMd5Str=" << dstFileMd5Str;
        if (srcFileMd5Str.isEmpty() || dstFileMd5Str.isEmpty() || srcFileMd5Str != dstFileMd5Str) {
            QFile(targetPath).remove();
            sync();
            self->sig_copyFailed();
            if (srcFileMd5Str.isEmpty() || dstFileMd5Str.isEmpty()) {
                qCritical() << __func__ << 925 << "copy file fail, md5 calc fail:" << targetPath;
            } else {
                qCritical() << __func__ << 927 << "copy file fail, md5 not same:" << targetPath;
            }
            g_isFail = true;
            break;
        }
    }
    if (!MainWindow::instMainWindow->m_bUsbMounted) {
        self->sig_copyFailed();
        qCritical() << "copy fail , usb remove";
        g_isFail = true;
    }
    qCritical() << "../source/UI/showCameraPicture.cpp" << __func__ << "g_isFail : " << g_isFail;
    if (!g_isFail) {
        self->sig_copySuccessful();
    }
    self->m_bCopying = false;
    qCritical() << "..................copy progress finished...............";
    return 0;
}
