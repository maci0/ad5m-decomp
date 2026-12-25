#include <exception>

#include <QtCore/QDebug>
#include <QtCore/QString>

#include "classes/GlobalDomainManager.h"

// Prime .rodata .LANCHOR0+0 so __func__ pools via ldr [pc] where the stock TU does.
static const char *__attribute__((used)) s_gdm_thread_w38_rodata_anchor() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x001e4afc
// SYMBOL: _ZN19GlobalDomainManager10threadLoopEv
void GlobalDomainManager::threadLoop() {
    qDebug() << __func__ << 262 << "global domain thread loop start";
    while (!m_stop) {
        try {
            if (isPullDue()) {
                doPullOnce();
            }
            sleepUntilDue();
        } catch (const std::exception &e) {
            qCritical() << __func__ << 272 << "exception: " << QString::fromStdString(e.what());
        } catch (...) {
            qCritical() << __func__ << 274 << "unknown exception";
        }
    }
    m_stop = false;
    qDebug() << __func__ << 278 << "global domain thread loop exit";
}
