#include <QtCore/QCoreApplication>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

enum Icon_Type {
    ICON_0 = 0,
    ICON_1 = 1
};

class SerialObject {
public:
    bool checkLevelPinStatus();
};

class ConfirmDialog : public QDialog {
    Q_OBJECT
public:
    static ConfirmDialog *instConfirmDialog;
    void *m_ui;
    ConfirmDialog(Icon_Type type, QString text, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type type, QString text);
};

class WeightAdjust : public QWidget {
    Q_OBJECT
public:
    char _pad[0x4];
    SerialObject *m_serial;

    void on_H1_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00189978
// SYMBOL: _ZN12WeightAdjust13on_H1_clickedEv
void WeightAdjust::on_H1_clicked()
{
    if (!m_serial->checkLevelPinStatus()) {
        QString text = tr("Level probe can not clear.\nPlease check the level probe.");
        if (ConfirmDialog::instConfirmDialog == 0) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_1, QString(text), ConfirmDialog::tr("Ok"), 0);
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(ICON_1, text);
        }
        ConfirmDialog::instConfirmDialog->setVisible(true);
        repaint();
        QCoreApplication::processEvents();
    }
}
