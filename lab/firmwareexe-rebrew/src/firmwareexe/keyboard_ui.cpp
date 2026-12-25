#include <stdint.h>
#include <stddef.h>
#include <string.h>

// TU layout: first-party FlashForge Keyboard UI (Qt 4.8.6
// widget slots), FUNCTION not LIBRARY. VA-ordered slots
// 0x000e538c..; keep declaration order (vtable/layout pinned).
// Class-owned TU (consolidated): 19 anchored functions --
// (displayMode @0x000e50b4 is anchored in keyboard_display_w49.cpp;
// the copy here is unanchored compile context, see its banner)
// widget slots 0x000e538c..0x000e5844 (15 bodies) and
// this class's moc methods (metaObject/sendData/backDialog/
// qt_metacall, 0x0026a288..0x0026a47c; 4 bodies, grouped under
// the moc banner below; qt_metacast stays in
// moc_metacast.cpp, see layout note). The 19 widget/moc
// anchors carry file= rows bound to this TU except
// on_specialUp_clicked @0x000e5708 and
// on_specialDown_clicked @0x000e57a8 are anchored here but their
// toml rows carry no file=/kind= binding (no other TU defines
// them; rebrew test on this file resolves all 19 to RELOC).
// Sibling Keyboard bodies
// (on_toolButton_del_pressed, slot_*,
// on_toolButton_*_clicked, ctor/dtor/Enter/get_key_letter;
// displayMode: keyboard_display_w49.cpp)
// live in ff_batch11_kb_temp.cpp / ff_batch11_dialogs.cpp
// under real Qt headers + -ffunction-sections; those siblings
// cannot merge into this stub-Qt TU without changing
// codegen for the 19 bound RELOC functions here, so the
// split stays and only the layout contract is shared
// (see Keyboard layout note below).
// Consolidation barrier (verified 2026-12-15): this TU's 17
// toml-bound rows + 2 anchor-only are flag-homogeneous -O2,
// but absorbing sibling bodies from ff_batch11_kb_temp.cpp/
// ff_batch11_dialogs.cpp (real-Qt + -ffunction-sections flags)
// would mix flag sets and needs rebrew rehome of their rows
// writing rebrew-functions.toml -- outside this lane's
// writable scope. Bodies stay put. Intra-file consolidation
// (verified this lane): all stub-Qt declarations (QObjectData/
// QObject/widgets/Ui::Keyboard/Keyboard) already sit in one
// block above the first anchored body, and the moc bodies sit
// under one banner in VA order (qt_static_metacall between
// metaObject and sendData, unanchored to avoid duplicate-VA
// against its sourceless toml row); no declaration or body was
// scattered, so no move was needed beyond this note. Cross-file
// sibling absorption still needs the toml rehome above.

struct QMetaObject {
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;

    enum Call {
        InvokeMetaMethod = 0,
        ReadProperty,
        WriteProperty,
        ResetProperty,
        QueryPropertyDesignable,
        QueryPropertyScriptable,
        QueryPropertyStored,
        QueryPropertyEditable,
        QueryPropertyUser,
        CreateInstance
    };

    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};

class QObjectData {
public:
    // Stock Qt 4.8.6 QObjectData (qobject.h): virtual dtor vptr
    // +0x00, q_ptr +0x04, parent +0x08, children QList +0x0c,
    // flags/postedEvents, metaObject +0x18 (assert dynamic).
    // Only metaObject offset is accessed in this TU
    // (Keyboard::metaObject); q_ptr/parent spell the real slots.
    void *vptr;
    QObject *q_ptr;   // +0x04
    QObject *parent;  // +0x08
    // Qt 4.8.6 qobject.h:93 QObjectList children (typedef
    // QList<QObject*> qobject.h:78; sole Data* 4B ARM32, qlist.h).
    // Stub QList below is single-Data* (sibling TUs); layout-
    // identical to former void*, offset pin kb_assert_..._children.
    struct ChildrenList {
        void *d;
    };
    typedef ChildrenList QObjectList;
    QObjectList children; // +0x0c
    uint32_t flags;   // +0x10: isWidget/pendTimer/blockSig/... bitfield word
    int postedEvents; // +0x14
    QMetaObject *metaObject; // +0x18
};

class QEvent;
class QTimerEvent;
class QChildEvent;
class QObject {
public:
    // Stock Qt4 vtable head (_ZTV8Keyboard @0x3d9ea8 264B sec15 /
    // _ZTV10DrawWidget @0x3e6e38 264B sec15, .rodata-verified):
    // slot0 metaObject, slot1 qt_metacast, slot2 qt_metacall,
    // slot3 D1, slot4 D0. Declaring only ~QObject put D1/D0 in
    // slots 0/1 and dropped the first three slots. Slots 5..12
    // (event..devType, cf. camera_ui.cpp canonical QObject decls)
    // put QWidget::setVisible at stock slot 13 (+0x34,
    // `ldr r3,[r3,#52]` in displayMode @0xe50b4).
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    virtual bool event(QEvent *e);
    virtual bool eventFilter(QObject *watched, QEvent *event);
    virtual void timerEvent(QTimerEvent *e);
    virtual void childEvent(QChildEvent *e);
    virtual void customEvent(QEvent *e);
    virtual void connectNotify(const char *signal);
    virtual void disconnectNotify(const char *signal);
    virtual int devType() const;
    QObjectData *d_ptr; // +0x04
};

class QString;

namespace Qt {
enum FocusPolicy {
    NoFocus = 0,
    TabFocus = 1
};
}

class QPoint {
public:
    int xp;
    int yp;
    QPoint(int xpos, int ypos) : xp(xpos), yp(ypos) {}
};

class QIcon;
class QWidget : public QObject {
public:
    // Stock slot 13 (+0x34): first QWidget-declared virtual after
    // the QObject head + fillers above (_ZTV8Keyboard slot13 =
    // QDialog::setVisible @0x31c1c PLT).
    virtual void setVisible(bool visible);
    void move(const QPoint &p);
    inline void move(int x, int y) { move(QPoint(x, y)); }
    bool close();
    void setEnabled(bool enable);
};

