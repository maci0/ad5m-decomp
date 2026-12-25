#include <stdint.h>
#include <stddef.h>
#include <string>
#include <memory>
#include <mutex>
#include <condition_variable>

// Attribution: paho-mqtt-cpp 1.2 library code (pinned
// third_party/paho.mqtt.cpp), kind="LIBRARY" (note "paho-mqtt-cpp
// 1.2") in rebrew-functions.toml, -O2 -std=gnu++11 -fno-exceptions.
// Third-party library code, not first-party rows; this TU carries
// zero first-party FUNCTION rows.
// LIBRARY audit re-verified 2026-12-15 (rebrew 6.154.0, match-lib
// --dry-run only): 31 LIBRARY rows bound here (16 EXACT + 15 RELOC,
// 298B, note "paho-mqtt-cpp 1.2"), zero FUNCTION rows, plus the
// sourceless tokenD0 LIBRARY row @0x003763c8 (18B, note
// "paho-mqtt-cpp 1.2.0"; see below). Toolchain-archive probes
// (libstdc++.a 5/170B already LIBRARY, libc_nonshared.a 5/96B not
// yet tomled, libgcc.a/libsupc++.a 0) and upstream source-dir
// dry-runs (zlib 29/-O3, libqrencode 32/-O2, librtmp 56/-O2,
// paho-mqtt-c 156/-O3 -fPIC -- all already LIBRARY; paho.mqtt.cpp
// source-dir 0 new this run) touch none of this TU's bound VAs
// beyond its existing LIBRARY rows. Do not hand-edit toml.
// Verified against pinned upstream
// headers (callback/token/ssl_options/
// connect_options/create_options/
// properties/async_client) and stock disasm.
//
// TU layout (consolidated): paho-mqtt-cpp 1.2, one class block per
// original class layout, definitions in VA order within each block:
// callback 0x00042fd8..0x00043010 (D2/D0 share one body, pinned first),
// token getters 0x00375a7c..0x00375a8c then ~token 0x003763c8 then
// on_failure/on_success 0x0037d5d8..0x0037e3f0, ssl_options 0x0037c198
// (class must precede connect_options, which embeds it; its VA
// therefore precedes the connect setters -- class-block, not global,
// VA order, cf. lib_batch9_mqttpp.cpp), connect_options setters
// 0x003772dc..0x00377598, response_options 0x0037b3f8, property
// 0x0037b110..0x0037b128, properties 0x0037b168, create_options
// 0x003792f8, async_client 0x003754ac..0x00375b28. Exception:
// async_client::is_connected @0x0004303c stays with the async_client
// block (needs its complete layout) though its VA is callback-adjacent.
// Companion ssl/connect string setters (0x003775a4..0x0037c19c) stay in
// lib_batch9_mqttpp.cpp: that TU is class-owned (create_options/
// ssl_options/connect_options sections, 11 LIBRARY rows) and this TU
// only backs its layouts (connect_options ssl_ @+0xb8, ssl_options
// enableServerCertAuth_ @+0x1c); folding it in would be a rehome of
// those 11 rows, not a plain move. Both TUs share
// -O2 -std=gnu++11 -fno-exceptions. Bodies unchanged.
// ~token 0x003763c8: body below carries ADDRESS/SYMBOL annotations
// and byte-matches RELOC 18/18B, but its rebrew-functions.toml row
// stays a file-less LIBRARY row (no file binding): match-lib
// created the row named by the
// mangled symbol (_ZN4mqtt5tokenD0Ev, note "paho-mqtt-cpp 1.2.0";
// bound sibling rows here carry "paho-mqtt-cpp 1.2"),
// and `rebrew source register` refuses it ("names
// '_ZN4mqtt5tokenD0Ev'; use source rename", re-verified 2026-12-14
// rebrew 6.154.0) while rename rejects the demangled
// mqtt::token::~token name the sibling rows carry. Rebind probe:
// `source binding rebind 0x003763c8 <this file> --name
// "mqtt::token::~token" --symbol _ZN4mqtt5tokenD0Ev --dry-run`
// fails "must compile one unambiguous definition" (preprocessed
// finder cannot resolve the dtor spelling) before the discovery-
// roots check sibling rows hit; row also carries upstream
// -O3 -DNDEBUG -fPIC -std=c++11 -DOPENSSL cflags vs this TU's
// -O2 -std=gnu++11 -fno-exceptions, so it must not merge with
// lib_batch9_mqttpp.cpp rows until a mangled-symbol binding path
// exists (toml-owner work, never by hand-edit).
// The D1/D2 alias @0x00376350 (120B per symtab) does NOT share
// this 18B D0 body (see token class note); do not add a second
// anchor for D0 here, and D1/D2 stays unrecovered in this TU.
struct MQTTAsync_failureData;
struct MQTTAsync_failureData5;
struct MQTTAsync_successData;
struct MQTTAsync_successData5;
struct MQTTProperty {
    // Pinned paho-mqtt-c MQTTProperty: identifier + union whose widest
    // member is two MQTTLenString (16B) = 20B total. The 20B stride is
    // load-bearing: properties(initializer_list) advances 20B/element
    // in stock @0x0037b174 (adds r4,#20; end = size*20). Union payload
    // (string/binary/etc.) is accessed only by word copies in this TU,
    // so it stays word storage -- no member name is invented for it.
    uint32_t identifier;     // +0x00 (MQTTPropertyCode)
    uint32_t valueWords[4];  // +0x04..+0x13 (union, widest 16B)
};
struct MQTTProperties {
    // Pinned paho-mqtt-c MQTTProperties, canonical sibling view in
    // lib_batch9_mqttpp.cpp:56 (count/max_count/length/array; ctor
    // @0x0037b168 zeroes all four,
    // _ZN4mqtt10properties13DFLT_C_STRUCTE 16B @0x62853c sec15).
    uint32_t count;      // +0x00
    uint32_t max_count;  // +0x04
    uint32_t length;     // +0x08
    void *array;         // +0x0c (MQTTProperty*)
};

