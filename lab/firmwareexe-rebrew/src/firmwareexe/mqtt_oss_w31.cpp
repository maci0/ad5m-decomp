#include <cstdint>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <stdint.h>
#include <stddef.h>
#include <string>
#include <string.h>
#include <utility>
#include <vector>

extern "C" {
struct MQTTProperties {
    int count;
    int max_count;
    int length;
    void *array;
};

struct MQTTAsync_disconnectOptions {
    char struct_id[4];
    int struct_version;
    int timeout;
    void *onSuccess;
    void *onFailure;
    void *context;
    MQTTProperties properties;
    int reasonCode;
    void *onSuccess5;
    void *onFailure5;
};

void MQTTProperties_free(MQTTProperties *props);
}

namespace mqtt {

class token;
class delivery_token;
class message;
class callback;
class iaction_listener;
class connect_options;
class subscribe_options;
class string_collection;
template <typename T> class buffer_ref;

typedef std::shared_ptr<token> token_ptr;
typedef std::shared_ptr<delivery_token> delivery_token_ptr;
typedef std::shared_ptr<const message> const_message_ptr;
typedef std::shared_ptr<const string_collection> const_string_collection_ptr;

class properties {
    MQTTProperties props_;
public:
    properties();
    properties(const properties& other);
    ~properties() { ::MQTTProperties_free(&props_); }
    const MQTTProperties& c_struct() const { return props_; }
};

class disconnect_options {
    MQTTAsync_disconnectOptions opts_;
    token_ptr tok_;
    properties props_;

public:
    disconnect_options();
    // ADDRESS: FIRMWAREEXE 0x00043304
    // SYMBOL: _ZN4mqtt18disconnect_optionsD1Ev
    ~disconnect_options() {}
};

class iasync_client {
public:
    virtual void remove_token(token *tok) = 0;
    virtual ~iasync_client() {}
    virtual token_ptr connect() = 0;
    virtual token_ptr connect(connect_options options) = 0;
    virtual token_ptr connect(connect_options options, void *userContext, iaction_listener &cb) = 0;
    virtual token_ptr connect(void *userContext, iaction_listener &cb) = 0;
    virtual token_ptr reconnect() = 0;
    virtual token_ptr disconnect() = 0;
    virtual token_ptr disconnect(disconnect_options options) = 0;
    virtual token_ptr disconnect(int timeout) = 0;
    virtual token_ptr disconnect(int timeout, void *userContext, iaction_listener &cb) = 0;
    virtual token_ptr disconnect(void *userContext, iaction_listener &cb) = 0;
    virtual delivery_token_ptr get_pending_delivery_token(int msgID) const = 0;
    virtual std::vector<delivery_token_ptr> get_pending_delivery_tokens() const = 0;
    virtual std::string get_client_id() const = 0;
    virtual std::string get_server_uri() const = 0;
    virtual bool is_connected() const = 0;
    virtual delivery_token_ptr publish(buffer_ref<char> topic, const void *payload, size_t n, int qos, bool retained) = 0;
    virtual delivery_token_ptr publish(buffer_ref<char> topic, const void *payload, size_t n) = 0;
    virtual delivery_token_ptr publish(buffer_ref<char> topic, const void *payload, size_t n, int qos, bool retained, void *userContext, iaction_listener &cb) = 0;
    virtual delivery_token_ptr publish(buffer_ref<char> topic, buffer_ref<char> payload, int qos, bool retained) = 0;
    virtual delivery_token_ptr publish(buffer_ref<char> topic, buffer_ref<char> payload) = 0;
    virtual delivery_token_ptr publish(const_message_ptr msg) = 0;
    virtual delivery_token_ptr publish(const_message_ptr msg, void *userContext, iaction_listener &cb) = 0;
    virtual void set_callback(callback &cb) = 0;
    virtual void disable_callbacks() = 0;
    virtual token_ptr subscribe(const std::string &topicFilter, int qos, const subscribe_options &opts, const properties &props) = 0;
    virtual token_ptr subscribe(const std::string &topicFilter, int qos, void *userContext, iaction_listener &cb, const subscribe_options &opts, const properties &props) = 0;
    virtual token_ptr subscribe(const_string_collection_ptr topicFilters, const std::vector<int> &qos, const std::vector<subscribe_options> &opts, const properties &props) = 0;
    virtual token_ptr subscribe(const_string_collection_ptr topicFilters, const std::vector<int> &qos, void *userContext, iaction_listener &cb, const std::vector<subscribe_options> &opts, const properties &props) = 0;
    virtual token_ptr unsubscribe(const std::string &topicFilter, const properties &props) = 0;
    virtual token_ptr unsubscribe(const_string_collection_ptr topicFilters, const properties &props) = 0;
    virtual token_ptr unsubscribe(const_string_collection_ptr topicFilters, void *userContext, iaction_listener &cb, const properties &props) = 0;
    virtual token_ptr unsubscribe(const std::string &topicFilter, void *userContext, iaction_listener &cb, const properties &props) = 0;
    virtual void start_consuming() = 0;
    virtual void stop_consuming() = 0;
    virtual const_message_ptr consume_message() = 0;
    virtual bool try_consume_message(const_message_ptr *msg) = 0;
};

extern void _ext_remove_token(void *, token *);
extern void _ext_dtor(void *);
extern void _ext_set_callback(void *, callback &);
extern void _ext_start_consuming(void *);
extern void _ext_stop_consuming(void *);

class async_client : public virtual iasync_client {
public:
    // UNPROMOTED: 0x00373958
    // UNPROMOTED_SYMBOL: _ZTv0_n12_N4mqtt12async_client12remove_tokenEPNS_5tokenE
    void remove_token(token *tok) override;

