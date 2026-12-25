#include <stdint.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QStringList>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_print_w10_rodata_anchor() { return __func__; }

enum Machine_Status {
    Machine_Status_Paused = 2
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setMainMachineStatus(Machine_Status s);
};

class OneLableDialog : public QDialog {
public:
    static OneLableDialog *instOneLableDialog;
};

namespace Ui {
class Print {
public:
    uint8_t pad00[0xc4];
    QLabel *label_state;            // +0xc4
};
}

class Print : public QDialog {
    Q_OBJECT
public:
    uint8_t pad14[0x2c - 0x14];
    Ui::Print *ui;                  // +0x2c
    bool m_isCancel;                // +0x30
    uint8_t pad31[0x54 - 0x31];
    QString m_filePath;             // +0x54
    uint8_t pad58[0x110 - 0x58];
    int m_printState;               // +0x110

    void homePrintPauseFinish();
    void printPauseToMain();
    void initWidget();
    void startPthreadUncompress();
    void getPrintFileDetailMsg(QString path);
};

// ADDRESS: FIRMWAREEXE 0x00138804
// SYMBOL: _ZN5Print20homePrintPauseFinishEv
void Print::homePrintPauseFinish()
{
    if (m_printState == 6 || m_isCancel) {
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << " has been cancel";
        return;
    }
    ui->label_state->setText(tr("- Paused -"));
    if (OneLableDialog::instOneLableDialog != 0) {
        OneLableDialog::instOneLableDialog->close();
        OneLableDialog::instOneLableDialog = 0;
    }
    m_printState = 4;
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_Paused);
    emit printPauseToMain();
}

// UNPROMOTED: Print::initWidget 0x00146fe8 (430 B) - TU-context sibling for homePrintPauseFinish; best 275/430 B (414 B) at lui=100 iug=20
void Print::initWidget()
{
    QString suffix = m_filePath.split("/").last().split('.').last().trimmed();
    QString path;
    if (suffix == "3mf") {
        startPthreadUncompress();
    } else {
        path = m_filePath;
        getPrintFileDetailMsg(path);
    }
}
