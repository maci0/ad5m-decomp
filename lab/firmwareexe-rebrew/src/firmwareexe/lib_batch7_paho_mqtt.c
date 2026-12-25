// TU boundary (consolidation review): single library TU (Paho MQTT
// C 1.3.13 helpers, one C flag set). Verified in firmwareExe
// .symtab: helpers span disjoint clusters (MQTTAsync_setTrace*
// 0x382018/0x38201c, getVersionInfo 0x382020, strerror 0x382074,
// freeMessage 0x3821a4 .. sleep 0x382900; Tree*/List* 0x3910e4..
// 0x3975cc) -- collected here only because they share one verified
// flag set, not VA contiguity. First block (13 bound library
// rows) is VA-ascending (0x37fe10..0x3975cc); second block (8
// further rows below at 0x382020..0x3829cc, RELOC-verified, bound
// LIBRARY via `rebrew library bind-source` (non-dry-run,
// 2026-12-15) with native _MQTTAsync_* symbols (kind=LIBRARY,
// file=this TU; name/note stay unset as bind-source writes
// neither -- never hand-edit toml or retag as first-party) is
// VA-ascending within itself but kept after the first block:
// its bodies depend on the s_asyncGlobals/StackTrace model
// declared between the blocks, and MQTTAsync_strerror carries
// TU-wide `#pragma GCC optimize ("-fno-shrink-wrap")`, so
// interleaving the blocks would move that pragma ahead of the
// first block and regress its 13 rows (verified: VA-sorting
// the whole tail shrinks MQTTProperties_len 20B RELOC -> 14B
// NEAR_MATCHING; block order re-verified RELOC 20/20B). Stock
// -O2 (rebrew-functions.toml verification cflags for the 13 bound
// library rows; 8 further rows below are RELOC-verified and bound
// 2026-12-15), with per-function
// -O2 -fno-merge-constants -ffunction-sections at freeMessage
// (0x3821a4) and sleep (0x382900) only -- see notes at those VAs.
// (Upstream match-lib dry-run with -O3 -DNDEBUG -fPIC also matches
// 156 symbols, but the bound rows here verify at -O2; do not
// retune this TU to -O3/-fPIC. Lane-16 audit 2026-12-15:
// upstream -O2 dry-run matches 73 (41 EXACT + 32 RELOC, 3408B,
// 28 compiled / 13 failed); of block 2 only sleep/lock/unlock
// re-match upstream there. Toolchain: libstdc++.a 5 recorded
// rows/170B (0 new), libgcc.a 0, libc_nonshared.a 5 rows/96B
// with no toml row yet (__libc_csu_init @0x3975d0 64B RELOC,
// __libc_csu_fini @0x397610 2B EXACT, __stat/stat @0x397614
// 10B RELOC, __fstat @0x397620 10B RELOC, stat64 @0x39762c
// 10B RELOC; note 'eglibc 2.19') -- toml owner to --apply.
// Bodies are upstream-verbatim
// (MQTTAsync.c getVersionInfo/strerror/freeMessage/free/malloc,
// MQTTAsyncUtils.c sleep, Tree.c/LinkedList.c/Base64.c/
// MQTTProperties.c/MQTTProtocolClient.c helpers) except for the
// s_asyncGlobals span model and StackTrace line constants pinned
// to stock __LINE__ (MQTTAsync.c:1821../MQTTAsyncUtils.c:105..).
// Already consolidated; do not merge with C++ batch TUs or mask.c.

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <sys/time.h>
#include <semaphore.h>
#include <unistd.h>
#include <stdio.h>

typedef struct ListElementStruct {
    struct ListElementStruct *prev;
    struct ListElementStruct *next;
    void *content;
} ListElement;

typedef struct {
    ListElement *first;
    ListElement *last;
    ListElement *current;
    int count;
    size_t size;
} List;

typedef struct NodeStruct {
    struct NodeStruct *parent;
    struct NodeStruct *child[2];
    void *content;
    size_t size;
    unsigned int red : 1;
} Node;

typedef struct {
    Node *root;
    int (*compare)(void *, void *, int);
} TreeIndex;

