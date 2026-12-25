#include <stdint.h>
#include <string>

#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtGui/QDialog>
#include <QtGui/QLabel>

static const char _rodata_anchor_print_w20[] = "x";
extern "C" const char *_get_rodata_anchor_print_w20() { return _rodata_anchor_print_w20; }

class QDebug {
    struct Stream {
        Stream(QtMsgType t) : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    QDebug &operator<<(const char *t);
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }

enum Enum_Print_State {
    Print_State_None = 0,
    Print_State_Heating = 1,
    Print_State_Play = 2,
    Print_State_Pause = 3,
    Print_State_Paused = 4,
    Print_State_Resuming = 5,
    Print_State_Stop = 6,
    Print_State_Complete = 7
};

struct PrintSetInfo {
    std::string m_s0;        // +0x00
    int m_f04;               // +0x04
    int m_f08;               // +0x08
    int m_layer;             // +0x0c
    uint32_t m_pad10[8];     // +0x10..0x30
    std::string m_s1;        // +0x30
    std::string m_s2;        // +0x34
};

namespace Ui {
class Print {
public:
    uint8_t pad00[0x164];
    QLabel *label_layer;     // +0x164
};
} // namespace Ui

class Print : public QDialog {
public:
    uint8_t pad14[0x2c - 0x14];
    Ui::Print *ui;           // +0x2c
    uint8_t pad30[0xd8 - 0x30];
    int m_totalLayers;       // +0xd8

    void getPrintSetInfo(PrintSetInfo &info);
    void setPrintSetInfo(PrintSetInfo &info);
    void homePrintLayer(int layer);
    void showPrintState(Enum_Print_State state);
};

// ADDRESS: FIRMWAREEXE 0x00130268
// SYMBOL: _ZN5Print14homePrintLayerEi
void Print::homePrintLayer(int layer)
{
    if (m_totalLayers == 0) {
        ui->label_layer->setText(QString().number(layer));
    } else {
        if (layer >= m_totalLayers) {
            layer = m_totalLayers;
        }
        ui->label_layer->setText(QString().number(layer) + "/" + QString().number(m_totalLayers));
    }
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_layer = layer;
    setPrintSetInfo(info);
}

// ADDRESS: FIRMWAREEXE 0x00139204
// SYMBOL: _ZN5Print14showPrintStateE16Enum_Print_State
void Print::showPrintState(Enum_Print_State state)
{
    switch (state) {
    case Print_State_None:
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "Print_State_None";
        break;
    case Print_State_Heating:
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "Print_State_Heating";
        break;
    case Print_State_Play:
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "Print_State_Play";
        break;
    case Print_State_Pause:
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "Print_State_Pause";
        break;
    case Print_State_Paused:
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "Print_State_Paused";
        break;
    case Print_State_Resuming:
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "Print_State_Resuming";
        break;
    case Print_State_Stop:
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "Print_State_Stop";
        break;
    case Print_State_Complete:
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "Print_State_Complete";
        break;
    default:
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "default";
        break;
    }
}
