#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

/* paho-mqtt-c 1.3.13 (LIBRARY, -O2): helpers scattered
 * 0x00382284-0x00396f3c across MQTTClient/MQTTPacket/Socket/List/
 * TreeIndex TUs (compare callbacks, packet encode/decode, list/tree
 * walks). Kept in one library-owned TU; do not merge with -O0/-fPIC
 * fragments in lib_batch7_paho_mqtt.c / lib_batch8_paho_mqtt.c
 * (different recorded cflags) or first-party -O2 Qt TUs.
 * Two rows (MQTTTime_difftime, MQTTPacket_VBIdecode) carry recorded
 * -O2 -fPIC cflags vs plain -O2 for the other rows in
 * rebrew-functions.toml; do not "unify" flags without a rebind.
 * Rows below the original 28 (clientID/SocketCompare, writeUTF/
 * writeData/writeMQTTLenString, MQTTTime_start_clock/now/elapsed,
 * TreeRotate/TreeAdd/TreeFindIndex1/FindIndex/FindContentIndex,
 * Base64_decodeLength, TreeSuccessor: 15 rows, 786B, 7 EXACT +
 * 8 RELOC at plain -O2) were sourceless LIBRARY in the toml (match-lib
 * -O3 record, no file binding) but match-lib --dry-run at plain -O2
 * against third_party/paho.mqtt.c/src reproduces them (sizes from stock
 * .symtab); binding here gives them source without changing their
 * recorded verdict cflags. TreeSuccessor is the upstream Tree.c body
 * (no null guard) with its TreeMinimum walk inlined via a static
 * helper: an extern TreeMinimum call tail-calls (b.w, 48B object)
 * vs stock 52B inline loop.
 * Socket_addPendingWrite/Socket_clearPendingWrite are empty in the
 * binary: upstream Socket.c guards their FD_SET/FD_CLR bodies with
 * #if defined(USE_SELECT) (Socket.h pending_wset), and this build
 * uses poll (PAHO_USE_SELECT=OFF upstream default), so USE_SELECT is
 * undefined here. Socket_error is not in this TU: it is sourceless
 * LIBRARY RELOC from upstream Socket.o (-O3 -DNDEBUG -fPIC
 * -DOPENSSL -D_GNU_SOURCE -DPAHO_MQTT_STATIC -fvisibility=hidden,
 * match-lib; recorded cflags on 193 of 218 sourceless paho C rows,
 * other 25 carry plain -O3 -DNDEBUG -fPIC).
 * Native symbol is clientSockCompare (stock .symtab type t @0x382284,
 * no leading underscore); stored name/symbol stay clientSockCompare.
 * Remaining unmatched paho C (reproduced 2026-12-15, pinned 1.3.13,
 * `rebrew match-lib --dry-run --json` at plain -O2: 73 matched,
 * 41 EXACT + 32 RELOC, 3,408 B, 28 TUs compiled / 13 failed):
 * upstream MQTTAsync.c/MQTTProtocolClient.c/Socket.c/WebSocket.c
 * large bodies (e.g. MQTTAsync_create @0x3802a4,
 * MQTTAsync_connect @0x380784, Socket_close @0x38ddb8) do not
 * appear in that dry-run (their TUs are among the 13 failed).
 * Eight RELOC in that dry-run are still mis-tagged kind=FUNCTION
 * in rebrew-functions.toml (1,332 B, all MQTTAsyncUtils.c);
 * match-lib --apply refuses to clobber existing rows, so fixing
 * them needs rebrew source binding/library commands on the toml
 * (out of scope for this lane; do not hand-edit the toml):
 * MQTTAsync_freeCommand1 @0x3822b0 (254 B),
 * MQTTAsync_unpersistCommandsAndMessages @0x382de0 (336 B),
 * MQTTAsync_writeContinue @0x38363c (60 B),
 * MQTTAsync_emptyMessageQueue @0x38396c (136 B; needs per-function
 * -fno-merge-constants -ffunction-sections, plain -O2 144B),
 * MQTTAsync_NULLPublishResponses @0x3857f8 (88 B),
 * MQTTAsync_NULLPublishCommands @0x385850 (120 B),
 * setRetryLoopInterval @0x385ab4 (60 B),
 * MQTTAsync_disconnect1 @0x385af0 (228 B).
 * A ninth FUNCTION row here, unpersistCommand_isra @0x382744
 * (172 B), is the GCC IPA clone of upstream
 * MQTTAsync_unpersistCommand (no standalone upstream symbol, so
 * match-lib cannot emit it) but its body is verbatim upstream
 * plus IPC splitting; it likewise needs a toml LIBRARY rebind.
 * Present below (stock sizes, plain -O2 RELOC per match-lib
 * dry-run above; bodies verbatim upstream MQTTAsyncUtils.c):
 * cmpkeys @0x382704 (62 B), MQTTAsync_randomJitter @0x382934
 * (116 B). Both carry toml rows (kind LIBRARY, sized) so a
 * full-file test verifies them RELOC; rows are sourceless
 * (file= absent), so no rebind is needed to test them here.
 * MQTTAsync_sleep/lock/unlock @0x382900/@0x3829a8/@0x3829cc are
 * already kind=LIBRARY in the toml (lib_batch7 bodies).
 * TreeRemoveKey @0x39759c (4 B) is absent from the match-lib
 * dry-run: the verbatim upstream tail-call below assembles
 * b.w/JUMP24 (6B object), relaxed only at link to b.n
 * @3974ec (objdump-verified). A pinned b.n body is 4B/JUMP11
 * but rebrew test measures it NEAR_MATCHING 3/4B (type-102
 * JUMP11 has no _ARM_MOV_FIELDS entry, and offset 2 in a 4B
 * function fails the r <= min_len-4 guard in
 * smart_reloc_compare), so neither form promotes here; the
 * clean tail-call is kept (no inline asm) and its toml row
 * stays FUNCTION with blocker, no SIZE.
 * This TU's 28+15 rows are unaffected (43 anchors: 35 EXACT +
 * 8 RELOC, 1,542 B; of these 28 are bound LIBRARY rows -- 26
 * plain -O2 plus MQTTTime_difftime/MQTTPacket_VBIdecode at
 * -O2 -fPIC -- and 15 are sourceless LIBRARY rows keeping their
 * -O3 -DNDEBUG -fPIC -DOPENSSL record). The nine FUNCTION rows
 * below are additionally bound here (1,454 B RELOC, plain -O2),
 * for 37 bound sized anchors in all (28 EXACT + 9 RELOC,
 * 2,210 B) plus TreeRemoveKey's sizeless FUNCTION row.
 * Twelve further anchors below (the nine MQTTAsyncUtils bodies
 * above plus TreeRemoveKey, cmpkeys, MQTTAsync_randomJitter)
 * sit after the bound block: TreeRemoveKey alone SKIPs in a
 * full-file test (FUNCTION blocker row, no SIZE); the other 11
 * verify RELOC per-VA at stock size (cmpkeys 62B +
 * randomJitter 116B are toml LIBRARY sourceless rows, verbatim
 * upstream; the nine MQTTAsyncUtils bodies are FUNCTION rows
 * pending the toml rebind above). TreeRemoveKey's full-file
 * verdict is bounded by the JUMP11 note above.
 * Consolidation: already library-owned single TU (28 EXACT rows + 7 EXACT + 8 RELOC bound rows incl. TreeSuccessor);
 * 2026-12-15: trailing MQTTAsyncUtils/TreeRemoveKey cluster
 * folded into VA order in-file (see below); still no merge
 * with lib_batch7/8 fragments without a rebrew rebind.
 * All 55 anchors below are in firmwareExe VA order
 * (0x382284..0x39759c, .symtab contiguity per upstream TU
 * cluster): the 15 formerly-appended bound rows and the ten
 * unbound bodies (MQTTAsyncUtils cluster @0x3822b0..0x385af0
 * incl. cmpkeys/randomJitter/unpersist*; TreeRemoveKey
 * @0x39759c with the Tree.c block) were interleaved by VA in
 * the 2026-12-15 consolidation; no body moved files, so no
 * toml rebind is needed and no anchor changed.
 * Order does not affect per-function codegen (each anchor compiles
 * standalone at its recorded cflags); verified 54/54 sized
 * anchors unchanged, TreeRemoveKey SKIP as above.
 * Consolidation review 2026-12-14 (STT_FILE + .symtab, rebrew
 * 6.154.0): companion fragments stay split, not merged here --
 * lib_batch7_paho_mqtt.c (21 anchors: 13 bound rows + 8 unbound
 * RELOC bodies incl. MQTTAsync_sleep/lock/unlock; 19 plain -O2 +
 * 2x -O2 -fno-merge-constants -ffunction-sections) and
 * lib_batch8_paho_mqtt.c (3 anchors, all -O2 -fPIC: MQTTPacket_name
 * @0x0038b3dc MQTTPacket.c, Log_setTraceCallback @0x0038f73c Log.c,
 * Thread_destroy_cond @0x00391310 Thread.c; tu-coverage.txt
 * Log.c 9/9, Thread.c 16/16, MQTTPacket.c 34/35). Folding any of
 * them into this TU needs a `rebrew source rehome` (writes
 * rebrew-functions.toml, never hand-edit) plus, for lib_batch8,
 * keeping its -O2 -fPIC rows distinct from this TU's 26 plain -O2
 * rows; the fragment files are outside this lane's writable scope
 * and cannot be deleted here, so no definition is duplicated.
 * This TU verified unchanged: 54/54 sized anchors (35 EXACT +
 * 19 RELOC incl. sourceless cmpkeys/randomJitter and the nine
 * FUNCTION-tagged MQTTAsyncUtils bodies); TreeRemoveKey SKIP. */