class QAbstractButton : public QWidget {
public:
    void setText(const QString &text);
    void setIcon(const QIcon &icon);
};

class QPushButton : public QAbstractButton {
};

class QDialog : public QWidget {
public:
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QLabel : public QWidget {
};

class QChar {
public:
    QChar(char c);
};

struct QStringData { int ref; };
class QString {
public:
    // Qt 4.8.6 qstring.h:603 Data{ref,alloc,size,data*,bits,array[1]}
    // (20B) + sole member Data *d at +0x00 (camera_ui.cpp canonical;
    // was void*). Layout-identical 4B pointer.
    struct Data {
        int ref;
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
    Data *d; // +0x00
    QString();
    QString(const QString &other);
    QString(const char *str);
    ~QString();
    int length() const;
    void remove(int position, int n);
    QString &fill(const QChar &ch, int size = -1);
    bool operator==(const char *str) const;
    bool operator==(const QString &other) const;
};

inline bool operator==(const char *lhs, const QString &rhs) { return rhs == lhs; }

enum Table_Diaplay_Mode {
    MODE_DIGITAL = 0,
    MODE_UPPER = 1,
    MODE_LOWER = 2,
    MODE_SIGN = 3
};

class QLineEdit : public QWidget {
public:
    int cursorPosition();
    void setCursorPosition(int pos);
    void setText(const QString &text);
};

// Ui::Keyboard::hidePasswd is a QToolButton (setupUi QToolButton
// ctor @0xeb684, canonical ff_batch11_kb_temp.cpp Ui::Keyboard);
// declared before Ui::Keyboard below so the member type names it.
class QToolButton : public QAbstractButton {
public:
    QString text();
};

namespace Ui {
// Ui::Keyboard widget ptrs every 4B (setupUi @0xe859c stores
// [ui,#off] after new+ctor per widget; names = objectName strings
// at the fromUtf8 VA preceding each store, read from firmwareExe
// .rodata). Evidenced head: specialUp +0xfc (ldr [ui,#0xfc]
// on_specialUp/Down), specialDown +0x100, backSpecial +0x104,
// special_digital +0x108, specialSpace +0x10c, widget +0x110,
// hidePasswd +0x114, pinyin +0x118, back2 +0x11c,
// pushButton_Enter +0x120, tip +0x124. Slots +0x118 is used as
// QLineEdit* in Enter (ldr.w [ui,#0x118] @0xe5af8, text()) and as
// ui->lineEdit in kb_temp.cpp -- canonical name retained as
// lineEdit despite setupUi objectName pinyin (cross-TU alias in
// kb_temp, outside this TU).
class Keyboard {
public:
    // Head evidenced by displayMode @0xe50b4 (loads [ui,#0/#0xc/
    // #0x88/#0xcc]) + setupUi @0xe859c (objectNames widgetLetter
    // @0xe8666 store+0, toolButton_cap @0xe8848 store+0xc QToolButton
    // ctor PLT 0x2efc8, widgetNumber store+0x88, widgetSpecial
    // store+0xcc; widget* ctors QWidget PLT 0x313e8).
    QWidget *widgetLetter;        // +0x00 "widgetLetter"
    uint8_t pad_004[0x8];         // +0x04..+0x0b
    QToolButton *toolButton_cap;  // +0x0c "toolButton_cap"
    uint8_t pad_010[0x78];        // +0x10..+0x87
    QWidget *widgetNumber;        // +0x88 "widgetNumber"
    uint8_t pad_08c[0x40];        // +0x8c..+0xcb
    QWidget *widgetSpecial;       // +0xcc "widgetSpecial"
    uint8_t pad_0d0[0x2c];        // +0xd0..+0xfb
    QPushButton *specialUp;   // +0xfc
    QPushButton *specialDown; // +0x100
    QPushButton *backSpecial;        // +0x104 "backSpecial" (setupUi @0xeb39a)
    QPushButton *special_digital;    // +0x108 "special_digital" (setupUi @0xeb462)
    QPushButton *specialSpace;       // +0x10c "specialSpace" (setupUi @0xeb504)
    QWidget *widget;                 // +0x110 "widget" (setupUi @0xeb5ec; container parent; canonical QWidget* per ff_batch11_kb_temp.cpp Ui::Keyboard, was correctly QLabel-adjacent here only for tip)
    QToolButton *hidePasswd; // +0x114 "hidePasswd" (setupUi @0xeb688 name,
                             // @0xeb684 QToolButton ctor PLT 0x2efc8;
                             // canonical ff_batch11_kb_temp.cpp)
    QLineEdit *lineEdit;     // +0x118 (setupUi objname "pinyin" @0xeb796;
                             // Enter text() @0xe5af8 -- canonical cross-TU
                             // name, see above)
    QPushButton *back2;              // +0x11c "back2" (setupUi @0xeb840)
    QPushButton *pushButton_Enter;   // +0x120 "pushButton_Enter" (setupUi @0xeb908)
    QLabel *tip;                     // +0x124 "tip" (setupUi @0xeb9b2 name, @0xeb9ae QLabel ctor PLT 0x30cd8)
};
}

// Canonical Keyboard layout, cross-checked with ff_batch11_kb_temp.cpp
// (full member list there; this TU's stub QDialog base is 8B, so
// bytes 0x08..0x13 stay pad and ui lands at +0x14 as in the real Qt
// hierarchy). Consolidation boundary: qt_metacast 0x0026a450 stays in
// moc_metacast.cpp, qt_static_metacall 0x0026a29c carries a
// sourceless toml row (no file=/kind=) in
// rebrew-functions.toml, and slot_*/ctor/dtor siblings
// stay in ff_batch11_kb_temp.cpp (real Qt headers;
// displayMode is anchored in keyboard_display_w49.cpp).
//   +0x14 Ui::Keyboard *ui  (ui->lineEdit there)
//   +0x18 m_displayMode     (canonical name in ff_batch11_kb_temp.cpp;
//     Table_Diaplay_Mode type + MODE_* stores here -- same 4B slot,
//     same codegen; former alias spelling removed)
//   +0x1c m_specialPage     (declared there, no accessor in either TU)
//   +0x20 m_letterBtns[26]  (slot_click_btn_file compares sender())
//   +0x88 m_specialBtns[9]  (slot_special_clicked compares sender())
//   +0xac m_text            (on_toolButton_del_pressed edits it)
//   +0xb0.. tail cross-checked against ctor _ZN8KeyboardC1Eb7QString
//   S0_bbiiS0_P7QWidget 0xe6da8 / dtor 0xe5858 / Enter 0xe5a68:
//   +0xb0 m_initText QString ctor arg2 (0xe6e04,0xe597c): trimmed
//     source for m_text @0xe6f84; no meta/UI semantic name (see below)
//   +0xb4 m_unkB4: str.w r3(0),[r4,#0xb4] @0xe6f7a (only write; no
//     read in ctor/dtor/Enter/get_key_letter/on_hidePasswd_clicked
//     instruction scans -- no meta/UI/symtab name exists for this
//     slot, so the offset name is retained per no-guess rule,
//     not renamed)
//   +0xb8 m_unkB8: strb.w r5(0),[r4,#0xb8] @0xe70be (only write in
//     same scans; likewise unnamed -- retained, see +0xb4)
//   +0xb9 m_hidePasswd ctor arg1 (0xe6e1e), read del 0xe53e4/get_key
//   +0xba m_hidePasswdVisible (ff_batch11_kb_temp.cpp canonical name):
//     inverse of m_hidePasswd toggled together in
//     on_hidePasswd_clicked 0xe5498 (ldrb/strb [r0,#0xba]+[r0,#0xb9])
//   +0xbb m_notEmpty: ctor bool arg3 (0xe6e22); Enter: empty text ->
//     ConfirmDialog "Can not is empty." (0x3ad61c) at 0xe5c64/0xe5f48
//   +0xbc m_checkLength: ctor bool arg4 (0xe6e2c); Enter: gates range
//     check 0xe5c6e ("The range of characters is: " 0x3ad630)
//   +0xc0 ctor int arg1 (0xe6e26); Enter: "range is <c0>~<c4>" lower
//     bound printed 0xe5d3c, compared to trimmed length 0xe5ce4
//   +0xc4 ctor int arg2 (0xe6e30); Enter: upper bound printed
//     0xe5dce, compared to trimmed length 0xe60b0
//   None of the tail members are accessed by this TU; declaring them
//   keeps sizeof/offsets canonical without touching codegen.
class Keyboard : public QDialog {
public:
    uint8_t pad_08[0xc]; // +0x08..0x13: real-Qt QDialog tail (stub base is 8B)
    Ui::Keyboard *ui;           // +0x14
    Table_Diaplay_Mode m_displayMode;  // +0x18 (canonical: ff_batch11_kb_temp.cpp)
    int m_specialPage;          // +0x1c
    QToolButton *m_letterBtns[26];  // +0x20
    QToolButton *m_specialBtns[9];  // +0x88
    QString m_text;             // +0xac
    // +0xb0 m_initText: QString ctor arg2 (mangled
    // _ZN8KeyboardC1Eb7QStringS0_bbiiS0_P7QWidget @0xe6da8; ldr.w
    // [sl] + str.w [r4,#0xb0] @0xe6e04, released in ~Keyboard
    // @0xe597c; trimmed source for m_text @0xe6f84). Ctor arg order
    // arg1(bool)->+0xb9, arg2->+0xb0 (trimmed into m_text),
    // arg4->+0xbb, arg5->+0xbc, arg6->+0xc0, arg7->+0xc4 proves arg2
    // is the initial-text storage, not a title/hint kept for
    // display: m_initText. No ui->/meta name evidenced; dialogs-TU
    // param names title/content stay unproven (arg3 use unproven).
    QString m_initText;         // +0xb0 (ctor QString arg2; canonical ff_batch11_kb_temp.cpp)
    uint32_t m_unkB4; // +0xb4 (str.w 0 @0xe6f7a; SEALED: ctor-only
                      // zero-init, no read/write in any Keyboard body
                      // in firmwareExe -- name intentionally unk*, same
                      // in ff_batch11_kb_temp.cpp)
    bool m_unkB8;     // +0xb8 (strb.w 0 @0xe70be; SEALED: ctor-only
                      // zero-init, no other access in any Keyboard body
                      // -- name intentionally unk*, same in
                      // ff_batch11_kb_temp.cpp)
    bool m_hidePasswd;          // +0xb9
    bool m_hidePasswdVisible;   // +0xba (ff_batch11_kb_temp.cpp canonical)
    bool m_notEmpty;            // +0xbb (ctor bool: reject-empty gate)
    bool m_checkLength;         // +0xbc (ctor bool: range-check gate)
    uint8_t pad_bd[3];          // +0xbd..0xbf: alignment to m_minLength (canonical: ff_batch11_kb_temp.cpp)
    int m_minLength;            // +0xc0 (ctor int: range lower bound)
    int m_maxLength;            // +0xc4 (ctor int: range upper bound)

