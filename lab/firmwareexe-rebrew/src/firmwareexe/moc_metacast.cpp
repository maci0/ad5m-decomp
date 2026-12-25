// TU layout: consolidated moc_* dispatchers. Original units are
// per-class moc_<class>.cpp (firmwareExe FILE symtab, e.g.
// moc_selectDialog.cpp 0x002698b0..0x00269934, moc_nimManager.cpp
// 0x00271e24..0x00272070); each class block follows its cluster.
// qt_metacall/qt_static_metacall bodies relocated here from
// ff_batch9_moc_metacall.cpp / ff_batch10_net_cloud2.cpp (-O2 only;
// never merge -O0 OSS/ffsdk library TUs into this TU). Non-moc
// bodies stay in their class TUs.
// Base-class fidelity: every block below inherits its stock
// direct base from _ZTI<Class> (si_class base field, symtab
// evidence): most are QDialog (base _ZTI7QDialog), some QWidget,
// MainWindow QMainWindow, GlobalApplication QApplication, the
// rest QObject. Metacast bodies call the qt_metacast of that
// direct base, as stock does (audit_operands.py checks it);
// metacall blocks keep their qualified QDialog::qt_metacall
// chain. (Previously metacast-only blocks said QObject, which
// contradicts _ZTI* and other TUs' declarations of the same
// classes, e.g. ShowFileList:QDialog in ff_batch7_app.cpp.)
// First-party FlashForge FUNCTIONs: moc-generated dispatchers
// (kind="FUNCTION" in rebrew-functions.toml), not LIBRARY -- Qt 4.8.6
// types below are stub declarations only (QBasicAtomicInt asm fallback
// is verbatim upstream qatomic_armv6.h ref/deref); no Qt
// template/inline weak symbol is defined as a row in this TU.
// TU boundary (consolidation review): consolidated moc dispatch TU,
// 92 rows VA-ordered. 88 rows use default -O2; 4 rows carry
// per-function -ffunction-sections overrides in rebrew-functions.toml
// (SelectDialog/NetworkEth/GuiderPrintState qt_metacall,
// NimManager qt_static_metacall) -- do not "normalize" them away
// without re-testing those rows. Unanchored duplicate bodies below
// (Serial/ClientAPI qt_static_metacall: no toml row, verified RELOC
// 124/124B via `test --va ... --size 124 --symbol ...`; SelectDialog/
// NetworkEth/CustomTemp/GuiderPrintState qt_static_metacall: rows
// live in ff_batch9_moc13/moc14/settings_ui/moc_guider_print_state)
// are load-bearing for in-TU codegen/clone numbering; do not delete
// or re-anchor them here. Do not merge -O0 OSS/ffsdk TUs into this TU.
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <string>

// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as serial_object.cpp / ff_batch9_free_funcs.cpp:
// real headers supply the inlined QBasicAtomicInt ref/deref, no inline
// asm in source); the hand-rolled stub below is the fallback preserving
// RELOC matches under the default no-Qt cflags recorded in
// rebrew-functions.toml for this TU. Real QString/QMetaObject are
// single-pointer/16B on ARM32, matching the stub layout.
// QString for the Serial/ClientAPI qt_static_metacall bodies
// below (single QString signal sig_bedMesh, moc index 0 each).
// Stock disasm (0x268cc8/0x26c17c, 124B) copies _a[1] via inline
// QBasicAtomicInt ref(), activates with a rebuilt argv, then
// derefs/frees the copy - the same inline-refcount pattern proven
// RELOC in ff_batch9_free_funcs.cpp (NetworkHot/ExtruderTypeInfo
// qt_static_metacall). Metacast bodies do not reference QString,
// so existing codegen is unaffected.
#if defined(__has_include) && __has_include(<QtCore/QString>) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtGui/QDialog>)
#include <QtCore/QString>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#else
struct QBasicAtomicInt {
    volatile int _q_value;
    bool ref() __attribute__((always_inline)) {
        register int newValue;
        register int result;
        asm volatile("0:\n"
                     "ldrex %[newValue], [%[_q_value]]\n"
                     "add %[newValue], %[newValue], #1\n"
                     "strex %[result], %[newValue], [%[_q_value]]\n"
                     "teq %[result], #0\n"
                     "bne 0b\n"
                     : [newValue] "=&r" (newValue),
                       [result] "=&r" (result),
                       "+m" (_q_value)
                     : [_q_value] "r" (&_q_value)
                     : "cc", "memory");
        return newValue != 0;
    }
    bool deref() __attribute__((always_inline)) {
        register int newValue;
        register int result;
        asm volatile("0:\n"
                     "ldrex %[newValue], [%[_q_value]]\n"
                     "sub %[newValue], %[newValue], #1\n"
                     "strex %[result], %[newValue], [%[_q_value]]\n"
                     "teq %[result], #0\n"
                     "bne 0b\n"
                     : [newValue] "=&r" (newValue),
                       [result] "=&r" (result),
                       "+m" (_q_value)
                     : [_q_value] "r" (&_q_value)
                     : "cc", "memory");
        return newValue != 0;
    }
};
class QString {
public:
    struct Data {
        QBasicAtomicInt ref;
        int alloc, size;
        unsigned short *data;
        unsigned short clean : 1;
        unsigned short simpletext : 1;
        unsigned short righttoleft : 1;
        unsigned short asciiCache : 1;
        unsigned short capacity : 1;
        unsigned short reserved : 11;
        unsigned short array[1];
    };
    Data *d;
    QString(const QString &other) : d(other.d) { d->ref.ref(); }
    ~QString() __attribute__((always_inline)) { if (!d->ref.deref()) free(d); }
    static void free(Data *dd);
};