/* Layouts are upstream paho-mqtt-c 1.3.13 (third_party/paho.mqtt.c/src)
 * at the stock build's configuration, verified in firmwareExe:
 * - Clients is 168B (MQTTAsync_create @0x3803e2 mallocs 168 for
 *   m->c, then stores ListInitialize results at Clients+96/+100 and
 *   m at Clients+148): the no-OPENSSL form (28B prefix + 48B
 *   networkHandles + 92B tail; with OPENSSL it would be 192B).
 *   MQTTAsyncs is 308B (@0x38038e malloc 308, c stored at +12
 *   @0x3803f0); the sync MQTTClients wrapper has no create symbol
 *   in firmwareExe, so @0x382284 is MQTTAsyncUtils.c's
 *   clientSockCompare on MQTTAsyncs (c at +0x0c), not MQTTClient.c's.
 * - clientSockCompare @0x382284 ldr [r0,#0xc]; ldr [r2,#0x1c],
 *   cmdMessageIDCompare @0x3822a0 ldr [r0,#0x14] on
 *   MQTTAsync_queuedCommand (command is its first member, token at
 *   command+0x14), messageIDCompare @0x386d30 ldr [r0,#8] on
 *   Messages, ptrCompare @0x396260 ldr [r0,#8]/[r1,#8] on
 *   storageElement (mymalloc @0x3962c6..0x3962e2 stores file/line/
 *   ptr/size at +0/+4/+8/+12).
 * Only the proven fields are traversed by the bodies below; the
 * remaining upstream members are spelled at their upstream offsets
 * (callback pointers as void* where the typedef is not traversed)
 * so sizeof and every proven offset are exact. */
typedef struct {
    int socket; /* +0x00 (networkHandles.socket, Clients.h) */
    struct timeval lastSent; /* +0x04 (START_TIME_TYPE) */
    struct timeval lastReceived; /* +0x0c */
    struct timeval lastPing; /* +0x14 */
    char *http_proxy; /* +0x1c (no-OPENSSL Clients 168B form) */
    char *http_proxy_auth; /* +0x20 */
    int websocket; /* +0x24 */
    char *websocket_key; /* +0x28 */
    const void *httpHeaders; /* +0x2c; net ends at Clients+0x4c */
} MQTTNetwork;

typedef struct {
    char *serverURI; /* +0x00 (MQTTAsyncs.serverURI) */
    int ssl; /* +0x04 */
    int websocket; /* +0x08 */
    struct ClientsObjStruct *c; /* +0x0c (MQTTAsyncs.c) */
} MQTTAsyncsObj;

typedef struct {
    int count; /* +0x00 (MQTTProperties.count, MQTTProperties.h) */
    int max_count; /* +0x04 */
    int length; /* +0x08 */
    void *array; /* +0x0c (MQTTProperty*) */
} MQTTPropertiesObj; /* sizeof==16 */

typedef struct {
    int type; /* +0x00 (MQTTAsync_command.type) */
    void *onSuccess; /* +0x04 (MQTTAsync_onSuccess*) */
    void *onFailure; /* +0x08 (MQTTAsync_onFailure*) */
    void *onSuccess5; /* +0x0c (MQTTAsync_onSuccess5*) */
    void *onFailure5; /* +0x10 (MQTTAsync_onFailure5*) */
    int token; /* +0x14 (MQTTAsync_command.token, MQTTAsync_token) */
    void *context; /* +0x18 */
    struct timeval start_time; /* +0x1c (START_TIME_TYPE) */
    MQTTPropertiesObj properties; /* +0x24 (MQTTAsync_command.properties) */
    union {
        struct {
            int count; /* +0x34 (details.sub.count) */
            char **topics; /* +0x38 */
            int *qoss; /* +0x3c */
            uint8_t opts[12];
            void *optlist; /* +0x48 (MQTTSubscribe_options*) */
        } sub; /* largest member: 28B, ends +0x50 */
        struct {
            int count;
            char **topics;
        } unsub;
        struct {
            char *destinationName;
            int payloadlen;
            void *payload;
            int qos;
            int retained;
        } pub;
        struct {
            int internal;
            int timeout;
            int reasonCode; /* +0x40 (enum MQTTReasonCodes) */
        } dis;
        struct {
            int currentURI;
            int MQTTVersion;
        } conn;
    } details; /* +0x34; sizeof(MQTTCommand)==80 (MQTTAsyncUtils.h) */
} MQTTCommand; /* sizeof==80 (MQTTAsyncUtils.h) */

