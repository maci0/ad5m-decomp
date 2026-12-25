#include <cstdint>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <string>

namespace AlibabaCloud {
namespace OSS {

enum RequestPayer {
    RequestPayer_Default = 0,
    RequestPayer_BucketOwner = 1,
    RequestPayer_Requester = 2
};

namespace Http {
extern const char *CONTENT_TYPE;
}

class TransferProgress {
public:
    TransferProgress();
    TransferProgress &operator=(const TransferProgress &other);
    std::function<void(size_t, int64_t, int64_t, void *)> Handler; // +0x00 (16B)
    void *UserData;                                                // +0x10
};

struct caseInsensitiveLess {
    bool operator()(const std::string &lhs, const std::string &rhs) const;
};
struct caseSensitiveLess {
    bool operator()(const std::string &lhs, const std::string &rhs) const;
};

typedef std::map<std::string, std::string, caseInsensitiveLess> HeaderCollection;
typedef std::map<std::string, std::string, caseSensitiveLess> ParameterCollection;
typedef std::function<std::shared_ptr<std::iostream>()> IOStreamFactory;

std::string ToLower(const char *source);
const char *ToRequestPayerName(RequestPayer payer);

class ServiceRequest {
public:
    ServiceRequest();
    virtual ~ServiceRequest() = 0;
    virtual HeaderCollection Headers() const = 0;
    virtual ParameterCollection Parameters() const = 0;
    virtual std::shared_ptr<std::iostream> Body() const = 0;
    void setTransferProgress(const TransferProgress &v);

protected:
    int m_flags;                             // +0x04
    std::string m_path;                      // +0x08
    IOStreamFactory m_responseStreamFactory; // +0x0c (16B)
    TransferProgress m_transferProgress;     // +0x1c (20B)
};

class OssRequest : public ServiceRequest {
public:
    OssRequest(const std::string &bucket, const std::string &key);
    virtual ~OssRequest();
    virtual HeaderCollection Headers() const;
    virtual ParameterCollection Parameters() const;
    virtual std::shared_ptr<std::iostream> Body() const;
    virtual int validate() const;
    virtual std::string payload() const;
    virtual HeaderCollection specialHeaders() const;
    virtual ParameterCollection specialParameters() const;

protected:
    std::string m_bucket; // +0x30
    std::string m_key;    // +0x34
};

class OssObjectRequest : public OssRequest {
public:
    virtual HeaderCollection specialHeaders() const;
    virtual ParameterCollection specialParameters() const;
    virtual int validate() const;

    RequestPayer m_requestPayer; // +0x38
    std::string m_versionId;     // +0x3c
};

// ADDRESS: FIRMWAREEXE 0x002dc108
// SYMBOL: _ZN12AlibabaCloud3OSS10OssRequestC2ERKSsS3_
OssRequest::OssRequest(const std::string &bucket, const std::string &key)
    : ServiceRequest(), m_bucket(bucket), m_key(key)
{
}

// ADDRESS: FIRMWAREEXE 0x002dc154
// SYMBOL: _ZNK12AlibabaCloud3OSS10OssRequest7HeadersEv
HeaderCollection OssRequest::Headers() const
{
    auto headers = specialHeaders();
    if (headers.size() == 0 || (headers.size() > 0 && headers.count(Http::CONTENT_TYPE) == 0)) {
        headers[Http::CONTENT_TYPE] = "application/xml";
    }
    return headers;
}

// ADDRESS: FIRMWAREEXE 0x002dc25c
// SYMBOL: _ZNK12AlibabaCloud3OSS10OssRequest10ParametersEv
ParameterCollection OssRequest::Parameters() const
{
    return specialParameters();
}

// ADDRESS: FIRMWAREEXE 0x002dc280
// SYMBOL: _ZNK12AlibabaCloud3OSS10OssRequest4BodyEv
std::shared_ptr<std::iostream> OssRequest::Body() const
{
    const auto &p = payload();
    std::shared_ptr<std::iostream> content;
    if (!p.empty()) {
        content = std::make_shared<std::stringstream>();
        *content << p;
    }
    return content;
}

// ADDRESS: FIRMWAREEXE 0x002dc338
// SYMBOL: _ZNK12AlibabaCloud3OSS10OssRequest7payloadEv
std::string OssRequest::payload() const
{
    return "Parse resumable copy record failed.";
}

// ADDRESS: FIRMWAREEXE 0x002dc574
// SYMBOL: _ZNK12AlibabaCloud3OSS16OssObjectRequest14specialHeadersEv
HeaderCollection OssObjectRequest::specialHeaders() const
{
    auto headers = OssRequest::specialHeaders();
    if (m_requestPayer == RequestPayer_Requester) {
        headers["x-oss-request-payer"] = ToLower(ToRequestPayerName(RequestPayer_Requester));
    }
    return headers;
}

// ADDRESS: FIRMWAREEXE 0x002dc608
// SYMBOL: _ZNK12AlibabaCloud3OSS16OssObjectRequest17specialParametersEv
ParameterCollection OssObjectRequest::specialParameters() const
{
    auto parameters = OssRequest::specialParameters();
    if (!m_versionId.empty()) {
        parameters["versionId"] = m_versionId;
    }
    return parameters;
}

} // namespace OSS
} // namespace AlibabaCloud

// Explicit instantiation anchor for map::count with caseInsensitiveLess
template AlibabaCloud::OSS::HeaderCollection::size_type
std::map<std::string, std::string, AlibabaCloud::OSS::caseInsensitiveLess>::count(const std::string &) const;

// ADDRESS: FIRMWAREEXE 0x002dcc04
// SYMBOL: _ZNKSt3mapISsSsN12AlibabaCloud3OSS19caseInsensitiveLessESaISt4pairIKSsSsEEE5countERS4_
static void _map_count_anchor() {}
