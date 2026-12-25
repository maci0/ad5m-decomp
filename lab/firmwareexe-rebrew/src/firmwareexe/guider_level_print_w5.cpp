#include <pthread.h>
#include <stdint.h>

#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

void *pthreadGuiderSaveCfg(void *arg);

class GuiderLevelPrint : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    void startSavePrinter();
};

// ADDRESS: FIRMWAREEXE 0x00192aac
// SYMBOL: _ZN16GuiderLevelPrint16startSavePrinterEv
void GuiderLevelPrint::startSavePrinter() {
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, pthreadGuiderSaveCfg, this) != 0) {
        qCritical() << "../source/guider/guiderLevelPrint.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}
