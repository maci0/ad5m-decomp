#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <initializer_list>
#include <memory>
#include <utility>

extern "C" {
struct MQTTProperties {
    int count;
    int max_count;
    int length;
    void *array;
};

struct MQTTLenString {
    int len;
    char *data;
};

struct MQTTProperty {
    int identifier;
    union {
        int byte;
        unsigned short integer2;
        unsigned int integer4;
        MQTTLenString data;
        struct {
            MQTTLenString data;
            MQTTLenString value;
        } value;
    } value;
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

int MQTTProperties_add(MQTTProperties *props, const MQTTProperty *prop);
void MQTTProperties_free(MQTTProperties *props);
MQTTProperties MQTTProperties_copy(const MQTTProperties *props);
}

namespace mqtt {

class token;
typedef std::shared_ptr<token> token_ptr;

class property {
    MQTTProperty prop_;
public:
    const MQTTProperty& c_struct() const { return prop_; }
};

class properties {
    MQTTProperties props_;
public:
    properties();
    properties(const properties& other);
    properties(properties&& other) : props_(other.props_) {
        memset(&other.props_, 0, sizeof(MQTTProperties));
    }
    properties(std::initializer_list<property> props);
    ~properties() { ::MQTTProperties_free(&props_); }
    const MQTTProperties& c_struct() const { return props_; }
    properties& operator=(const properties& rhs);
    properties& operator=(properties&& rhs);
};

// ADDRESS: FIRMWAREEXE 0x0037b174
// SYMBOL: _ZN4mqtt10propertiesC1ESt16initializer_listINS_8propertyEE
properties::properties(std::initializer_list<property> props)
    : props_{0, 0, 0, nullptr}
{
    for (const auto& prop : props) {
        ::MQTTProperties_add(&props_, &prop.c_struct());
    }
}

class disconnect_options {
    MQTTAsync_disconnectOptions opts_;
    token_ptr tok_;
    properties props_;

    static const MQTTAsync_disconnectOptions DFLT_C_STRUCT;
    static const MQTTAsync_disconnectOptions DFLT_C_STRUCT5;

    void update_c_struct();

    explicit disconnect_options(const MQTTAsync_disconnectOptions& opts)
        : opts_(opts) {}

    friend class disconnect_options_builder;

public:
    disconnect_options();
    disconnect_options(const disconnect_options& opt);
    disconnect_options(disconnect_options&& opt);
    disconnect_options& operator=(const disconnect_options& opt);
    disconnect_options& operator=(disconnect_options&& opt);

    static disconnect_options v3() { return disconnect_options(DFLT_C_STRUCT); }
    static disconnect_options v5() { return disconnect_options(DFLT_C_STRUCT5); }
};

class disconnect_options_builder {
public:
    static disconnect_options v3() { return disconnect_options(disconnect_options::DFLT_C_STRUCT); }
    static disconnect_options v5() { return disconnect_options(disconnect_options::DFLT_C_STRUCT5); }
};

const MQTTAsync_disconnectOptions disconnect_options::DFLT_C_STRUCT = {
    {'M', 'Q', 'T', 'D'}, 0, 0, nullptr, nullptr, nullptr, {0, 0, 0, nullptr}, 0, nullptr, nullptr
};

const MQTTAsync_disconnectOptions disconnect_options::DFLT_C_STRUCT5 = {
    {'M', 'Q', 'T', 'D'}, 1, 0, nullptr, nullptr, nullptr, {0, 0, 0, nullptr}, 0, nullptr, nullptr
};

// ADDRESS: FIRMWAREEXE 0x00379324
// SYMBOL: _ZN4mqtt18disconnect_options15update_c_structEv
__attribute__((noinline))
void disconnect_options::update_c_struct()
{
    opts_.properties = props_.c_struct();
    opts_.context = tok_.get();
}

// ADDRESS: FIRMWAREEXE 0x00379648
// SYMBOL: _ZN4mqtt18disconnect_optionsC1Ev
disconnect_options::disconnect_options()
    : opts_(DFLT_C_STRUCT)
{
}

// ADDRESS: FIRMWAREEXE 0x0037968c
// SYMBOL: _ZN4mqtt18disconnect_optionsC1ERKS0_
disconnect_options::disconnect_options(const disconnect_options& opt)
    : opts_(opt.opts_), tok_(opt.tok_), props_(opt.props_)
{
    update_c_struct();
}

// ADDRESS: FIRMWAREEXE 0x00379714
// SYMBOL: _ZN4mqtt18disconnect_optionsC1EOS0_
disconnect_options::disconnect_options(disconnect_options&& opt)
    : opts_(opt.opts_), tok_(std::move(opt.tok_)), props_(std::move(opt.props_))
{
    update_c_struct();
}

// ADDRESS: FIRMWAREEXE 0x00379340
// SYMBOL: _ZN4mqtt18disconnect_optionsaSERKS0_
disconnect_options& disconnect_options::operator=(const disconnect_options& opt)
{
    opts_ = opt.opts_;
    tok_ = opt.tok_;
    props_ = opt.props_;
    update_c_struct();
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x00379444
// SYMBOL: _ZN4mqtt18disconnect_optionsaSEOS0_
disconnect_options& disconnect_options::operator=(disconnect_options&& opt)
{
    opts_ = opt.opts_;
    tok_ = std::move(opt.tok_);
    props_ = std::move(opt.props_);
    update_c_struct();
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x00379780
// SYMBOL: _ZN4mqtt18disconnect_options2v3Ev
static void _anchor_00379780() {}

// ADDRESS: FIRMWAREEXE 0x0037984c
// SYMBOL: _ZN4mqtt18disconnect_options2v5Ev
static void _anchor_0037984c() {}

// ADDRESS: FIRMWAREEXE 0x003797c4
// SYMBOL: _ZN4mqtt26disconnect_options_builder2v3Ev
static void _anchor_003797c4() {}

// ADDRESS: FIRMWAREEXE 0x00379808
// SYMBOL: _ZN4mqtt26disconnect_options_builder2v5Ev
static void _anchor_00379808() {}

__attribute__((used))
static void _anchor_mqtt_v3v5()
{
    static disconnect_options (* volatile p1)() = &disconnect_options::v3;
    static disconnect_options (* volatile p2)() = &disconnect_options::v5;
    static disconnect_options (* volatile p3)() = &disconnect_options_builder::v3;
    static disconnect_options (* volatile p4)() = &disconnect_options_builder::v5;
    (void)p1; (void)p2; (void)p3; (void)p4;
}

} // namespace mqtt
