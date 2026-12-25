// TU: ff_batch10_serial_free.cpp — VA-ordered free-function remainder
// cluster (all -O2 except the trailing zip-crypto trio, which carry
// optimize("O0") attributes; do not merge -O0 ffsdk TUs here):
//   AnalysisGcodeOffset @0xa22bc, PowerSavingModeFile @0x12b34c,
//   base64Decode @0x1b0778 + ProgressCallback @0x1b09d0 (base64Encode
//   twin lives in ff_batch10_serial_free2.cpp), IsIntersect @0x243ed0
//   (geometry TU with IsPointOnLine / Point_In_Polygon_2D),
//   onWriteData @0x25d530 (static curl callback, OssLogUploader.cpp
//   STT_FILE, followed by onReadFileData), zip-crypto
//   decrypt_byte/update_keys/init_keys @0x27c18c..0x27c254 (LOCAL
//   bodies of the ZipImpl.cpp STT_FILE TU: .symtab FILE ZipImpl.cpp
//   owns exactly this trio at 0x27c18d/0x27c1c1/0x27c255, ahead of the
//   ZipImpl ctor cluster @0x27c2b0; C twins in unzip.c/zip.c). No two
//   bodies share an original class TU, so this file stays a
//   free-function remainder; class bodies belong to their canonical
//   TUs (serial_object.cpp, main_window.cpp — see
//   ff_batch11_serial_app.cpp).
// Consolidation review: VA contiguity + STT_FILE ownership verified
// against firmwareExe .symtab — AnalysisGcodeOffset isolated
// (neighbours getEtcMacAddress @0xa21ec / strToUtf_8 @0xa2360, other
// TUs), PowerSavingModeFile factory adjacent only to its own
// CPowerSavingModeFile ctor/getter, base64Decode + ProgressCallback
// separated by AppClient .part rows (not one TU), IsIntersect inside
// geometry TU (IsPointOnLine @0x243dd4 + Point_In_Polygon_2D
// @0x24403c, owned elsewhere), onWriteData first LOCAL of
// OssLogUploader.cpp (onReadFileData @0x25d551 follows), zip-crypto
// trio is the head of ZipImpl.cpp (FILE range 12978-12988) but
// -O0-opt-attr local twins of the C minizip LIBRARY bodies, not the
// -O2 ZipImpl ctor TU. Cross-file moves need a rebrew source rehome,
// which in this build refuses C++ method/definition names
// (verified dry-run 2026-12-14, see ff_batch7_ui2.cpp QrencodeApp
// note), so bindings stay split. No class-owned merge is safe here;
// file kept as the single -O2 free-function remainder TU.
// Section numbers below were scrambled (5,2,8,6,7,1,4); renumbered to
// VA order 1..7 (comment-only, no codegen change).
// Re-probed 2026-12-14: STT_FILE map confirms 7 distinct original
// TUs (common/powerSavingModeFile/Base64/appClient/drawWidget/
// OssLogUploader/ZipImpl) for the 9 anchors; no two share a class
// TU, so no merge target exists without toml rehome.
// LIBRARY re-audit 2026-12-15: zip-crypto trio rows verified
// (decrypt_byte 0x0027c18c + update_keys 0x0027c1c0 +
// init_keys 0x0027c254, kindless RELOC test verdicts, no
// LIBRARY/FUNCTION tag -- -O0-opt-attr LOCAL twins, toml-lane
// metadata write only; C twins already LIBRARY in unzip.c/zip.c).
// Upstream dry-runs hit only bound rows (zlib 7/60B, qrencode
// 32/3350B, librtmp 56/6798B, paho-C 73/3408B).
#define __NO_CTYPE 1
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <signal.h>
#include <unistd.h>
#include <iostream>
#include <string>
#include <vector>


