#include <cstdint>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <vector>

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

class OssResult {
public:
    virtual ~OssResult() {}

protected:
    bool m_parseDone;        // +0x04
    std::string m_requestId; // +0x08
};

class OssObjectResult : public OssResult {
public:
    virtual ~OssObjectResult() {}
};

class DeleteObjectResult : public OssObjectResult {
public:
    virtual ~DeleteObjectResult();

private:
    std::string m_versionId; // +0x0c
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
    virtual ~ListObjectsResult();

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

// UNPROMOTED: 0x001d07d0
// UNPROMOTED_SYMBOL: _ZN12AlibabaCloud3OSS19DeleteObjectRequestD0Ev
DeleteObjectRequest::~DeleteObjectRequest() {}

// UNPROMOTED: 0x001d157c
// UNPROMOTED_SYMBOL: _ZN12AlibabaCloud3OSS16OssObjectRequestD0Ev
OssObjectRequest::~OssObjectRequest() {}

// ADDRESS: FIRMWAREEXE 0x001d0c08
// SYMBOL: _ZN12AlibabaCloud3OSS18DeleteObjectResultD1Ev
// ADDRESS: FIRMWAREEXE 0x001d0e94
// SYMBOL: _ZN12AlibabaCloud3OSS18DeleteObjectResultD0Ev
DeleteObjectResult::~DeleteObjectResult() {}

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

// ADDRESS: FIRMWAREEXE 0x001d0870
// SYMBOL: _ZN12AlibabaCloud3OSS17ListObjectsResultD1Ev
// UNPROMOTED: 0x001d0a68
// UNPROMOTED_SYMBOL: _ZN12AlibabaCloud3OSS17ListObjectsResultD0Ev
ListObjectsResult::~ListObjectsResult() {}

// UNPROMOTED: 0x001d26d4
// UNPROMOTED_SYMBOL: _ZN12AlibabaCloud3OSS19ClientConfigurationD1Ev
ClientConfiguration::~ClientConfiguration() {}

} // namespace OSS
} // namespace AlibabaCloud