    static QString SpecialCode[3][9];
    static QString LowerKeyCode[26];
    static QString CapKeyCode[26];
    static Keyboard *instKeyboard;
    // Stock _ZN8Keyboard12LowerKeyCodeE @0x6a1e38 / CapKeyCode
    // @0x6a1ea0 (note mangled _ZN8Keyboard10CapKeyCodeE), 104B
    // OBJECT GLOBAL sec26 (.bss) each = 26 x 4B QString; singleton
    // _ZN8Keyboard12instKeyboardE @0x6a1f78, 4B OBJECT GLOBAL sec26
    // (.bss), Keyboard* (sibling decl in ff_batch11_dialogs.cpp,
    // same type; definition below with SpecialCode/LowerKeyCode/
    // CapKeyCode -- no other TU defines it, so this TU's .bss
    // anchor layout matches stock, hence pool loads for
    // SpecialCode rows in on_specialUp/on_specialDown).

    // Stock: _ZN8Keyboard16staticMetaObjectE @0x3d9770, 16B OBJECT
    // sec15 (.rodata) = {super _ZN7QDialog16staticMetaObjectE
    // @0x6a14c8 (sec26 .bss, 16B), stringdata
    // _ZL27qt_meta_stringdata_Keyboard @0x3d9780 964B, data
    // _ZL21qt_meta_data_Keyboard @0x3d9b44 840B, extraData
    // _ZN8Keyboard25staticMetaObjectExtraDataE @0x3d9fb0 8B
    // GLOBAL HIDDEN sec15 {0, qt_static_metacall @0x26a29d thumb}
    // (.rodata-verified word1 = 0x26a29d)};
    // _ZTI8Keyboard @0x3d9e98 12B sec15 base word+8 =
    // _ZTI7QDialog @0x6a17f0 (12B sec26); data header (14 words,
    // .rodata-verified): revision 6, classname 0, 39 methods at word 14,
    // 2 signals (index 0 sendData(QString) flags 5, index 1 backDialog()
    // flags 5) -- activate() indices 0/1 below match. _ZTV8Keyboard
    // @0x3d9ea8 264B sec15 (.rodata-verified): slot0 metaObject
    // @0x26a289, slot1 qt_metacast @0x26a451, slot2 qt_metacall
    // @0x26a47d, slot3 D1 @0xe5859, slot4 D0 @0xe5a4d (thumb-tagged
    // vtable words; .symtab VAs are even), matching the
    // QObject/QDialog virtual order declared above.
    static const QMetaObject staticMetaObject;
    // _ZN8Keyboard25staticMetaObjectExtraDataE @0x3d9fb0, 8B, as
    // above. Real Qt 4.8.6 QMetaObjectExtraData {objects*,
    // static_metacall} (8B ARM32, qobjectdefs.h:478;
    // ff_batch11_dialogs.cpp SelectDialog/Keyboard canonical) --
    // former void*const[2] misstated the type. Declared-only.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;