// ============================================================
// 1. AnalysisGcodeOffset (0x000a22bc, 164B)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x000a22bc
// SYMBOL: _Z19AnalysisGcodeOffsetPKcS0_S0_Pc
char *AnalysisGcodeOffset(const char *src, const char *startTag, const char *endTag, char *out)
{
    if (!src || !startTag || !out) {
        printf("Error parameter: NULL");
        return 0;
    }
    const char *p = strstr(src, startTag);
    if (!p) {
        return 0;
    }
    size_t lenSrc = strlen(src);
    size_t lenStart = strlen(startTag);
    size_t lenEnd = strlen(endTag);
    if (lenSrc < lenStart + lenEnd) {
        printf("Error paramenter: too long.");
        return 0;
    }
    if (!strstr(p, endTag)) {
        return strcpy(out, p + lenStart);
    }
    const char *q = p + lenStart;
    const char *e = strstr(q, endTag);
    return strncpy(out, q, strlen(q) - strlen(e));
}

// ============================================================
// 2. PowerSavingModeFile (0x0012b34c, 92B)
// ============================================================

struct PrintContinueConfig;

// Qt 4.8.6 types: real headers when built with the Qt include path
// (same __has_include pattern as ff_batch9_moc02.cpp/moc04.cpp);
// stub fallback below preserves EXACT/RELOC matches under this TU's
// recorded no-Qt cflags (adding <QtCore/QFile> unconditionally
// breaks compile -- verified in header history).
// Sizes/order only: QFile 8B (vptr+d_ptr, qfile.h: QIODevice head),
// QMutex 4B (single QMutexPrivate* d, qmutex.h). Ctor/dtor symbols
// stay undefined (PLT) exactly as stock; no inline bodies here.
#if defined(__has_include) && __has_include(<QtCore/QFile>) && __has_include(<QtCore/QMutex>)
#include <QtCore/QFile>
#include <QtCore/QMutex>
#else
// Qt 4.8.6 qfile.h:65 QFile : QIODevice; qiodevice.h:66-69
// QIODevice : QObject. Intermediate spelled here (was a flat
// QFile) so the stub mirrors the real Qt 4.8.6 library hierarchy;
// same 8B head (vptr + d_ptr), codegen unchanged.
class QIODevice {
public:
    virtual ~QIODevice();
    void *d_ptr;
};
class QFile : public QIODevice {
public:
    // Virtual dtor inherited via QIODevice gives the vptr word
    // real QFile/QIODevice/QObject has: without it
    // sizeof(QFile)==4 and the stock 12B static instance
    // (_ZZ19PowerSavingModeFilevE19PowerSavingModeFile @0x6a20d8)
    // rebuilds as 8B. Dtor stays undefined (PLT) as stock.
    QFile();
};
class QMutex {
public:
    // Qt 4.8.6 qmutex.h:66 enum RecursionMode { NonRecursive,
    // Recursive }; :68 explicit QMutex(RecursionMode = NonRecursive).
    // Spelled here (was QMutex()) to mirror the library ctor the
    // stock PLT resolves to (_ZN6QMutexC1ENS_13RecursionModeE);
    // default arg keeps the stub's call sites unchanged, 4B head.
    enum RecursionMode { NonRecursive, Recursive };
    void *d;
    QMutex(RecursionMode mode = NonRecursive);
    ~QMutex();
};
#endif

class CPowerSavingModeFile {
public:
    // Stock instance is 12B (_ZZ19PowerSavingModeFilevE19PowerSavingModeFile
    // @0x6a20d8, size 12 in .symtab). Ctor @0x12af9c PLT-resolves to
    // QFileC1(this+0) (@0x2e9b4 -> GOT 0x69ecd0 _ZN5QFileC1Ev) then
    // QMutexC1(this+8) (@0x2e774 -> GOT 0x69ec10
    // _ZN6QMutexC1ENS_13RecursionModeE, r1=0): 8B QFile (QObject head)
    // + 4B QMutex (QBasicMutex/QMutexPrivate* word) = 12B, matching
    // .symtab size exactly. get/set bodies lock this+8 (ldrex/strex,
    // dmb sy = QMutex unlock/lock inlined), NOT a QString detach:
    // [this+8] is the mutex's private word, its +4 flag byte is the
    // recursive-mutex bit, and the factory @0x12b3d6 `str r7,[r8,#8]`
    // with r7=0x6a1598 is QString::shared_null (COPY reloc
    // @0x6a1598, _ZN7QString11shared_nullE) passed to the QMutex
    // ctor's null check path, not a
    // path member. Real Qt 4.8.6 types (QFile/QMutex) keep sizeof 12
    // and the static-instance guard codegen identical (RELOC kept).
    QFile m_file;   // +0x00 (8B: vptr + d_ptr)
    QMutex m_mutex; // +0x08 (4B: d_ptr)
    CPowerSavingModeFile();
    ~CPowerSavingModeFile();
    // Evidenced in ff_batch11_serial_app.cpp (SerialObject::loadPowerCfgFile):
    // PowerSavingModeFile().getPowerSavingMode(m_powerCfg).
    void getPowerSavingMode(PrintContinueConfig &cfg);
};

