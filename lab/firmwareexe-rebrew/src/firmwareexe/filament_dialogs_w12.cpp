#include <stdint.h>

#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

#include <QtCore/QDebug>

enum Icon_Type {
    ICON_NONE = 0,
    ICON_WARN = 1,
    ICON_OK = 2
};

class SelectDialog : public QDialog {
public:
    static SelectDialog *instSelectDialog;
    void *ui;
    SelectDialog(Icon_Type icon, QString msg, QString okText, QString cancelText, QWidget *parent = 0);
};

class SerialObject {
public:
    uint8_t pad_00[0x72];
    bool m_isPreheating; // +0x72
    void setNozzleHeat(int temp);
};

class Print : public QDialog {
public:
    static Print *instPrint;
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setOperationFilament(bool flag);
    void setPrinterStatus(bool a, bool b);
};

class LoadFilament : public QWidget {
public:
    static LoadFilament *instLoadFilament;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    void *ui;               // +0x14
    QTimer *m_timer;        // +0x18
    SerialObject *m_serial; // +0x1c
    int m_targetTemp;       // +0x20
    int m_retryCount;       // +0x24
    int m_elapsedSec;       // +0x28
    bool m_isIdle;          // +0x2c
    uint8_t pad_2d[0x34 - 0x2d];
    int m_state;            // +0x34

    virtual ~LoadFilament();
    void initWidget();
    void closeWidget();
};

class ChangeFilament : public QWidget {
public:
    static ChangeFilament *instChangeFilament;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    void *ui;               // +0x14
    QTimer *m_timer;        // +0x18
    SerialObject *m_serial; // +0x1c
    int m_targetTemp;       // +0x20
    int m_retryCount;       // +0x24
    int m_elapsedSec;       // +0x28
    bool m_isIdle;          // +0x2c
    uint8_t pad_2d[0x38 - 0x2d];
    int m_state;            // +0x38

    virtual ~ChangeFilament();
    void initWidget();
    void closeWidget();
};

class UnloadFilament : public QWidget {
public:
    static UnloadFilament *instUnloadFilament;
    void *ui;               // +0x14
    QTimer *m_timer;        // +0x18
    SerialObject *m_serial; // +0x1c

    virtual ~UnloadFilament();
};

class GuiderFilament : public QDialog {
public:
    static GuiderFilament *instGuiderFilament;
    void *ui;               // +0x14
    QTimer *m_timer;        // +0x18
    SerialObject *m_serial; // +0x1c

    virtual ~GuiderFilament();
};

#include <iostream>
#include <string>

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}

LoadFilament *LoadFilament::instLoadFilament = 0;

// UNPROMOTED: FIRMWAREEXE 0x0011b3e0 (372/380B)
// UNPROMOTED_SYMBOL: _ZN12LoadFilament11closeWidgetEv
void LoadFilament::closeWidget() {
    if (!m_isIdle && m_state != 5) {
        SelectDialog::instSelectDialog = new SelectDialog(ICON_WARN, tr("Are you sure to\n cancel load?"), tr("Yes"), tr("No"), 0);
        if (SelectDialog::instSelectDialog->exec() != QDialog::Accepted) {
            return;
        }
        m_timer->stop();
        m_serial->setNozzleHeat(0);
        MainWindow::instMainWindow->setOperationFilament(false);
        if (Print::instPrint == 0) {
            MainWindow::instMainWindow->setPrinterStatus(false, false);
        }
        initWidget();
    } else {
        m_timer->stop();
        m_serial->setNozzleHeat(0);
        if (Print::instPrint == 0) {
            MainWindow::instMainWindow->setPrinterStatus(false, false);
        }
        MainWindow::instMainWindow->setOperationFilament(false);
        initWidget();
    }
}

// UNPROMOTED: FIRMWAREEXE 0x001a6570 (372/380B)
// UNPROMOTED_SYMBOL: _ZN14ChangeFilament11closeWidgetEv
void ChangeFilament::closeWidget() {
    if (!m_isIdle && m_state != 5) {
        SelectDialog::instSelectDialog = new SelectDialog(ICON_WARN, tr("Are you sure to\n cancel load?"), tr("Yes"), tr("No"), 0);
        if (SelectDialog::instSelectDialog->exec() != QDialog::Accepted) {
            return;
        }
        m_timer->stop();
        m_serial->setNozzleHeat(0);
        MainWindow::instMainWindow->setOperationFilament(false);
        if (Print::instPrint == 0) {
            MainWindow::instMainWindow->setPrinterStatus(false, false);
        }
        initWidget();
    } else {
        m_timer->stop();
        m_serial->setNozzleHeat(0);
        if (Print::instPrint == 0) {
            MainWindow::instMainWindow->setPrinterStatus(false, false);
        }
        MainWindow::instMainWindow->setOperationFilament(false);
        initWidget();
    }
}

// ADDRESS: FIRMWAREEXE 0x0011b968
// SYMBOL: _ZN12LoadFilamentD2Ev
LoadFilament::~LoadFilament() {
    qCritical() << "../source/UI/loadFilament.cpp" << "~LoadFilament";
    m_timer->stop();
    if (Print::instPrint != 0) {
        if (m_serial->m_isPreheating) {
            m_serial->setNozzleHeat(0);
        }
    } else {
        m_serial->setNozzleHeat(0);
    }
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
    instLoadFilament = 0;
    delete ui;
}

// UNPROMOTED: FIRMWAREEXE 0x001a6ab4 (475/476B, 1B .bss anchor offset [r3,#16] vs [r3,#0])
// UNPROMOTED_SYMBOL: _ZN14ChangeFilamentD2Ev
ChangeFilament::~ChangeFilament() {
    qCritical() << "../source/UI/changeFilament.cpp" << "~ChangeFilament";
    m_timer->stop();
    if (Print::instPrint != 0) {
        if (m_serial->m_isPreheating) {
            m_serial->setNozzleHeat(0);
        }
    } else {
        m_serial->setNozzleHeat(0);
    }
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
    instChangeFilament = 0;
    delete ui;
}

// UNPROMOTED: FIRMWAREEXE 0x0011f830 (475/476B, 1B .bss anchor offset [r3,#16] vs [r3,#0])
// UNPROMOTED_SYMBOL: _ZN14UnloadFilamentD2Ev
UnloadFilament::~UnloadFilament() {
    qCritical() << "../source/UI/unloadFilament.cpp" << "~UnloadFilament";
    m_timer->stop();
    if (Print::instPrint != 0) {
        if (m_serial->m_isPreheating) {
            m_serial->setNozzleHeat(0);
        }
    } else {
        m_serial->setNozzleHeat(0);
    }
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
    instUnloadFilament = 0;
    delete ui;
}

// UNPROMOTED: FIRMWAREEXE 0x0018dcd8 (447/448B, 1B .bss anchor offset [r3,#16] vs [r3,#0])
// UNPROMOTED_SYMBOL: _ZN14GuiderFilamentD2Ev
GuiderFilament::~GuiderFilament() {
    qCritical() << "../source/guider/guiderFilament.cpp" << "~GuiderFilament";
    m_timer->stop();
    m_serial->setNozzleHeat(0);
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
    instGuiderFilament = 0;
    delete ui;
}
