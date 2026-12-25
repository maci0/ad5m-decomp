#include <memory>
#include <stdint.h>

#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QMainWindow>
#include <QtGui/QMovie>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

namespace ffsdk {
class Mutex {};
class MutexLocker {
public:
    Mutex *m_m;
    MutexLocker(Mutex *m);
    ~MutexLocker();
};
template <typename T>
class Singleton {
public:
    static std::unique_ptr<T> m_instance;
    static Mutex m_mutex;
    static T *getInstance() {
        if (!m_instance) {
            MutexLocker lock(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }
};
} // namespace ffsdk

struct FanInfo {
    char pad[4];
    bool led;  // +4
    bool fan2; // +5
};

class FanRunInfo {
public:
    char pad[0x24];
    FanRunInfo();
    ~FanRunInfo();
    FanInfo *getFanInfo();
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    float getTvocValue();
};

class Ui_Home {
public:
    QWidget *widgetOne;      // +0x00
    QWidget *widgetIdle;     // +0x04
    QToolButton *btnMachine; // +0x08
    QLabel *btnMachineName;  // +0x0c
    void *pad10[4];          // +0x10..0x1f
    QToolButton *platform;   // +0x20
    QToolButton *extruderL;  // +0x24
    QToolButton *led;        // +0x28
    QToolButton *info;       // +0x2c
    QLabel *fan;             // +0x30
    QLabel *extruderT;       // +0x34
    QLabel *bedT;            // +0x38
    QWidget *widgetADM;      // +0x3c
    QToolButton *platformAdm;// +0x40
    QToolButton *extruderAdm;// +0x44
    QToolButton *infoAdm;    // +0x48
    QLabel *extruderTAdm;    // +0x4c
    QLabel *bedTAdm;         // +0x50
};

namespace Ui {
class Home : public Ui_Home {};
}

class Home : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    Ui::Home *ui;           // +0x14
    void *m_serial;         // +0x18
    void *m_1c;             // +0x1c
    QMovie *m_movie;        // +0x20
    bool m_24;              // +0x24
    bool m_25;              // +0x25

    void getTemperature();
};

// ADDRESS: FIRMWAREEXE 0x00060fb4
// SYMBOL: _ZN4Home14getTemperatureEv
void Home::getTemperature() {
    int curExt = MainWindow::instMainWindow->getNozzleRightRealTemp();
    int tarExt = MainWindow::instMainWindow->getNozzleRightTargetTemp();
    int curBed = MainWindow::instMainWindow->getBedRealTemp();
    int tarBed = MainWindow::instMainWindow->getBedTargetTemp();

    if (tarExt == 0) {
        ui->extruderL->setText(QString().number(curExt) + "℃");
        ui->extruderAdm->setText(QString().number(curExt) + "℃");
        if (ui->extruderTAdm->isVisible() || ui->extruderT->isVisible()) {
            ui->extruderTAdm->setVisible(false);
            ui->extruderT->setVisible(false);
        }
    } else {
        ui->extruderL->setText(QString().number(curExt) + "℃");
        ui->extruderAdm->setText(QString().number(curExt) + "℃");
        ui->extruderTAdm->setText(QString().number(tarExt) + "℃");
        ui->extruderT->setText(QString().number(tarExt) + "℃");
        if (!ui->extruderTAdm->isVisible() || !ui->extruderT->isVisible()) {
            ui->extruderTAdm->setVisible(true);
            ui->extruderT->setVisible(true);
        }
    }

    if (tarBed == 0) {
        ui->platform->setText(QString().number(curBed) + "℃");
        ui->platformAdm->setText(QString().number(curBed) + "℃");
        if (ui->bedTAdm->isVisible() || ui->bedT->isVisible()) {
            ui->bedT->setVisible(false);
            ui->bedTAdm->setVisible(false);
        }
    } else {
        ui->platform->setText(QString().number(curBed) + "℃");
        ui->platformAdm->setText(QString().number(curBed) + "℃");
        ui->bedTAdm->setText(QString().number(tarBed) + "℃");
        ui->bedT->setText(QString().number(tarBed) + "℃");
        if (!ui->bedTAdm->isVisible() || !ui->bedT->isVisible()) {
            ui->bedT->setVisible(true);
            ui->bedTAdm->setVisible(true);
        }
    }

    int tvoc = MainWindow::instMainWindow->getTvocValue();
    if (ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo()->fan2) {
        if (tvoc < 30) {
            ui->fan->setStyleSheet("background-image: url(:/res/icon/home/tvoc_green.png);background-color: #343434;border:none;border-bottom-left-radius:15px;border-bottom-right-radius:15px;border-top-left-radius:0px;border-top-right-radius:0px;");
            if (m_24) {
                m_24 = false;
                m_25 = true;
                m_movie->setFileName(":/res/icon/home/tvoc_green.gif");
                if (m_movie->state() == QMovie::NotRunning) {
                    ui->fan->setMovie(m_movie);
                    m_movie->start();
                    ui->fan->setVisible(true);
                }
            }
        } else {
            ui->fan->setStyleSheet("background-image: url(:/res/icon/home/tvoc_orange.png);background-color: #343434;border:none;border-bottom-left-radius:15px;border-bottom-right-radius:15px;border-top-left-radius:0px;border-top-right-radius:0px;");
            if (m_25) {
                m_25 = false;
                m_24 = true;
                m_movie->setFileName(":/res/icon/home/tvoc_orange.gif");
                if (m_movie->state() == QMovie::NotRunning) {
                    ui->fan->setMovie(m_movie);
                    m_movie->start();
                    ui->fan->setVisible(true);
                }
            }
        }
    } else {
        m_25 = true;
        m_24 = true;
        m_movie->stop();
        if (tvoc < 30) {
            ui->fan->setStyleSheet("background-image: url(:/res/icon/home/tvoc_green.png);background-color: #343434;border:none;border-bottom-left-radius:15px;border-bottom-right-radius:15px;border-top-left-radius:0px;border-top-right-radius:0px;");
        } else {
            ui->fan->setStyleSheet("background-image: url(:/res/icon/home/tvoc_orange.png);background-color: #343434;border:none;border-bottom-left-radius:15px;border-bottom-right-radius:15px;border-top-left-radius:0px;border-top-right-radius:0px;");
        }
    }

    QTimer::singleShot(1000, this, SLOT(getTemperature()));
}
