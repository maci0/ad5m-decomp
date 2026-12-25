#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace AlibabaCloud {
namespace OSS {

class OssResult {
public:
    virtual ~OssResult() {}

protected:
    bool m_parseDone;        // +0x04
    std::string m_requestId; // +0x08
};

struct ObjectSummary {
    std::string key;          // +0x00
    std::string eTag;         // +0x04
    uint64_t size;            // +0x08
    std::string lastModified; // +0x10
    std::string storageClass; // +0x14
    std::string type;         // +0x18
    std::string ownerId;      // +0x1c
    std::string ownerName;    // +0x20
    uint32_t pad24;           // +0x24
}; // 0x28 = 40B

class ListObjectsResult : public OssResult {
public:
#ifdef LIST_OBJECTS_D0
    virtual ~ListObjectsResult() {}
    virtual void _key();
#else
    virtual ~ListObjectsResult();
#endif

private:
    std::string m_name;                      // +0x0c
    std::string m_prefix;                    // +0x10
    std::string m_marker;                    // +0x14
    std::string m_nextMarker;                // +0x18
    std::string m_delimiter;                 // +0x1c
    std::string m_encodingType;              // +0x20
    uint32_t m_pad24[2];                     // +0x24..+0x2b
    std::vector<std::string> m_commonPrefix; // +0x2c (12B)
    std::vector<ObjectSummary> m_objects;    // +0x38 (12B)
};

class ClientConfiguration {
public:
    ~ClientConfiguration();

private:
    std::string m_userAgent;                // +0x00
    uint32_t m_pad04[4];                    // +0x04..+0x13
    std::shared_ptr<void> m_sp14;           // +0x14 (8B; _M_pi at +0x18)
    uint32_t m_pad1c;                       // +0x1c
    std::string m_proxyHost;                // +0x20
    uint32_t m_pad24;                       // +0x24
    std::string m_proxyUserName;            // +0x28
    std::string m_proxyPassword;            // +0x2c
    uint32_t m_pad30;                       // +0x30
    std::string m_caPath;                   // +0x34
    std::string m_caFile;                   // +0x38
    uint32_t m_pad3c;                       // +0x3c
    std::shared_ptr<void> m_sp40;           // +0x40 (8B; _M_pi at +0x44)
    std::shared_ptr<void> m_sp48;           // +0x48 (8B; _M_pi at +0x4c)
    std::string m_s50;                      // +0x50
    std::shared_ptr<void> m_sp54;           // +0x54 (8B; _M_pi at +0x58)
    std::shared_ptr<void> m_sp5c;           // +0x5c (8B; _M_pi at +0x60)
};

#ifdef LIST_OBJECTS_D0
void ListObjectsResult::_key() {}
#else
// UNPROMOTED: FIRMWAREEXE 0x001d0a68
// UNPROMOTED_SYMBOL: _ZN12AlibabaCloud3OSS17ListObjectsResultD0Ev
ListObjectsResult::~ListObjectsResult() {}
#endif

// ADDRESS: FIRMWAREEXE 0x001d26d4
// SYMBOL: _ZN12AlibabaCloud3OSS19ClientConfigurationD1Ev
ClientConfiguration::~ClientConfiguration() {}

} // namespace OSS
} // namespace AlibabaCloud