    // UNPROMOTED: 0x003754a0
    // UNPROMOTED_SYMBOL: _ZTv0_n16_N4mqtt12async_clientD1Ev
    ~async_client() override;

    // ADDRESS: FIRMWAREEXE 0x00043388
    // SYMBOL: _ZN4mqtt12async_client10disconnectEv
    // ADDRESS: FIRMWAREEXE 0x00043430
    // SYMBOL: _ZTv0_n40_N4mqtt12async_client10disconnectEv
    token_ptr disconnect() override {
        return disconnect(disconnect_options());
    }
    token_ptr disconnect(disconnect_options options) override;

    // UNPROMOTED: 0x00372178
    // UNPROMOTED_SYMBOL: _ZTv0_n108_N4mqtt12async_client12set_callbackERNS_8callbackE
    void set_callback(callback &cb) override;

    // UNPROMOTED: 0x00375a70
    // UNPROMOTED_SYMBOL: _ZTv0_n148_N4mqtt12async_client15start_consumingEv
    void start_consuming() override;

    // UNPROMOTED: 0x003753a8
    // UNPROMOTED_SYMBOL: _ZTv0_n152_N4mqtt12async_client14stop_consumingEv
    void stop_consuming() override;
};

__attribute__((noinline))
void async_client::remove_token(token *tok) { _ext_remove_token(this, tok); }
__attribute__((noinline))
async_client::~async_client() { _ext_dtor(this); _ext_dtor(this); }
__attribute__((noinline))
void async_client::set_callback(callback &cb) { _ext_set_callback(this, cb); }
__attribute__((noinline))
void async_client::start_consuming() { _ext_start_consuming(this); }
__attribute__((noinline))
void async_client::stop_consuming() { _ext_stop_consuming(this); }

} // namespace mqtt

namespace AlibabaCloud {
namespace OSS {

struct caseInsensitiveLess {
    bool operator()(const std::string &lhs, const std::string &rhs) const;
};
typedef std::map<std::string, std::string, caseInsensitiveLess> HeaderCollection;
typedef std::function<std::shared_ptr<std::iostream>()> IOStreamFactory;

class TransferProgress {
public:
    std::function<void(size_t, int64_t, int64_t, void *)> Handler; // +0x00 (16B)
    void *UserData;                                                // +0x10
};

class ServiceRequest {
public:
    virtual ~ServiceRequest() = 0;

protected:
    int m_flags;                             // +0x04
    std::string m_path;                      // +0x08
    IOStreamFactory m_responseStreamFactory; // +0x0c (16B)
    TransferProgress m_transferProgress;     // +0x1c (20B)
};

inline ServiceRequest::~ServiceRequest() {}

class OssRequest : public ServiceRequest {
public:
    virtual ~OssRequest() {}

protected:
    std::string m_bucket; // +0x30
    std::string m_key;    // +0x34
};

class OssObjectRequest : public OssRequest {
public:
    virtual ~OssObjectRequest();

protected:
    int m_requestPayer;      // +0x38
    std::string m_versionId; // +0x3c
};

class DeleteObjectRequest : public OssObjectRequest {
public:
    virtual ~DeleteObjectRequest();
};

class ListObjectsRequest : public OssRequest {
public:
    virtual ~ListObjectsRequest();

private:
    std::string m_delimiter;     // +0x38
    int m_delimiterIsSet;        // +0x3c
    std::string m_marker;        // +0x40
    uint32_t m_pad44[3];         // +0x44..+0x4f
    std::string m_prefix;        // +0x50
    int m_prefixIsSet;           // +0x54
    std::string m_encodingType;  // +0x58
};

class PutObjectRequest : public OssObjectRequest {
public:
    virtual ~PutObjectRequest();

private:
    std::shared_ptr<std::iostream> m_content; // +0x40 (8B; _M_pi at +0x44)
    HeaderCollection m_headers;               // +0x48 (24B)
    HeaderCollection m_userMeta;              // +0x60 (24B)
};

// UNPROMOTED: 0x001d157c
// UNPROMOTED_SYMBOL: _ZN12AlibabaCloud3OSS16OssObjectRequestD0Ev
OssObjectRequest::~OssObjectRequest() {}

// UNPROMOTED: 0x001d07d0
// UNPROMOTED_SYMBOL: _ZN12AlibabaCloud3OSS19DeleteObjectRequestD0Ev
DeleteObjectRequest::~DeleteObjectRequest() {}

// UNPROMOTED: 0x001d3274
// UNPROMOTED_SYMBOL: _ZN12AlibabaCloud3OSS18ListObjectsRequestD2Ev
// UNPROMOTED: 0x001d3348
// UNPROMOTED_SYMBOL: _ZN12AlibabaCloud3OSS18ListObjectsRequestD0Ev
ListObjectsRequest::~ListObjectsRequest() {}

// UNPROMOTED: 0x001d3504
// UNPROMOTED_SYMBOL: _ZN12AlibabaCloud3OSS16PutObjectRequestD1Ev
// UNPROMOTED: 0x001d3628
// UNPROMOTED_SYMBOL: _ZN12AlibabaCloud3OSS16PutObjectRequestD0Ev
PutObjectRequest::~PutObjectRequest() {}

} // namespace OSS
} // namespace AlibabaCloud
