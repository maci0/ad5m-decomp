#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QTableWidget>
#include <QtGui/QTableWidgetItem>
#include <stdint.h>

namespace WIFINAMESPACE {
class WifiInfo {
public:
    void setConnect(QString connect);
};
}

class Ui_NetworkWifi {
public:
    uint8_t pad_00[0x08];
    QTableWidget *tableWidget; // +0x08
};

class NetworkWifi : public QDialog {
public:
    Ui_NetworkWifi *ui;                                 // +0x14
    QList<WIFINAMESPACE::WifiInfo *> m_wifiInfoList18;  // +0x18
    QList<WIFINAMESPACE::WifiInfo *> m_wifiInfoList1c;  // +0x1c
    QTableWidgetItem *m_curItem;                        // +0x20
    uint8_t pad_24[0x38 - 0x24];
    QString m_ssid38;                                   // +0x38
    uint8_t pad_3c[0x6c - 0x3c];
    bool m_flag6c;                                      // +0x6c

    void changeUIForWIFIDisconnect();
};

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x000dfdbc
// SYMBOL: _ZN11NetworkWifi25changeUIForWIFIDisconnectEv
void NetworkWifi::changeUIForWIFIDisconnect() {
    qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__;
    m_ssid38 = "";
    m_flag6c = true;
    m_curItem = 0;
    for (int i = 0; i < m_wifiInfoList18.size(); ++i) {
        m_wifiInfoList18.at(i)->setConnect("");
    }
    if (ui->tableWidget->rowCount() > 0) {
        ui->tableWidget->setItem(0, 3, new QTableWidgetItem(" "));
    }
}