struct QMetaObject {
    // Qt 4.8.6 QMetaObject is 16B in stock (every
    // _ZN<Class>16staticMetaObjectE in firmwareExe .symtab is OBJECT
    // 16 .rodata: superdata, stringdata, data, extraData). Canonical
    // stub per moc_metacall.cpp / moc_serial_object.cpp; an empty
    // stub would type staticMetaObject as 1B and misstate its size.
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extraData;
    enum Call { InvokeMetaMethod = 0, ReadProperty = 1, WriteProperty = 2,
                ResetProperty = 3, QueryPropertyDesignable = 4,
                QueryPropertyScriptable = 5, QueryPropertyStored = 6,
                QueryPropertyEditable = 7, QueryPropertyUser = 8 };
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};

struct QObjectData;
class QObject {
public:
    // Stock slot order (_ZTV6Serial @0x3d7b80 56B, _ZTV10CustomTemp
    // @0x3df5d0 264B, _ZTV19GlobalDomainManager @0x3e4e90 56B:
    // slot0 metaObject, slot1 qt_metacast, slot2 qt_metacall,
    // slot3 D1/D2, slot4 D0; Serial/GDM slot3=D2, CustomTemp=D1).
    // Was dtor-first: qt_metacast landed in
    // slot1 only by accident (D1/D0 occupied slots 0/1 here vs
    // 3/4 stock) and qt_metacall in slot2 vs stock slot2-by-luck.
    // metacast bodies call the base qt_metacast directly (no
    // vtable dispatch), so fixing order changes no codegen.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    // Real Qt 4.8.6 qobject.h: QScopedPointer<QObjectData> d_ptr
    // +0x04 (4B ptr-sized wrapper; QObjectData* here, same offset/size).
    // Keeps NimManager padReg/m_regInfo_d at canonical +0x08/+0x1c,
    // matching nim_manager.cpp / moc_meta_object.cpp stubs.
    struct QScopedPointer { QObjectData *d; };
    QScopedPointer d_ptr; // +0x04 (QObject size 0x08 on ARM32)
};

class QWidget : public QObject {
public:
    virtual void *qt_metacast(const char *_clname); virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual void *qt_metacast(const char *_clname); virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QMainWindow : public QWidget {
public:
    virtual void *qt_metacast(const char *_clname); virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QApplication : public QObject {
public:
    virtual void *qt_metacast(const char *_clname); virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
#endif

// Unanchored padding function: absorbs the literal-pool/movw flip
// that QDialog-derived bodies below trigger in the first function
// of this TU (MainWindow::qt_metacast; same base, so it is emitted first). Do not remove.
static const char qt_meta_stringdata_Padding[] = "Padding";
class Padding : public QMainWindow {
public:
    virtual void *qt_metacast(const char *_clname);
};

void *Padding::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Padding))
        return static_cast<void*>(const_cast<Padding*>(this));
    return QMainWindow::qt_metacast(_clname);
}

static const char qt_meta_stringdata_MainWindow[] = "MainWindow";
class MainWindow : public QMainWindow {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00267918
// SYMBOL: _ZN10MainWindow11qt_metacastEPKc
void *MainWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_MainWindow))
        return static_cast<void*>(const_cast<MainWindow*>(this));
    return QMainWindow::qt_metacast(_clname);
}



static const char qt_meta_stringdata_Home[] = "Home";
class Home : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x002679ec
// SYMBOL: _ZN4Home11qt_metacastEPKc
void *Home::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Home))
        return static_cast<void*>(const_cast<Home*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ShowFileList[] = "ShowFileList";
class ShowFileList : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00267c80
// SYMBOL: _ZN12ShowFileList11qt_metacastEPKc
void *ShowFileList::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ShowFileList))
        return static_cast<void*>(const_cast<ShowFileList*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_Settings[] = "Settings";
class Settings : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00268124
// SYMBOL: _ZN8Settings11qt_metacastEPKc
void *Settings::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Settings))
        return static_cast<void*>(const_cast<Settings*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_Filament[] = "Filament";
class Filament : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x002681b4
// SYMBOL: _ZN8Filament11qt_metacastEPKc
void *Filament::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Filament))
        return static_cast<void*>(const_cast<Filament*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_MoreInfo[] = "MoreInfo";
class MoreInfo : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x002685b4
// SYMBOL: _ZN8MoreInfo11qt_metacastEPKc
void *MoreInfo::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_MoreInfo))
        return static_cast<void*>(const_cast<MoreInfo*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_PreBuild[] = "PreBuild";
class PreBuild : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00268c10
// SYMBOL: _ZN8PreBuild11qt_metacastEPKc
void *PreBuild::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_PreBuild))
        return static_cast<void*>(const_cast<PreBuild*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_PrintList[] = "PrintList";
class PrintList : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00268c84
// SYMBOL: _ZN9PrintList11qt_metacastEPKc
void *PrintList::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_PrintList))
        return static_cast<void*>(const_cast<PrintList*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_Serial[] = "Serial";
class Serial : public QObject {
public:
    static const QMetaObject staticMetaObject;
    // Qt4 signal @moc index 0 (include/classes/Serial.h staticMetaObject;
    // qt_static_metacall below activates index 0 directly). Decl-only:
    // defining it here would emit a duplicate _ZN6Serial11sig_bedMeshE7QString
    // body (definition lives in moc_ui_signals.cpp family).
    void sig_bedMesh(QString);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00268d64
// SYMBOL: _ZN6Serial11qt_metacastEPKc
void *Serial::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Serial))
        return static_cast<void*>(const_cast<Serial*>(this));
    return QObject::qt_metacast(_clname);
}

// VA 0x00268cc8 (no stored row; unanchored body verified RELOC 124/124B
// via `rebrew test --va 0x00268cc8 --size 124` on this TU). Not anchored:
// ADDRESS here without a toml size row yields LINT ERROR "Invalid size 0"
// + SKIP; registration needs a toml write (source register), owned
// outside this lane. First-party moc FUNCTION, not LIBRARY.
void Serial::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Serial *_t = static_cast<Serial *>(_o);
        switch (_id) {
        case 0: {
            QString _t1 = (*reinterpret_cast<QString *>(_a[1]));
            void *_a2[] = { 0, const_cast<void *>(reinterpret_cast<const void *>(&_t1)) };
            QMetaObject::activate(_t, &staticMetaObject, 0, _a2);
        } break;
        default: ;
        }
    }
}

