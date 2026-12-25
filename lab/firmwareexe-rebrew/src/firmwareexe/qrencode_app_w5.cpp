#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QLabel>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

class Ui_QrencodeApp {
public:
    QToolButton *back;       // +0x00
    QWidget *qrcodeWidget;   // +0x04
    QLabel *qrcodeTip;       // +0x08
    QWidget *widget;         // +0x0c
    QLabel *labelQrencode;   // +0x10
    QToolButton *refresh;    // +0x14
    QWidget *noNetworkWidget;// +0x18
    QLabel *noNetwork;       // +0x1c
    QWidget *accountWidget;  // +0x20
    QLabel *accountName;     // +0x24
    QToolButton *out;        // +0x28
    QLabel *accountIcon;     // +0x2c
    QWidget *lanWidget;      // +0x30
    QLabel *lantip;          // +0x34

    void setupUi(QWidget *QrencodeApp);
    void retranslateUi(QWidget *QrencodeApp);
};

namespace Ui {
class QrencodeApp : public Ui_QrencodeApp {};
}

#include <QtGui/QDialog>

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void mainStartAppClient();
};

class QrencodeApp : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    Ui::QrencodeApp *ui; // +0x14

    void clearUserThum();
    void showNoNetwork();
    void showExistOutFailed();
    void showExistOut();
    void createQrencode();
    void onGetUserInfoResult(int ret);
};

// ADDRESS: FIRMWAREEXE 0x001aa808
// SYMBOL: _ZN11QrencodeApp13clearUserThumEv
void QrencodeApp::clearUserThum() {
    qDebug() << "clearUserThum" << 338;
    if (ui->accountIcon != 0) {
        ui->accountIcon->clear();
    }
}

// ADDRESS: FIRMWAREEXE 0x001aab10
// SYMBOL: _ZN11QrencodeApp13showNoNetworkEv
void QrencodeApp::showNoNetwork() {
    qDebug() << __FUNCTION__ << 222;
    ui->noNetworkWidget->show();
    ui->accountWidget->hide();
    ui->qrcodeWidget->hide();
    ui->lanWidget->hide();
}

// ADDRESS: FIRMWAREEXE 0x001aa968
// SYMBOL: _ZN11QrencodeApp18showExistOutFailedEv
void QrencodeApp::showExistOutFailed() {
    qDebug() << "../source/UI/qrencodeApp.cpp" << __FUNCTION__;
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    update();
}

// ADDRESS: FIRMWAREEXE 0x001af3cc
// SYMBOL: _ZN11QrencodeApp12showExistOutEv
void QrencodeApp::showExistOut() {
    qDebug() << "../source/UI/qrencodeApp.cpp" << __FUNCTION__;
    createQrencode();
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    update();
}

// ADDRESS: FIRMWAREEXE 0x001aee40
// SYMBOL: _ZN11QrencodeApp19onGetUserInfoResultEi
void QrencodeApp::onGetUserInfoResult(int ret) {
    qDebug() << __FUNCTION__ << 88 << " ret: " << ret;
    if (ret == -2) {
        MainWindow::instMainWindow->mainStartAppClient();
        createQrencode();
    }
}