// Stock .bss: guard @0x6a20d4 (4B), instance @0x6a20d8 (12B,
// _ZZ19PowerSavingModeFilevE19PowerSavingModeFile); the preceding word
// @0x6a20d0 is this TU's _ZL9ICON_PATH, the anchor in the code. The pad
// reproduces the guard/instance adjacency the factory codegen needs
// (removing it shrinks _Z19PowerSavingModeFilev 92B->88B); it is not a
// stock named global (no g_bss_pad_before_psm in .symtab).
static int psm_bss_pad_before_guard;
static void __attribute__((used)) touch_bss_pad()
{
    psm_bss_pad_before_guard = 1;
}

// ADDRESS: FIRMWAREEXE 0x0012b34c
// SYMBOL: _Z19PowerSavingModeFilev
CPowerSavingModeFile &PowerSavingModeFile()
{
    // Stock guard/instance names embed the return-reference
    // spelling: _ZGVZ19PowerSavingModeFilevE19PowerSavingModeFile
    // @0x6a20d4 (4B) / _ZZ19PowerSavingModeFilevE19PowerSavingModeFile
    // @0x6a20d8 (12B, sec26). Plain `static CPowerSavingModeFile
    // instance` mangles _ZZ...E8instance (ours emitted that);
    // __asm__ label pins the stock LOCAL names (both LOCAL, so
    // no cross-TU clash either way; size/layout already matched).
    static CPowerSavingModeFile PowerSavingModeFile __asm__("_ZZ19PowerSavingModeFilevE19PowerSavingModeFile");
    return PowerSavingModeFile;
}

// ============================================================
// 3. base64Decode (0x001b0778, 480B)
// ============================================================

// firmwareExe .symtab: _ZL13g_Base64Chars @0x6a230c, OBJECT LOCAL, sec26
// (.bss), size 4 (std::string ptr) -- file-local `static std::string
// g_Base64Chars`, NOT global `base64_chars` (_Z13base64_chars absent).
// base64Decode loads 0x6a230c (movw 0x230c/movt 0x6a) and calls
// string::find (PLT 0x31874) on it; same TU-local pattern as
// ff_batch10_serial_free2.cpp's `extern` hack for Sylar::base64Encode.
// Mangling must bind _ZL13g_Base64Chars (LOCAL): plain
// `extern const std::string g_Base64Chars` mangles _Z13g_Base64Chars
// (GLOBAL, absent from .symtab). __asm__ label pins the LOCAL
// symbol. const reconciles this TU with ff_batch10_serial_free2.cpp
// (same _ZL13g_Base64Chars, const there) and selects const
// find(char) (_ZNKSs4findEcj, PLT 0x31874 -> GOT 0x69fc24) matching
// stock base64Decode; non-const find resolves to the identical
// const overload (verified byte-identical relocs), so codegen is
// unchanged. Object itself is ctor-initialized in .bss (size 4).
extern const std::string g_Base64Chars __asm__("_ZL13g_Base64Chars");

static inline bool is_base64(unsigned char c)
{
    return ((isalnum)(c) || (c == '+') || (c == '/'));
}