static const char qt_meta_stringdata_SerialObject[] = "SerialObject";
class SerialObject : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x002696cc
// SYMBOL: _ZN12SerialObject11qt_metacastEPKc
void *SerialObject::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_SerialObject))
        return static_cast<void*>(const_cast<SerialObject*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_HotPlug[] = "HotPlug";
class HotPlug : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00269854
// SYMBOL: _ZN7HotPlug11qt_metacastEPKc
void *HotPlug::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_HotPlug))
        return static_cast<void*>(const_cast<HotPlug*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_SelectDialog[] = "SelectDialog";
class SelectDialog : public QDialog {
public:
    void on_close_clicked();
    void on_confirm_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

void SelectDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        SelectDialog *_t = static_cast<SelectDialog *>(_o);
        switch (_id) {
        case 0: _t->on_close_clicked(); break;
        case 1: _t->on_confirm_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x002698dc
// SYMBOL: _ZN12SelectDialog11qt_metacastEPKc
void *SelectDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_SelectDialog))
        return static_cast<void*>(const_cast<SelectDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

// ADDRESS: FIRMWAREEXE 0x00269908
// SYMBOL: _ZN12SelectDialog11qt_metacallEN11QMetaObject4CallEiPPv
int SelectDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2) qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    return _id;
}

static const char qt_meta_stringdata_ConfirmDialog[] = "ConfirmDialog";
class ConfirmDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00269978
// SYMBOL: _ZN13ConfirmDialog11qt_metacastEPKc
void *ConfirmDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ConfirmDialog))
        return static_cast<void*>(const_cast<ConfirmDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_PrintCompleteDialog[] = "PrintCompleteDialog";
class PrintCompleteDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00269a68
// SYMBOL: _ZN19PrintCompleteDialog11qt_metacastEPKc
void *PrintCompleteDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_PrintCompleteDialog))
        return static_cast<void*>(const_cast<PrintCompleteDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_WaitMovieDialog[] = "WaitMovieDialog";
class WaitMovieDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00269adc
// SYMBOL: _ZN15WaitMovieDialog11qt_metacastEPKc
void *WaitMovieDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_WaitMovieDialog))
        return static_cast<void*>(const_cast<WaitMovieDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ProgressDialog[] = "ProgressDialog";
class ProgressDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00269b2c
// SYMBOL: _ZN14ProgressDialog11qt_metacastEPKc
void *ProgressDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ProgressDialog))
        return static_cast<void*>(const_cast<ProgressDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

// Stock local is _ZL38qt_meta_stringdata_WIFINAMESPACE__Wifi
// @0x3d8d30, 399B .rodata (double underscore: moc encodes "::" as
// "_"); single-underscore spelling mangles to a nonexistent
// _ZL37... symbol. String content is the full moc blob in stock;
// this TU holds only the classname prefix qt_metacast compares.
static const char qt_meta_stringdata_WIFINAMESPACE__Wifi[] = "WIFINAMESPACE::Wifi";
namespace WIFINAMESPACE {
class Wifi : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};
} // namespace WIFINAMESPACE

// ADDRESS: FIRMWAREEXE 0x00269f64
// SYMBOL: _ZN13WIFINAMESPACE4Wifi11qt_metacastEPKc
void *WIFINAMESPACE::Wifi::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_WIFINAMESPACE__Wifi))
        return static_cast<void*>(const_cast<WIFINAMESPACE::Wifi*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_NetworkWifi[] = "NetworkWifi";
class NetworkWifi : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026a1e4
// SYMBOL: _ZN11NetworkWifi11qt_metacastEPKc
void *NetworkWifi::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_NetworkWifi))
        return static_cast<void*>(const_cast<NetworkWifi*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_OneLableDialog[] = "OneLableDialog";
class OneLableDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026a258
// SYMBOL: _ZN14OneLableDialog11qt_metacastEPKc
void *OneLableDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_OneLableDialog))
        return static_cast<void*>(const_cast<OneLableDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_Keyboard[] = "Keyboard";
class Keyboard : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026a450
// SYMBOL: _ZN8Keyboard11qt_metacastEPKc
void *Keyboard::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Keyboard))
        return static_cast<void*>(const_cast<Keyboard*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_NetworkEth[] = "NetworkEth";
class NetworkEth : public QDialog {
public:
    void changeConnectedStatus();
    void on_switchEth_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

void NetworkEth::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        NetworkEth *_t = static_cast<NetworkEth *>(_o);
        switch (_id) {
        case 0: _t->changeConnectedStatus(); break;
        case 1: _t->on_switchEth_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0026aec0
// SYMBOL: _ZN10NetworkEth11qt_metacastEPKc
void *NetworkEth::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_NetworkEth))
        return static_cast<void*>(const_cast<NetworkEth*>(this));
    return QDialog::qt_metacast(_clname);
}

// ADDRESS: FIRMWAREEXE 0x0026aeec
// SYMBOL: _ZN10NetworkEth11qt_metacallEN11QMetaObject4CallEiPPv
int NetworkEth::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2) qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    return _id;
}

