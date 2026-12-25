#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QPointer>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

class GlobalDomainManager : public QObject {
public:
    void setKeepAlive(bool enable);
    void requestRefreshNow();
};

class AppClient : public QObject {
public:
    uint8_t pad[0x2fc - sizeof(QObject)];
    GlobalDomainManager *m_domainManager;
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad[0x144 - sizeof(QWidget)];
    AppClient *m_appClient;
};

class QrencodeApp : public QDialog {
public:
    uint8_t pad[0x1c - sizeof(QDialog)];
    QPointer<GlobalDomainManager> m_domainMgr;

    void setDomainKeepAlive(bool enable);
};

// ADDRESS: FIRMWAREEXE 0x001aac98
// SYMBOL: _ZN11QrencodeApp18setDomainKeepAliveEb
void QrencodeApp::setDomainKeepAlive(bool enable) {
    if (enable) {
        if (MainWindow::instMainWindow == 0 ||
            MainWindow::instMainWindow->m_appClient == 0 ||
            MainWindow::instMainWindow->m_appClient->m_domainManager == 0) {
            return;
        }
        GlobalDomainManager *mgr = MainWindow::instMainWindow->m_appClient->m_domainManager;
        m_domainMgr = mgr;
        mgr->setKeepAlive(true);
        mgr->requestRefreshNow();
    } else {
        if (m_domainMgr == 0) {
            goto log;
        }
        m_domainMgr->setKeepAlive(false);
        m_domainMgr = 0;
    }
log:
#line 131
    qDebug() << __FUNCTION__ << __LINE__ << "domain keepAlive=" << enable;
}