    // Stock ctor _ZN8KeyboardC1Eb7QStringS0_bbiiS0_P7QWidget
    // @0xe6da8 (declared-only here; body in ff_batch11_kb_temp.cpp
    // cluster). Arg order evidenced above: (bool,QString,QString,
    // bool,bool,int,int,QString,QWidget*).
    Keyboard(bool hidePasswd, QString initText, QString text, bool notEmpty, bool checkLength,
             int minLength, int maxLength, QString hint, QWidget *parent = 0);

    void displayMode(Table_Diaplay_Mode mode);
    void on_toolButton_del_pressed();

    void on_digital_pressed();
    void on_letter_pressed();
    void on_sign_pressed();
    void on_toolButton_cap_pressed();
    void on_back_clicked();
    void on_backNumber_clicked();
    void on_toolButton_del_number_clicked() __attribute__((noinline));
    void on_singNumber_clicked();
    void on_special_letter_clicked();
    void on_special_digital_clicked();
    void on_backSpecial_clicked();
    void on_specialDel_clicked() __attribute__((noinline));
    void on_specialUp_clicked();
    void on_specialDown_clicked();
    void on_back2_clicked();
    void on_hidePasswd_pressed();
    void on_hidePasswd_released();
    void on_hidePasswd_clicked();
    void slot_click_btn_file();
    void slot_special_clicked();
    void on_toolButton_space_pressed();
    void on_toolButton_1_clicked();
    void on_toolButton_2_clicked();
    void on_toolButton_3_clicked();
    void on_toolButton_4_clicked();
    void on_toolButton_5_clicked();
    void on_toolButton_6_clicked();
    void on_toolButton_7_clicked();
    void on_toolButton_8_clicked();
    void on_toolButton_9_clicked();
    void on_toolButton_0_clicked();
    void on_spaceNumber_clicked();
    void on_pointNumber_clicked();
    void on_specialSpace_clicked();
    void on_point_clicked();
    void on_pushButton_Enter_clicked();
    void get_key_letter(QString str);
    QObject *sender();