typedef struct {
    MQTTCommand command; /* +0x00 (MQTTAsync_queuedCommand.command) */
    void *client; /* +0x50 (MQTTAsyncs*; not traversed here) */
    unsigned int seqno; /* +0x54 */
    int not_restored; /* +0x58 */
    char *key; /* +0x5c */
} MQTTQueuedCommand;

typedef struct {
    int qos; /* +0x00 (Messages.qos, Clients.h) */
    int retain; /* +0x04 */
    int msgid; /* +0x08 (Messages.msgid) */
    int MQTTVersion; /* +0x0c */
    MQTTPropertiesObj properties; /* +0x10 (Messages.properties) */
    void *publish; /* +0x20 (Publications*) */
    struct timeval lastTouch; /* +0x24 (START_TIME_TYPE) */
    char nextMessageType; /* +0x2c */
    uint8_t pad[3]; /* alignment before len */
    int len; /* +0x30; sizeof(Messages)==52 */
} MessagesObj;

typedef struct {
    int len;
    char *data;
} MQTTLenString;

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

typedef struct {
    char *file; /* +0x00 (storageElement.file, Heap.c) */
    int line; /* +0x04 (storageElement.line) */
    void *ptr; /* +0x08 (ptrCompare @0x396260) */
    size_t size; /* +0x0c (mymalloc str [r6,#12]); sizeof==16 */
} HeapItem;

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
    unsigned int heap_tracking : 1; /* +0x1c (Tree.h; TreeInitializeNoMalloc strb [r4,#28]) */
    unsigned int allow_duplicates : 1;
} Tree;
/* sizeof(Tree)==32 per firmwareExe .symtab TreeInitialize{malloc,memset}
 * 32 (0x3969d2/0x3969e0); truncated 28B form misdeclared the global. */

/* clientIDCompare @0x388954 reads clientID at +0x00
 * (ldr r0,[r0,#0] then strcmp with b). clientSocketCompare
 * @0x388964 is Clients.c's direct form: socket at Clients+0x1c
 * (ldr [r0,#28]), whereas the 0x382284 clientSockCompare reaches
 * the same socket via MQTTAsyncs.c at +0x0c then net.socket at
 * c+0x1c. Bitfields are upstream Clients.h (trailing fields past
 * net are spelled so sizeof(Clients)==168 matches the @0x3803e2
 * malloc; willMessages *will at +0x5c typed as void*). */
typedef struct ClientsObjStruct {
    char *clientID; /* +0x00 (Clients.clientID, Clients.h) */
    const char *username; /* +0x04 */
    int passwordlen; /* +0x08 */
    const void *password; /* +0x0c */
    unsigned int cleansession : 1; /* +0x10 (Clients.h bitfields) */
    unsigned int cleanstart : 1;
    unsigned int connected : 1;
    unsigned int good : 1;
    unsigned int ping_outstanding : 1;
    unsigned int ping_due : 1;
    signed int connect_state : 4;
    struct timeval ping_due_time; /* +0x14 (START_TIME_TYPE) */
    MQTTNetwork net; /* +0x1c (Clients.net by value; net.socket is
                        the +0x1c load; net ends at +0x4c) */
    int msgID; /* +0x4c */
    int keepAliveInterval; /* +0x50 */
    int retryInterval; /* +0x54 */
    int maxInflightMessages; /* +0x58 */
    void *will; /* +0x5c (willMessages*) */
    List *inboundMsgs; /* +0x60 (MQTTAsync_create str [c,#96]) */
    List *outboundMsgs; /* +0x64 (str [c,#100]) */
    int connect_count; /* +0x68 */
    int connect_sent; /* +0x6c */
    List *messageQueue; /* +0x70 */
    List *outboundQueue; /* +0x74 */
    unsigned int qentry_seqno; /* +0x78 */
    void *phandle; /* +0x7c */
    void *persistence; /* +0x80 (MQTTClient_persistence*) */
    void *beforeWrite; /* +0x84 */
    void *afterRead; /* +0x88 */
    void *beforeWrite_context; /* +0x8c */
    void *afterRead_context; /* +0x90 */
    void *context; /* +0x94 (MQTTAsync_create str [c,#148]) */
    int MQTTVersion; /* +0x98 */
    unsigned int sessionExpiry; /* +0x9c */
    char *httpProxy; /* +0xa0 */
    char *httpsProxy; /* +0xa4; sizeof(Clients)==168 (0xa8) */
} ClientsObj;

/* Layout pins (ARM32, verified against upstream headers above and
 * firmwareExe malloc/str immediates: Clients 168, MQTTCommand.token
 * +0x14, Messages.msgid +8/nextMessageType +0x2c, HeapItem.ptr +8,
 * Tree 32). Guard against silent layout drift. */
_Static_assert(sizeof(ClientsObj) == 168, "Clients size");
_Static_assert(sizeof(MQTTNetwork) == 48, "MQTTNetwork size");
_Static_assert(sizeof(MQTTCommand) == 80, "MQTTCommand size");
_Static_assert(sizeof(MQTTQueuedCommand) == 96, "MQTTQueuedCommand size");
_Static_assert(sizeof(MessagesObj) == 52, "Messages size");
_Static_assert(sizeof(MQTTLenString) == 8, "MQTTLenString size");
_Static_assert(sizeof(MQTTPropertiesObj) == 16, "MQTTProperties size");
_Static_assert(offsetof(MQTTCommand, properties) == 0x24, "command properties");
_Static_assert(offsetof(MQTTCommand, details) == 0x34, "command details");
_Static_assert(offsetof(MessagesObj, properties) == 0x10, "Messages properties");
_Static_assert(offsetof(ClientsObj, will) == 0x5c, "Clients will");
_Static_assert(sizeof(List) == 20, "List size");
_Static_assert(sizeof(HeapItem) == 16, "HeapItem size");
_Static_assert(sizeof(Node) == 24, "Node size");
_Static_assert(sizeof(TreeIndex) == 8, "TreeIndex size");
_Static_assert(sizeof(Tree) == 32, "Tree size");
_Static_assert(offsetof(MQTTCommand, token) == 0x14, "command token");
_Static_assert(offsetof(MessagesObj, msgid) == 8, "Messages msgid");
_Static_assert(offsetof(MessagesObj, nextMessageType) == 0x2c, "Messages next");
_Static_assert(offsetof(MessagesObj, len) == 0x30, "Messages len");
_Static_assert(offsetof(HeapItem, ptr) == 8, "HeapItem ptr");
_Static_assert(offsetof(Tree, indexes) == 16, "Tree indexes");
_Static_assert(offsetof(ClientsObj, net.socket) == 0x1c, "Clients net.socket");
_Static_assert(offsetof(ClientsObj, inboundMsgs) == 96, "Clients inbound");
_Static_assert(offsetof(ClientsObj, context) == 148, "Clients context");