static const char qt_meta_stringdata_NetworkHot[] = "NetworkHot";
class NetworkHot : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026afc8
// SYMBOL: _ZN10NetworkHot11qt_metacastEPKc
void *NetworkHot::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_NetworkHot))
        return static_cast<void*>(const_cast<NetworkHot*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_NetworkStatic[] = "NetworkStatic";
class NetworkStatic : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b0b0
// SYMBOL: _ZN13NetworkStatic11qt_metacastEPKc
void *NetworkStatic::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_NetworkStatic))
        return static_cast<void*>(const_cast<NetworkStatic*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_SetTempDialog[] = "SetTempDialog";
class SetTempDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b208
// SYMBOL: _ZN13SetTempDialog11qt_metacastEPKc
void *SetTempDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_SetTempDialog))
        return static_cast<void*>(const_cast<SetTempDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_SelectFilament[] = "SelectFilament";
class SelectFilament : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b300
// SYMBOL: _ZN14SelectFilament11qt_metacastEPKc
void *SelectFilament::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_SelectFilament))
        return static_cast<void*>(const_cast<SelectFilament*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_LoadFilament[] = "LoadFilament";
class LoadFilament : public QWidget {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b3a8
// SYMBOL: _ZN12LoadFilament11qt_metacastEPKc
void *LoadFilament::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_LoadFilament))
        return static_cast<void*>(const_cast<LoadFilament*>(this));
    return QWidget::qt_metacast(_clname);
}

static const char qt_meta_stringdata_UnloadFilament[] = "UnloadFilament";
class UnloadFilament : public QWidget {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b498
// SYMBOL: _ZN14UnloadFilament11qt_metacastEPKc
void *UnloadFilament::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_UnloadFilament))
        return static_cast<void*>(const_cast<UnloadFilament*>(this));
    return QWidget::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ClearFilament[] = "ClearFilament";
class ClearFilament : public QWidget {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b508
// SYMBOL: _ZN13ClearFilament11qt_metacastEPKc
void *ClearFilament::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ClearFilament))
        return static_cast<void*>(const_cast<ClearFilament*>(this));
    return QWidget::qt_metacast(_clname);
}

static const char qt_meta_stringdata_FlashConfig[] = "FlashConfig";
class FlashConfig : public QWidget {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b56c
// SYMBOL: _ZN11FlashConfig11qt_metacastEPKc
void *FlashConfig::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_FlashConfig))
        return static_cast<void*>(const_cast<FlashConfig*>(this));
    return QWidget::qt_metacast(_clname);
}

static const char qt_meta_stringdata_Language[] = "Language";
class Language : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b6f4
// SYMBOL: _ZN8Language11qt_metacastEPKc
void *Language::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Language))
        return static_cast<void*>(const_cast<Language*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_SetParameter[] = "SetParameter";
class SetParameter : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b7dc
// SYMBOL: _ZN12SetParameter11qt_metacastEPKc
void *SetParameter::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_SetParameter))
        return static_cast<void*>(const_cast<SetParameter*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CloudDownLoadProgress[] = "CloudDownLoadProgress";
class CloudDownLoadProgress : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b868
// SYMBOL: _ZN21CloudDownLoadProgress11qt_metacastEPKc
void *CloudDownLoadProgress::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CloudDownLoadProgress))
        return static_cast<void*>(const_cast<CloudDownLoadProgress*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_Print[] = "Print";
class Print : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026c10c
// SYMBOL: _ZN5Print11qt_metacastEPKc
void *Print::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Print))
        return static_cast<void*>(const_cast<Print*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ClientAPI[] = "ClientAPI";
class ClientAPI : public QObject {
public:
    static const QMetaObject staticMetaObject;
    // Qt4 signal @moc index 0 (include/classes/ClientAPI.h staticMetaObject;
    // qt_static_metacall below activates index 0 directly). Decl-only, cf. Serial.
    void sig_bedMesh(QString);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026c218
// SYMBOL: _ZN9ClientAPI11qt_metacastEPKc
void *ClientAPI::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ClientAPI))
        return static_cast<void*>(const_cast<ClientAPI*>(this));
    return QObject::qt_metacast(_clname);
}

// VA 0x0026c17c (no stored row; unanchored body verified RELOC 124/124B
// via `rebrew test --va 0x0026c17c --size 124` on this TU). Not anchored:
// ADDRESS here without a toml size row yields LINT ERROR "Invalid size 0"
// + SKIP; registration needs a toml write (source register), owned
// outside this lane. First-party moc FUNCTION, not LIBRARY.
void ClientAPI::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        ClientAPI *_t = static_cast<ClientAPI *>(_o);
        switch (_id) {
        case 0: {
            QString _t1 = (*reinterpret_cast<QString *>(_a[1]));
            void *_a2[] = { 0, const_cast<void *>(reinterpret_cast<const void *>(&_t1)) };
            QMetaObject::activate(_t, &staticMetaObject, 0, _a2);
        } break;
        default: ;
        }
    }
}

static const char qt_meta_stringdata_PolarConfig[] = "PolarConfig";
class PolarConfig : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026c3e0
// SYMBOL: _ZN11PolarConfig11qt_metacastEPKc
void *PolarConfig::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_PolarConfig))
        return static_cast<void*>(const_cast<PolarConfig*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ShowCameraPicture[] = "ShowCameraPicture";
class ShowCameraPicture : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026cafc
// SYMBOL: _ZN17ShowCameraPicture11qt_metacastEPKc
void *ShowCameraPicture::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ShowCameraPicture))
        return static_cast<void*>(const_cast<ShowCameraPicture*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ShowBigPicture[] = "ShowBigPicture";
class ShowBigPicture : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026cbcc
// SYMBOL: _ZN14ShowBigPicture11qt_metacastEPKc
void *ShowBigPicture::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ShowBigPicture))
        return static_cast<void*>(const_cast<ShowBigPicture*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_PlayCameraVideo[] = "PlayCameraVideo";
class PlayCameraVideo : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026ccb0
// SYMBOL: _ZN15PlayCameraVideo11qt_metacastEPKc
void *PlayCameraVideo::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_PlayCameraVideo))
        return static_cast<void*>(const_cast<PlayCameraVideo*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CustomTemp[] = "CustomTemp";
// Consolidated moc_customTemp.cpp dispatch (ex ff_batch9_moc24.cpp):
// qt_static_metacall 0x0026cd18/.part.0 + 0x0026cdc8, qt_metacast
// 0x0026cdfc here, qt_metacall 0x0026ce28 in moc_metacall.cpp; all
// -O2 (toml-verified). Stock chain QObject<-QWidget<-QDialog
// (_ZTI7QDialog @0x6a17f0; CustomTemp _ZTI @0x3df5c0 base QDialog),
// matching moc_metacall.cpp; the unanchored qt_metacall body below
// (duplicate VA, ex moc24) is load-bearing: without a caller in
// this TU, -O2 partial inlining no longer emits the .part.0 clone
// at 0x0026cd18 (moc24-verified: removal turns 0x0026cdc8 into a
// 176B SIZE_MISMATCH).
class CustomTemp : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    inline void sig_sendValue(int _t1) { void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) }; QMetaObject::activate(this, &staticMetaObject, 0, _a); }
    void on_decrease_clicked();
    void on_increase_clicked();
    void on_ok_clicked();
    void on_number0_clicked();
    void on_number1_clicked();
    void on_number2_clicked();
    void on_number3_clicked();
    void on_number4_clicked();
    void on_number5_clicked();
    void on_number6_clicked();
    void on_number7_clicked();
    void on_number8_clicked();
    void on_number9_clicked();
    void on_numberDelete_clicked();
    void on_numberClear_clicked();
    void on_cancel_clicked();
    void on_numberClear_pressed();
    void on_numberClear_released();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// VAs 0x0026cd18/.part.0 + 0x0026cdc8 bound to deleted ff_batch9_moc24.cpp