typedef struct {
    TreeIndex index[2];
    int indexes;
    int count;
    size_t size;
    unsigned int heap_tracking : 1;
    unsigned int allow_duplicate_keys : 1;
} Tree;

typedef struct {
    int count;
    int max_count;
    int length;
    void *array;
} MQTTProperties;

/* Only +0x94 is evidenced: MQTTProtocol_closeSession (0x3869fc)
 * `ldr.w r0,[r0,#148]` then nextOrClose(r0,-3,__func__ text)
 * (@0x386a0c). Param type upstream is Clients* (Paho
 * MQTTProtocolClient.h:48; field at +0x94 is Clients.context,
 * Clients.h) but stock tail-calls nextOrClose, not upstream
 * MQTTClient_disconnect_internal((MQTTClient)c->context,0)
 * (MQTTClient.c:1982) -- stock TU variant differs; the
 * 0x98 session view here is stock-only. +0x00..0x93 uninspected. */
typedef struct {
    uint8_t opaque0[0x94]; /* +0x00..0x93, not traversed in this TU */
    void *c;               /* +0x94 Clients.context (closeSession) */
} MQTTClientSession;
#if __SIZEOF_POINTER__ == 4 /* ARM32 stock layout; 64-bit host syntax checks differ */
typedef char MQTTClientSession_size_must_be_0x98[sizeof(MQTTClientSession) == 0x98 ? 1 : -1];
#endif

extern void Log_setTraceLevel(int level);
extern void Log_setTraceCallback(void *callback);
extern int MQTTPacket_VBIlen(int rem_len);
extern struct timeval MQTTTime_start_clock(void);
extern void nextOrClose(void *c, int rc, char *message);
/* Extern types verified vs firmwareExe .symtab (GLOBAL HIDDEN FUNC sec13
 * except nextOrClose LOCAL DEFAULT): Log_setTraceLevel 0x38f748 28B,
 * Log_setTraceCallback 0x38f73c 12B (def in lib_batch8_paho_mqtt.c,
 * void(void*)), MQTTPacket_VBIlen 0x38c768 30B, MQTTTime_start_clock
 * 0x386c1c 46B (struct timeval by value), nextOrClose 0x3841ec 1048B.
 * VAs above are even (function start); .symtab stores Thumb VA+1. */

// ADDRESS: FIRMWAREEXE 0x0037fe10
// SYMBOL: MQTTAsync_init_rand
void MQTTAsync_init_rand(void)
{
    struct timeval now = MQTTTime_start_clock();
    srand((unsigned int)now.tv_usec);
}

// ADDRESS: FIRMWAREEXE 0x00382018
// SYMBOL: MQTTAsync_setTraceLevel
void MQTTAsync_setTraceLevel(int level)
{
    Log_setTraceLevel(level);
}

// ADDRESS: FIRMWAREEXE 0x0038201c
// SYMBOL: MQTTAsync_setTraceCallback
void MQTTAsync_setTraceCallback(void *callback)
{
    Log_setTraceCallback(callback);
}

// ADDRESS: FIRMWAREEXE 0x003869fc
// SYMBOL: MQTTProtocol_closeSession
void MQTTProtocol_closeSession(MQTTClientSession *client, int sendwill)
{
    (void)sendwill;
    nextOrClose(client->c, -3, "MQTTProtocol_closeSession");
}

// ADDRESS: FIRMWAREEXE 0x003910e4
// SYMBOL: Thread_check_sem
int Thread_check_sem(sem_t *sem)
{
    return sem_trywait(sem) == 0;
}

// ADDRESS: FIRMWAREEXE 0x0039311c
// SYMBOL: ListZero
void ListZero(List *newl)
{
    memset(newl, '\0', sizeof(List));
}

// ADDRESS: FIRMWAREEXE 0x003937a4
// SYMBOL: MQTTProperties_len
int MQTTProperties_len(MQTTProperties *props)
{
    int rc = 0;

    if (props == NULL)
        rc = 1;
    else
        rc = props->length + MQTTPacket_VBIlen(props->length);
    return rc;
}

// ADDRESS: FIRMWAREEXE 0x00394654
// SYMBOL: Base64_encodeLength
size_t Base64_encodeLength(const unsigned char *in, size_t in_len)
{
    size_t out_len;
    (void)in;
    out_len = ((4 * in_len / 3) + 3) & ~3;
    return out_len;
}