/* Original TU: MQTTAsyncUtils.c (STT_FILE cluster 0x382284-0x385af0). */
// ADDRESS: FIRMWAREEXE 0x00382284
int clientSockCompare(void *a, void *b)
{
    MQTTAsyncsObj *c = (MQTTAsyncsObj *)a;
    return c->c->net.socket == *(int *)b;
}

// ADDRESS: FIRMWAREEXE 0x00382294
int clientStructCompare(void *a, void *b)
{
    MQTTAsyncsObj *c = (MQTTAsyncsObj *)a;
    return c->c == (ClientsObj *)b;
}

// ADDRESS: FIRMWAREEXE 0x003822a0
int cmdMessageIDCompare(void *a, void *b)
{
    MQTTQueuedCommand *cmd = (MQTTQueuedCommand *)a;
    return cmd->command.token == *(int *)b;
}

#define MQTT_PACKET_PUBLISH 3
#define MQTT_PACKET_SUBSCRIBE 8
#define MQTT_PACKET_UNSUBSCRIBE 10
#define MQTT_PACKET_DISCONNECT 14
#define MQTTVERSION_5_VALUE 5
#define MQTTASYNC_SUCCESS_VALUE 0
#define MQTTASYNC_FAILURE_VALUE -1
#define PAHO_MEMORY_ERROR_VALUE -99
/* MQTTAsyncUtils.c cross-TU decls (definitions in owning TUs below
 * or sourceless LIBRARY; TreeRemoveKeyIndex is Tree.c internal,
 * grouped at its TreeAddByIndex decl in the Tree.c cluster). */
extern void StackTrace_entry(const char *name, int line, int level);
extern void StackTrace_exit(const char *name, int line, void *rc, int level);
extern void myfree(char *file, int line, void *p);
extern void *mymalloc(char *file, int line, size_t size);
extern void MQTTProperties_free(MQTTPropertiesObj *props);
extern MQTTPropertiesObj MQTTProperties_copy(const MQTTPropertiesObj *props);
extern ListElement *ListFindItem(List *aList, void *data, int (*compare)(void *, void *));
extern void Log(int level, int loglevel, const char *fmt, ...);
/* Forward decls: definitions below at their VA anchors; the
 * VA-ordered cluster above them (writeContinue/emptyMessageQueue/
 * NULLPublish*) calls both. Attribute-free decls emit no code. */
extern struct timeval MQTTTime_now(void);
extern ListElement *ListNextElement(List *aList, ListElement **pos);
extern void ListEmpty(List *aList);
extern int MQTTAsync_addCommand(MQTTQueuedCommand *command, int command_size);
extern List *MQTTAsync_handles;
extern List *MQTTAsync_commands;
static int retryLoopIntervalms = 5000;
typedef struct {
    void *msg;
    char *topicName;
    int topicLen;
    unsigned int seqno;
} QEntryObj;
typedef struct {
    char *serverURI;
    int ssl;
    int websocket;
    ClientsObj *c;
    uint8_t opaque1[0xE4 - 16];
    List *responses;
    uint8_t opaque2[0xF4 - 0xE8];
    int shouldBeConnected;
} MQTTAsyncsFull;
typedef struct {
    char struct_id[4];
    int struct_version;
    int timeout;
    void *onSuccess;
    void *onFailure;
    void *context;
    MQTTPropertiesObj properties;
    int reasonCode;
    void *onSuccess5;
    void *onFailure5;
} DisconnectOptionsObj;
_Static_assert(offsetof(MQTTAsyncsFull, responses) == 0xE4, "responses off");
_Static_assert(offsetof(MQTTAsyncsFull, shouldBeConnected) == 0xF4, "shouldBeConnected off");
_Static_assert(offsetof(DisconnectOptionsObj, properties) == 24, "props off");
_Static_assert(offsetof(DisconnectOptionsObj, onSuccess5) == 44, "onSuccess5 off");
_Static_assert(offsetof(DisconnectOptionsObj, onFailure5) == 48, "onFailure5 off");

// ADDRESS: FIRMWAREEXE 0x003822b0
// SYMBOL: MQTTAsync_freeCommand1
static void __attribute__((used)) MQTTAsync_freeCommand1(MQTTQueuedCommand *command)
{
    if (command->command.type == MQTT_PACKET_SUBSCRIBE) {
        int i;
        for (i = 0; i < command->command.details.sub.count; i++)
            myfree("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsyncUtils.c", 1025, command->command.details.sub.topics[i]);
        myfree("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsyncUtils.c", 1027, command->command.details.sub.topics);
        command->command.details.sub.topics = NULL;
        myfree("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsyncUtils.c", 1029, command->command.details.sub.qoss);
        command->command.details.sub.qoss = NULL;
    } else if (command->command.type == MQTT_PACKET_UNSUBSCRIBE) {
        int i;
        for (i = 0; i < command->command.details.unsub.count; i++)
            myfree("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsyncUtils.c", 1037, command->command.details.unsub.topics[i]);
        myfree("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsyncUtils.c", 1039, command->command.details.unsub.topics);
        command->command.details.unsub.topics = NULL;
    } else if (command->command.type == MQTT_PACKET_PUBLISH) {
        if (command->command.details.pub.destinationName)
            myfree("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsyncUtils.c", 1046, command->command.details.pub.destinationName);
        command->command.details.pub.destinationName = NULL;
        if (command->command.details.pub.payload)
            myfree("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsyncUtils.c", 1049, command->command.details.pub.payload);
        command->command.details.pub.payload = NULL;
    }
    MQTTProperties_free(&command->command.properties);
    if (command->not_restored && command->key)
        myfree("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsyncUtils.c", 1054, command->key);
}

/* Toml-bound LIBRARY (sourceless match-lib row, sized):
 * upstream MQTTAsyncUtils.c:609 cmpkeys, persistence qsort
 * comparator. Stock 62 B RELOC at plain -O2. */
