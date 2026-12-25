// Wave 18: Json::FastWriter::~FastWriter, Json::Reader::~Reader, and
// std::deque<Json::Reader::ErrorInfo>::_M_destroy_data_aux.

#include <cstddef>
#include <deque>
#include <string>

namespace Json {

class Writer {
public:
    virtual ~Writer();
};

class FastWriter : public Writer {
public:
    virtual ~FastWriter();
    std::string document_;
    bool yamlCompatibilityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
};

FastWriter::~FastWriter() {}

class Reader {
public:
    struct Token {
        int type_;
        const char *start_;
        const char *end_;
    };
    struct ErrorInfo {
        Token token_;
        std::string message_;
        const char *extra_;
    };
    typedef std::deque<ErrorInfo> Errors;
    typedef std::deque<void *> Nodes;

    Nodes nodes_;
    Errors errors_;
    std::string document_;
    const char *begin_;
    const char *end_;
    const char *current_;
    const char *lastValueEnd_;
    void *lastValue_;
    std::string commentsBefore_;
    int features_;
    bool collectComments_;

    ~Reader();
};

Reader::~Reader() {}

} // namespace Json

// ADDRESS: FIRMWAREEXE 0x001d3428
// SYMBOL: _ZN4Json10FastWriterD1Ev
static void _anchor_001d3428() {}

// ADDRESS: FIRMWAREEXE 0x001d3494
// SYMBOL: _ZN4Json10FastWriterD0Ev
static void _anchor_001d3494() {}

// ADDRESS: FIRMWAREEXE 0x00044618
// SYMBOL: _ZN4Json6ReaderD1Ev
static void _anchor_00044618() {}

// ADDRESS: FIRMWAREEXE 0x000aa59c
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.17
static void _anchor_000aa59c() {}

// ADDRESS: FIRMWAREEXE 0x000b52f0
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.17
static void _anchor_000b52f0() {}

// ADDRESS: FIRMWAREEXE 0x0012ee5c
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.17
static void _anchor_0012ee5c() {}

// ADDRESS: FIRMWAREEXE 0x001d5718
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.17
static void _anchor_001d5718() {}

// ADDRESS: FIRMWAREEXE 0x001de980
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.17
static void _anchor_001de980() {}

// ADDRESS: FIRMWAREEXE 0x00243c0c
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.17
static void _anchor_00243c0c() {}

// ADDRESS: FIRMWAREEXE 0x00254d10
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.17
static void _anchor_00254d10() {}

// ADDRESS: FIRMWAREEXE 0x0025d554
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.17
static void _anchor_0025d554() {}