// ADDRESS: FIRMWAREEXE 0x003969fc
// SYMBOL: TreeAddIndex
void TreeAddIndex(Tree *aTree, int (*compare)(void *, void *, int))
{
    aTree->index[aTree->indexes].compare = compare;
    aTree->indexes++;
}

// ADDRESS: FIRMWAREEXE 0x00396eb0
// SYMBOL: TreeMinimum
Node *TreeMinimum(Node *curnode)
{
    if (curnode)
        while (curnode->child[0])
            curnode = curnode->child[0];
    return curnode;
}

// ADDRESS: FIRMWAREEXE 0x003975a0
// SYMBOL: TreeIntCompare
int TreeIntCompare(void *a, void *b, int value)
{
    int i = *((int *)a);
    int j = *((int *)b);
    (void)value;
    return (i > j) ? -1 : (i == j) ? 0 : 1;
}

// ADDRESS: FIRMWAREEXE 0x003975b8
// SYMBOL: TreePtrCompare
int TreePtrCompare(void *a, void *b, int value)
{
    (void)value;
    return (a > b) ? -1 : (a == b) ? 0 : 1;
}

// ADDRESS: FIRMWAREEXE 0x003975cc
// SYMBOL: TreeStringCompare
int TreeStringCompare(void *a, void *b, int value)
{
    (void)value;
    return strcmp((char *)a, (char *)b);
}

extern void StackTrace_entry(const char *name, int line, int level);
/* arg is void* (upstream StackTrace.h): StackTrace_exit @0x395ef4 only
 * tests r2 for NULL (cbz r7 @0x395f94) and forwards it as a vararg
 * value to Log_stackTrace (str r7,[sp,#8] @0x395fa4); it never
 * dereferences it as int*. int* here forced a cast at the one
 * non-NULL call (MQTTAsync_malloc passes &rc) -- void* takes both
 * stock call shapes (NULL, &rc) with no cast and identical codegen. */
extern void StackTrace_exit(const char *name, int line, void *arg, int level);
extern void *mymalloc(const char *file, int line, size_t size);
extern void myfree(const char *file, int line, void *ptr);
extern void MQTTProperties_free(MQTTProperties *props);
/* Above verified vs .symtab (GLOBAL HIDDEN FUNC sec13): StackTrace_entry
 * 0x395de4 272B, StackTrace_exit 0x395ef4 276B, mymalloc 0x396278 328B,
 * myfree 0x3963c0 304B, MQTTProperties_free 0x393cc0 236B.
 * MQTTAsync_freeMessage disasm: MQTTProperties_free(msg+32),
 * myfree(file,1823,*(msg+12)), myfree(file,1824,msg). */

struct MQTTAsyncVersionInfo {
    char *name;
    char *value;
};

/* Stock .bss sec26 has two distinct OBJECTs, not one struct mirroring
 * their span: global_initialized @0x6a7538 (4B GLOBAL HIDDEN OBJECT)
 * and libinfo.11027 @0x6a753c (72B LOCAL OBJECT, ends 0x6a7584).
 * getVersionInfo bases its stores on 0x6a7538: entries at +4/+12/+20
 * (libinfo+0/+8/+16), terminator +28/+32 (libinfo+24/+28), returns
 * base+4. libinfo's trailing 40B (+32..+72) is never touched here.
 * errorBuf is a separate OBJECT buf.11032 @0x6a75a0 (30B LOCAL sec26):
 * strerror reaches it as base+104/+133 only via the 0x6a7538 base
 * register, i.e. 0x6a75a0 and 0x6a75a0+29. s_asyncGlobals keeps those
 * two stock offsets in one TU-local struct purely so the emitted
 * code matches; it is not a stock object (no single 134B symbol). */
static struct {
    uint32_t global_initialized; /* models global_initialized @0x6a7538 */
    struct MQTTAsyncVersionInfo entries[3];
    struct MQTTAsyncVersionInfo terminator;
    uint8_t opaque_trailing_libinfo[0x68 - 0x24]; /* libinfo +0x20..0x47, untouched here */
    char errorBuf[30]; /* models buf.11032 at stock base+0x68 */
} s_asyncGlobals;
/* 134B of modelled stock span, tail-padded to 136 by 4B alignment. */
#if __SIZEOF_POINTER__ == 4 /* ARM32 stock layout; 64-bit host syntax checks differ */
typedef char s_asyncGlobals_size_must_be_0x88[sizeof(s_asyncGlobals) == 0x88 ? 1 : -1];
#endif

