#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QPushButton>

namespace Ui {
class DelayDialog {
public:
    char _pad[0x8];
    QPushButton *confirm;
};
}

class DelayDialog : public QDialog {
    Q_OBJECT
public:
    Ui::DelayDialog *ui;
    int m_delayCount;

    void slot_delay();
    void on_confirm_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0018b8d0
// SYMBOL: _ZN11DelayDialog10slot_delayEv
void DelayDialog::slot_delay()
{
    m_delayCount--;
    if (m_delayCount <= 0) {
        m_delayCount = 5;
        on_confirm_clicked();
        return;
    }
    ui->confirm->setText(tr("Continue") + " (" + QString().number(m_delayCount) + ")");
    QTimer::singleShot(1000, this, SLOT(slot_delay()));
}
