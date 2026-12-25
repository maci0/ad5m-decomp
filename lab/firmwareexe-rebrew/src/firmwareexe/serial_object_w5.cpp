#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <unistd.h>
#include <string>
#include <memory>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTextStream>

// Note: stock SerialObject::clientOpen() emits __FUNCTION__ via movw/movt (not .LANCHOR0 pool).

class MainWindow {
public:
    static MainWindow *instMainWindow;
    QString getErrorCode();
    void setErrorCode(QString code);
};

class ClientAPI : public QObject {
public:
    ClientAPI();
    virtual ~ClientAPI();
    int clientOpen();
    void clientClose();
    uint8_t pad[24];
};

class SerialObject : public QObject {
public:
    static QString m_dev;
    QMutex m_recoveryMutex;         // +0x08
    QStringList m_list0c;           // +0x0c
    QStringList m_list10;           // +0x10
    uint8_t pad14[0x2c - 0x14];
    QMutex m_mutex;                 // +0x2c
    QMutex m_waitTempMutex;         // +0x30
    QMutex m_e0Mutex;               // +0x34
    uint8_t pad38[0x79 - 0x38];
    bool m_isE0Filament;            // +0x79

    void setE0Filament(bool flag);
    ClientAPI *clientOpen();
};

// ADDRESS: FIRMWAREEXE 0x000b5868
// SYMBOL: _ZN12SerialObject13setE0FilamentEb
void SerialObject::setE0Filament(bool flag)
{
    m_e0Mutex.lock();
    m_isE0Filament = flag;
    QString err = MainWindow::instMainWindow->getErrorCode();
    if (flag) {
        if (err == "E0113") {
            MainWindow::instMainWindow->setErrorCode("");
        }
    } else {
        if (err == "") {
            MainWindow::instMainWindow->setErrorCode("E0113");
        }
    }
    m_e0Mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000b8b74
// SYMBOL: _ZN12SerialObject10clientOpenEv
ClientAPI *SerialObject::clientOpen()
{
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__ << "clientApi";
    ClientAPI *api = new ClientAPI();
    if (api->clientOpen() >= 0) {
        return api;
    }
    qDebug() << __FUNCTION__ << "clientApi clientOpen error";
    delete api;
    return NULL;
}