// in stored metadata; body kept unanchored (load-bearing for .part.0 clone,
// see class note above) so this TU loads -- do not re-anchor here.
void CustomTemp::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        CustomTemp *_t = static_cast<CustomTemp *>(_o);
        switch (_id) {
        case 0: _t->sig_sendValue((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 1: _t->on_decrease_clicked(); break;
        case 2: _t->on_increase_clicked(); break;
        case 3: _t->on_ok_clicked(); break;
        case 4: _t->on_number0_clicked(); break;
        case 5: _t->on_number1_clicked(); break;
        case 6: _t->on_number2_clicked(); break;
        case 7: _t->on_number3_clicked(); break;
        case 8: _t->on_number4_clicked(); break;
        case 9: _t->on_number5_clicked(); break;
        case 10: _t->on_number6_clicked(); break;
        case 11: _t->on_number7_clicked(); break;
        case 12: _t->on_number8_clicked(); break;
        case 13: _t->on_number9_clicked(); break;
        case 14: _t->on_numberDelete_clicked(); break;
        case 15: _t->on_numberClear_clicked(); break;
        case 16: _t->on_cancel_clicked(); break;
        case 17: _t->on_numberClear_pressed(); break;
        case 18: _t->on_numberClear_released(); break;
        default: ;
        }
    }
}

int CustomTemp::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 19) qt_static_metacall(this, _c, _id, _a);
        _id -= 19;
    }
    return _id;
}