/* Log @0x38f7ec (symtab 0x38f7ed+Thumb) 188B GLOBAL HIDDEN FUNC sec13. */
extern void Log(int level, int trace, const char *format, ...);

// ADDRESS: FIRMWAREEXE 0x00382020
// SYMBOL: MQTTAsync_getVersionInfo
struct MQTTAsyncVersionInfo *MQTTAsync_getVersionInfo(void)
{
    s_asyncGlobals.entries[0].name = "Product name";
    s_asyncGlobals.entries[0].value = "Eclipse Paho Asynchronous MQTT C Client Library";
    s_asyncGlobals.entries[1].name = "Version";
    s_asyncGlobals.entries[1].value = "1.3.13";
    s_asyncGlobals.entries[2].name = "Build level";
    s_asyncGlobals.entries[2].value = "2026-04-21T08:23:12Z";
    s_asyncGlobals.terminator.name = NULL;
    s_asyncGlobals.terminator.value = NULL;
    return &s_asyncGlobals.entries[0];
}

// Target (0x00382074, 302B): push {r3,r4,r5,lr} at +4, every TBB case
// ends pop {r3,r4,r5,pc}, default reuses r5 zero for both the strb
// and the Log arg. Plain -O2 shrink-wraps to push {r4,lr} in the
// default branch only. #pragma GCC optimize (not the attribute)
// -fno-shrink-wrap plus truncating errorBuf before Log reproduces
// the target frame and scheduling.
#pragma GCC optimize ("-fno-shrink-wrap")
// ADDRESS: FIRMWAREEXE 0x00382074
// SYMBOL: MQTTAsync_strerror
char *MQTTAsync_strerror(int code)
{
    switch (code) {
    case 0:
        return "Success";
    case -19:
        return "maxBufferedMessages in the connect options must be >= 0";
    case -1:
        return "Failure";
    case -2:
        return "Persistence error";
    case -3:
        return "Disconnected";
    case -4:
        return "Maximum in-flight messages amount reached";
    case -5:
        return "Invalid UTF8 string";
    case -6:
        return "Invalid (NULL) parameter";
    case -7:
        return "Topic containing NULL characters has been truncated";
    case -8:
        return "Bad structure";
    case -9:
        return "Invalid QoS value";
    case -10:
        return "Too many pending commands";
    case -11:
        return "Operation discarded before completion";
    case -12:
        return "No more messages can be buffered";
    case -13:
        return "SSL is not supported";
    case -14:
        return "Invalid protocol scheme";
    case -15:
        return "Options for wrong MQTT version";
    case -16:
        return "Client created for another version of MQTT";
    case -17:
        return "Zero length will topic on connect";
    case -18:
        return "Connect or disconnect command ignored";
    default: {
        int n = snprintf(s_asyncGlobals.errorBuf, 30, "Unknown error code %d", code);
        if ((unsigned int)n > 29) {
            s_asyncGlobals.errorBuf[29] = '\0';
            Log(5, 0, "Error writing %d chars with snprintf", n);
        }
        return s_asyncGlobals.errorBuf;
    }
    }
}

// Target (0x003821a4, 84B): entry-name pool in r6 (ldr [pc]), path
// in r5 via movw/movt, pop.w epilogue. Plain -O2 gives 86B (both
// strings via movw/movt). This VA resolves with per-function cflags
// -fno-merge-constants -ffunction-sections persisted by rebrew test
// (same mechanism as MQTTAsync_sleep below): unmerged constants
// split materialization -- __func__ pooled, path movw/movt --
// 84B RELOC. TU-wide -fno-merge-constants regresses
// MQTTAsync_getVersionInfo (82B -> 64B), so it stays per-function.
// ADDRESS: FIRMWAREEXE 0x003821a4
// SYMBOL: MQTTAsync_freeMessage
void MQTTAsync_freeMessage(void *msg)
{
    void **slot = (void **)msg;
    StackTrace_entry(__func__, 1821, 3);
    MQTTProperties_free((MQTTProperties *)((char *)*slot + 32));
    myfree("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsync.c", 1823, *(void **)((char *)*slot + 12));
    myfree("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsync.c", 1824, *slot);
    *slot = NULL;
    StackTrace_exit(__func__, 1826, 0, 3);
}