// ADDRESS: FIRMWAREEXE 0x00382704
static int __attribute__((used)) cmpkeys(const void *p1, const void *p2)
{
    int key1 = atoi(strchr(*(char *const *)p1, '-') + 1);
    int key2 = atoi(strchr(*(char *const *)p2, '-') + 1);
    return (key1 == key2) ? 0 : ((key1 < key2) ? -1 : 1);
}

/* Persistence store vtable (MQTTClientPersistence.h): premove at
 * +20, pkeys at +24 (confirmed by blx sites in both bodies). */
typedef struct {
    void *context;
    void *popen_fn;
    void *pclose_fn;
    void *pput_fn;
    void *pget_fn;
    int (*premove)(void *handle, char *key);
    int (*pkeys)(void *handle, char ***keys, int *nkeys);
    void *pclear_fn;
    void *pcontainskey_fn;
} PersistenceObj;
/* Log decl consolidated with MQTTAsyncUtils cross-TU decls above. */

/* Stock isra clone: call sites pass &qcmd->client (qcmd+80) and
 * &qcmd->seqno (qcmd+84) after IPC splitting of the upstream
 * MQTTAsync_unpersistCommand(MQTTAsync_queuedCommand*) body. */
_Static_assert(offsetof(ClientsObj, phandle) == 124, "phandle off");
_Static_assert(offsetof(ClientsObj, persistence) == 128, "persistence off");
_Static_assert(offsetof(PersistenceObj, premove) == 20, "premove off");
_Static_assert(offsetof(PersistenceObj, pkeys) == 24, "pkeys off");

/* Anchor pad: GCC 4.9 emits the first mergeable string (.LANCHOR0+0)
 * via movw/movt but later strings via a pooled ldr. Stock
 * MQTTAsync_unpersistCommand.isra.1 pools its __func__ (ldr, 172B);
 * without this pad our __func__ lands at offset 0 and costs 8B
 * (180B). This named static is emitted first in .rodata.str1.1,
 * displacing __func__ to a pooled offset. No anchored VA uses it. */
static const char rebrew_anchor_pad[] = "A";
__attribute__((used)) const char *rebrew_anchor_ref(void)
{
    return rebrew_anchor_pad;
}

// ADDRESS: FIRMWAREEXE 0x00382744
// SYMBOL: MQTTAsync_unpersistCommand_isra
static int __attribute__((used)) MQTTAsync_unpersistCommand_isra(void *clientp_, void *seqno_)
{
    static const char func[] = "MQTTAsync_unpersistCommand"; /* __func__ before the isra split */
    int rc = 0;
    char key[11];
    int chars = 0;
    void **clientp = (void **)clientp_;
    unsigned int *seqno = (unsigned int *)seqno_;
    StackTrace_entry(func, 232, 3);
    if (((MQTTAsyncsObj *)*clientp)->c->MQTTVersion >= 5)
        chars = snprintf(key, sizeof(key), "%s%u", "c5-", *seqno);
    else
        chars = snprintf(key, sizeof(key), "%s%u", "c-", *seqno);
    if (chars >= sizeof(key))
    {
        rc = -2;
        Log(5, 0, "Error writing %d chars with snprintf", chars);
    }
    else if ((rc = ((PersistenceObj *)(((MQTTAsyncsObj *)*clientp)->c)->persistence)->premove(((MQTTAsyncsObj *)*clientp)->c->phandle, key)) != 0)
        Log(5, 0, "Error %d removing command from persistence", rc);
    StackTrace_exit(func, 244, &rc, 3);
    return rc;
}

/* Toml-bound LIBRARY (sourceless match-lib row, sized):
 * upstream MQTTAsyncUtils.c:119 MQTTAsync_randomJitter.
 * Stock 116 B RELOC at plain -O2; min/max per
 * upstream MQTTAsyncUtils.c:100 / Socket.h:91. */
#define PAHO_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define PAHO_MAX(a, b) (((a) > (b)) ? (a) : (b))
// ADDRESS: FIRMWAREEXE 0x00382934
int MQTTAsync_randomJitter(int currentIntervalBase, int minInterval, int maxInterval)
{
    const int max_sleep = (int)(PAHO_MIN(maxInterval, currentIntervalBase) * 1.2);
    const int min_sleep = (int)(PAHO_MAX(minInterval, currentIntervalBase) / 1.2);
    if (min_sleep >= max_sleep)
    {
        return min_sleep;
    }
    {
        int r;
        int range = max_sleep - min_sleep + 1;
        const int buckets = RAND_MAX / range;
        const int limit = buckets * range;
        do
        {
            r = rand();
        } while (r >= limit);
        {
            const int randResult = r / buckets;
            return min_sleep + randResult;
        }
    }
}
#undef PAHO_MIN
#undef PAHO_MAX

// ADDRESS: FIRMWAREEXE 0x00382de0
// SYMBOL: MQTTAsync_unpersistCommandsAndMessages
int MQTTAsync_unpersistCommandsAndMessages(ClientsObj *c)
{
    int rc = 0;
    char **msgkeys;
    int nkeys;
    int i = 0;
    int messages_deleted = 0;
    StackTrace_entry(__func__, 695, 3);
    if (c->persistence && (rc = ((PersistenceObj *)c->persistence)->pkeys(c->phandle, &msgkeys, &nkeys)) == 0)
    {
        while (rc == 0 && i < nkeys)
        {
            if (strncmp(msgkeys[i], "c-", strlen("c-")) == 0 ||
                strncmp(msgkeys[i], "c5-", strlen("c5-")) == 0 ||
                strncmp(msgkeys[i], "q-", strlen("q-")) == 0 ||
                strncmp(msgkeys[i], "q5-", strlen("q5-")) == 0)
            {
                if ((rc = ((PersistenceObj *)c->persistence)->premove(c->phandle, msgkeys[i])) == 0)
                    messages_deleted++;
                else
                    Log(5, 0, "Error %d removing queued message from persistence", rc);
            }
            if (msgkeys[i])
                myfree("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsyncUtils.c", 711, msgkeys[i]);
            i++;
        }
        if (msgkeys != NULL)
            myfree("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsyncUtils.c", 715, msgkeys);
    }
    Log(3, -1, "%d queued messages deleted for client %s", messages_deleted, c->clientID);
    StackTrace_exit(__func__, 718, &rc, 3);
    return rc;
}

// ADDRESS: FIRMWAREEXE 0x0038363c
// SYMBOL: MQTTAsync_writeContinue
void MQTTAsync_writeContinue(int socket)
{
    ListElement *found = ListFindItem(MQTTAsync_handles, &socket, clientSockCompare);
    if (found != NULL) {
        MQTTAsyncsObj *m = (MQTTAsyncsObj *)(found->content);
        m->c->net.lastSent = MQTTTime_now();
    }
}