// ADDRESS: FIRMWAREEXE 0x0026cdfc
// SYMBOL: _ZN10CustomTemp11qt_metacastEPKc
void *CustomTemp::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CustomTemp))
        return static_cast<void*>(const_cast<CustomTemp*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_WaitTempArrive[] = "WaitTempArrive";
class WaitTempArrive : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026ce88
// SYMBOL: _ZN14WaitTempArrive11qt_metacastEPKc
void *WaitTempArrive::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_WaitTempArrive))
        return static_cast<void*>(const_cast<WaitTempArrive*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_UpdateFirmwareDialog[] = "UpdateFirmwareDialog";
class UpdateFirmwareDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026cf10
// SYMBOL: _ZN20UpdateFirmwareDialog11qt_metacastEPKc
void *UpdateFirmwareDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_UpdateFirmwareDialog))
        return static_cast<void*>(const_cast<UpdateFirmwareDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_UpdateMainDialog[] = "UpdateMainDialog";
// moc_updateMainDialog.cpp dispatch: qt_static_metacall
// 0x0026cf78/.part.1 + 0x0026d004 anchored in ff_batch9_moc23.cpp,
// qt_metacast 0x0026d04c below, qt_metacall 0x0026d078 in
// moc_metacall.cpp; all -O2 (toml-verified, same flags as this TU).
// Stock chain QObject<-QWidget<-QDialog per moc_meta_object.cpp /
// moc_metacall.cpp / ff_batch9_qwidget_thunks.cpp
// (_ZTI16UpdateMainDialog base _ZTI7QDialog).
// Consolidation (moc23 fold probe, rebrew 6.154.0): moving moc23's
// two anchored rows here is still blocked -- `source rehome
// 0x26cf78=...moc_metacast.cpp:qt_static_metacall` truncates the
// row to name="qt_static_metacall"/symbol="_qt_static_metacall",
// `source binding rebind` refuses "*.cpp" (project has no
// source_ext=.cpp, discovery is .c-only), and `source merge`
// rejects .cpp inputs. Original unit is moc_updateMainDialog.cpp
// (symtab FILE idx 9956, .part.1 @0x26cf79); moc23 stays its home
// until those paths accept C++ TUs. Re-probed 2026-12-14
// (AUTO_FIX run): `source rehome --from ff_batch9_moc23.cpp
// --to moc_metacast.cpp` also fails ("does not define
// UpdateMainDialog::qt_static_metacall"); `source organize
// review` returns safe_to_reorganize=false on .cpp pairs
// (C-only parser, no bounded C++ member definitions). Re-probed
// again 2026-12-14 (AUTO_FIX consolidation run, scratch copies):
// duplicating the body unanchored here does not help --
// `--from/--to` still refuses, short-name rehome truncates the
// row and `test` skips it. No _b9_seed here: it pins
// moc23's .part.1 clone only, never this TU's codegen.
class UpdateMainDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    void updateProgress();
    void showProgressBar();
    void hideProgressBar();
    void findNewFirmware();
    void showCheckProgress();
    void on_btnRecord_clicked();
    void on_btnLogs_clicked();
    void on_btnUpdate_clicked();
    void on_btnUpdateForce_clicked();
    void on_btnNo_clicked();
    void on_restart_clicked();
    void on_cancel_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// VAs 0x0026cf78/.part.1 + 0x0026d004 (qt_static_metacall) and
// 0x0026d078 (qt_metacall): anchored bodies now live solely in
// ff_batch9_moc23.cpp (moc_updateMainDialog.cpp unit, -O2, EXACT/RELOC);
// qt_metacast 0x0026d04c below is the only anchored body kept here.
// The former unanchored duplicate bodies were load-bearing only for
// this TU's .part.1 clone numbering; deleting them is verified by
// `rebrew test` on both TUs (re-anchoring here would duplicate VAs).

// ADDRESS: FIRMWAREEXE 0x0026d04c
// SYMBOL: _ZN16UpdateMainDialog11qt_metacastEPKc
void *UpdateMainDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_UpdateMainDialog))
        return static_cast<void*>(const_cast<UpdateMainDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ShowFirmwareLogs[] = "ShowFirmwareLogs";
class ShowFirmwareLogs : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d0c0
// SYMBOL: _ZN16ShowFirmwareLogs11qt_metacastEPKc
void *ShowFirmwareLogs::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ShowFirmwareLogs))
        return static_cast<void*>(const_cast<ShowFirmwareLogs*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_Scanner[] = "Scanner";
class Scanner : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d21c
// SYMBOL: _ZN7Scanner11qt_metacastEPKc
void *Scanner::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Scanner))
        return static_cast<void*>(const_cast<Scanner*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_WeightAdjust[] = "WeightAdjust";
class WeightAdjust : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d2cc
// SYMBOL: _ZN12WeightAdjust11qt_metacastEPKc
void *WeightAdjust::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_WeightAdjust))
        return static_cast<void*>(const_cast<WeightAdjust*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_DelayDialog[] = "DelayDialog";
class DelayDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d354
// SYMBOL: _ZN11DelayDialog11qt_metacastEPKc
void *DelayDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_DelayDialog))
        return static_cast<void*>(const_cast<DelayDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_GuiderStart[] = "GuiderStart";
class GuiderStart : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d3dc
// SYMBOL: _ZN11GuiderStart11qt_metacastEPKc
void *GuiderStart::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GuiderStart))
        return static_cast<void*>(const_cast<GuiderStart*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_GuiderFilament[] = "GuiderFilament";
class GuiderFilament : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d498
// SYMBOL: _ZN14GuiderFilament11qt_metacastEPKc
void *GuiderFilament::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GuiderFilament))
        return static_cast<void*>(const_cast<GuiderFilament*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_GuiderLevelPrint[] = "GuiderLevelPrint";
class GuiderLevelPrint : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d72c
// SYMBOL: _ZN16GuiderLevelPrint11qt_metacastEPKc
void *GuiderLevelPrint::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GuiderLevelPrint))
        return static_cast<void*>(const_cast<GuiderLevelPrint*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_GuiderPrintState[] = "GuiderPrintState";
class GuiderPrintState : public QDialog {
public:
    void on_home_clicked();
    void on_again_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// Visible (unanchored) copy: qt_metacall codegen needs the static
// definition in-TU (register allocation); anchored row stays in
// moc_guider_print_state.cpp. Do not delete without re-test.
void GuiderPrintState::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        GuiderPrintState *_t = static_cast<GuiderPrintState *>(_o);
        switch (_id) {
        case 0: _t->on_home_clicked(); break;
        case 1: _t->on_again_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0026d7b4
// SYMBOL: _ZN16GuiderPrintState11qt_metacastEPKc
void *GuiderPrintState::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GuiderPrintState))
        return static_cast<void*>(const_cast<GuiderPrintState*>(this));
    return QDialog::qt_metacast(_clname);
}

// ADDRESS: FIRMWAREEXE 0x0026d7e0
// SYMBOL: _ZN16GuiderPrintState11qt_metacallEN11QMetaObject4CallEiPPv
int GuiderPrintState::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    return _id;
}

static const char qt_meta_stringdata_GuiderComplete[] = "GuiderComplete";
class GuiderComplete : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d82c
// SYMBOL: _ZN14GuiderComplete11qt_metacastEPKc
void *GuiderComplete::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GuiderComplete))
        return static_cast<void*>(const_cast<GuiderComplete*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_AutoCloseDialog[] = "AutoCloseDialog";
class AutoCloseDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d8a0
// SYMBOL: _ZN15AutoCloseDialog11qt_metacastEPKc
void *AutoCloseDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_AutoCloseDialog))
        return static_cast<void*>(const_cast<AutoCloseDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_License[] = "License";
class License : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d930
// SYMBOL: _ZN7License11qt_metacastEPKc
void *License::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_License))
        return static_cast<void*>(const_cast<License*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_SetFanDialog[] = "SetFanDialog";
class SetFanDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d9c0
// SYMBOL: _ZN12SetFanDialog11qt_metacastEPKc
void *SetFanDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_SetFanDialog))
        return static_cast<void*>(const_cast<SetFanDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_MachineInfo[] = "MachineInfo";
class MachineInfo : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026de30
// SYMBOL: _ZN11MachineInfo11qt_metacastEPKc
void *MachineInfo::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_MachineInfo))
        return static_cast<void*>(const_cast<MachineInfo*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ChangeFilament[] = "ChangeFilament";
class ChangeFilament : public QWidget {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026dedc
// SYMBOL: _ZN14ChangeFilament11qt_metacastEPKc
void *ChangeFilament::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ChangeFilament))
        return static_cast<void*>(const_cast<ChangeFilament*>(this));
    return QWidget::qt_metacast(_clname);
}

