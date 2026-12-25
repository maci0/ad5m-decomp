#include <QtCore/QDebug>
#include <QtCore/QString>

enum NIMDataSyncType {
    NIMDataSyncType_0 = 0
};

enum NIMDataSyncStatus {
    NIMDataSyncStatus_0 = 0
};

struct NimUserData {
    char _pad[0x29];
    bool m_loggedIn;
};

// UNPROMOTED: FIRMWAREEXE 0x002556e4
// UNPROMOTED_SYMBOL: _Z14NimMultispotCBPKcPKv
void NimMultispotCB(const char *json_extension, const void *user_data)
{
    (void)user_data;
    qDebug() << __FUNCTION__ << "msg: " << QString(json_extension);
}

// ADDRESS: FIRMWAREEXE 0x002558c0
// SYMBOL: _Z12NimKickOutCBPKcPKv
void NimKickOutCB(const char *json_extension, const void *user_data)
{
    NimUserData *mgr = (NimUserData *)user_data;
    qDebug() << __FUNCTION__ << "msg: " << QString(json_extension);
    mgr->m_loggedIn = false;
}

// ADDRESS: FIRMWAREEXE 0x00255aac
// SYMBOL: _Z13NimSyncDataCB15NIMDataSyncType17NIMDataSyncStatusPKcPKv
void NimSyncDataCB(NIMDataSyncType sync_type, NIMDataSyncStatus status,
                   const char *json_attachment, const void *user_data)
{
    (void)json_attachment;
    (void)user_data;
    qDebug() << "../source/app/nimManager.cpp"
             << "NimSyncDataCB,NIMDataSyncType is: " << sync_type
             << ",NIMDataSyncStatus is: " << status;
}
