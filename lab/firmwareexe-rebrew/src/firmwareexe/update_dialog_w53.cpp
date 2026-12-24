#include <stdint.h>
#include <unistd.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QProgressBar>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

class UpdateManager : public QObject {
public:
    void getCurrentFirmwareUpdateProcess(int &process);
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    bool getNetworkConnectStatus();
    uint8_t pad[0x2e4 - sizeof(QWidget)];
    UpdateManager *m_updateManager;
};

class Ui_UpdateMainDialog {
public:
    QWidget *widgetMain;
    QLabel *labelMessage;
    QProgressBar *progressBar;
    QToolButton *btnRecord;
    QToolButton *btnNo;
    QToolButton *btnUpdate;
    QToolButton *btnUpdateForce;
    QToolButton *btnLogs;
    QWidget *widgetComplete;
    QLabel *title;
    QToolButton *restart;
    QLabel *completeTip;
    QLabel *icon;
    QWidget *widgetSearch;
    QLabel *labelWait;
    QLabel *searchTip;
};

class UpdateMainDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    uint8_t pad14[0x20 - sizeof(QDialog)];
    Ui_UpdateMainDialog *ui;
    bool m_showProgressBar;
    bool m_findNewFirmware;

    void sig_updateProgress();
    void sig_showProgressBar();
    void sig_hideProgressBar();
    void sig_findNewFirmware();
    int updateProcess();
};

// ADDRESS: FIRMWAREEXE 0x001826e0
// SYMBOL: _ZN16UpdateMainDialog13updateProcessEv
int UpdateMainDialog::updateProcess() {
    qDebug() << __FUNCTION__ << "Network: "
             << MainWindow::instMainWindow->getNetworkConnectStatus();
    if (!MainWindow::instMainWindow->getNetworkConnectStatus()) {
        ui->widgetSearch->setVisible(false);
        ui->widgetComplete->setVisible(true);
        ui->widgetMain->setVisible(false);
        ui->completeTip->setText(tr("Please make sure the\nnetwork has been connected\nand try again!"));
        ui->icon->setStyleSheet(
            "QLabel{background-image: url(:/res/icon/dialog/fail.png);"
            "background-repeat: no-repeat;background-position: center;}");
        return 0;
    }

    int status;
    MainWindow::instMainWindow->m_updateManager->getCurrentFirmwareUpdateProcess(status);
    qCritical() << "../source/dialog/updateMainDialog.cpp" << __FUNCTION__ << status;

    switch (status) {
    case 0:
        ui->widgetSearch->setVisible(true);
        ui->widgetComplete->setVisible(false);
        ui->widgetMain->setVisible(false);
        ui->searchTip->setText(tr("Checking new version\nof firmware..."));
        return 0;
    case 1:
        ui->labelMessage->setText(tr("Downloading..."));
        if (!m_showProgressBar) {
            m_showProgressBar = true;
            emit sig_showProgressBar();
        }
        return 0;
    case 2:
        if (!m_showProgressBar) {
            m_showProgressBar = true;
            emit sig_showProgressBar();
        }
        emit sig_updateProgress();
        return 0;
    case 3:
        if (m_showProgressBar) {
            m_showProgressBar = false;
            emit sig_hideProgressBar();
        }
        if (!m_findNewFirmware) {
            m_findNewFirmware = true;
            emit sig_findNewFirmware();
        }
        return 0;
    case 4:
        ui->widgetSearch->setVisible(false);
        ui->widgetMain->setVisible(false);
        ui->widgetComplete->setVisible(true);
        ui->icon->setStyleSheet(
            "QLabel{background-image: url(:/res/icon/dialog/fail.png);"
            "background-repeat: no-repeat;background-position: center;}");
        ui->completeTip->setText(tr("Update failed.\nPlease check the network\nand try again!"));
        ui->restart->setVisible(true);
        return -1;
    case 5:
        ui->widgetMain->setVisible(false);
        ui->widgetSearch->setVisible(true);
        ui->widgetComplete->setVisible(false);
        ui->searchTip->setText(tr("Installing..."));
        ui->btnNo->setVisible(false);
        ui->btnUpdate->setVisible(false);
        ui->btnRecord->setVisible(false);
        ui->btnLogs->setVisible(false);
        ui->btnUpdateForce->setVisible(false);
        return 0;
    case 6:
        ui->widgetMain->setVisible(false);
        ui->widgetSearch->setVisible(true);
        ui->widgetComplete->setVisible(false);
        ui->searchTip->setText(tr("Installing..."));
        ui->btnNo->setVisible(false);
        ui->btnUpdate->setVisible(false);
        ui->btnRecord->setVisible(false);
        ui->btnLogs->setVisible(false);
        ui->btnUpdateForce->setVisible(false);
        QCoreApplication::processEvents();
        return 0;
    case 7:
        ui->widgetSearch->setVisible(false);
        ui->widgetComplete->setVisible(true);
        ui->widgetMain->setVisible(false);
        ui->restart->setVisible(false);
        ui->icon->setStyleSheet(
            "QLabel{background-image: url(:/res/icon/dialog/success.png);"
            "background-repeat: no-repeat;background-position: center;}");
        ui->completeTip->setText(tr("update completed.") + "\n" + tr("Please restart printer."));
        usleep(2500000);
        usleep(2500000);
        return -1;
    case 8:
        ui->widgetSearch->setVisible(false);
        ui->widgetComplete->setVisible(true);
        ui->widgetMain->setVisible(false);
        ui->icon->setStyleSheet(
            "QLabel{background-image: url(:/res/icon/dialog/success.png);"
            "background-repeat: no-repeat;background-position: center;}");
        ui->completeTip->setText(
            tr("It's the latest version.\nVersion: V") +
            QString("5.2.0 20261110").section(QChar(' '), 0, 0).trimmed());
        return 0;
    default:
        return 0;
    }
}