// Plain -O2 pools __func__ via movw/movt here (144B); stock pools
// it via ldr (136B), reproduced with per-function -fno-merge-constants
// -ffunction-sections at verify time (same mechanism as
// MQTTAsync_sleep in lib_batch7_paho_mqtt.c). Payload is
// MQTTPersistence_message.payload at msg+12 (index 3).
// ADDRESS: FIRMWAREEXE 0x0038396c
// SYMBOL: MQTTAsync_emptyMessageQueue
void MQTTAsync_emptyMessageQueue(ClientsObj *client)
{
    StackTrace_entry(__func__, 1841, 3);
    if (client->messageQueue->count > 0) {
        ListElement *current = NULL;
        while (ListNextElement(client->messageQueue, &current)) {
            QEntryObj *qe = (QEntryObj *)(current->content);
            myfree("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsyncUtils.c", 1849, qe->topicName);
            myfree("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsyncUtils.c", 1850, ((void **)qe->msg)[3]);
            myfree("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsyncUtils.c", 1851, qe->msg);
        }
        ListEmpty(client->messageQueue);
    }
    StackTrace_exit(__func__, 1855, NULL, 3);
}

// ADDRESS: FIRMWAREEXE 0x003857f8
// SYMBOL: MQTTAsync_NULLPublishResponses
void MQTTAsync_NULLPublishResponses(void *m_)
{
    MQTTAsyncsFull *m = (MQTTAsyncsFull *)m_;
    StackTrace_entry(__func__, 2458, 3);
    if (m->responses) {
        ListElement *cur_response = NULL;
        while (ListNextElement(m->responses, &cur_response)) {
            MQTTQueuedCommand *command = (MQTTQueuedCommand *)(cur_response->content);
            if (command->command.type == MQTT_PACKET_PUBLISH) {
                command->command.details.pub.destinationName = NULL;
                command->command.details.pub.payload = NULL;
            }
        }
    }
    StackTrace_exit(__func__, 2474, NULL, 3);
}

// ADDRESS: FIRMWAREEXE 0x00385850
// SYMBOL: MQTTAsync_NULLPublishCommands
void MQTTAsync_NULLPublishCommands(void *m)
{
    ListElement *current = NULL;
    ListElement *next = NULL;
    StackTrace_entry(__func__, 2489, 3);
    current = ListNextElement(MQTTAsync_commands, &next);
    ListNextElement(MQTTAsync_commands, &next);
    while (current) {
        MQTTQueuedCommand *command = (MQTTQueuedCommand *)(current->content);
        if (command->client == m && command->command.type == MQTT_PACKET_PUBLISH) {
            command->command.details.pub.destinationName = NULL;
            command->command.details.pub.payload = NULL;
        }
        current = next;
        ListNextElement(MQTTAsync_commands, &next);
    }
    StackTrace_exit(__func__, 2505, NULL, 3);
}

// ADDRESS: FIRMWAREEXE 0x00385ab4
// SYMBOL: setRetryLoopInterval
void setRetryLoopInterval(int keepalive)
{
    retryLoopIntervalms = (keepalive * 1000) / 10;
    if (retryLoopIntervalms < 100)
        retryLoopIntervalms = 100;
    else if (retryLoopIntervalms > 5000)
        retryLoopIntervalms = 5000;
}

// ADDRESS: FIRMWAREEXE 0x00385af0
// SYMBOL: MQTTAsync_disconnect1
int MQTTAsync_disconnect1(void *handle, const DisconnectOptionsObj *options, int internal)
{
    MQTTAsyncsFull *m = (MQTTAsyncsFull *)handle;
    int rc = MQTTASYNC_SUCCESS_VALUE;
    MQTTQueuedCommand *dis;
    StackTrace_entry(__func__, 2654, 3);
    if (m == NULL || m->c == NULL) {
        rc = MQTTASYNC_FAILURE_VALUE;
        goto exit;
    }
    if (!internal)
        m->shouldBeConnected = 0;
    if (m->c->connected == 0) {
        rc = -3;
        goto exit;
    }
    if ((dis = (MQTTQueuedCommand *)mymalloc("/opt/mqtt/paho.mqtt.c-1.3.13/src/MQTTAsyncUtils.c", 2669, sizeof(MQTTQueuedCommand))) == NULL) {
        rc = PAHO_MEMORY_ERROR_VALUE;
        goto exit;
    }
    memset(dis, 0, sizeof(MQTTQueuedCommand));
    dis->client = m;
    if (options) {
        dis->command.onSuccess = options->onSuccess;
        dis->command.onFailure = options->onFailure;
        dis->command.onSuccess5 = options->onSuccess5;
        dis->command.onFailure5 = options->onFailure5;
        dis->command.context = options->context;
        dis->command.details.dis.timeout = options->timeout;
        if (m->c->MQTTVersion >= MQTTVERSION_5_VALUE && options->struct_version >= 1) {
            dis->command.properties = MQTTProperties_copy(&options->properties);
            dis->command.details.dis.reasonCode = options->reasonCode;
        }
    }
    dis->command.type = MQTT_PACKET_DISCONNECT;
    dis->command.details.dis.internal = internal;
    /* Stock passes sizeof(dis)==4 (pointer), not 96, @0x385bb2:
     * upstream MQTTAsyncUtils.c bug reproduced verbatim. */
    rc = MQTTAsync_addCommand(dis, (int)sizeof(dis));
exit:
    StackTrace_exit(__func__, 2695, &rc, 3);
    return rc;
}

/* Original TU: MQTTTime.c (cluster 0x386c1c-0x386cd0). */
// ADDRESS: FIRMWAREEXE 0x00386c1c
struct timeval MQTTTime_start_clock(void)
{
    struct timeval start;
    struct timespec start_ts;

    clock_gettime(CLOCK_MONOTONIC, &start_ts);
    start.tv_sec = start_ts.tv_sec;
    start.tv_usec = start_ts.tv_nsec / 1000;
    return start;
}

// ADDRESS: FIRMWAREEXE 0x00386c4c
struct timeval __attribute__((noinline)) MQTTTime_now(void)
{
    return MQTTTime_start_clock();
}

// ADDRESS: FIRMWAREEXE 0x00386c7c
int64_t MQTTTime_difftime(struct timeval new_t, struct timeval old_t)
{
    /* Upstream MQTTTime.c (non-Windows/AIX) calls timersub(); its
     * semantics are inlined here to match the -O2 -fPIC EXACT record
     * (82B) without a libc macro dependency in this standalone TU. */
    struct timeval result;
    result.tv_sec = new_t.tv_sec - old_t.tv_sec;
    result.tv_usec = new_t.tv_usec - old_t.tv_usec;
    if (result.tv_usec < 0) {
        --result.tv_sec;
        result.tv_usec += 1000000;
    }
    return ((int64_t)result.tv_sec) * 1000 + result.tv_usec / 1000;
}