// ADDRESS: FIRMWAREEXE 0x003821f8
// SYMBOL: MQTTAsync_free
void MQTTAsync_free(void *ptr)
{
    StackTrace_entry(__func__, 1832, 3);
    myfree("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsync.c", 1833, ptr);
    StackTrace_exit(__func__, 1834, 0, 3);
}

// ADDRESS: FIRMWAREEXE 0x00382234
// SYMBOL: MQTTAsync_malloc
void *MQTTAsync_malloc(size_t size)
{
    void *result;
    int rc = 0;
    StackTrace_entry(__func__, 1843, 3);
    result = mymalloc("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsync.c", 1844, size);
    rc = result != NULL;
    StackTrace_exit(__func__, 1846, &rc, 3);
    return result;
}

// ADDRESS: FIRMWAREEXE 0x00382900
// SYMBOL: MQTTAsync_sleep
void MQTTAsync_sleep(int seconds)
{
    StackTrace_entry(__func__, 105, 3);
    usleep((useconds_t)seconds * 1000);
    StackTrace_exit(__func__, 111, 0, 3);
}

/* Paho_thread_lock/unlock_mutex @0x390fb4/0x390fb8 4B GLOBAL HIDDEN
 * FUNC sec13 (symtab stores Thumb VA+1). */
extern int Paho_thread_lock_mutex(void *mutex);
extern int Paho_thread_unlock_mutex(void *mutex);

// MQTTAsync_lock_mutex/unlock_mutex (0x003829a8/0x003829cc, 36B each
// in binary): bodies verified RELOC 36/36B via `rebrew test --va
// <VA> --size 36` (8 further paho rows at 0x382020..0x3829cc are
// likewise RELOC-verified; `library bind-source` with native
// _MQTTAsync_* symbols bound for all 8 (2026-12-15)).
// ADDRESS: FIRMWAREEXE 0x003829a8
// SYMBOL: MQTTAsync_lock_mutex
void MQTTAsync_lock_mutex(void *mutex)
{
    int rc = Paho_thread_lock_mutex(mutex);
    if (rc != 0)
        Log(5, 0, "Error %s locking mutex", strerror(rc));
}

// ADDRESS: FIRMWAREEXE 0x003829cc
// SYMBOL: MQTTAsync_unlock_mutex
void MQTTAsync_unlock_mutex(void *mutex)
{
    int rc = Paho_thread_unlock_mutex(mutex);
    if (rc != 0)
        Log(5, 0, "Error %s unlocking mutex", strerror(rc));
}

/* Binary symbol-name aliases for the 8 bound LIBRARY rows above
 * (rebrew binder native symbols `_MQTTAsync_*`; stock toml name
 * stays plain `MQTTAsync_*`, see SYMBOL lines). Primary
 * definitions keep plain names so __func__ strings stay stock;
 * aliases emit no code, so bound rows bytes are unchanged. */
void _MQTTAsync_getVersionInfo(void) __attribute__((alias("MQTTAsync_getVersionInfo")));
char *_MQTTAsync_strerror(int code) __attribute__((alias("MQTTAsync_strerror")));
void _MQTTAsync_freeMessage(void *msg) __attribute__((alias("MQTTAsync_freeMessage")));
void _MQTTAsync_free(void *ptr) __attribute__((alias("MQTTAsync_free")));
void *_MQTTAsync_malloc(size_t size) __attribute__((alias("MQTTAsync_malloc")));
void _MQTTAsync_sleep(int seconds) __attribute__((alias("MQTTAsync_sleep")));
void _MQTTAsync_lock_mutex(void *mutex) __attribute__((alias("MQTTAsync_lock_mutex")));
void _MQTTAsync_unlock_mutex(void *mutex) __attribute__((alias("MQTTAsync_unlock_mutex")));