    virtual const QMetaObject *metaObject() const;
    void sendData(QString _t1); // Qt signal 0 (qt_meta_data_Keyboard 0x3d9b44: 39 methods, 2 signals)
    __attribute__((noinline)) void backDialog(); // Qt signal 1
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a) __attribute__((noinline));
};

// Offset-verified layout pins (ARM32, stub-Qt base as above): fail
// compile if any evidenced offset drifts. Evidence: ctor stores
// @0xe6e04..0xe6e30, Enter reads @0xe5c64..0xe60b0, Ui loads
// [ui,#0xfc/#0x100/#0x118]. C-array typedef (pre-C++11 TU default).
typedef char kb_assert_specialUp[(offsetof(Ui::Keyboard, specialUp) == 0xfc) ? 1 : -1];
typedef char kb_assert_specialDown[(offsetof(Ui::Keyboard, specialDown) == 0x100) ? 1 : -1];
typedef char kb_assert_lineEdit[(offsetof(Ui::Keyboard, lineEdit) == 0x118) ? 1 : -1];
typedef char kb_assert_backSpecial[(offsetof(Ui::Keyboard, backSpecial) == 0x104) ? 1 : -1];
typedef char kb_assert_special_digital[(offsetof(Ui::Keyboard, special_digital) == 0x108) ? 1 : -1];
typedef char kb_assert_specialSpace[(offsetof(Ui::Keyboard, specialSpace) == 0x10c) ? 1 : -1];
typedef char kb_assert_widget_ui[(offsetof(Ui::Keyboard, widget) == 0x110) ? 1 : -1];
typedef char kb_assert_hidePasswd_ui[(offsetof(Ui::Keyboard, hidePasswd) == 0x114) ? 1 : -1];
typedef char kb_assert_back2_ui[(offsetof(Ui::Keyboard, back2) == 0x11c) ? 1 : -1];
typedef char kb_assert_pushButton_Enter[(offsetof(Ui::Keyboard, pushButton_Enter) == 0x120) ? 1 : -1];
typedef char kb_assert_tip[(offsetof(Ui::Keyboard, tip) == 0x124) ? 1 : -1];
typedef char kb_assert_uikb_size[(sizeof(Ui::Keyboard) == 0x128) ? 1 : -1];
typedef char kb_assert_ui[(offsetof(Keyboard, ui) == 0x14) ? 1 : -1];
typedef char kb_assert_displayMode[(offsetof(Keyboard, m_displayMode) == 0x18) ? 1 : -1];
typedef char kb_assert_specialPage[(offsetof(Keyboard, m_specialPage) == 0x1c) ? 1 : -1];
typedef char kb_assert_letterBtns[(offsetof(Keyboard, m_letterBtns) == 0x20) ? 1 : -1];
typedef char kb_assert_specialBtns[(offsetof(Keyboard, m_specialBtns) == 0x88) ? 1 : -1];
typedef char kb_assert_text[(offsetof(Keyboard, m_text) == 0xac) ? 1 : -1];
typedef char kb_assert_initText[(offsetof(Keyboard, m_initText) == 0xb0) ? 1 : -1];
typedef char kb_assert_unkB4[(offsetof(Keyboard, m_unkB4) == 0xb4) ? 1 : -1];
typedef char kb_assert_unkB8[(offsetof(Keyboard, m_unkB8) == 0xb8) ? 1 : -1];
typedef char kb_assert_hidePasswd[(offsetof(Keyboard, m_hidePasswd) == 0xb9) ? 1 : -1];
typedef char kb_assert_hidePasswdVisible[(offsetof(Keyboard, m_hidePasswdVisible) == 0xba) ? 1 : -1];
typedef char kb_assert_notEmpty[(offsetof(Keyboard, m_notEmpty) == 0xbb) ? 1 : -1];
typedef char kb_assert_checkLength[(offsetof(Keyboard, m_checkLength) == 0xbc) ? 1 : -1];
typedef char kb_assert_minLength[(offsetof(Keyboard, m_minLength) == 0xc0) ? 1 : -1];
typedef char kb_assert_maxLength[(offsetof(Keyboard, m_maxLength) == 0xc4) ? 1 : -1];
typedef char kb_assert_size[(sizeof(Keyboard) == 0xc8) ? 1 : -1];
// .bss sizes (stock symtab): Lower/Cap 104B each, Special 108B.
typedef char kb_assert_lowerkeycode[(sizeof(Keyboard::LowerKeyCode) == 104) ? 1 : -1];
typedef char kb_assert_capkeycode[(sizeof(Keyboard::CapKeyCode) == 104) ? 1 : -1];
typedef char kb_assert_specialcode[(sizeof(Keyboard::SpecialCode) == 108) ? 1 : -1];
typedef char kb_assert_instkeyboard[(sizeof(Keyboard::instKeyboard) == 4) ? 1 : -1];
// QMetaObject 16B (super/stringdata/data/extradata, qobjectdefs.h
// private d) = _ZN8Keyboard16staticMetaObjectE 16B @0x3d9770;
// QObjectData metaObject +0x18 (q_ptr +0x04, parent +0x08).
typedef char kb_assert_extradata[(sizeof(Keyboard::staticMetaObjectExtraData) == 8) ? 1 : -1];
typedef char kb_assert_qmetaobject_size[(sizeof(QMetaObject) == 16) ? 1 : -1];
typedef char kb_assert_qobjectdata_qptr[(offsetof(QObjectData, q_ptr) == 0x04) ? 1 : -1];
typedef char kb_assert_qobjectdata_parent[(offsetof(QObjectData, parent) == 0x08) ? 1 : -1];
typedef char kb_assert_qobjectdata_children[(offsetof(QObjectData, children) == 0x0c) ? 1 : -1];
typedef char kb_assert_qobjectdata_flags[(offsetof(QObjectData, flags) == 0x10) ? 1 : -1];
typedef char kb_assert_qobjectdata_posted[(offsetof(QObjectData, postedEvents) == 0x14) ? 1 : -1];
typedef char kb_assert_qobjectdata_metaobject[(offsetof(QObjectData, metaObject) == 0x18) ? 1 : -1];

// Stock: _ZN8Keyboard11SpecialCodeE @0x6a1f08, 108B OBJECT GLOBAL
// sec26 (.bss) = 27 x 4B QString, matches [3][9] (27) here and in
// ff_batch11_kb_temp.cpp.
QString Keyboard::SpecialCode[3][9];
QString Keyboard::LowerKeyCode[26];
QString Keyboard::CapKeyCode[26];
// Stock _ZN8Keyboard12instKeyboardE @0x6a1f78, 4B OBJECT GLOBAL
// sec26 (.bss): zero-init singleton pointer (cf. DelayDialog
// instDelayDialog in ff_batch9_moc06.cpp). Declared in
// ff_batch11_dialogs.cpp, defined only here.
Keyboard *Keyboard::instKeyboard;

// TU-local spelling of Qt 4.8.6's inline QString copy/dtor +
// fromAscii/append for displayMode's cap-icon expression only
// (stock keyboard.cpp: `QIcon(ICON_PATH + "keyboard/Cap.png")` /
// Cap_h -- ff_batch11_dialogs.cpp computes the same idiom under
// real Qt headers). The stub QString copy/dtor above are
// declared-only (PLT), so spelling the real expression here would
// emit PLT copy/append/operator+ calls instead of stock's inline
// refcount + PLT fromAscii/append/QIcon (see QStringInlineCopy
// spelling below, same qatomic_armv6 ldrex/strex loops). Layout
// matches QString (single d pointer at +0); free goes through
// operator delete (single file-scope decl here, reused by
// QStringInlineCopy in the moc section below).
void operator delete(void *);
struct QStringTmp {
    QString::Data *d; // +0x00 (QString layout; was void*)
    explicit QStringTmp(const QString &other) : d(other.d) {
        int *_q_value = &reinterpret_cast<QStringData *>(d)->ref;
        __atomic_add_fetch(_q_value, 1, __ATOMIC_RELAXED);
    }
    ~QStringTmp() {
        int *_q_value = &reinterpret_cast<QStringData *>(d)->ref;
        if (__atomic_sub_fetch(_q_value, 1, __ATOMIC_RELAXED) == 0) { ::operator delete(d); }
    }
    static QStringTmp fromAscii(const char *str, int size);
    QStringTmp &append(const QStringTmp &other);
};

// Stock _ZN5QIconC1ERK7QString / _ZN5QIconD1Ev are UND PLT in
// firmwareExe .dynsym; declared-only here, the ctor param is the
// TU-local QStringTmp above (reloc-masked in RELOC compare).
class QIcon {
public:
    explicit QIcon(const QStringTmp &iconPath);
    ~QIcon();
};

// Stock ICON_PATH (keyboard.cpp TU static QString @0x6a1f74)
// sits 0x13c past Keyboard::LowerKeyCode @0x6a1e38 (.bss:
// Lower 104B + Cap 104B + Special 108B = 0x13c, then ICON_PATH;
// cf. ff_batch11_kb_temp.cpp kb_icon_anchor spelling). This TU
// defines LowerKeyCode itself, so GCC folds &LowerKeyCode[0] to
// the .bss anchor (.LANCHOR0 == &CapKeyCode[0] here: Cap, Lower,
// Special, instKeyboard in .bss order) and a LowerKeyCode-based
// slot would encode ldr.w [reg,#0x1a4]. Anchoring the slot at
// &CapKeyCode[0] instead encodes stock's movw/movt + ldr.w
// [reg,#0x13c] (@0xe512a UPPER, via r9 LOWER; the slot word is
// this TU's instKeyboard word -- only the addressing matters).
struct KbIconSlot {
    uint8_t pad_000[0x13c];
    QString icon;
};


// Matched body of 0x000e50b4: keyboard_display_w49.cpp (real Qt
// headers). This stub-Qt copy is compile context for the callers below.
// DISASM-RECOVERED (displayMode @0xe50b4, 728B): tbh switch on
// mode (cmp r1,#3; bhi epilogue): 0 MODE_DIGITAL @0xe5312,
// 1 MODE_UPPER @0xe50cc, 2 MODE_LOWER @0xe5224, 3 MODE_SIGN
// @0xe51be. Each case move(0,260)s its shown worksheet
// (QPoint temp {0,[sp,12]=0x104} -> QWidget::move PLT 0x314ac),
// setVisible via vtable +0x34 (slot13) the three worksheets
// (number 0x88 / letter +0 / special 0xcc: shown=true, others
// false, in that binary order), then per-case text/icon work:
// DIGITAL none; UPPER/LOWER setText Cap/LowerKeyCode[0..25] on
// m_letterBtns (pointer-walk loops) + cap icon Cap_h.png/Cap.png
// (ICON_PATH + suffix via fromAscii 0x2fab4/append 0x3185c,
// QIcon PLT 0x308d8, setIcon 0x30998 on ui+0xc toolButton_cap,
// ~QIcon 0x324d0); SIGN stores m_specialPage=0 then setText
// SpecialCode[0][0..8] on m_specialBtns. EH cleanup pads call
// out-of-line QStringD1 (0x3ca10) + __cxa_end_cleanup (0x316d4).
// NEAR-MISS delta (candidate 704B vs stock 728B, verified by
// manual compile+objdump 2026-12-15): the full 24B deficit is
// the 6 inline-refcount sites (UPPER/LOWER x inc/suffix-dec/
// path-dec) where stock's qatomic_armv6.h asm templates emit
// wide add.w/sub.w + teq (4B each) and the __atomic builtins
// above emit narrow adds/subs + cmp (2B each). Secondary deltas
// for the near-miss lane: stock loads the setIcon receiver
// (ui+0xc) right after the ICON_PATH load (@0xe5138) where this
// spelling loads it at the QIcon point, and stock tail-merges
// LOWER's suffix/path frees through the shared block @0xe5356
// where this spelling keeps both inline. The real-Qt header
// TU keyboard_display_w49.cpp closes the gap; this
// stub TU cannot spell wide atomics without inline asm.
void Keyboard::displayMode(Table_Diaplay_Mode mode)
{
    switch (mode) {
    case MODE_DIGITAL:
        ui->widgetNumber->move(0, 260);
        ui->widgetNumber->setVisible(true);
        ui->widgetLetter->setVisible(false);
        ui->widgetSpecial->setVisible(false);
        break;
    case MODE_UPPER: {
        ui->widgetLetter->move(0, 260);
        ui->widgetNumber->setVisible(false);
        ui->widgetLetter->setVisible(true);
        ui->widgetSpecial->setVisible(false);
        for (int i = 0; i < 26; i++)
            m_letterBtns[i]->setText(CapKeyCode[i]);
        {
            QToolButton *capButton = ui->toolButton_cap;
            QStringTmp path(reinterpret_cast<const KbIconSlot *>(&CapKeyCode[0])->icon);
            {
                QStringTmp suffix = QStringTmp::fromAscii("keyboard/Cap_h.png", -1);
                path.append(suffix);
            }
            capButton->setIcon(QIcon(path));
        }
        break;
    }
    case MODE_LOWER: {
        ui->widgetLetter->move(0, 260);
        ui->widgetNumber->setVisible(false);
        ui->widgetLetter->setVisible(true);
        ui->widgetSpecial->setVisible(false);
        for (int i = 0; i < 26; i++)
            m_letterBtns[i]->setText(LowerKeyCode[i]);
        {
            QToolButton *capButton = ui->toolButton_cap;
            QStringTmp path(reinterpret_cast<const KbIconSlot *>(&CapKeyCode[0])->icon);
            {
                QStringTmp suffix = QStringTmp::fromAscii("keyboard/Cap.png", -1);
                path.append(suffix);
            }
            capButton->setIcon(QIcon(path));
        }
        break;
    }
    case MODE_SIGN:
        ui->widgetSpecial->move(0, 260);
        ui->widgetNumber->setVisible(false);
        ui->widgetLetter->setVisible(false);
        ui->widgetSpecial->setVisible(true);
        m_specialPage = 0;
        for (int i = 0; i < 9; i++)
            m_specialBtns[i]->setText(SpecialCode[0][i]);
        break;
    }
}

// ADDRESS: FIRMWAREEXE 0x000e538c
// SYMBOL: _ZN8Keyboard18on_digital_pressedEv
void Keyboard::on_digital_pressed()
{
    m_displayMode = MODE_DIGITAL;
    displayMode(MODE_DIGITAL);
}

// ADDRESS: FIRMWAREEXE 0x000e5394
// SYMBOL: _ZN8Keyboard17on_letter_pressedEv
void Keyboard::on_letter_pressed()
{
    m_displayMode = MODE_LOWER;
    displayMode(MODE_LOWER);
}

// ADDRESS: FIRMWAREEXE 0x000e539c
// SYMBOL: _ZN8Keyboard15on_sign_pressedEv
void Keyboard::on_sign_pressed()
{
    m_displayMode = MODE_SIGN;
    displayMode(MODE_SIGN);
}

// ADDRESS: FIRMWAREEXE 0x000e53a4
// SYMBOL: _ZN8Keyboard25on_toolButton_cap_pressedEv
void Keyboard::on_toolButton_cap_pressed()
{
    if (m_displayMode == MODE_LOWER) {
        m_displayMode = MODE_UPPER;
        displayMode(MODE_UPPER);
    } else if (m_displayMode == MODE_UPPER) {
        m_displayMode = MODE_LOWER;
        displayMode(MODE_LOWER);
    }
}

// ADDRESS: FIRMWAREEXE 0x000e5484
// SYMBOL: _ZN8Keyboard15on_back_clickedEv
void Keyboard::on_back_clicked()
{
    backDialog();
    close();
}

// ADDRESS: FIRMWAREEXE 0x000e56c0
// SYMBOL: _ZN8Keyboard21on_backNumber_clickedEv
void Keyboard::on_backNumber_clicked()
{
    backDialog();
    close();
}

// ADDRESS: FIRMWAREEXE 0x000e56d4
// SYMBOL: _ZN8Keyboard32on_toolButton_del_number_clickedEv
void Keyboard::on_toolButton_del_number_clicked()
{
    on_toolButton_del_pressed();
}

// ADDRESS: FIRMWAREEXE 0x000e56d8
// SYMBOL: _ZN8Keyboard21on_singNumber_clickedEv
void Keyboard::on_singNumber_clicked()
{
    m_displayMode = MODE_SIGN;
    displayMode(MODE_SIGN);
}

// ADDRESS: FIRMWAREEXE 0x000e56e0
// SYMBOL: _ZN8Keyboard25on_special_letter_clickedEv
void Keyboard::on_special_letter_clicked()
{
    m_displayMode = MODE_LOWER;
    displayMode(MODE_LOWER);
}

// ADDRESS: FIRMWAREEXE 0x000e56e8
// SYMBOL: _ZN8Keyboard26on_special_digital_clickedEv
void Keyboard::on_special_digital_clicked()
{
    m_displayMode = MODE_DIGITAL;
    displayMode(MODE_DIGITAL);
}

// ADDRESS: FIRMWAREEXE 0x000e56f0
// SYMBOL: _ZN8Keyboard22on_backSpecial_clickedEv
void Keyboard::on_backSpecial_clicked()
{
    backDialog();
    close();
}

// ADDRESS: FIRMWAREEXE 0x000e5704
// SYMBOL: _ZN8Keyboard21on_specialDel_clickedEv
void Keyboard::on_specialDel_clicked()
{
    on_toolButton_del_pressed();
}

// ADDRESS: FIRMWAREEXE 0x000e5708
// SYMBOL: _ZN8Keyboard20on_specialUp_clickedEv
void Keyboard::on_specialUp_clicked()
{
    switch (m_specialPage) {
    case 0:
    case 1:
        m_specialPage = 0;
        ui->specialDown->setEnabled(true);
        ui->specialUp->setEnabled(false);
        for (int i = 0; i < 9; i++) {
            m_specialBtns[i]->setText(SpecialCode[0][i]);
        }
        break;
    case 2:
        m_specialPage = 1;
        ui->specialDown->setEnabled(true);
        ui->specialUp->setEnabled(true);
        for (int i = 0; i < 9; i++) {
            m_specialBtns[i]->setText(SpecialCode[1][i]);
        }
        break;
    default:
        break;
    }
}

// ADDRESS: FIRMWAREEXE 0x000e57a8
// SYMBOL: _ZN8Keyboard22on_specialDown_clickedEv
void Keyboard::on_specialDown_clicked()
{
    switch (m_specialPage) {
    case 0:
        m_specialPage = 1;
        ui->specialDown->setEnabled(true);
        ui->specialUp->setEnabled(true);
        for (int i = 0; i < 9; i++) {
            m_specialBtns[i]->setText(SpecialCode[1][i]);
        }
        break;
    case 1:
        m_specialPage = 2;
        ui->specialDown->setEnabled(false);
        ui->specialUp->setEnabled(true);
        for (int i = 0; i < 9; i++) {
            m_specialBtns[i]->setText(SpecialCode[2][i]);
        }
        break;
    }
}

// ADDRESS: FIRMWAREEXE 0x000e5844
// SYMBOL: _ZN8Keyboard16on_back2_clickedEv
void Keyboard::on_back2_clicked()
{
    backDialog();
    close();
}

// ============================================================
// moc: Keyboard meta-object methods (moc_keyboard.cpp,
// VA 0x0026a288..0x0026a47c)
// ============================================================
// Grouped here so this class-owned TU reads as slots + moc; VA order
// preserved (qt_metacast 0x0026a450 stays in moc_metacast.cpp).
// Original moc_keyboard.cpp emission order (stock .symtab): metaObject
// @0x0026a288, qt_static_metacall @0x0026a29c (386B, HIDDEN; body below
// between metaObject and sendData), sendData @0x0026a420, backDialog
// @0x0026a440, qt_metacast @0x0026a450 (moc_metacast.cpp), qt_metacall
// @0x0026a47c. qt_static_metacall @0x0026a29c now carries a
// sourceless RELOC toml row (no file=/kind=; verified
// 2026-12-14: 386B RELOC at 66.7% under
// -O2 -std=gnu++11 -I../../build/upstream-libs/qt-4.8.6/include)
// but no ADDRESS anchor here -- anchoring it would create a
// duplicate-VA annotation against that row. Case 0 uses QStringInlineCopy, a TU-local spelling of
// the real Qt 4.8.6 header inline `QString _t1 = *_a[1]` (qstring.h:
// copy ctor is unconditional d->ref.ref(), dtor is
// `if (!d->ref.deref()) free(d)`, with the qatomic_armv6 ldrex/strex
// loops below): spelled with the stub's external QString copy/dtor
// this body instead emits PLT copy/dtor calls (322B) and loses
// stock's inline refcount. Forwarding _a directly shrinks this body
// but lets GCC inline qt_static_metacall into qt_metacall
// (@0x0026a47c regresses 48B RELOC -> 24/42B SIZE_MISMATCH,
// verified), so qt_static_metacall is noinline + compiled with
// no-inline-small-functions (also keeps the in-TU slot bodies for
// cases 2/3/4/38 as calls, as in stock's separate moc TU; the two
// empty slots on_toolButton_del_number_clicked /
// on_specialDel_clicked are noinline so GCC cannot delete their
// calls). Remaining gap vs stock 386B: 408B compiled -- the EH
// cleanup landing pad inlines QStringInlineCopy's deref loop
// instead of stock's out-of-line ~QString call + __cxa_end_cleanup
// tail (+22B). Anchor stays off while the sourceless RELOC row
// above holds the VA; the +22B tail gap is the remaining
// byte-match blocker for this body.

// ADDRESS: FIRMWAREEXE 0x0026a288
// SYMBOL: _ZNK8Keyboard10metaObjectEv
const QMetaObject *Keyboard::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

// TU-local spelling of Qt 4.8.6's inline QString copy/dtor for
// qt_static_metacall case 0 only (see moc banner above). Layout
// matches QString (single d pointer at +0) so activation reads the
// same object. Ref/deref use __atomic fetch-op builtins (no
// inline assembler; relaxed emits the same qatomic_armv6
// ldrex/strex loop with no dmb); free goes through operator delete.
// _ZdlPv (operator delete(void*), UND _ZdlPv@GLIBCXX_3.4 in
// firmwareExe .dynsym) declared once at file scope above
// QStringTmp (single decl serves both TU-local spellings): the
// former `extern void _ZdlPv(void*)` mangled in C++ to
// _Z6_ZdlPvPv (not the stock symbol) despite its name; spelling
// the real operator emits the exact UND reloc (verified:
// arm-linux-gnueabi-g++ 4.9.4 `U _ZdlPv` vs `U _Z6_ZdlPvPv`,
// identical call bytes).
struct QStringInlineCopy {
    QString::Data *d; // +0x00 (QString layout; was void*)
    explicit QStringInlineCopy(const QString &other) : d(other.d) {
        int *_q_value = &reinterpret_cast<QStringData *>(d)->ref;
        __atomic_add_fetch(_q_value, 1, __ATOMIC_RELAXED);
    }
    ~QStringInlineCopy() {
        int *_q_value = &reinterpret_cast<QStringData *>(d)->ref;
        if (__atomic_sub_fetch(_q_value, 1, __ATOMIC_RELAXED) == 0) { ::operator delete(d); }
    }
};

__attribute__((optimize("no-inline-small-functions"))) void Keyboard::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Keyboard *_t = static_cast<Keyboard *>(_o);
        switch (_id) {
        case 0: {
            QStringInlineCopy _t1 = QStringInlineCopy(*reinterpret_cast< QString(*)>(_a[1]));
            void *_a2[] = { 0, const_cast<void *>(reinterpret_cast<const void *>(&_t1)) };
            QMetaObject::activate(_t, &staticMetaObject, 0, _a2);
        } break;
        case 1: QMetaObject::activate(_t, &staticMetaObject, 1, 0); break;
        case 2: _t->on_digital_pressed(); break;
        case 3: _t->on_letter_pressed(); break;
        case 4: _t->on_sign_pressed(); break;
        case 5: _t->on_toolButton_cap_pressed(); break;
        case 6: _t->on_toolButton_del_pressed(); break;
        case 7: _t->slot_click_btn_file(); break;
        case 8: _t->on_pushButton_Enter_clicked(); break;
        case 9: _t->on_toolButton_space_pressed(); break;
        case 10: _t->on_hidePasswd_clicked(); break;
        case 11: _t->on_hidePasswd_pressed(); break;
        case 12: _t->on_hidePasswd_released(); break;
        case 13: _t->on_back_clicked(); break;
        case 14: _t->on_toolButton_1_clicked(); break;
        case 15: _t->on_toolButton_2_clicked(); break;
        case 16: _t->on_toolButton_3_clicked(); break;
        case 17: _t->on_toolButton_4_clicked(); break;
        case 18: _t->on_toolButton_5_clicked(); break;
        case 19: _t->on_toolButton_6_clicked(); break;
        case 20: _t->on_toolButton_7_clicked(); break;
        case 21: _t->on_toolButton_8_clicked(); break;
        case 22: _t->on_toolButton_9_clicked(); break;
        case 23: _t->on_toolButton_0_clicked(); break;
        case 24: _t->on_backNumber_clicked(); break;
        case 25: _t->on_spaceNumber_clicked(); break;
        case 26: _t->on_pointNumber_clicked(); break;
        case 27: _t->on_toolButton_del_number_clicked(); break;
        case 28: _t->on_singNumber_clicked(); break;
        case 29: _t->on_special_letter_clicked(); break;
        case 30: _t->on_specialSpace_clicked(); break;
        case 31: _t->on_special_digital_clicked(); break;
        case 32: _t->on_backSpecial_clicked(); break;
        case 33: _t->on_specialDel_clicked(); break;
        case 34: _t->on_specialUp_clicked(); break;
        case 35: _t->on_specialDown_clicked(); break;
        case 36: _t->slot_special_clicked(); break;
        case 37: _t->on_point_clicked(); break;
        case 38: _t->on_back2_clicked(); break;
        default: ;
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x0026a420
// SYMBOL: _ZN8Keyboard8sendDataE7QString
void Keyboard::sendData(QString _t1)
{
    void *_a[] = { 0, &_t1 };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026a440
// SYMBOL: _ZN8Keyboard10backDialogEv
void Keyboard::backDialog()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026a47c
// SYMBOL: _ZN8Keyboard11qt_metacallEN11QMetaObject4CallEiPPv
int Keyboard::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 39)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 39;
    }
    return _id;
}