// Consolidation re-probed 2026-12-14 (this lane): qt_metacast
// (0x0026df6c) belongs to moc_maintenanceDialog TU home
// ff_batch9_moc08.cpp (with qt_static_metacall); move attempted
// + reverted (anchor conflict; rehome/rebind refuse .cpp).
// Stays here until toml-scoped rehome lands; no VA moved.
static const char qt_meta_stringdata_MaintenanceDialog[] = "MaintenanceDialog";
class MaintenanceDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026df6c
// SYMBOL: _ZN17MaintenanceDialog11qt_metacastEPKc
void *MaintenanceDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_MaintenanceDialog))
        return static_cast<void*>(const_cast<MaintenanceDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_MakeImg[] = "MakeImg";
class MakeImg : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026dfd8
// SYMBOL: _ZN7MakeImg11qt_metacastEPKc
void *MakeImg::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_MakeImg))
        return static_cast<void*>(const_cast<MakeImg*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_GlobalApplication[] = "GlobalApplication";
class GlobalApplication : public QApplication {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026e028
// SYMBOL: _ZN17GlobalApplication11qt_metacastEPKc
void *GlobalApplication::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GlobalApplication))
        return static_cast<void*>(const_cast<GlobalApplication*>(this));
    return QApplication::qt_metacast(_clname);
}

static const char qt_meta_stringdata_LcdProtect[] = "LcdProtect";
class LcdProtect : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026e09c
// SYMBOL: _ZN10LcdProtect11qt_metacastEPKc
void *LcdProtect::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_LcdProtect))
        return static_cast<void*>(const_cast<LcdProtect*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_QrencodeApp[] = "QrencodeApp";
class QrencodeApp : public QWidget {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026e134
// SYMBOL: _ZN11QrencodeApp11qt_metacastEPKc
void *QrencodeApp::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_QrencodeApp))
        return static_cast<void*>(const_cast<QrencodeApp*>(this));
    return QWidget::qt_metacast(_clname);
}

static const char qt_meta_stringdata_AppClient[] = "AppClient";
class AppClient : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026fe70
// SYMBOL: _ZN9AppClient11qt_metacastEPKc
void *AppClient::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_AppClient))
        return static_cast<void*>(const_cast<AppClient*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_HttpCmdManager[] = "HttpCmdManager";
class HttpCmdManager : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026ffd4
// SYMBOL: _ZN14HttpCmdManager11qt_metacastEPKc
void *HttpCmdManager::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_HttpCmdManager))
        return static_cast<void*>(const_cast<HttpCmdManager*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_GlobalDomainManager[] = "GlobalDomainManager";
class GlobalDomainManager : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00270158
// SYMBOL: _ZN19GlobalDomainManager11qt_metacastEPKc
void *GlobalDomainManager::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GlobalDomainManager))
        return static_cast<void*>(const_cast<GlobalDomainManager*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ExtruderTypeInfo[] = "ExtruderTypeInfo";
class ExtruderTypeInfo : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00270294
// SYMBOL: _ZN16ExtruderTypeInfo11qt_metacastEPKc
void *ExtruderTypeInfo::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ExtruderTypeInfo))
        return static_cast<void*>(const_cast<ExtruderTypeInfo*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_NetworkMode[] = "NetworkMode";
class NetworkMode : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00270324
// SYMBOL: _ZN11NetworkMode11qt_metacastEPKc
void *NetworkMode::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_NetworkMode))
        return static_cast<void*>(const_cast<NetworkMode*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_InputCamera[] = "InputCamera";
class InputCamera : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271520
// SYMBOL: _ZN11InputCamera11qt_metacastEPKc
void *InputCamera::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_InputCamera))
        return static_cast<void*>(const_cast<InputCamera*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_RTMPControl[] = "RTMPControl";
class RTMPControl : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271568
// SYMBOL: _ZN11RTMPControl11qt_metacastEPKc
void *RTMPControl::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_RTMPControl))
        return static_cast<void*>(const_cast<RTMPControl*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CameraControl[] = "CameraControl";
class CameraControl : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x002715b0
// SYMBOL: _ZN13CameraControl11qt_metacastEPKc
void *CameraControl::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CameraControl))
        return static_cast<void*>(const_cast<CameraControl*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CameraFacade[] = "CameraFacade";
class CameraFacade : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271670
// SYMBOL: _ZN12CameraFacade11qt_metacastEPKc
void *CameraFacade::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CameraFacade))
        return static_cast<void*>(const_cast<CameraFacade*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_TestQrencode[] = "TestQrencode";
class TestQrencode : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x002716e4
// SYMBOL: _ZN12TestQrencode11qt_metacastEPKc
void *TestQrencode::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_TestQrencode))
        return static_cast<void*>(const_cast<TestQrencode*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CompletePrintDialog[] = "CompletePrintDialog";
class CompletePrintDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271780
// SYMBOL: _ZN19CompletePrintDialog11qt_metacastEPKc
void *CompletePrintDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CompletePrintDialog))
        return static_cast<void*>(const_cast<CompletePrintDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ErrorDialog[] = "ErrorDialog";
class ErrorDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271820
// SYMBOL: _ZN11ErrorDialog11qt_metacastEPKc
void *ErrorDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ErrorDialog))
        return static_cast<void*>(const_cast<ErrorDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_GuiderWifi[] = "GuiderWifi";
class GuiderWifi : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271aa4
// SYMBOL: _ZN10GuiderWifi11qt_metacastEPKc
void *GuiderWifi::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GuiderWifi))
        return static_cast<void*>(const_cast<GuiderWifi*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_GuiderQrencode[] = "GuiderQrencode";
class GuiderQrencode : public QWidget {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271b40
// SYMBOL: _ZN14GuiderQrencode11qt_metacastEPKc
void *GuiderQrencode::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GuiderQrencode))
        return static_cast<void*>(const_cast<GuiderQrencode*>(this));
    return QWidget::qt_metacast(_clname);
}