// Elapsed calls start_clock directly (now is its noinline wrapper)
// so elapsed keeps stock inlining while writeContinue calls now.
// Upstream ELAPSED_TIME_TYPE is uint64_t (MQTTTime.h:40), DIFF is
// int64_t above; same 64-bit ARM32 return pair, signedness only.
// ADDRESS: FIRMWAREEXE 0x00386cd0
uint64_t MQTTTime_elapsed(struct timeval milliseconds)
{
    return (uint64_t)MQTTTime_difftime(MQTTTime_start_clock(), milliseconds);
}

/* Original TU: MQTTProtocolClient.c (messageIDCompare @0x386d30). */
// ADDRESS: FIRMWAREEXE 0x00386d30
int messageIDCompare(void *a, void *b)
{
    MessagesObj *m = (MessagesObj *)a;
    return m->msgid == *(int *)b;
}

/* Original TU: Clients.c (cluster 0x388954-0x388964). */
// ADDRESS: FIRMWAREEXE 0x00388954
int clientIDCompare(void *a, void *b)
{
    ClientsObj *client = (ClientsObj *)a;
    return strcmp(client->clientID, (char *)b) == 0;
}

// ADDRESS: FIRMWAREEXE 0x00388964
int clientSocketCompare(void *a, void *b)
{
    ClientsObj *client = (ClientsObj *)a;
    return client->net.socket == *(int *)b;
}

/* Original TU: MQTTPacket.c (cluster 0x38bb9c-0x38c788). */
// ADDRESS: FIRMWAREEXE 0x0038bb9c
int readInt(char **pptr)
{
    char *ptr = *pptr;
    int len = 256 * ((unsigned char)(*ptr)) + ((unsigned char)(*(ptr + 1)));
    *pptr += 2;
    return len;
}

// ADDRESS: FIRMWAREEXE 0x0038bc28
char readChar(char **pptr)
{
    char c = **pptr;
    (*pptr)++;
    return c;
}

// ADDRESS: FIRMWAREEXE 0x0038bc34
void writeChar(char **pptr, char c)
{
    **pptr = c;
    (*pptr)++;
}

// ADDRESS: FIRMWAREEXE 0x0038bc40
void writeInt(char **pptr, int anInt)
{
    **pptr = (char)(anInt / 256);
    (*pptr)++;
    **pptr = (char)(anInt % 256);
    (*pptr)++;
}

// ADDRESS: FIRMWAREEXE 0x0038bc64
void writeUTF(char **pptr, const char *string)
{
    size_t len = strlen(string);
    writeInt(pptr, (int)len);
    memcpy(*pptr, string, len);
    *pptr += len;
}

// ADDRESS: FIRMWAREEXE 0x0038bca4
void writeData(char **pptr, const void *data, int datalen)
{
    writeInt(pptr, datalen);
    memcpy(*pptr, data, datalen);
    *pptr += datalen;
}

// ADDRESS: FIRMWAREEXE 0x0038c6a0
void writeInt4(char **pptr, unsigned int anInt)
{
    **pptr = (char)(anInt / 16777216);
    (*pptr)++;
    anInt %= 16777216;
    **pptr = (char)(anInt / 65536);
    (*pptr)++;
    anInt %= 65536;
    **pptr = (char)(anInt / 256);
    (*pptr)++;
    **pptr = (char)(anInt % 256);
    (*pptr)++;
}

// ADDRESS: FIRMWAREEXE 0x0038c6d4
int readInt4(char **pptr)
{
    unsigned char *ptr = (unsigned char *)*pptr;
    int value = 16777216 * (*ptr) + 65536 * (*(ptr + 1)) + 256 * (*(ptr + 2)) + (*(ptr + 3));
    *pptr += 4;
    return value;
}

// ADDRESS: FIRMWAREEXE 0x0038c6f4
void writeMQTTLenString(char **pptr, MQTTLenString lenstring)
{
    writeInt(pptr, lenstring.len);
    memcpy(*pptr, lenstring.data, lenstring.len);
    *pptr += lenstring.len;
}

// ADDRESS: FIRMWAREEXE 0x0038c734
int MQTTLenStringRead(MQTTLenString *data, char **pptr, char *enddata)
{
    int rc = -1;
    if (enddata - (*pptr) > 1) {
        data->len = readInt(pptr);
        if (&(*pptr)[data->len] <= enddata) {
            data->data = *pptr;
            *pptr += data->len;
            rc = data->len + 2;
        }
    }
    return rc;
}

// ADDRESS: FIRMWAREEXE 0x0038c768
int MQTTPacket_VBIlen(int rem_len)
{
    int rc = 0;
    if (rem_len < 128)
        rc = 1;
    else if (rem_len < 16384)
        rc = 2;
    else if (rem_len < 2097152)
        rc = 3;
    else
        rc = 4;
    return rc;
}

// ADDRESS: FIRMWAREEXE 0x0038c788
int MQTTPacket_VBIdecode(int (*getcharfn)(char *, int), unsigned int *value)
{
    char c;
    int multiplier = 1;
    int len = 0;
    *value = 0;
    do {
        int rc = 0;
        if (++len > 4) {
            rc = -1;
            goto exit;
        }
        rc = (*getcharfn)(&c, 1);
        if (rc != 1)
            goto exit;
        *value += (c & 127) * multiplier;
        multiplier *= 128;
    } while ((c & 128) != 0);
exit:
    return len;
}

/* Original TU: Socket.c (cluster 0x38d2e4-0x38dc60). */
// ADDRESS: FIRMWAREEXE 0x0038d2e4
int cmpfds(const void *p1, const void *p2)
{
    int key1 = *(int *)p1;
    int key2 = *(int *)p2;
    return (key1 == key2) ? 0 : ((key1 < key2) ? -1 : 1);
}

// ADDRESS: FIRMWAREEXE 0x0038dc5c
void Socket_addPendingWrite(int socket)
{
    (void)socket;
}

// ADDRESS: FIRMWAREEXE 0x0038dc60
void Socket_clearPendingWrite(int socket)
{
    (void)socket;
}

/* Original TU: SocketBuffer.c (cluster 0x392958-0x392968). */
// ADDRESS: FIRMWAREEXE 0x00392958
int socketcompare(void *a, void *b)
{
    return *(int *)a == *(int *)b;
}

// ADDRESS: FIRMWAREEXE 0x00392968
int pending_socketcompare(void *a, void *b)
{
    return *(int *)a == *(int *)b;
}

