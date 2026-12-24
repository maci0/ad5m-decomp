#include <cstdint>
#include <string>
#include <vector>

namespace AlibabaCloud {
namespace OSS {

class OssResult {
public:
    virtual ~OssResult() {}

protected:
    bool m_parseDone;
    std::string m_requestId;
};

struct ObjectSummary {
    std::string key;
    std::string eTag;
    uint64_t size;
    std::string lastModified;
    std::string storageClass;
    std::string type;
    std::string ownerId;
    std::string ownerName;
    uint32_t pad24;
};

class ListObjectsResult : public OssResult {
public:
    virtual ~ListObjectsResult() {}
    virtual void _key();

private:
    std::string m_name;
    std::string m_prefix;
    std::string m_marker;
    std::string m_nextMarker;
    std::string m_delimiter;
    std::string m_encodingType;
    uint32_t m_pad24[2];
    std::vector<std::string> m_commonPrefix;
    std::vector<ObjectSummary> m_objects;
};

// ADDRESS: FIRMWAREEXE 0x001d0a68
// SYMBOL: _ZN12AlibabaCloud3OSS17ListObjectsResultD0Ev
void ListObjectsResult::_key() {}

} // namespace OSS
} // namespace AlibabaCloud