// ADDRESS: FIRMWAREEXE 0x001b0778
// SYMBOL: _Z12base64DecodeRKSsRSs
int base64Decode(const std::string &encoded_string, std::string &ret)
{
    int in_len = encoded_string.size();
    int i = 0;
    int j = 0;
    int in_ = 0;
    unsigned char char_array_4[4], char_array_3[3];

    ret = "";
    while (in_len-- && (encoded_string[in_] != '=') && is_base64(encoded_string[in_])) {
        char_array_4[i++] = encoded_string[in_];
        in_++;
        if (i == 4) {
            for (i = 0; i < 4; i++)
                char_array_4[i] = g_Base64Chars.find(char_array_4[i]);

            char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
            char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
            char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

            for (i = 0; i < 3; i++)
                ret += char_array_3[i];
            i = 0;
        }
    }

    if (i) {
        for (j = i; j < 4; j++)
            char_array_4[j] = 0;

        for (j = 0; j < 4; j++)
            char_array_4[j] = g_Base64Chars.find(char_array_4[j]);

        char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
        char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
        char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

        for (j = 0; j < i - 1; j++)
            ret += char_array_3[j];
    }

    return 0;
}

// ============================================================
// 4. ProgressCallback (0x001b09d0, 204B)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x001b09d0
// SYMBOL: _Z16ProgressCallbackjxxPv
void ProgressCallback(size_t increment, int64_t transfered, int64_t total, void *userData)
{
    std::cout << "ProgressCallback[" << userData << "] => " << increment << " ," << transfered << "," << total << std::endl;
}

// ============================================================
// 5. IsIntersect (0x00243ed0, 364B)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x00243ed0
// SYMBOL: _Z11IsIntersectdddddddd
bool IsIntersect(double px1, double py1, double px2, double py2,
                 double px3, double py3, double px4, double py4)
{
    bool flag = false;
    double d = (px2 - px1) * (py4 - py3) - (py2 - py1) * (px4 - px3);
    if (d != 0) {
        double r = ((py1 - py3) * (px4 - px3) - (px1 - px3) * (py4 - py3)) / d;
        double s = ((py1 - py3) * (px2 - px1) - (px1 - px3) * (py2 - py1)) / d;
        if ((r >= 0) && (r <= 1) && (s >= 0) && (s <= 1)) {
            flag = true;
        }
    }
    return flag;
}

// ============================================================
// 6. onWriteData (0x0025d530, 32B)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x0025d530
// SYMBOL: _ZL11onWriteDataPvjjPSs
static __attribute__((used)) size_t onWriteData(void *buffer, size_t size, size_t nmemb, std::string *str)
{
    try {
        size_t total = size * nmemb;
        str->append(static_cast<const char *>(buffer), total);
        return total;
    } catch (...) {
        return 0;
    }
}