extern "C" int MQTTAsync_isConnected(void *handle);

namespace mqtt {

class message;
class delivery_token;
class iasync_client;
class string_collection;
class iaction_listener;

class callback {
public:
    virtual ~callback();
    virtual void connected(const std::string &cause);
    virtual void connection_lost(const std::string &cause);
    virtual void message_arrived(std::shared_ptr<const message> msg);
    virtual void delivery_complete(std::shared_ptr<delivery_token> tok);
};

// ADDRESS: FIRMWAREEXE 0x00042fd8
// SYMBOL: _ZN4mqtt8callbackD2Ev
// ADDRESS: FIRMWAREEXE 0x00043010
// SYMBOL: _ZN4mqtt8callbackD0Ev
mqtt::callback::~callback() {}

// ADDRESS: FIRMWAREEXE 0x00042fdc
// SYMBOL: _ZN4mqtt8callback9connectedERKSs
void mqtt::callback::connected(const std::string &) {}

// ADDRESS: FIRMWAREEXE 0x00042fe0
// SYMBOL: _ZN4mqtt8callback15connection_lostERKSs
void mqtt::callback::connection_lost(const std::string &) {}

// ADDRESS: FIRMWAREEXE 0x00042fe4
// SYMBOL: _ZN4mqtt8callback15message_arrivedESt10shared_ptrIKNS_7messageEE
void mqtt::callback::message_arrived(std::shared_ptr<const message>) {}

// ADDRESS: FIRMWAREEXE 0x00042fe8
// SYMBOL: _ZN4mqtt8callback17delivery_completeESt10shared_ptrINS_14delivery_tokenEE
void mqtt::callback::delivery_complete(std::shared_ptr<delivery_token>) {}

class token {
public:
    virtual ~token();
    // Virtual order per stock _ZTVN4mqtt5tokenE @0x69e990 (64B,
    // .data.rel.ro; slots 0/1 = D2/D0 (D2/D1 alias 120B @0x376350,
    // D0 18B @0x3763c8 per symtab -- distinct bodies, only the
    // empty D0 is anchored here), slots 2..13:
    // get_action_callback, get_client, get_message_id, get_topics,
    // get_user_context, is_complete, get_return_code,
    // set_action_callback, set_user_context, wait, try_wait, wait_for.
    // Only the four anchored getters below have recovered bodies here;
    // the rest are declared (undefined) to keep vtable slot order exact.
    virtual std::shared_ptr<iaction_listener> get_action_callback() const;
    virtual iasync_client *get_client() const;
    virtual int get_message_id() const;
    virtual std::shared_ptr<const string_collection> get_topics() const;
    virtual void *get_user_context() const;
    virtual bool is_complete() const;
    virtual int get_return_code() const;
    virtual void set_action_callback(iaction_listener &cb);
    virtual void set_user_context(void *ctx);
    virtual void wait();
    virtual bool try_wait();
    virtual void wait_for(long timeout);
    void on_failure(MQTTAsync_failureData *rsp);
    void on_failure5(MQTTAsync_failureData5 *rsp);
    void on_success(MQTTAsync_successData *rsp);
    void on_success5(MQTTAsync_successData5 *rsp);
    static void on_failure(void *context, MQTTAsync_failureData *rsp);
    static void on_failure5(void *context, MQTTAsync_failureData5 *rsp);
    static void on_success(void *context, MQTTAsync_successData *rsp);
    static void on_success5(void *context, MQTTAsync_successData5 *rsp);
private:
    // Offsets verified by getters: get_client ldr [r0,#0x54] @0x00375a7c,
    // get_return_code ldr [r0,#0x58] @0x00375a8c, get_message_id
    // ldr [r0,#0x64] @0x00375a80, is_complete ldrb [r0,#0x7c] @0x00375a84.
    // Interior slots typed per pinned upstream token.h member order
    // (lock_, cond_, type_, cli_, rc_, reasonCode_, errMsg_, msgId_,
    // topics_, userContext_, listener_, nExpected_, complete_):
    // the forced offsets 0x50 (type_ int), 0x5c (reasonCode_ int),
    // 0x60 (errMsg_ string 4B), 0x68 (topics_ shared_ptr 8B),
    // 0x70 (userContext_ void*), 0x74 (listener_ iaction_listener*),
    // 0x78 (nExpected_ size_t) follow from the anchored neighbours;
    // lock_/cond_ (+0x04..+0x4f) now typed per pinned upstream
    // token.h order: mutable std::mutex lock_ (24B, +0x04) then
    // mutable std::condition_variable cond_ (48B, +0x1c), summing to
    // the evidenced 0x4c span so type_ stays at +0x50. Sizes
    // measured with Linaro 4.9.4 libstdc++ (static_assert probe);
    // getters below touch cli_/rc_/msgId_/complete_ only, so
    // codegen is unchanged (verified RELOC/EXACT by rebrew test).
    mutable std::mutex lock_;              // +0x04 (24B)
    mutable std::condition_variable cond_; // +0x1c (48B)
    int type_;                // +0x50 (token::Type)
    iasync_client *cli_;    // +0x54
    int rc_;                // +0x58
    int reasonCode_;        // +0x5c
    std::string errMsg_;    // +0x60 (4B pre-dual-ABI string)
    int msgId_;             // +0x64
    std::shared_ptr<const string_collection> topics_; // +0x68 (8B)
    void *userContext_;     // +0x70
    iaction_listener *listener_; // +0x74
    size_t nExpected_;      // +0x78
    bool complete_;         // +0x7c
};

// ADDRESS: FIRMWAREEXE 0x00375a7c
// SYMBOL: _ZNK4mqtt5token10get_clientEv
iasync_client *mqtt::token::get_client() const { return cli_; }

// ADDRESS: FIRMWAREEXE 0x00375a80
// SYMBOL: _ZNK4mqtt5token14get_message_idEv
int mqtt::token::get_message_id() const { return msgId_; }

// ADDRESS: FIRMWAREEXE 0x00375a84
// SYMBOL: _ZNK4mqtt5token11is_completeEv
bool mqtt::token::is_complete() const { return complete_; }

// ADDRESS: FIRMWAREEXE 0x00375a8c
// SYMBOL: _ZNK4mqtt5token15get_return_codeEv
int mqtt::token::get_return_code() const { return rc_; }

// ADDRESS: FIRMWAREEXE 0x003763c8
// SYMBOL: _ZN4mqtt5tokenD0Ev
mqtt::token::~token() {}

// ADDRESS: FIRMWAREEXE 0x0037d5d8
// SYMBOL: _ZN4mqtt5token10on_failureEPvP21MQTTAsync_failureData
void mqtt::token::on_failure(void *context, MQTTAsync_failureData *rsp)
{
    if (context)
        static_cast<token *>(context)->on_failure(rsp);
}

// ADDRESS: FIRMWAREEXE 0x0037d73c
// SYMBOL: _ZN4mqtt5token11on_failure5EPvP22MQTTAsync_failureData5
void mqtt::token::on_failure5(void *context, MQTTAsync_failureData5 *rsp)
{
    if (context)
        static_cast<token *>(context)->on_failure5(rsp);
}

// ADDRESS: FIRMWAREEXE 0x0037e044
// SYMBOL: _ZN4mqtt5token10on_successEPvP21MQTTAsync_successData
void mqtt::token::on_success(void *context, MQTTAsync_successData *rsp)
{
    if (context)
        static_cast<token *>(context)->on_success(rsp);
}

// ADDRESS: FIRMWAREEXE 0x0037e3f0
// SYMBOL: _ZN4mqtt5token11on_success5EPvP22MQTTAsync_successData5
void mqtt::token::on_success5(void *context, MQTTAsync_successData5 *rsp)
{
    if (context)
        static_cast<token *>(context)->on_success5(rsp);
}

class ssl_options {
public:
    ssl_options &operator=(const ssl_options &rhs);
    void set_enable_server_cert_auth(bool enable);
private:
    // Full pinned MQTTAsync_SSLOptions (paho-mqtt-c 1.3.13,
    // struct_version 5, sizeof 0x48): opts_ head struct_id[4]
    // +0x00, struct_version +0x04, trustStore/keyStore/
    // privateKey/privateKeyPassword/enabledCipherSuites char* slots
    // +0x08..+0x18, enableServerCertAuth int +0x1c (setter here
    // stores at +0x1c), sslVersion +0x20, verify +0x24, CApath
    // +0x28, ssl_error_cb/context +0x2c/+0x30, ssl_psk_cb/context
    // +0x34/+0x38, disableDefaultTrustStore +0x3c, protos +0x40,
    // protos_len +0x44. Tail verified against
    // lib_batch9_mqttpp.cpp ssl_options (same 0x48 total,
    // trustStore_ string at +0x48) and stock ssl copy
    // @0x37bdcc (movs r2,#0x48; memcpy from +0x48). Former head-only
    // projection was 0x20, truncating every connect_options
    // set_ssl copy; appended tail is unaccessed here, so codegen
    // for set_enable_server_cert_auth/set_ssl is unchanged.
    char struct_id[4];       // +0x00 "MQTS"
    int struct_version;      // +0x04
    const char *trustStore;  // +0x08
    const char *keyStore;    // +0x0c
    const char *privateKey;  // +0x10
    const char *privateKeyPassword; // +0x14
    const char *enabledCipherSuites; // +0x18
    int enableServerCertAuth_; // +0x1c
    int sslVersion;          // +0x20
    int verify;              // +0x24
    const char *CApath;      // +0x28
    void *ssl_error_cb;      // +0x2c (v>=3 ERR_print_errors_cb)
    void *ssl_error_context; // +0x30 (v>=3)
    void *ssl_psk_cb;        // +0x34 (v>=4 TLS-PSK callback)
    void *ssl_psk_context;   // +0x38 (v>=4)
    int disableDefaultTrustStore; // +0x3c (v>=4)
    const unsigned char *protos;  // +0x40 (v>=5 ALPN)
    unsigned int protos_len;      // +0x44 (v>=5)
};

// ADDRESS: FIRMWAREEXE 0x0037c198
// SYMBOL: _ZN4mqtt11ssl_options27set_enable_server_cert_authEb
void mqtt::ssl_options::set_enable_server_cert_auth(bool enable)
{
    enableServerCertAuth_ = enable ? 1 : 0;
}

class connect_options {
public:
    void set_clean_session(bool cleanSession);
    void set_clean_start(bool cleanStart);
    void set_automatic_reconnect(int minRetryInterval, int maxRetryInterval);
    void set_mqtt_version(int mqttVersion);
    void set_ssl(const ssl_options &ssl);
    void set_ssl(ssl_options &&ssl);
private:
    // opts_ projection per pinned MQTTAsync_connectOptions (paho-c
    // order): struct_id/struct_version/keepAliveInterval head, then
    // cleansession/maxInflight/will/username/password/connectTimeout/
    // retryInterval/ssl/onSuccess/onFailure/context/serverURIcount/
    // serverURIs -- offsets forced by the anchored cleansession_
    // (+0x0c) and mqttVersion_ (+0x40) stores.
    char struct_id[4];      // +0x00 "MQTC"
    int struct_version;     // +0x04
    int keepAliveInterval;  // +0x08
    int cleansession_;      // +0x0c (lib_batch9_mqttpp.cpp:147)
    int maxInflight;        // +0x10
    void *willPtr_;         // +0x14 (lib_batch9 set_will str [r4,#20])
    const char *userNamePtr_;   // +0x18 (lib_batch9 update_c_struct)
    const char *passwordPtr_;   // +0x1c (lib_batch9 update_c_struct)
    int connectTimeout;     // +0x20
    int retryInterval;      // +0x24 (update_c_struct's int at +0x24;
                            // formerly misnamed serversPtr_ -- the C
                            // serverURIs pointer slot is at +0x3c)
    ssl_options *ssl_ptr_;  // +0x28
    void *onSuccess;        // +0x2c
    void *onFailure;        // +0x30
    void *context;          // +0x34
    int serverURIcount;     // +0x38
    void *serverURIs;       // +0x3c (char* const*)
    int mqttVersion_;       // +0x40
    int automaticReconnect_; // +0x44
    int minRetryInterval_;  // +0x48
    int maxRetryInterval_;  // +0x4c
    int binarypwd_len;      // +0x50
    const void *binarypwd_data; // +0x54
    int cleanstart_;        // +0x58 (set_clean_start strgt [r0,#0x58] @0x00377310)
    // +0x5c..+0xb7 per canonical lib_batch9_mqttpp.cpp
    // connect_options / pinned MQTTAsync_connectOptions tail order
    // (connectProperties, willProperties, onSuccess5, onFailure5,
    // httpHeaders, httpProxy, httpsProxy): connectProperties_ +0x5c
    // (&props_.c_struct() str [r4,#0x5c] @0x3775b4), willProperties_
    // +0x60 (set_will conditional str [r4,#0x60] @0x377152:
    // ldr.w r3,[r4,#0xa8]; str r3,[r4,#0x60] -- +0xa8 is will_
    // +0x30 props_ inside the +0x78 will_), onSuccess5_ +0x64,
    // onFailure5_ +0x68, httpHeadersPtr_ +0x6c, httpProxyPtr_ +0x70
    // (str [r4,#0x70] @0x3775ee), httpsProxyPtr_ +0x74
    // (str [r4,#0x74] @0x37760e). Former spellings misplaced
    // willProperties_ at +0x64 and named +0x60 willOptionsPtr_ (no
    // such member in pinned connect_options.h); corrected offsets
    // are codegen-neutral here (unaccessed, anchored slots fixed),
    // verified by rebrew test. will_ is the nested will_options
    // projection (lib_batch9: opts_ 0x20 + topic_/payload_ shared_ptr
    // pairs +0x20..+0x2c + props_ at +0x30, sizeof 0x40), formerly
    // raw bytes; typed span is identical, so ssl_ stays at +0xb8.
    MQTTProperties *connectProperties_; // +0x5c
    MQTTProperties *willProperties_;    // +0x60
    void *onSuccess5_;       // +0x64 (MQTTAsync_onSuccess5*)
    void *onFailure5_;       // +0x68 (MQTTAsync_onFailure5*)
    const void *httpHeadersPtr_;  // +0x6c (MQTTAsync_nameValue* array)
    const char *httpProxyPtr_;  // +0x70
    const char *httpsProxyPtr_; // +0x74
    struct {
        char struct_id[4];        // +0x78 "MQTW"
        int struct_version;       // +0x7c
        const char *topicName;    // +0x80
        const char *message;      // +0x84
        int retained;             // +0x88
        int qos;                  // +0x8c
        int payload_len;          // +0x90 (payload.len)
        const void *payload_data; // +0x94 (payload.data)
        void *topicPtr;           // +0x98 string_ref shared_ptr ptr
        void *topicCtrl;          // +0x9c
        void *payloadPtr;         // +0xa0 binary_ref shared_ptr ptr
        void *payloadCtrl;        // +0xa4
        MQTTProperties props_;    // +0xa8 (16B -> +0xb8)
    } will_;                      // +0x78..+0xb7 (sizeof 0x40)
    ssl_options ssl_;         // +0xb8 (set_ssl: add.w r5,r0,#0xb8 @0x003772dc)
};

// ADDRESS: FIRMWAREEXE 0x003772dc
// SYMBOL: _ZN4mqtt15connect_options7set_sslERKNS_11ssl_optionsE
void mqtt::connect_options::set_ssl(const ssl_options &ssl)
{
    ssl_ = ssl;
    ssl_ptr_ = &ssl_;
}

// ADDRESS: FIRMWAREEXE 0x003772f0
// SYMBOL: _ZN4mqtt15connect_options7set_sslEONS_11ssl_optionsE
void mqtt::connect_options::set_ssl(ssl_options &&ssl)
{
    ssl_ = ssl;
    ssl_ptr_ = &ssl_;
}

// ADDRESS: FIRMWAREEXE 0x00377304
// SYMBOL: _ZN4mqtt15connect_options17set_clean_sessionEb
void mqtt::connect_options::set_clean_session(bool cleanSession)
{
    if (mqttVersion_ <= 4)
        cleansession_ = cleanSession ? 1 : 0;
}

// ADDRESS: FIRMWAREEXE 0x00377310
// SYMBOL: _ZN4mqtt15connect_options15set_clean_startEb
void mqtt::connect_options::set_clean_start(bool cleanStart)
{
    if (mqttVersion_ > 4)
        cleanstart_ = cleanStart ? 1 : 0;
}

// ADDRESS: FIRMWAREEXE 0x00377588
// SYMBOL: _ZN4mqtt15connect_options16set_mqtt_versionEi
void mqtt::connect_options::set_mqtt_version(int mqttVersion)
{
    mqttVersion_ = mqttVersion;
    if (mqttVersion <= 4)
        cleanstart_ = 0;
    else
        cleansession_ = 0;
}

// ADDRESS: FIRMWAREEXE 0x00377598
// SYMBOL: _ZN4mqtt15connect_options23set_automatic_reconnectEii
void mqtt::connect_options::set_automatic_reconnect(int minRetryInterval, int maxRetryInterval)
{
    automaticReconnect_ = 1;
    minRetryInterval_ = minRetryInterval;
    maxRetryInterval_ = maxRetryInterval;
}

class subscribe_options {
public:
    // Pinned paho-c MQTTSubscribe_options: struct_id[4] +0x00,
    // struct_version +0x04, noLocal +0x08, retainAsPublished +0x09,
    // retainHandling +0x0a (12B total; words only as storage before).
    char struct_id[4];      // +0x00 "MQSO"
    int struct_version;     // +0x04
    uint8_t noLocal;        // +0x08
    uint8_t retainAsPublished; // +0x09
    uint8_t retainHandling; // +0x0a
    uint8_t pad0b;          // +0x0b
};

class response_options {
public:
    void set_subscribe_options(const subscribe_options &opts);
private:
    // opts_ = MQTTAsync_responseOptions (pinned paho-c order:
    // struct_id/struct_version/onSuccess/onFailure/context/token/
    // onSuccess5/onFailure5/properties) + tok_/props_ before
    // subOpts_ per pinned response_options.h member order
    // (opts_, tok_ weak_ptr 8B, props_ 16B). subscribeOptions
    // slot at opts_+0x30 anchors subOpts_ at +0x30 (setter copies
    // 12B there); split sums to the former pad0_[0x30], unaccessed
    // here except the copy, so codegen unchanged.
    char struct_id[4];      // +0x00 "MQTR"
    int struct_version;     // +0x04
    void *onSuccess;        // +0x08
    void *onFailure;        // +0x0c
    void *context;          // +0x10
    void *token;            // +0x14
    void *onSuccess5;       // +0x18
    void *onFailure5;       // +0x1c
    MQTTProperties properties; // +0x20 (16B -> +0x30)
    subscribe_options subOpts_; // +0x30 (opts_.subscribeOptions)
};

// ADDRESS: FIRMWAREEXE 0x0037b3f8
// SYMBOL: _ZN4mqtt16response_options21set_subscribe_optionsERKNS_17subscribe_optionsE
void mqtt::response_options::set_subscribe_options(const subscribe_options &opts)
{
    subOpts_ = opts;
}

class property {
public:
    property(const MQTTProperty &cprop);
    property(const property &other);
    property &operator=(const property &rhs);
private:
    void copy(const MQTTProperty &cprop);
    MQTTProperty prop_;
};

// ADDRESS: FIRMWAREEXE 0x0037b110
// SYMBOL: _ZN4mqtt8propertyC2ERK12MQTTProperty
mqtt::property::property(const MQTTProperty &cprop)
{
    copy(cprop);
}

// ADDRESS: FIRMWAREEXE 0x0037b11c
// SYMBOL: _ZN4mqtt8propertyC2ERKS0_
mqtt::property::property(const property &other)
{
    copy(other.prop_);
}

// ADDRESS: FIRMWAREEXE 0x0037b128
// SYMBOL: _ZN4mqtt8propertyaSERKS0_
mqtt::property &mqtt::property::operator=(const mqtt::property &rhs)
{
    if (&rhs != this)
        copy(rhs.prop_);
    return *this;
}

class properties {
public:
    properties();
private:
    MQTTProperties props_;
};

// ADDRESS: FIRMWAREEXE 0x0037b168
// SYMBOL: _ZN4mqtt10propertiesC2Ev
mqtt::properties::properties()
{
    props_.count = 0;
    props_.max_count = 0;
    props_.length = 0;
    props_.array = 0;
}

class create_options {
public:
    create_options();
    create_options(int mqttVersion);
private:
    // opts_ = MQTTAsync_createOptions (pinned paho-c, cf. the full
    // projection in lib_batch9_mqttpp.cpp): struct_id/struct_version/
    // sendWhileDisconnected/maxBufferedMessages head; the int ctor
    // stores at +0x10, which is MQTTVersion -- stock disasm
    // @0x00379302: str r5,[r4,#16].
    char struct_id[4];        // +0x00 "MQCO"
    int struct_version;       // +0x04
    int sendWhileDisconnected; // +0x08
    int maxBufferedMessages;  // +0x0c
    int MQTTVersion_; // +0x10
    // Trailing pinned fields (MQTTAsync_createOptions v2:
    // allowDisconnectedSendAtAnyTime +0x14, deleteOldestMessages
    // +0x18, restoreMessages +0x1c, persistQoS0 +0x20; sizeof 0x24
    // per lib_batch9_mqttpp.cpp projection + initializer
    // {MQCO,2,0,100,version,0,0,1,1}). Unaccessed here, so the
    // delegating-ctor store at +0x10 is unchanged.
    int allowDisconnectedSendAtAnyTime; // +0x14
    int deleteOldestMessages;           // +0x18
    int restoreMessages;                // +0x1c
    int persistQoS0;                    // +0x20
};

// ADDRESS: FIRMWAREEXE 0x003792f8
// SYMBOL: _ZN4mqtt14create_optionsC2Ei
mqtt::create_options::create_options(int mqttVersion)
    : create_options()
{
    MQTTVersion_ = mqttVersion;
}

// Virtual base as in stock (_ZTTN4mqtt12async_clientE): it makes D1 and D2
// separate functions, and D0 @0x003754ac calls D1 @0x003753b4.
class iasync_client {
public:
    virtual void remove_token(token *tok) = 0;
    virtual ~iasync_client() {}
};

class async_client : public virtual iasync_client {
public:
    virtual void remove_token(token *tok);
    // Only D0 is anchored in this TU (@0x003754ac); upstream paho
    // async_client (1.2) declares connect/disconnect/publish/subscribe
    // etc. virtuals after the dtor, so this minimal spine emits a
    // truncated vtable vs stock _ZTVN4mqtt12async_clientE (332B,
    // .data.rel.ro @0x69e7a8; primary address point @+0xa4 (vptr
    // 0x69e84c): slot0 remove_token(token*) @0x3737b0,
    // slot1 D1 @0x3753b4, slot2 D0 @0x3754ac, slot3 connect(),
    // ... slot17 is_connected @0x0004303c (+0x44 from vptr),
    // _ZTTN4mqtt12async_clientE @0x69e7a0 both entries 0x69e84c;
    // secondary iasync_client subtable occupies +0x00..+0x9f).
    // No virtual call in this TU goes through async_client
    // (is_connected is called directly here, getters read members),
    // so codegen here is unaffected; declaring the full slot spine
    // (all iasync_client slots) belongs to the
    // qt-and-types owner -- do not invent slots beyond _ZTV evidence.
    virtual ~async_client();
    std::string get_server_uri() const;
    std::string get_client_id() const;
    bool is_connected() const;
private:
    // Stock offsets (firmwareExe disasm): cli_ ldr [r0,#28]
    // @0x004303e (is_connected), serverURI_ adds r1,#32
    // @0x00375afa, clientId_ adds r1,#36 @0x00375b2a. Pinned
    // upstream async_client.h order is lock_, cli_, serverURI_,
    // clientId_: mutable std::mutex lock_ (24B) at +0x04 lands
    // cli_ at +0x1c exactly, replacing the former pad0_[0x18]
    // (same span; getters/is_connected codegen unchanged,
    // verified by rebrew test). Do not widen -- that
    // double-counts vptr.
    mutable std::mutex lock_; // +0x04 (24B)
    void *cli_;              // +0x1c (MQTTAsync)
    std::string serverURI_;  // +0x20
    std::string clientId_;   // +0x24
};

// ADDRESS: FIRMWAREEXE 0x003754ac
// SYMBOL: _ZN4mqtt12async_clientD0Ev
mqtt::async_client::~async_client() {}

// ADDRESS: FIRMWAREEXE 0x00375af8
// SYMBOL: _ZNK4mqtt12async_client14get_server_uriEv
std::string mqtt::async_client::get_server_uri() const { return serverURI_; }

// ADDRESS: FIRMWAREEXE 0x00375b28
// SYMBOL: _ZNK4mqtt12async_client13get_client_idEv
std::string mqtt::async_client::get_client_id() const { return clientId_; }

// VA note: 0x0004303c is callback-adjacent, but this definition needs
// the complete async_client layout above; kept with its class block.
// ADDRESS: FIRMWAREEXE 0x0004303c
// SYMBOL: _ZNK4mqtt12async_client12is_connectedEv
bool mqtt::async_client::is_connected() const { return MQTTAsync_isConnected(cli_) != 0; }

} // namespace mqtt