/* Original TU: LinkedList.c (cluster 0x393148-0x393744). */
// ADDRESS: FIRMWAREEXE 0x00393148
void ListAppendNoMalloc(List *aList, void *content, ListElement *newel, size_t size)
{
    newel->content = content;
    newel->next = NULL;
    newel->prev = aList->last;
    if (aList->first == NULL)
        aList->first = newel;
    else
        aList->last->next = newel;
    aList->last = newel;
    ++(aList->count);
    aList->size += size;
}

// ADDRESS: FIRMWAREEXE 0x00393724
ListElement *__attribute__((noinline)) ListNextElement(List *aList, ListElement **pos)
{
    return *pos = (*pos == NULL) ? aList->first : (*pos)->next;
}

// ADDRESS: FIRMWAREEXE 0x00393734
ListElement *ListPrevElement(List *aList, ListElement **pos)
{
    return *pos = (*pos == NULL) ? aList->last : (*pos)->prev;
}

// ADDRESS: FIRMWAREEXE 0x00393744
int intcompare(void *a, void *b)
{
    return *(int *)a == *(int *)b;
}

/* Original TU: Base64.c (Base64_decodeLength @0x394610). Upstream
 * b64_size_t is unsigned int (Base64.h:26); identical to size_t on
 * ARM32, spelled exactly here. */
// ADDRESS: FIRMWAREEXE 0x00394610
unsigned int Base64_decodeLength(const char *in, unsigned int in_len)
{
    unsigned int pad = 0;

    if (in && in_len > 1)
        pad += (in[in_len - 2] == '=' ? 1 : 0);
    if (in && in_len > 0)
        pad += (in[in_len - 1] == '=' ? 1 : 0);
    return (in_len / 4 * 3) - pad;
}

/* Original TU: Heap.c (ptrCompare @0x396260). */
// ADDRESS: FIRMWAREEXE 0x00396260
int ptrCompare(void *a, void *b, int value)
{
    a = ((HeapItem *)a)->ptr;
    if (value)
        b = ((HeapItem *)b)->ptr;
    return (a > b) ? -1 : (a == b) ? 0 : 1;
}

/* Original TU: Tree.c (cluster 0x396a28-0x39759c). */
// ADDRESS: FIRMWAREEXE 0x00396a28
int isRed(Node *aNode)
{
    return (aNode != NULL) && (aNode->red);
}

// ADDRESS: FIRMWAREEXE 0x00396a34
int isBlack(Node *aNode)
{
    return (aNode == NULL) || (aNode->red == 0);
}

// ADDRESS: FIRMWAREEXE 0x00396a48
void TreeRotate(Tree *aTree, Node *curnode, int direction, int index)
{
    Node *other = curnode->child[!direction];

    curnode->child[!direction] = other->child[direction];
    if (other->child[direction] != NULL)
        other->child[direction]->parent = curnode;
    other->parent = curnode->parent;
    if (curnode->parent == NULL)
        aTree->index[index].root = other;
    else if (curnode == curnode->parent->child[direction])
        curnode->parent->child[direction] = other;
    else
        curnode->parent->child[!direction] = other;
    other->child[direction] = curnode;
    curnode->parent = other;
}

/* Tree.c internal (upstream Tree.c:42 prov/210 def, TreeAdd cluster). */
extern void *TreeAddByIndex(Tree *aTree, void *content, size_t size, int index);
// ADDRESS: FIRMWAREEXE 0x00396da8
void *TreeAdd(Tree *aTree, void *content, size_t size)
{
    void *rc = NULL;
    int i;

    for (i = 0; i < aTree->indexes; ++i)
        rc = TreeAddByIndex(aTree, content, size, i);

    return rc;
}

// ADDRESS: FIRMWAREEXE 0x00396dd4
Node *TreeFindIndex1(Tree *aTree, void *key, int index, int value)
{
    int result = 0;
    Node *curnode = aTree->index[index].root;

    while (curnode) {
        result = aTree->index[index].compare(curnode->content, key, value);
        if (result == 0)
            break;
        curnode = curnode->child[result > 0];
    }
    return curnode;
}

// ADDRESS: FIRMWAREEXE 0x00396e0c
Node *TreeFindIndex(Tree *aTree, void *key, int index)
{
    return TreeFindIndex1(aTree, key, index, 0);
}

// ADDRESS: FIRMWAREEXE 0x00396e44
Node *TreeFindContentIndex(Tree *aTree, void *key, int index)
{
    return TreeFindIndex1(aTree, key, index, 1);
}

// ADDRESS: FIRMWAREEXE 0x00396e7c
Node *TreeFind(Tree *aTree, void *key)
{
    int result = 0;
    Node *curnode = aTree->index[0].root;
    while (curnode) {
        result = aTree->index[0].compare(curnode->content, key, 0);
        if (result == 0)
            break;
        curnode = curnode->child[result > 0];
    }
    return curnode;
}
static Node *TreeMinimumForSuccessor(Node *curnode)
{
    if (curnode)
        while (curnode->child[0])
            curnode = curnode->child[0];
    return curnode;
}

// ADDRESS: FIRMWAREEXE 0x00396ec0
Node *TreeSuccessor(Node *curnode)
{
    if (curnode->child[1])
        curnode = TreeMinimumForSuccessor(curnode->child[1]);
    else {
        Node *curparent = curnode->parent;
        while (curparent && curnode == curparent->child[1]) {
            curnode = curparent;
            curparent = curparent->parent;
        }
        curnode = curparent;
    }
    return curnode;
}

// ADDRESS: FIRMWAREEXE 0x00396f3c
Node *TreeNextElement(Tree *aTree, Node *curnode)
{
    if (curnode == NULL) {
        curnode = aTree->index[0].root;
        if (curnode) {
            while (curnode->child[0])
                curnode = curnode->child[0];
        }
    } else if (curnode->child[1]) {
        curnode = curnode->child[1];
        while (curnode->child[0])
            curnode = curnode->child[0];
    } else {
        Node *parent = curnode->parent;
        while (parent && curnode == parent->child[1]) {
            curnode = parent;
            parent = parent->parent;
        }
        curnode = parent;
    }
    return curnode;
}

/* Tree.c internal (upstream Tree.c prov; TreeRemoveKey tail-call). */
extern void *TreeRemoveKeyIndex(Tree *aTree, void *key, int index);
// Stock 4B is the linker-relaxed short tail branch to
// TreeRemoveKeyIndex @0x3974ec (movs r2,#0; b.n). Verbatim
// upstream tail-call assembles b.w (6B object, JUMP24 reloc)
// and only relaxes at link; match-lib at -O2 records no match
// for it either. A pinned b.n body would be 4B/JUMP11 but
// still measures NEAR_MATCHING 3/4B (see TU header).
// ADDRESS: FIRMWAREEXE 0x0039759c
void *TreeRemoveKey(Tree *aTree, void *key)
{
    return TreeRemoveKeyIndex(aTree, key, 0);
}
