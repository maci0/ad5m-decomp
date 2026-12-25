#include <pthread.h>
#include <unistd.h>
#include <QtCore/QDebug>

class UpdateManager {
public:
    char _pad0[0x6c];
    int m_state;
    pthread_mutex_t m_stateMutex;
    char _pad1[0xa0 - (0x70 + sizeof(pthread_mutex_t))];
    pthread_mutex_t m_checkMutex;
    char _pad2[0xd4 - (0xa0 + sizeof(pthread_mutex_t))];
    bool m_needCheck;

    int checkUpdateFromUpdateSever();
};

// ADDRESS: FIRMWAREEXE 0x00154c50
// SYMBOL: _Z18checkUpdatePthreadPv
void *checkUpdatePthread(void *arg) {
    UpdateManager *manager = (UpdateManager *)arg;
    qDebug() << "../source/common/UpdateManager.cpp" << __FUNCTION__;
    int count = 43200;
    while (true) {
        pthread_testcancel();
        pthread_mutex_lock(&manager->m_checkMutex);
        bool needCheck = manager->m_needCheck;
        pthread_mutex_unlock(&manager->m_checkMutex);
        if (needCheck) {
            if (manager->checkUpdateFromUpdateSever() != 0) {
                sleep(2);
                continue;
            }
            pthread_mutex_lock(&manager->m_checkMutex);
            manager->m_needCheck = false;
            pthread_mutex_unlock(&manager->m_checkMutex);
            count = 43199;
        } else {
            if (count-- <= 0) {
                pthread_mutex_lock(&manager->m_stateMutex);
                int st = manager->m_state;
                pthread_mutex_unlock(&manager->m_stateMutex);
                if (st == 4 || st == 8) {
                    pthread_mutex_lock(&manager->m_checkMutex);
                    manager->m_needCheck = true;
                    pthread_mutex_unlock(&manager->m_checkMutex);
                }
                count = 43200;
            }
        }
        sleep(3);
    }
}