static const char qt_meta_stringdata_DrawWidget[] = "DrawWidget";
class DrawWidget : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271be4
// SYMBOL: _ZN10DrawWidget11qt_metacastEPKc
void *DrawWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_DrawWidget))
        return static_cast<void*>(const_cast<DrawWidget*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ResumeDialog[] = "ResumeDialog";
class ResumeDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271c58
// SYMBOL: _ZN12ResumeDialog11qt_metacastEPKc
void *ResumeDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ResumeDialog))
        return static_cast<void*>(const_cast<ResumeDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_UncompressDialog[] = "UncompressDialog";
class UncompressDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271cc4
// SYMBOL: _ZN16UncompressDialog11qt_metacastEPKc
void *UncompressDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_UncompressDialog))
        return static_cast<void*>(const_cast<UncompressDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_UncompressPrint[] = "UncompressPrint";
class UncompressPrint : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271d0c
// SYMBOL: _ZN15UncompressPrint11qt_metacastEPKc
void *UncompressPrint::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_UncompressPrint))
        return static_cast<void*>(const_cast<UncompressPrint*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_RecoveryProgressDialog[] = "RecoveryProgressDialog";
class RecoveryProgressDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271d54
// SYMBOL: _ZN22RecoveryProgressDialog11qt_metacastEPKc
void *RecoveryProgressDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_RecoveryProgressDialog))
        return static_cast<void*>(const_cast<RecoveryProgressDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CancelDialog[] = "CancelDialog";
class CancelDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271dc8
// SYMBOL: _ZN12CancelDialog11qt_metacastEPKc
void *CancelDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CancelDialog))
        return static_cast<void*>(const_cast<CancelDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_NimManager[] = "NimManager";
class NimManager : public QObject {
public:
    // Canonical per nim_manager.cpp: QObject 8B, then NimRegInfo
    // 0x1cB flat head; +0x1c/+0x20 are m_regInfo.d/e (ctor @0x255cc0
    // string-inits abs +0x1c/+0x20; sendP2PDataMsg targets). Former
    // opaque m_s1c/m_s20 kept offsets/types, only names were stale.
    uint8_t padReg[0x14];
    std::string m_regInfo_d; // +0x1c
    std::string m_regInfo_e; // +0x20
    uint8_t pad24[0x04];
    bool m_connectStatus; // +0x28 (nim_manager.cpp canonical)
    bool m_kickout;       // +0x29
    uint8_t pad2a[0x06];
    bool m_b30;           // +0x30
    uint8_t pad31[0x03];
    bool m_delayLogin;    // +0x34
    static const QMetaObject staticMetaObject;
    inline void sigNimConnected() { QMetaObject::activate(this, &staticMetaObject, 0, 0); }
    inline void sigNimLoginFailed() { QMetaObject::activate(this, &staticMetaObject, 1, 0); }
    inline void sigNimRecvMsg(std::string _t1) { void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) }; QMetaObject::activate(this, &staticMetaObject, 2, _a); }
    inline void sigLogoutPre() { QMetaObject::activate(this, &staticMetaObject, 3, 0); }
    inline void sigLogouted() { QMetaObject::activate(this, &staticMetaObject, 4, 0); }
    inline void sigNimDisconnected() { QMetaObject::activate(this, &staticMetaObject, 5, 0); }
    inline void sigUpdateMsg() { QMetaObject::activate(this, &staticMetaObject, 6, 0); }
    void delayLogin();
    void nimCleanup();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00271e38
// SYMBOL: _ZN10NimManager18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void NimManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        NimManager *_t = static_cast<NimManager *>(_o);
        switch (_id) {
        case 0: _t->sigNimConnected(); break;
        case 1: _t->sigNimLoginFailed(); break;
        case 2: _t->sigNimRecvMsg((*reinterpret_cast<std::string(*)>(_a[1]))); break;
        case 3: _t->sigLogoutPre(); break;
        case 4: _t->sigLogouted(); break;
        case 5: _t->sigNimDisconnected(); break;
        case 6: _t->sigUpdateMsg(); break;
        case 7: _t->delayLogin(); break;
        case 8: _t->nimCleanup(); break;
        default: ;
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x00272014
// SYMBOL: _ZN10NimManager11qt_metacastEPKc
void *NimManager::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_NimManager))
        return static_cast<void*>(const_cast<NimManager*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_WaitMovieBtn[] = "WaitMovieBtn";
class WaitMovieBtn : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00272090
// SYMBOL: _ZN12WaitMovieBtn11qt_metacastEPKc
void *WaitMovieBtn::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_WaitMovieBtn))
        return static_cast<void*>(const_cast<WaitMovieBtn*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_OssLogUploader[] = "OssLogUploader";
class OssLogUploader : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x002720fc
// SYMBOL: _ZN14OssLogUploader11qt_metacastEPKc
void *OssLogUploader::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_OssLogUploader))
        return static_cast<void*>(const_cast<OssLogUploader*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CloudSliceQueueDialog[] = "CloudSliceQueueDialog";
class CloudSliceQueueDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00272170
// SYMBOL: _ZN21CloudSliceQueueDialog11qt_metacastEPKc
void *CloudSliceQueueDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CloudSliceQueueDialog))
        return static_cast<void*>(const_cast<CloudSliceQueueDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CloudSliceProgressDialog[] = "CloudSliceProgressDialog";
class CloudSliceProgressDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00272210
// SYMBOL: _ZN24CloudSliceProgressDialog11qt_metacastEPKc
void *CloudSliceProgressDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CloudSliceProgressDialog))
        return static_cast<void*>(const_cast<CloudSliceProgressDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CloudTaskLoadingDialog[] = "CloudTaskLoadingDialog";
class CloudTaskLoadingDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00272284
// SYMBOL: _ZN22CloudTaskLoadingDialog11qt_metacastEPKc
void *CloudTaskLoadingDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CloudTaskLoadingDialog))
        return static_cast<void*>(const_cast<CloudTaskLoadingDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CloudDecompressingDialog[] = "CloudDecompressingDialog";
class CloudDecompressingDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x002722cc
// SYMBOL: _ZN24CloudDecompressingDialog11qt_metacastEPKc
void *CloudDecompressingDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CloudDecompressingDialog))
        return static_cast<void*>(const_cast<CloudDecompressingDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