// ============================================================
// 7. ZipImpl zip-crypto trio (0x0027c18c/0x0027c1c0/0x0027c254)
// ============================================================
// ZipImpl.cpp STT_FILE head (FILE @12978 owns exactly these three
// LOCALs @0x27c18d/0x27c1c1/0x27c255 ahead of the ZipImpl ctor cluster
// @0x27c2b0). Byte-identical twins of the C minizip (unzip.c) LIBRARY
// bodies already attributed in rebrew-functions.toml: decrypt_byte
// 0x2a9ce0 (50B, LIBRARY EXACT), update_keys 0x2a6fd0/0x2a9d14 (146B,
// LIBRARY EXACT), init_keys 0x2a7064 (90B, LIBRARY EXACT, note
// "minizip (zlib 1.2.11)").
// All three are ZipImpl.cpp/minizip LIBRARY twins, not first-party
// FUNCTION bodies. Re-probed 2026-12-14 (rebrew 6.154.0, Linaro
// 4.9.4): `library bind-source` refuses .cpp/C++ symbols and
// `source binding rebind` to this .cpp errors "outside the
// target/shared source discovery roots", so no CLI path can bind
// these C++ twins as LIBRARY to this TU; binding to the C twins
// (unzip.c _decrypt_byte/_update_keys/_init_keys) is refused
// ("already belongs to 0x2a6fd0/0x2a9d14") and would break the
// ADDRESS anchors here. The FUNCTION mis-tag on update_keys
// 0x27c1c0 was retired via `source binding retire` (verdict kept
// in binding_history: 146B EXACT, byte-identical to LIBRARY C
// twins); decrypt_byte/init_keys rows are sourceless verdict-only
// (50B EXACT / 90B RELOC, similarity 100.0). `match-lib
// --source-dir` this TU dry-run matches all 9 incl. the trio
// (EXACT), but --apply would mis-tag the six first-party rows
// above, so bodies stay TU-local until rebrew gains C++
// bind-source. Do not hand-edit toml rows.
// Unsigned-char return in decrypt_byte matches the
// _ZL12decrypt_bytePmPKj mangling (C twin returns int) while emitting
// identical -O0 code (uxtb + mov r0).
// match-lib recheck 2026-12-14/15 (rebrew 6.154.0, --dry-run
// --source-dir this TU at project -O2): 10 matched incl. stray
// below / 9 TU-owned (4 EXACT + 5
// RELOC, 1146B) incl. one stray archive hit 0x5dbd0
// _ZNKSt5ctypeIcE8do_widenEc (LIBRARY "Qt 4.8.6", already bound,
// not part of this TU). The other 8 split exactly as above: 6
// first-party FUNCTION (AnalysisGcodeOffset/PowerSavingModeFile/
// base64Decode file-local/ProgressCallback/IsIntersect/onWriteData)
// + zip-crypto trio. NOTE base64Decode @0x1b0778 is absent from the
// match list (its g_Base64Chars asm-label extern resolves only
// under `rebrew test`, which reports it RELOC 480/480B) -- match-lib
// symbol mode skipping it is not a mis-tag. Probe only; --apply
// would mis-tag the six FUNCTION rows LIBRARY, so never apply.

// MOVED_TO_ZIP_KEYS_W17: FIRMWAREEXE 0x0027c18c
// MOVED_SYMBOL: _ZL12decrypt_bytePmPKj
static __attribute__((used, optimize("O0"))) unsigned char decrypt_byte(unsigned long *pkeys, const unsigned int *key)
{
    unsigned int v = ((*(pkeys + 2)) & 0xffff) | 2;
    return (unsigned char)((v * (v ^ 1)) >> 8);
}

// MOVED_TO_ZIP_KEYS_W17: FIRMWAREEXE 0x0027c1c0
// MOVED_SYMBOL: _ZL11update_keysPmPKji
static __attribute__((used, optimize("O0"))) int update_keys(unsigned long *pkeys, const unsigned int *pcrc_32_tab, int c)
{
    (*(pkeys + 0)) = (*(pcrc_32_tab + (((int)(*(pkeys + 0)) ^ (c)) & 0xff))) ^ ((*(pkeys + 0)) >> 8);
    (*(pkeys + 1)) += (*(pkeys + 0)) & 0xff;
    (*(pkeys + 1)) = (*(pkeys + 1)) * 134775813L + 1;
    {
        register int keyshift = (int)((*(pkeys + 1)) >> 24);
        (*(pkeys + 2)) = (*(pcrc_32_tab + (((int)(*(pkeys + 2)) ^ (keyshift)) & 0xff))) ^ ((*(pkeys + 2)) >> 8);
    }
    return c;
}

// init_keys (0x0027c254, 90B): body compiles RELOC (90/90B, 1 reloc,
// similarity 100.0) under this TU's -O0-attr + -O2 flags; toml carries
// only a sourceless RELOC verdict row (no kind/file/symbol) — see
// trio note above; do not invent a toml row here.
// MOVED_TO_ZIP_KEYS_W17: FIRMWAREEXE 0x0027c254
// MOVED_SYMBOL: _ZL9init_keysPKcPmPKj
static __attribute__((used, optimize("O0"))) void init_keys(const char *password, unsigned long *keys, const unsigned int *pcrc_32_tab)
{
    keys[0] = 0x12345678UL;
    keys[1] = 0x23456789UL;
    keys[2] = 0x34567890UL;
    while (*password) {
        update_keys(keys, pcrc_32_tab, (unsigned char)*password);
        password++;
    }
}
