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
    std::function<void(size_t, int64_t, int64_t, void *)> Handler;
    void *UserData;
};

class ServiceRequest {
public:
    virtual ~ServiceRequest() {}

protected:
    int m_flags;
    std::string m_path;
    IOStreamFactory m_responseStreamFactory;
    TransferProgress m_transferProgress;
};

class OssRequest : public ServiceRequest {
public:
    virtual ~OssRequest() {}

protected:
    std::string m_bucket;
    std::string m_key;
};

class OssObjectRequest : public OssRequest {
public:
    virtual ~OssObjectRequest() {}
    virtual void _key();

protected:
    int m_requestPayer;
    std::string m_versionId;
};

class DeleteObjectRequest : public OssObjectRequest {
public:
    virtual ~DeleteObjectRequest() {}
    virtual void _key();
};

class ListObjectsRequest : public OssRequest {
public:
    virtual ~ListObjectsRequest() {}
    virtual void _key();

private:
    std::string m_delimiter;
    int m_delimiterIsSet;
    std::string m_marker;
    uint32_t m_pad44[3];
    std::string m_prefix;
    int m_prefixIsSet;
    std::string m_encodingType;
};

class PutObjectRequest : public OssObjectRequest {
public:
    virtual ~PutObjectRequest() {}
    virtual void _key();

private:
    std::shared_ptr<std::iostream> m_content;
    HeaderCollection m_headers;
    HeaderCollection m_userMeta;
};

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

// ADDRESS: FIRMWAREEXE 0x001d157c
// SYMBOL: _ZN12AlibabaCloud3OSS16OssObjectRequestD0Ev
void OssObjectRequest::_key() {}

// ADDRESS: FIRMWAREEXE 0x001d07d0
// SYMBOL: _ZN12AlibabaCloud3OSS19DeleteObjectRequestD0Ev
void DeleteObjectRequest::_key() {}

// ADDRESS: FIRMWAREEXE 0x001d3274
// SYMBOL: _ZN12AlibabaCloud3OSS18ListObjectsRequestD2Ev
// ADDRESS: FIRMWAREEXE 0x001d3348
// SYMBOL: _ZN12AlibabaCloud3OSS18ListObjectsRequestD0Ev
void ListObjectsRequest::_key() {}

// ADDRESS: FIRMWAREEXE 0x001d3504
// SYMBOL: _ZN12AlibabaCloud3OSS16PutObjectRequestD1Ev
// ADDRESS: FIRMWAREEXE 0x001d3628
// SYMBOL: _ZN12AlibabaCloud3OSS16PutObjectRequestD0Ev
void PutObjectRequest::_key() {}

void ListObjectsResult::_key() {}

} // namespace OSS
} // namespace AlibabaCloud
