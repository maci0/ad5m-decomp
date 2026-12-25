#include <memory>
#include <stdint.h>

#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QMovie>
#include <QtGui/QWidget>

namespace ffsdk {
class Mutex {
public:
    ~Mutex();
    void lock();
    void unlock();
private:
    uint8_t pad[0x18];
};

class MutexLocker {
public:
    MutexLocker(Mutex *m);
    ~MutexLocker();
private:
    Mutex *m_mutex;
};

template <typename T>
class Singleton {
public:
    static T *getInstance() {
        if (!m_instance) {
            MutexLocker locker(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }
    static Mutex m_mutex;
    static std::unique_ptr<T> m_instance;
};

template <typename T>
Mutex Singleton<T>::m_mutex;
template <typename T>
std::unique_ptr<T> Singleton<T>::m_instance;
} // namespace ffsdk

struct FanInfo {
    uint8_t pad00[2];
    bool isChamberFanOpen;
    bool isFanOpen;
    bool isLedOpen;
    bool isTvocFanOpen;
};

class FanRunInfo {
public:
    uint8_t pad00[0x24];
    FanRunInfo();
    ~FanRunInfo();
    FanInfo &getFanInfo();
};

namespace std {
template <>
struct default_delete<FanRunInfo> {
    static __attribute__((noinline)) void destroy(FanRunInfo *p) {
        delete p;
    }
    void operator()(FanRunInfo *p) const {
        destroy(p);
    }
};
} // namespace std

class MainWindow : public QDialog {
public:
    static MainWindow *instMainWindow;
    float getTvocValue();
};

namespace Ui {
class Print {
public:
    uint8_t pad_00[0x11c];
    QLabel *tvocLabel; // +0x11c
};
} // namespace Ui

class Print : public QDialog {
public:
    uint8_t pad_14[0x2c - sizeof(QDialog)];
    Ui::Print *ui;       // +0x2c
    uint8_t pad_30[0x80];
    QMovie *m_tvocMovie; // +0xb0
    bool m_bB4;          // +0xb4
    bool m_bB5;          // +0xb5

    void checkTvocFan();
    bool isTvocFanRunning();
};

bool Print::isTvocFanRunning()
{
    return ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isTvocFanOpen;
}

// ADDRESS: FIRMWAREEXE 0x0012f140
// SYMBOL: _ZN5Print12checkTvocFanEv
void Print::checkTvocFan()
{
    int tvoc = static_cast<int>(MainWindow::instMainWindow->getTvocValue());
    if (ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isTvocFanOpen) {
        if (tvoc < 30) {
            if (m_bB4) {
                m_tvocMovie->stop();
                m_tvocMovie->setFileName(":/res/icon/home/tvoc_green.gif");
                if (m_tvocMovie->state() == QMovie::NotRunning) {
                    ui->tvocLabel->setMovie(m_tvocMovie);
                    m_tvocMovie->start();
                    ui->tvocLabel->setVisible(true);
                    m_bB4 = false;
                    m_bB5 = true;
                }
            }
        } else {
            if (m_bB5) {
                m_tvocMovie->stop();
                m_tvocMovie->setFileName(":/res/icon/home/tvoc_orange.gif");
                if (m_tvocMovie->state() == QMovie::NotRunning) {
                    ui->tvocLabel->setMovie(m_tvocMovie);
                    m_tvocMovie->start();
                    ui->tvocLabel->setVisible(true);
                    m_bB5 = false;
                    m_bB4 = true;
                }
            }
        }
    } else {
        m_bB5 = true;
        m_bB4 = true;
        m_tvocMovie->stop();
        if (tvoc < 30) {
            ui->tvocLabel->setStyleSheet(
                "background-image: url(:/res/icon/home/tvoc_green.png);"
                "background-color: #343434;border:none;"
                "border-bottom-left-radius:15px;border-bottom-right-radius:15px;"
                "border-top-left-radius:0px;border-top-right-radius:0px;");
        } else {
            ui->tvocLabel->setStyleSheet(
                "background-image: url(:/res/icon/home/tvoc_orange.png);"
                "background-color: #343434;border:none;"
                "border-bottom-left-radius:15px;border-bottom-right-radius:15px;"
                "border-top-left-radius:0px;border-top-right-radius:0px;");
        }
    }
}
