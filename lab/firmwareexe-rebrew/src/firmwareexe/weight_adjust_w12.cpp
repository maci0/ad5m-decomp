#include <stdint.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2
};

class SerialObject {
public:
    bool checkLevelPinStatus();
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    float getWeightValue();
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    void *ui;
    ConfirmDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
};

struct WeightAdjustUi {
    void *widget;   // +0x00
    QLabel *labelM114; // +0x04
    QLabel *label;  // +0x08
};

class WeightAdjust : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    WeightAdjustUi *ui;     // +0x14
    SerialObject *m_serial; // +0x18
    float m_zPosition;      // +0x1c
    void *m_timer;          // +0x20

    void getWeightValue();
    void on_H1_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00189850
// SYMBOL: _ZN12WeightAdjust14getWeightValueEv
void WeightAdjust::getWeightValue() {
    float v = MainWindow::instMainWindow->getWeightValue();
    ui->label->setText(tr("Weight: ") + QString().number((double)v, 'f', 1));
}

// Candidate for FIRMWAREEXE 0x00189978 (existing SIZE_MISMATCH in ff_batch9_final_o2.cpp - no // ADDRESS: during test)
void WeightAdjust::on_H1_clicked() {
    if (m_serial->checkLevelPinStatus()) {
        return;
    }
    QString msg = tr("Level probe can not clear.\nPlease check the level probe.");
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, QString(msg), ConfirmDialog::tr("Ok"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
    repaint();
    QCoreApplication::processEvents();
}
