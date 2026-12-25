#include <stdint.h>
#include <stddef.h>
#include <string>
#include <functional>
#include <memory>
#include <iostream>
#include <map>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <vector>
#include <list>

// Consolidated TU: OSS PIC (-O0 -fPIC -std=gnu++11 -fno-exceptions)
// destructors in VA order (0x002d6864..0x00371a18), all rows sharing
// those flags — do not merge -O2/-O0 non-PIC bodies here. Class defs
// travel with their dtors except HttpMessage/Signer pinned above
// (derived VA precedes base VA). Re-verified 2026-12-14: already the
// single class-owned OSS dtor TU; no VA moved, bodies unchanged.
// Seven dtors in this TU verify RELOC from here but their toml rows
// are sourceless match-lib library rows without a file binding
// (103 bound of 110 anchors): ObjectIdentifier 0x002f453c,
// InventorySSEKMS 0x00315ecc, InventoryEncryption 0x00315ee8,
// InventoryOSSBucketDestination 0x00315f04, InventoryFilter
// 0x00315f48, InventoryDestination 0x00315f64 and
// InventoryConfiguration 0x00315f80. The InventoryEncryption,
// InventoryDestination and InventoryConfiguration rows are recorded
// under the D2 alias (stock .symtab aliases D1/D2 at the same THUMB
// VA+1; toml symbol is ...D2Ev for 0x00315ee8/0x00315f64/0x00315f80,
// ...D1Ev for the other four); the SYMBOL anchors below keep the D1
// name the compiled TU emits, which is the same VA+body. Attribution
// check 2026-12-14: all seven rows are kind=LIBRARY with note
// "aliyun-oss-cpp-sdk" (no GAME/FUNCTION mis-tag), and
// `rebrew test` on this TU reports each as RELOC at full size.
// Bind via toml-lane promote only. The 103 bound rows here are
// likewise LIBRARY (note "aliyun-oss-cpp-sdk (master)", RELOC);
// toolchain archives re-checked dry-run 2026-12-14: libstdc++.a
// 5 already-accounted candidates (3 EXACT/2 RELOC, 170B: _M_dispose
// .part.2/.part.3 + _Sp_counted_base::_M_destroy LIBRARY
// "libstdc++ (GCC 4.9.4)", ctype do_widen/do_narrow LIBRARY
// "Qt 4.8.6" -- the last two are Qt-header inline bodies in the
// archive member, not libstdc++-owned rows; do not retag),
// libgcc.a 0 matched — no new LIBRARY rows from those archives.
// libc_nonshared.a re-checked dry-run 2026-12-15 (Linaro 4.9.4
// arm-linux-gnueabi/libc/usr/lib/libc_nonshared.a): 5 matched
// (1 EXACT + 4 RELOC, 96B: __libc_csu_init 0x003975d0 64B RELOC,
// __libc_csu_fini 0x00397610 2B EXACT, __stat 0x00397614 10B RELOC,
// __fstat 0x00397620 10B RELOC, stat64 0x0039762c 10B RELOC) with
// no rebrew-functions.toml rows at all — sourceless LIBRARY
// candidates for the toml lane via match-lib --apply (never
// hand-edit toml); libsupc++.a 0 matched. None is FUNCTION here.
// match-lib recheck 2026-12-14 (rebrew 6.154.0, --dry-run
// --source-dir this TU at -O0 -fno-exceptions -fPIC): 245 matched
// (10 EXACT + 235 RELOC, 12426B), every one already LIBRARY-bound
// in rebrew-functions.toml (or a sourceless verdict twin) -- no
// FUNCTION mis-tag, no new row; probe only, do not --apply.
// LIBRARY re-audit 2026-12-15: libc_nonshared 5/96B still have
// no toml rows -- match-lib --apply (toml lane) only, never
// FUNCTION here. libstdc++.a 5/170B + libgcc.a 0 re-confirmed.
// Bind audit 2026-12-14 (.symtab vs compiled TU): 99 of the 110
// dtors below carry __attribute__((weak)) because stock D1 is WEAK
// (inline-in-header upstream) while a plain out-of-line definition
// emits GLOBAL; the 11 stock-GLOBAL D1s stay plain. Weak attribute
// changes binding only (all 110 rows still RELOC at full size);
// ceiling: vtables for stock-WEAK-VT classes still emit GLOBAL here
// because the (weak) dtor remains the key function -- vague VT
// would need an inline dtor, which rebrew extraction cannot find.

namespace AlibabaCloud {
namespace OSS {

struct caseInsensitiveLess {
    bool operator()(const std::string &lhs, const std::string &rhs) const;
};

struct TransferProgress {
    std::function<void(unsigned long, long, long, void *)> Handler;
    void *UserData;
    ~TransferProgress();
};

typedef std::function<std::shared_ptr<std::iostream>()> IOStreamFactory;
typedef std::map<std::string, std::string, caseInsensitiveLess> HeaderCollection;

// _M members are std::string in stock (OssRequestD1 @0x2d7c54 calls
// _ZNSsD1Ev via PLT 0x322b0 at this+0x30/+0x34; no _ZN...OSS2_MD1Ev in
// firmwareExe .symtab). Typedef keeps the _M spelling at member sites.
typedef std::string _M;

// Stock ObjectMetaData (D1 @0x2d7dd0; HttpMetaData()/UserMetaData() in
// lib_batch7_oss_sdk.cpp): two HeaderCollection maps (24B each, 48B
// total). Members formerly typed _M (4B string stub) emitted the
// string dtor instead of the ObjectMetaData dtor at stock offsets.
class ObjectMetaData {
public:
    ~ObjectMetaData();
private:
    HeaderCollection m_userMetaData;
    HeaderCollection m_httpMetaData;
};

// Element types whose vector/list dtor manglings appear in stock D1s
// below (complete types required: incomplete vector element fails
// _Vector_base dtor instantiation under GCC 4.9.4). Storage beyond
// the dtor-bearing head is not accessed by any D1 in this TU.
struct ObjectIdentifier {
    ~ObjectIdentifier();
    _M key_;
    _M versionId_;
};
struct CORSRule {
    ~CORSRule();
    _M m_allowedOrigin;
};
struct MultipartUpload {
    ~MultipartUpload();
    _M m_key;
};
// Upstream model headers; members up to the last one with a dtor.
struct Owner {
    ~Owner();
    _M id_;
    _M displayName_;
};
struct Tag {
    ~Tag();
    _M key_;
    _M value_;
};
struct Tagging {
    ~Tagging();
    std::vector<Tag> tagSet_;
};
struct LiveChannelInfo {
    ~LiveChannelInfo();
    _M name, description, status, lastModified, publishUrl, playUrl;
};
struct LiveRecord {
    ~LiveRecord();
    _M startTime, endTime, remoteAddr;
};
struct Part {
    ~Part();
    int32_t partNumber_;
    int64_t size_;
    uint64_t cRC64_;
    _M lastModified_;
    _M eTag_;
};
struct DeletedObject {
    ~DeletedObject();
    _M key_;
    _M versionId_;
    _M deleteMarkerVersionId_;
    bool deleteMarker_;
};
struct DeleteMarkerSummary {
    ~DeleteMarkerSummary();
    _M key_;
    _M versionid_;
    _M lastModified_;
    bool isLatest_;
    Owner owner_;
};
struct ObjectVersionSummary {
    ~ObjectVersionSummary();
    _M key_, versionid_, eTag_, lastModified_, storageClass_, type_;
    int64_t size_;
    bool isLatest_;
    Owner owner_;
};
struct ObjectSummary {
    ~ObjectSummary();
    _M key_, eTag_;
    int64_t size_;
    _M lastModified_, storageClass_, type_;
    Owner owner_;
    _M restoreInfo_;
};
struct LifecycleRule {
    ~LifecycleRule();
    _M id_;
    _M prefix_;
};
struct Bucket {
    ~Bucket();
    _M location_, name_, creationDate_, intranetEndpoint_, extranetEndpoint_;
    int storageClass_;
    Owner owner_;
};
enum class InventoryOptionalField { NotSet = 0 };
typedef std::shared_ptr<std::iostream> IStreamPtr;

// Stock TI bases (.symtab _ZTIN...9OssResultE 8B root; _ZTV... 16B):
// OssResult{bool+pad,_M requestId} 12B, OssObjectResult:+_M versionId 16B.
// Derived *Result classes below formerly used an invented _VBase (4B,
// no _ZTV/_ZTI/_ZN..._VBase symbol in firmwareExe .symtab) + pad; rebased
// to TI-proven base with first pad shrunk by (baseSize-4) so every _M
// offset (and thus D1 member-dtor calls) is unchanged. _VBase removed:
// unused in this TU, and its declaration emitted undefined
// _ZN12AlibabaCloud3OSS6_VBaseD1Ev/D2Ev relocations if odr-used.
class OssResult {
public:
    virtual ~OssResult();
private:
    bool m_parseDone;
    uint8_t p0_[3];
    _M m_requestId;
};

class OssObjectResult : public OssResult {
public:
    virtual ~OssObjectResult();
private:
    _M m_versionId;
};

class Error;

// Base definitions pinned before VA-ordered dtors (derived classes precede
// base dtors in VA order: HttpMessage 0x00352aa4, Signer 0x00350124).
class HttpMessage {
public:
    virtual ~HttpMessage();
private:
    HeaderCollection headers_;
    std::shared_ptr<std::iostream> body_;
};

class Signer {
public:
    // Stock _ZTV...6SignerE 0x69e188 20B: D1/D0 slots are NULL,NULL
    // (0x69e190/0x69e194), generate is __cxa_pure_virtual. A pure
    // dtor (=0) emits __cxa_pure_virtual in D1/D0 under GCC 4.9.4
    // -fPIC (verified by compiling this TU); non-pure declared
    // dtor + out-of-line definition below emits no reloc there
    // (zero words == stock NULL, cf. tinyxml2.cpp XMLNode), and
    // abstractness is kept by pure generate().
    virtual ~Signer();
    virtual void generate(const std::string &, const std::string &) const = 0;
private:
    int type_;
    std::string name_;
    std::string version_;
};

class RetryStrategy {
public:
    // Stock _ZTV...13RetryStrategyE 0x69c5a0 24B: offset-to-top/RTTI,
    // then NULL,NULL,pure,pure (shouldRetry/calcDelayTimeMs pure).
    // Non-pure dtor: pure (=0) emits __cxa_pure_virtual in D1/D0
    // under GCC 4.9.4 -fPIC; non-pure emits no reloc there (zero
    // words == stock NULL, Signer note above). Dtor-only emits 16B.
    virtual ~RetryStrategy();
    virtual bool shouldRetry(const Error &, long) const = 0;
    virtual long calcDelayTimeMs(const Error &, long) const = 0;
private:
};
// ADDRESS: FIRMWAREEXE 0x002d6864
// SYMBOL: _ZN12AlibabaCloud3OSS13RetryStrategyD1Ev
__attribute__((weak)) AlibabaCloud::OSS::RetryStrategy::~RetryStrategy() {}

class ServiceRequest {
public:
    // Stock _ZTV...14ServiceRequestE 0x3c0478 (.rodata) 28B:
    // offset-to-top/RTTI, then NULL,NULL,pure,pure,pure
    // (Headers/Parameters/Body pure). Non-pure dtor (Signer note).
    virtual ~ServiceRequest();
    virtual const _M &Headers() const = 0;
    virtual const _M &Parameters() const = 0;
    virtual const _M &Body() const = 0;
private:
    int flags_;                         // +0x04
    std::string path_;                  // +0x08
    IOStreamFactory responseStreamFactory_; // +0x0c
    TransferProgress transferProgress_; // +0x1c
};
// ADDRESS: FIRMWAREEXE 0x002d7be0
// SYMBOL: _ZN12AlibabaCloud3OSS14ServiceRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::ServiceRequest::~ServiceRequest() {}

class OssRequest : public ServiceRequest {
public:
    virtual ~OssRequest();
    // Stock _ZTV...10OssRequestE 0x69c738 44B slots 5-8.
    virtual const _M &validate() const;
    virtual const _M &payload() const;
    virtual const _M &specialHeaders() const;
    virtual const _M &specialParameters() const;
protected:
    std::string bucket_; // +0x30
    std::string key_;    // +0x34
};
// ADDRESS: FIRMWAREEXE 0x002d7c54
// SYMBOL: _ZN12AlibabaCloud3OSS10OssRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::OssRequest::~OssRequest() {}

class OssBucketRequest : public OssRequest {
public:
    virtual ~OssBucketRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002db68c
// SYMBOL: _ZN12AlibabaCloud3OSS16OssBucketRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::OssBucketRequest::~OssBucketRequest() {}

class LiveChannelRequest : public OssRequest {
public:
    virtual ~LiveChannelRequest();
protected:
    std::string channelName_; // +0x38
};
// ADDRESS: FIRMWAREEXE 0x002dd278
// SYMBOL: _ZN12AlibabaCloud3OSS18LiveChannelRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::LiveChannelRequest::~LiveChannelRequest() {}

class OssResumableBaseRequest : public OssRequest {
public:
    virtual ~OssResumableBaseRequest();
private:
    // Upstream OssRequest.h (+0x38): partSize_/objectSize_ (u64,
    // 16B) + threadNum_ (u32) + pad = 20B; checkpointDir_ +
    // checkpointDirW_ (wstring) + mtime_ at +0x4c/+0x50/+0x54
    // (stock D1 0x2dd2e0); requestPayer_ + pad + trafficLimit_
    // (u64) = 16B; versionId_ string +0x68.
    uint8_t p0_[20];
    _M checkpointDir_;  // +0x4c
    std::wstring checkpointDirW_; // +0x50
    _M mtime_;          // +0x54
    uint8_t p1_[16];
    _M versionId_; // +0x68
};
// ADDRESS: FIRMWAREEXE 0x002dd2e0
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::OssResumableBaseRequest::~OssResumableBaseRequest() {}

class OssClientImpl;
class OssClient {
public:
    virtual ~OssClient();
protected:
    std::shared_ptr<OssClientImpl> client_;
};
// ADDRESS: FIRMWAREEXE 0x002de19c
// SYMBOL: _ZN12AlibabaCloud3OSS9OssClientD1Ev
AlibabaCloud::OSS::OssClient::~OssClient() {}

class UploadPartCopyResult : public OssObjectResult {
public:
    virtual ~UploadPartCopyResult();
private:
    _M lastModified_;     // +0x10 (upstream UploadPartCopyResult.h)
    _M eTag_;             // +0x14
    _M sourceVersionId_;  // +0x18
};
// ADDRESS: FIRMWAREEXE 0x002f122c
// SYMBOL: _ZN12AlibabaCloud3OSS20UploadPartCopyResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::UploadPartCopyResult::~UploadPartCopyResult() {}

// Stock TI base OssRequest; _ZTV...16OssObjectRequestE 44B (inherits
// OssRequest slots), size 64B. Upstream OssRequest.h: requestPayer_
// (enum, +0x38) then versionId_ (string, +0x3c); bucket_/key_ live
// in OssRequest (+0x30/+0x34). _M stand-ins keep the stock D1 call
// at +0x3c (string dtor via base 0x1d1410) byte-identical.
class OssObjectRequest : public OssRequest {
public:
    virtual ~OssObjectRequest();
private:
    _M requestPayer_; // +0x38 (upstream RequestPayer enum)
    _M versionId_;    // +0x3c (upstream std::string)
};

class HeadObjectRequest : public OssObjectRequest {
public:
    virtual ~HeadObjectRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f12a8
// SYMBOL: _ZN12AlibabaCloud3OSS17HeadObjectRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::HeadObjectRequest::~HeadObjectRequest() {}

class GetObjectResult : public OssObjectResult {
public:
    virtual ~GetObjectResult();
private:
    _M bucket_;     // +0x10 (upstream GetObjectResult.h)
    _M key_;        // +0x14
    ObjectMetaData m_metadata; // +0x18 (48B -> +0x48; stock D1 0x2f1304)
    IStreamPtr content_; // +0x48 shared_ptr<ISd> (stock D1 calls shared_ptr<ISd> D1 there)
};
// ADDRESS: FIRMWAREEXE 0x002f1304
// SYMBOL: _ZN12AlibabaCloud3OSS15GetObjectResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetObjectResult::~GetObjectResult() {}

class ListObjectVersionsRequest : public OssBucketRequest {
public:
    virtual ~ListObjectVersionsRequest();
private:
    // Upstream ListObjectVersionsRequest.h: string+bool pairs +
    // maxKeys_ int+bool; stock D1 0x2f1388 offsets below.
    _M delimiter_;          // +0x38
    bool delimiterIsSet_;   // +0x3c
    uint8_t pad1a[3];
    _M keyMarker_;     // +0x40
    bool keyMarkerIsSet_;  // +0x44
    uint8_t pad2a[3];
    int maxKeys_;      // +0x48
    bool maxKeysIsSet_;  // +0x4c
    uint8_t pad2b[3];
    _M prefix_;        // +0x50
    bool prefixIsSet_;  // +0x54
    uint8_t pad3[3];
    _M encodingType_;  // +0x58
    bool encodingTypeIsSet_;  // +0x5c
    uint8_t pad4[3];
    _M versionIdMarker_; // +0x60
};
// ADDRESS: FIRMWAREEXE 0x002f1388
// SYMBOL: _ZN12AlibabaCloud3OSS25ListObjectVersionsRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::ListObjectVersionsRequest::~ListObjectVersionsRequest() {}

class GetBucketAclResult : public OssResult {
public:
    virtual ~GetBucketAclResult();
private:
    // Upstream GetBucketAclResult.h: owner_ at +0x0c (stock D1
    // 0x2f1418 calls Owner D1 there); acl_ has no dtor.
    Owner owner_;
};
// ADDRESS: FIRMWAREEXE 0x002f1418
// SYMBOL: _ZN12AlibabaCloud3OSS18GetBucketAclResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketAclResult::~GetBucketAclResult() {}

class DeleteBucketRequest : public OssBucketRequest {
public:
    virtual ~DeleteBucketRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1480
// SYMBOL: _ZN12AlibabaCloud3OSS19DeleteBucketRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::DeleteBucketRequest::~DeleteBucketRequest() {}

class GetObjectMetaRequest : public OssObjectRequest {
public:
    virtual ~GetObjectMetaRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f14dc
// SYMBOL: _ZN12AlibabaCloud3OSS20GetObjectMetaRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetObjectMetaRequest::~GetObjectMetaRequest() {}

class ListBucketsRequest : public OssRequest {
public:
    virtual ~ListBucketsRequest();
private:
    // Upstream ListBucketsRequest.h: prefix_/marker_ strings,
    // maxKeys_ int+bool, tag_ Tag{key_,value_} at +0x50 (stock
    // D1 0x2f1538 calls Tag dtor 0x2ed9ec there).
    _M prefix_;     // +0x38
    bool prefixIsSet_;  // +0x3c
    uint8_t pad1[3];
    _M marker_;     // +0x40
    bool markerIsSet_;  // +0x44
    uint8_t pad2a[3];
    int maxKeys_;     // +0x48
    bool maxKeysIsSet_;  // +0x4c
    uint8_t pad2b[3];
    Tag tag_;       // +0x50 (key_+value_ pair)
};
// ADDRESS: FIRMWAREEXE 0x002f1538
// SYMBOL: _ZN12AlibabaCloud3OSS18ListBucketsRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::ListBucketsRequest::~ListBucketsRequest() {}

class CreateBucketRequest : public OssBucketRequest {
public:
    virtual ~CreateBucketRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f15b4
// SYMBOL: _ZN12AlibabaCloud3OSS19CreateBucketRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::CreateBucketRequest::~CreateBucketRequest() {}

class SetBucketAclRequest : public OssBucketRequest {
public:
    virtual ~SetBucketAclRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1610
// SYMBOL: _ZN12AlibabaCloud3OSS19SetBucketAclRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::SetBucketAclRequest::~SetBucketAclRequest() {}

class SetBucketLoggingRequest : public OssBucketRequest {
public:
    virtual ~SetBucketLoggingRequest();
private:
    // Ctor (string,string,string) per lib_batch9_oss_client.cpp:
    // target bucket is in OssBucketRequest; logging config is a
    // nested config object spanning +0x38..+0x3f. Head/tail _M
    // stubs keep both stock D1 member-dtor calls identical.
    _M m_loggingConfig_;
    _M m_loggingConfigTail_;
};
// ADDRESS: FIRMWAREEXE 0x002f166c
// SYMBOL: _ZN12AlibabaCloud3OSS23SetBucketLoggingRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::SetBucketLoggingRequest::~SetBucketLoggingRequest() {}

class SetBucketWebsiteRequest : public OssBucketRequest {
public:
    virtual ~SetBucketWebsiteRequest();
private:
    // Upstream: indexDocument_ string +0x38, errorDocument+bool
    // span +0x3c..+0x43, redirectAllRequestsTo_ +0x44. _M stubs
    // keep the two stock D1 calls (+0x38/+0x40) identical.
    _M m_indexDocument_;
    uint8_t m_reserved3c_[4];
    _M m_errorDocument_;
    uint8_t m_reserved44_[4];
};
// ADDRESS: FIRMWAREEXE 0x002f16dc
// SYMBOL: _ZN12AlibabaCloud3OSS23SetBucketWebsiteRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::SetBucketWebsiteRequest::~SetBucketWebsiteRequest() {}

class SetBucketRefererRequest : public OssBucketRequest {
public:
    virtual ~SetBucketRefererRequest();
private:
    // Ctor (string, vector<string>, bool) per oss_client TU: bool
    // block flag +0x38, referer vector<string> at +0x3c (stock D1
    // 0x2f174c calls vector<string> D1 there, 12B).
    bool m_blockReferer_;
    uint8_t m_reserved39_[3];
    std::vector<std::string> m_refererList_;
};
// ADDRESS: FIRMWAREEXE 0x002f174c
// SYMBOL: _ZN12AlibabaCloud3OSS23SetBucketRefererRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::SetBucketRefererRequest::~SetBucketRefererRequest() {}

class SetBucketCorsRequest : public OssBucketRequest {
public:
    virtual ~SetBucketCorsRequest();
private:
    // Per lib_batch9_oss_methods.cpp: std::list<CORSRule>
    // m_corsRules at +0x38 (Ctor 0x3040a0 joins list C1 there;
    // stock D1 0x2f17b4 calls list<CORSRule> D1 there, 8B).
    std::list<CORSRule> m_corsRules_;
};
// ADDRESS: FIRMWAREEXE 0x002f17b4
// SYMBOL: _ZN12AlibabaCloud3OSS20SetBucketCorsRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::SetBucketCorsRequest::~SetBucketCorsRequest() {}

class SetBucketStorageCapacityRequest : public OssBucketRequest {
public:
    virtual ~SetBucketStorageCapacityRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f181c
// SYMBOL: _ZN12AlibabaCloud3OSS31SetBucketStorageCapacityRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::SetBucketStorageCapacityRequest::~SetBucketStorageCapacityRequest() {}

class DeleteBucketLoggingRequest : public OssBucketRequest {
public:
    virtual ~DeleteBucketLoggingRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1878
// SYMBOL: _ZN12AlibabaCloud3OSS26DeleteBucketLoggingRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::DeleteBucketLoggingRequest::~DeleteBucketLoggingRequest() {}

class DeleteBucketWebsiteRequest : public OssBucketRequest {
public:
    virtual ~DeleteBucketWebsiteRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f18d4
// SYMBOL: _ZN12AlibabaCloud3OSS26DeleteBucketWebsiteRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::DeleteBucketWebsiteRequest::~DeleteBucketWebsiteRequest() {}

class DeleteBucketLifecycleRequest : public OssBucketRequest {
public:
    virtual ~DeleteBucketLifecycleRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1930
// SYMBOL: _ZN12AlibabaCloud3OSS28DeleteBucketLifecycleRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::DeleteBucketLifecycleRequest::~DeleteBucketLifecycleRequest() {}

class DeleteBucketCorsRequest : public OssBucketRequest {
public:
    virtual ~DeleteBucketCorsRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f198c
// SYMBOL: _ZN12AlibabaCloud3OSS23DeleteBucketCorsRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::DeleteBucketCorsRequest::~DeleteBucketCorsRequest() {}

class GetBucketAclRequest : public OssBucketRequest {
public:
    virtual ~GetBucketAclRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f19e8
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketAclRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketAclRequest::~GetBucketAclRequest() {}

class GetBucketLocationRequest : public OssBucketRequest {
public:
    virtual ~GetBucketLocationRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1a44
// SYMBOL: _ZN12AlibabaCloud3OSS24GetBucketLocationRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketLocationRequest::~GetBucketLocationRequest() {}

class GetBucketLoggingRequest : public OssBucketRequest {
public:
    virtual ~GetBucketLoggingRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1afc
// SYMBOL: _ZN12AlibabaCloud3OSS23GetBucketLoggingRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketLoggingRequest::~GetBucketLoggingRequest() {}

class GetBucketWebsiteRequest : public OssBucketRequest {
public:
    virtual ~GetBucketWebsiteRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1b58
// SYMBOL: _ZN12AlibabaCloud3OSS23GetBucketWebsiteRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketWebsiteRequest::~GetBucketWebsiteRequest() {}

class GetBucketRefererRequest : public OssBucketRequest {
public:
    virtual ~GetBucketRefererRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1bb4
// SYMBOL: _ZN12AlibabaCloud3OSS23GetBucketRefererRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketRefererRequest::~GetBucketRefererRequest() {}

class GetBucketLifecycleRequest : public OssBucketRequest {
public:
    virtual ~GetBucketLifecycleRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1c10
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketLifecycleRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketLifecycleRequest::~GetBucketLifecycleRequest() {}

class GetBucketStatRequest : public OssBucketRequest {
public:
    virtual ~GetBucketStatRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1c6c
// SYMBOL: _ZN12AlibabaCloud3OSS20GetBucketStatRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketStatRequest::~GetBucketStatRequest() {}

class GetBucketCorsRequest : public OssBucketRequest {
public:
    virtual ~GetBucketCorsRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1cc8
// SYMBOL: _ZN12AlibabaCloud3OSS20GetBucketCorsRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketCorsRequest::~GetBucketCorsRequest() {}

class GetBucketStorageCapacityRequest : public OssBucketRequest {
public:
    virtual ~GetBucketStorageCapacityRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1d24
// SYMBOL: _ZN12AlibabaCloud3OSS31GetBucketStorageCapacityRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketStorageCapacityRequest::~GetBucketStorageCapacityRequest() {}

class GetObjectRequest : public OssObjectRequest {
public:
    virtual ~GetObjectRequest();
private:
    // Upstream GetObjectRequest.h (+0x40): range_[2] i64 + bool +
    // pad = 20B; modifiedSince_/unmodifiedSince_ strings at
    // +0x54/+0x58; vector<string> members at +0x5c/+0x68 and
    // responseHeaderParameters_ map at +0x78 (stock D1 0x2f1d80:
    // vector D1s at +0x5c/+0x68, string at +0x74, map D1 at +0x78);
    // trafficLimit_ u64 at +0x90, rangeIsStandardMode_ + pad +
    // userAgent_ string at +0x9c.
    int64_t range_[2];        // +0x40..+0x48 (upstream order)
    bool rangeIsSet_;         // +0x48
    uint8_t pad0[3];
    _M modifiedSince_;    // +0x54
    _M unmodifiedSince_;  // +0x58
    std::vector<std::string> process_;     // +0x5c (12B vector<string>)
    std::vector<std::string> matchingETags_; // +0x68 (12B vector<string>)
    _M nonmatchingETags_; // +0x74 (string)
    std::map<std::string, std::string> m5_; // +0x78 (24B map; responseHeaderParameters_)
    uint64_t trafficLimit_;  // +0x90
    bool rangeIsStandardMode_; // +0x98
    uint8_t pad3_[3];
    _M userAgent_; // +0x9c
};
// ADDRESS: FIRMWAREEXE 0x002f1d80
// SYMBOL: _ZN12AlibabaCloud3OSS16GetObjectRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetObjectRequest::~GetObjectRequest() {}

class DeleteObjectsRequest : public OssBucketRequest {
public:
    virtual ~DeleteObjectsRequest();
private:
    // Canonical layout per lib_batch9_oss_methods.cpp (clearKeyList
    // clears the list at +0x40): m_quiet bool +0x38, encodingType
    // string +0x3c, keyList list<string> at +0x40 (stock D1
    // 0x2f1e24 calls list<string> D1 there, 8B). Member names
    // match the methods TU spelling (no trailing _).
    bool m_quiet;
    uint8_t m_reserved39[0x3];
    _M m_encodingType;
    std::list<std::string> m_keyList;
};
// ADDRESS: FIRMWAREEXE 0x002f1e24
// SYMBOL: _ZN12AlibabaCloud3OSS20DeleteObjectsRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::DeleteObjectsRequest::~DeleteObjectsRequest() {}

class DeleteObjectVersionsRequest : public OssBucketRequest {
public:
    virtual ~DeleteObjectVersionsRequest();
private:
    // Canonical layout per lib_batch9_oss_methods.cpp (addObject
    // pushes onto the vector at +0x40): m_quiet bool +0x38,
    // encodingType string +0x3c, objects vector<ObjectIdentifier>
    // at +0x40 (stock D1 0x2f1e94 calls that vector D1 there, 12B).
    // Member names match the methods TU spelling.
    bool m_quiet;
    uint8_t m_reserved39[0x3];
    _M m_encodingType;
    std::vector<ObjectIdentifier> m_objects;
};
// ADDRESS: FIRMWAREEXE 0x002f1e94
// SYMBOL: _ZN12AlibabaCloud3OSS27DeleteObjectVersionsRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::DeleteObjectVersionsRequest::~DeleteObjectVersionsRequest() {}

class RestoreObjectRequest : public OssObjectRequest {
public:
    virtual ~RestoreObjectRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1f04
// SYMBOL: _ZN12AlibabaCloud3OSS20RestoreObjectRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::RestoreObjectRequest::~RestoreObjectRequest() {}

class GetObjectByUrlRequest : public ServiceRequest {
public:
    virtual ~GetObjectByUrlRequest();
private:
    // The url goes to ServiceRequest::path_; stock D1 0x2f1f60
    // calls ObjectMetaData D1 at +0x30.
    ObjectMetaData metaData_;
};
// ADDRESS: FIRMWAREEXE 0x002f1f60
// SYMBOL: _ZN12AlibabaCloud3OSS21GetObjectByUrlRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetObjectByUrlRequest::~GetObjectByUrlRequest() {}

class PutObjectByUrlRequest : public ServiceRequest {
public:
    virtual ~PutObjectByUrlRequest();
private:
    // Layout per lib_batch9_oss_client.cpp ctor
    // (std::string const&, std::shared_ptr<std::iostream> const&,
    // [ObjectMetaData const&]): stock D1 0x2f1fc8 calls
    // shared_ptr<ISd> D1 at +0x30 and ObjectMetaData D1 at +0x38.
    IStreamPtr m_body_;
    ObjectMetaData m_metaData_;
};
// ADDRESS: FIRMWAREEXE 0x002f1fc8
// SYMBOL: _ZN12AlibabaCloud3OSS21PutObjectByUrlRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::PutObjectByUrlRequest::~PutObjectByUrlRequest() {}

class UploadPartRequest : public OssObjectRequest {
public:
    virtual ~UploadPartRequest();
private:
    // Original sequence/sizes verbatim (any re-typing grew this
    // D1 past stock 100B): partNumber_ int @+0x40
    // (setPartNumber @0x30b388 stores [this,#64]), uploadId_
    // string @+0x44 (setUploadId @0x30b3a0), content_
    // shared_ptr<istream> @+0x48 (setContent @0x30b3bc calls
    // shared_ptr<ISd> operator= there; D1 @0x2f2038 calls its
    // D1 at +0x48), contentLength_ u64 @+0x50 + bool @+0x58
    // (setContentLength @0x30b3f4 strd [this,#80], bool [this,#88]),
    // trafficLimit_ u64 @+0x60 (setTrafficLimit @0x30b41c strd
    // [this,#96]), userAgent_ string @+0x68 (setUserAgent
    // @0x30b43c), contentMd5_ string @+0x6c + bool @+0x70
    // (setContentMd5 @0x30b458). Sizes/types unchanged: the
    // Types keep the D1 member-dtor calls (shared_ptr at +0x48,
    // strings at +0x68/+0x6c) identical to stock D1 0x2f2038.
    uint8_t m_partNumber_[4];              // +0x40 partNumber_
    _M m_uploadId_;                        // +0x44 uploadId_
    IStreamPtr m_content_;                 // +0x48 content_ (8B shared_ptr<ISd>)
    uint8_t m_reserved4c_[24];             // +0x50..: contentLength_ @+0x50, trafficLimit_ @+0x60 inside
    _M m_userAgent_;                       // +0x68 userAgent_
    _M m_contentMd5_;                      // +0x6c contentMd5_
};
// ADDRESS: FIRMWAREEXE 0x002f2038
// SYMBOL: _ZN12AlibabaCloud3OSS17UploadPartRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::UploadPartRequest::~UploadPartRequest() {}

class UploadPartCopyRequest : public OssObjectRequest {
public:
    virtual ~UploadPartCopyRequest();
private:
    // Original sequence/sizes kept (re-typed scalars grew this
    // D1 past stock 132B): uploadId_ string @+0x40
    // (setUploadId @0x30bc28), srcBucket_ @+0x44 / srcKey_
    // @+0x48 (SetCopySource @0x30bc44), partNumber_ @+0x4c
    // (setPartNumber @0x30bc10 stores [this,#76]), copy source
    // range begin @+0x50 / end @+0x58 + bool @+0x60
    // (setCopySourceRange @0x30bc70), sourceIfMatch_ string
    // @+0x64 + bool @+0x68 (SetSourceIfMatchETag @0x30bca0),
    // sourceIfNotMatch_ @+0x6c + bool @+0x70 (@0x30bcc4),
    // sourceIfModifiedSince_ @+0x74 + bool @+0x78 (@0x30bce8),
    // sourceIfUnModifiedSince_ @+0x7c + bool @+0x80 (@0x30bd0c),
    // trafficLimit_ u64 @+0x88 (setTrafficLimit @0x30bd30 strd
    // [this,#136]). Names corrected to these setter-proven
    // offsets; types/sizes unchanged, so the D1 @0x2f20bc
    // member-dtor calls at +0x40/+0x44/+0x48/+0x64/+0x6c/
    // +0x74/+0x7c stay byte-identical.
    _M m_uploadId_;                        // +0x40 uploadId_
    _M m_srcBucket_;                       // +0x44 srcBucket_
    _M m_srcKey_;                          // +0x48 srcKey_
    uint8_t m_partNumber_[24];             // +0x4c partNumber_ @+0x4c, range @+0x50/+0x58 inside
    _M m_sourceIfMatch_;                   // +0x64 sourceIfMatch_
    uint8_t m_reserved68_[4];              // +0x68 bool + pad
    _M m_sourceIfNotMatch_;                // +0x6c sourceIfNotMatch_
    uint8_t m_reserved70_[4];              // +0x70 bool + pad
    _M m_sourceIfModifiedSince_;           // +0x74 sourceIfModifiedSince_
    uint8_t m_reserved78_[4];              // +0x78 bool + pad
    _M m_sourceIfUnModifiedSince_;         // +0x7c sourceIfUnModifiedSince_
};
// ADDRESS: FIRMWAREEXE 0x002f20bc
// SYMBOL: _ZN12AlibabaCloud3OSS21UploadPartCopyRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::UploadPartCopyRequest::~UploadPartCopyRequest() {}

class CopyObjectRequest : public OssObjectRequest {
public:
    virtual ~CopyObjectRequest();
private:
    // srcBucket_ string @+0x40 / srcKey_ @+0x44
    // (setCopySource @0x30a568 assigns [this,#64]/[this,#68];
    // C1 @0x30a4b4 constructs both there) and metaData_
    // ObjectMetaData @+0x48 (same C1 calls its C1 at +72).
    // Stock D1 @0x2f2160 calls ObjectMetaData D1 at +0x48.
    _M m_srcBucket_; // +0x40 srcBucket_
    _M m_srcKey_;    // +0x44 srcKey_
    ObjectMetaData m_metaData_; // +0x48 metaData_ (48B)
};
// ADDRESS: FIRMWAREEXE 0x002f2160
// SYMBOL: _ZN12AlibabaCloud3OSS17CopyObjectRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::CopyObjectRequest::~CopyObjectRequest() {}

// ObjectIdentifier defined with the element types above (vector
// member in DeleteObjectVersionsRequest needs the complete type).
// ADDRESS: FIRMWAREEXE 0x002f453c
// SYMBOL: _ZN12AlibabaCloud3OSS16ObjectIdentifierD1Ev
__attribute__((weak)) AlibabaCloud::OSS::ObjectIdentifier::~ObjectIdentifier() {}

class Credentials {
public:
    ~Credentials();
private:
    std::string accessKeyId_;
    std::string accessKeySecret_;
    std::string sessionToken_;
};

class CredentialsProvider {
public:
    // Stock _ZTV...19CredentialsProviderE 0x69cd88 20B: offset-to-top/RTTI, NULL,NULL (D1/D0), pure getCredentials. Non-pure dtor (Signer note).
    virtual ~CredentialsProvider();
    virtual _M getCredentials() = 0;
};

class SimpleCredentialsProvider : public CredentialsProvider {
public:
    virtual ~SimpleCredentialsProvider();
private:
    Credentials credentials_;
};
// ADDRESS: FIRMWAREEXE 0x002f4678
// SYMBOL: _ZN12AlibabaCloud3OSS25SimpleCredentialsProviderD1Ev
AlibabaCloud::OSS::SimpleCredentialsProvider::~SimpleCredentialsProvider() {}

// ADDRESS: FIRMWAREEXE 0x002f4770
// SYMBOL: _ZN12AlibabaCloud3OSS19CredentialsProviderD1Ev
AlibabaCloud::OSS::CredentialsProvider::~CredentialsProvider() {}

class Url {
public:
    ~Url();
private:
    std::string scheme_;
    std::string userName_;
    std::string password_;
    std::string host_;
    std::string path_;
    int port_;
    std::string query_;
    std::string fragment_;
};

enum HttpMethod { HttpGet, HttpHead, HttpPost, HttpPut, HttpDelete, HttpConnect, HttpOptions, HttpPatch, HttpTrace };

class HttpRequest : public HttpMessage {
public:
    virtual ~HttpRequest();
private:
    HttpMethod method_;                     // +0x24
    Url url_;                               // +0x28
    IOStreamFactory responseStreamFactory_; // +0x48
    TransferProgress transferProgress_;     // +0x58
    bool hasCheckCrc64_;                    // +0x6c
    uint64_t crc64Result_;                  // +0x70 (align 8)
    int64_t transferedBytes_;
    bool chunkedEncoding_;
};
// ADDRESS: FIRMWAREEXE 0x002f85b4
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpRequestD1Ev
AlibabaCloud::OSS::HttpRequest::~HttpRequest() {}

class HttpResponse : public HttpMessage {
public:
    virtual ~HttpResponse();
private:
    std::shared_ptr<HttpRequest> request_;
    int statusCode_;
    std::string statusMsg_;
};
// ADDRESS: FIRMWAREEXE 0x002f89e8
// SYMBOL: _ZN12AlibabaCloud3OSS12HttpResponseD1Ev
AlibabaCloud::OSS::HttpResponse::~HttpResponse() {}

class ServiceResult {
public:
    virtual ~ServiceResult();
private:
    std::string requestId_;
    std::shared_ptr<std::iostream> payload_;
    HeaderCollection headerCollection_;
    int responseCode_;
};
// ADDRESS: FIRMWAREEXE 0x00315d08
// SYMBOL: _ZN12AlibabaCloud3OSS13ServiceResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::ServiceResult::~ServiceResult() {}

class InventorySSEKMS {
public:
    ~InventorySSEKMS();
private:
    // Upstream InventoryConfiguration.h (lib_batch9_oss_methods.cpp
    // setKeyId / C1 @0x360ef8): keyId_ string at +0x00.
    _M keyId_;
};
// ADDRESS: FIRMWAREEXE 0x00315ecc
// SYMBOL: _ZN12AlibabaCloud3OSS15InventorySSEKMSD1Ev
__attribute__((weak)) AlibabaCloud::OSS::InventorySSEKMS::~InventorySSEKMS() {}

class InventoryEncryption {
public:
    ~InventoryEncryption();
private:
    // Per lib_batch9_oss_methods.cpp InventoryEncryption C1
    // @0x360f34: InventorySSEOSS residence +0x00 (1B, empty ctor),
    // hasSSEOSS bool +0x01, pad +0x02..+0x03, InventorySSEKMS +
    // 0x04, hasSSEKMS bool +0x08, tail pad +0x09..+0x0b (12B).
    // Stock D1 destroys only the SSEKMS string subobject at +0x04.
    uint8_t m_sseOSS_[1];
    bool m_hasSSEOSS_;
    uint8_t m_reserved02_[2];
    InventorySSEKMS m_sseKMS_;
    bool m_hasSSEKMS_;
    uint8_t m_reserved09_[3];
};
// ADDRESS: FIRMWAREEXE 0x00315ee8
// SYMBOL: _ZN12AlibabaCloud3OSS19InventoryEncryptionD1Ev
__attribute__((weak)) AlibabaCloud::OSS::InventoryEncryption::~InventoryEncryption() {}

class InventoryOSSBucketDestination {
public:
    ~InventoryOSSBucketDestination();
private:
    // Per lib_batch9_oss_methods.cpp C1 @0x360fc4: format enum
    // +0x00, accountId_/roleArn_/bucket_/prefix_ strings
    // +0x04/+0x08/+0x0c/+0x10, encryption_ (InventoryEncryption,
    // 12B) +0x14. _M stubs keep member-dtor calls identical.
    uint32_t m_format_;
    _M m_accountId_;
    _M m_roleArn_;
    _M m_bucket_;
    _M m_prefix_;
    InventoryEncryption m_encryption_;
};
// ADDRESS: FIRMWAREEXE 0x00315f04
// SYMBOL: _ZN12AlibabaCloud3OSS29InventoryOSSBucketDestinationD1Ev
__attribute__((weak)) AlibabaCloud::OSS::InventoryOSSBucketDestination::~InventoryOSSBucketDestination() {}

class InventoryFilter {
public:
    ~InventoryFilter();
private:
    // Upstream InventoryConfiguration.h (lib_batch9_oss_methods.cpp
    // setPrefix): prefix_ string at +0x00.
    _M prefix_;
};
// ADDRESS: FIRMWAREEXE 0x00315f48
// SYMBOL: _ZN12AlibabaCloud3OSS15InventoryFilterD1Ev
__attribute__((weak)) AlibabaCloud::OSS::InventoryFilter::~InventoryFilter() {}

class InventoryDestination {
public:
    ~InventoryDestination();
private:
    // Per lib_batch9_oss_methods.cpp: sole InventoryOSSBucket-
    // Destination subobject at +0x00 (C1 @0x3610c4 forwards).
    InventoryOSSBucketDestination m_destination_;
};
// ADDRESS: FIRMWAREEXE 0x00315f64
// SYMBOL: _ZN12AlibabaCloud3OSS20InventoryDestinationD1Ev
__attribute__((weak)) AlibabaCloud::OSS::InventoryDestination::~InventoryDestination() {}

class InventoryConfiguration {
public:
    ~InventoryConfiguration();
private:
    // Per lib_batch9_oss_methods.cpp / lib_batch9_oss_ctors_def.cpp
    // C1 @0x361010: id_ string +0x00, isEnabled_ bool +0x04,
    // pad +0x05..+0x07 (replaces 3B p0_, same offsets), filter_
    // +0x08, destination_ +0x0c..+0x2b, schedule_ enum +0x2c,
    // includedObjectVersions_ enum +0x30, optionalFields_ +0x34.
    _M m_id_;
    bool m_isEnabled_;
    uint8_t m_reserved05_[3];
    InventoryFilter m_filter_;
    InventoryDestination m_destination_;
    uint32_t m_schedule_;
    uint32_t m_includedObjectVersions_;
    std::vector<InventoryOptionalField> m_optionalFields_;
};
// ADDRESS: FIRMWAREEXE 0x00315f80
// SYMBOL: _ZN12AlibabaCloud3OSS22InventoryConfigurationD1Ev
__attribute__((weak)) AlibabaCloud::OSS::InventoryConfiguration::~InventoryConfiguration() {}

class ListLiveChannelResult : public OssResult {
public:
    virtual ~ListLiveChannelResult();
private:
    _M prefix_;
    _M marker_;
    _M nextMarker_;
    std::vector<LiveChannelInfo> liveChannelList_;
};
// ADDRESS: FIRMWAREEXE 0x0031ef88
// SYMBOL: _ZN12AlibabaCloud3OSS21ListLiveChannelResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::ListLiveChannelResult::~ListLiveChannelResult() {}

class GetLiveChannelHistoryResult : public OssResult {
public:
    virtual ~GetLiveChannelHistoryResult();
private:
    std::vector<LiveRecord> recordList_;
};
// ADDRESS: FIRMWAREEXE 0x0031f00c
// SYMBOL: _ZN12AlibabaCloud3OSS27GetLiveChannelHistoryResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetLiveChannelHistoryResult::~GetLiveChannelHistoryResult() {}

class GetLiveChannelStatResult : public OssResult {
public:
    virtual ~GetLiveChannelStatResult();
private:
    _M connectedTime_;
    uint8_t p1_[4];
    _M remoteAddr_;
    uint8_t p2_[24];
    _M videoCodec_;
    uint8_t p3_[20];
    _M audioCodec_;
};
// ADDRESS: FIRMWAREEXE 0x0031f0f0
// SYMBOL: _ZN12AlibabaCloud3OSS24GetLiveChannelStatResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetLiveChannelStatResult::~GetLiveChannelStatResult() {}

class GetVodPlaylistResult : public OssResult {
public:
    virtual ~GetVodPlaylistResult();
private:
    _M playListContent_;
};
// ADDRESS: FIRMWAREEXE 0x0031f174
// SYMBOL: _ZN12AlibabaCloud3OSS20GetVodPlaylistResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetVodPlaylistResult::~GetVodPlaylistResult() {}

class PutLiveChannelResult : public OssResult {
public:
    virtual ~PutLiveChannelResult();
private:
    _M publishUrl_;
    _M playUrl_;
};
// ADDRESS: FIRMWAREEXE 0x0031f1dc
// SYMBOL: _ZN12AlibabaCloud3OSS20PutLiveChannelResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::PutLiveChannelResult::~PutLiveChannelResult() {}

class ListPartsResult : public OssResult {
public:
    virtual ~ListPartsResult();
private:
    _M uploadId_;
    uint8_t p1_[12];
    _M encodingType_;
    _M key_;
    _M bucket_;
    uint8_t p2_[4];
    std::vector<Part> partList_;
};
// ADDRESS: FIRMWAREEXE 0x0031f24c
// SYMBOL: _ZN12AlibabaCloud3OSS15ListPartsResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::ListPartsResult::~ListPartsResult() {}

class ListMultipartUploadsResult : public OssResult {
public:
    virtual ~ListMultipartUploadsResult();
private:
    _M bucket_;
    _M keyMarker_;
    _M uploadIdMarker_;
    _M encodingType_;
    _M nextKeyMarker_;
    _M nextUploadIdMarker_;
    uint8_t p1_[8];
    std::vector<std::string> commonPrefixes_; // +0x2c (12B; stock D1 0x31f2dc)
    std::vector<MultipartUpload> multipartUploadList_; // +0x38 (12B)
};
// ADDRESS: FIRMWAREEXE 0x0031f2dc
// SYMBOL: _ZN12AlibabaCloud3OSS26ListMultipartUploadsResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::ListMultipartUploadsResult::~ListMultipartUploadsResult() {}

class CompleteMultipartUploadResult : public OssObjectResult {
public:
    virtual ~CompleteMultipartUploadResult();
private:
    _M location_;
    _M bucket_;
    _M key_;
    _M eTag_;
    _M encodingType_;
    uint8_t p1_[12];
    IStreamPtr content_;
};
// ADDRESS: FIRMWAREEXE 0x0031f388
// SYMBOL: _ZN12AlibabaCloud3OSS29CompleteMultipartUploadResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::CompleteMultipartUploadResult::~CompleteMultipartUploadResult() {}

class DeleteObjectTaggingResult : public OssObjectResult {
public:
    virtual ~DeleteObjectTaggingResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031f4a4
// SYMBOL: _ZN12AlibabaCloud3OSS25DeleteObjectTaggingResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::DeleteObjectTaggingResult::~DeleteObjectTaggingResult() {}

class GetObjectTaggingResult : public OssObjectResult {
public:
    virtual ~GetObjectTaggingResult();
private:
    Tagging tagging_;
};
// ADDRESS: FIRMWAREEXE 0x0031f500
// SYMBOL: _ZN12AlibabaCloud3OSS22GetObjectTaggingResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetObjectTaggingResult::~GetObjectTaggingResult() {}

class SetObjectTaggingResult : public OssObjectResult {
public:
    virtual ~SetObjectTaggingResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031f568
// SYMBOL: _ZN12AlibabaCloud3OSS22SetObjectTaggingResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::SetObjectTaggingResult::~SetObjectTaggingResult() {}

class CreateSelectObjectMetaResult : public OssResult {
public:
    virtual ~CreateSelectObjectMetaResult();
private:
    _M bucket_;
    _M key_;
    uint8_t p1_[40];
    _M errorMessage_;
};
// ADDRESS: FIRMWAREEXE 0x0031f5c4
// SYMBOL: _ZN12AlibabaCloud3OSS28CreateSelectObjectMetaResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::CreateSelectObjectMetaResult::~CreateSelectObjectMetaResult() {}

class SetObjectAclResult : public OssObjectResult {
public:
    virtual ~SetObjectAclResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031f640
// SYMBOL: _ZN12AlibabaCloud3OSS18SetObjectAclResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::SetObjectAclResult::~SetObjectAclResult() {}

class CreateSymlinkResult : public OssObjectResult {
public:
    virtual ~CreateSymlinkResult();
private:
    _M etag_;
};
// ADDRESS: FIRMWAREEXE 0x0031f69c
// SYMBOL: _ZN12AlibabaCloud3OSS19CreateSymlinkResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::CreateSymlinkResult::~CreateSymlinkResult() {}

class RestoreObjectResult : public OssObjectResult {
public:
    virtual ~RestoreObjectResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031f704
// SYMBOL: _ZN12AlibabaCloud3OSS19RestoreObjectResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::RestoreObjectResult::~RestoreObjectResult() {}

class GetSymlinkResult : public OssObjectResult {
public:
    virtual ~GetSymlinkResult();
private:
    _M symlink_;
    _M etag_;
};
// ADDRESS: FIRMWAREEXE 0x0031f760
// SYMBOL: _ZN12AlibabaCloud3OSS16GetSymlinkResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetSymlinkResult::~GetSymlinkResult() {}

class CopyObjectResult : public OssObjectResult {
public:
    virtual ~CopyObjectResult();
private:
    _M etag_;
    _M lastModified_;
    _M sourceVersionId_;
};
// ADDRESS: FIRMWAREEXE 0x0031f7d0
// SYMBOL: _ZN12AlibabaCloud3OSS16CopyObjectResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::CopyObjectResult::~CopyObjectResult() {}

class AppendObjectResult : public OssObjectResult {
public:
    virtual ~AppendObjectResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031f84c
// SYMBOL: _ZN12AlibabaCloud3OSS18AppendObjectResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::AppendObjectResult::~AppendObjectResult() {}

class GetObjectAclResult : public OssObjectResult {
public:
    virtual ~GetObjectAclResult();
private:
    Owner owner_;
};
// ADDRESS: FIRMWAREEXE 0x0031f8a8
// SYMBOL: _ZN12AlibabaCloud3OSS18GetObjectAclResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetObjectAclResult::~GetObjectAclResult() {}

class DeleteObjectVersionsResult : public OssResult {
public:
    virtual ~DeleteObjectVersionsResult();
private:
    uint8_t p0_[4];
    std::vector<DeletedObject> deletedObjects_;
};
// ADDRESS: FIRMWAREEXE 0x0031f910
// SYMBOL: _ZN12AlibabaCloud3OSS26DeleteObjectVersionsResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::DeleteObjectVersionsResult::~DeleteObjectVersionsResult() {}

class DeleteObjectsResult : public OssResult {
public:
    virtual ~DeleteObjectsResult();
private:
    uint8_t p0_[4];
    std::list<std::string> keyList_;
};
// ADDRESS: FIRMWAREEXE 0x0031f978
// SYMBOL: _ZN12AlibabaCloud3OSS19DeleteObjectsResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::DeleteObjectsResult::~DeleteObjectsResult() {}

class ListObjectVersionsResult : public OssResult {
public:
    virtual ~ListObjectVersionsResult();
private:
    _M name_;
    _M prefix_;
    _M keyMarker_;
    _M nextKeyMarker_;
    _M versionIdMarker_;
    _M nextVersionIdMarker_;
    _M delimiter_;
    _M encodingType_;
    uint8_t p1_[8];
    std::vector<std::string> commonPrefixes_;
    std::vector<ObjectVersionSummary> objectVersionSummarys_;
    std::vector<DeleteMarkerSummary> deleteMarkerSummarys_;
};
// ADDRESS: FIRMWAREEXE 0x0031f9e0
// SYMBOL: _ZN12AlibabaCloud3OSS24ListObjectVersionsResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::ListObjectVersionsResult::~ListObjectVersionsResult() {}

class ListObjectsV2Result : public OssResult {
public:
    virtual ~ListObjectsV2Result();
private:
    _M name_;
    _M prefix_;
    _M startAfter_;
    _M continuationToken_;
    _M nextContinuationToken_;
    _M delimiter_;
    _M encodingType_;
    uint8_t p1_[12];
    std::vector<std::string> commonPrefixes_;
    std::vector<ObjectSummary> objectSummarys_;
};
// ADDRESS: FIRMWAREEXE 0x0031faac
// SYMBOL: _ZN12AlibabaCloud3OSS19ListObjectsV2ResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::ListObjectsV2Result::~ListObjectsV2Result() {}

class GetBucketWormResult : public OssResult {
public:
    virtual ~GetBucketWormResult();
private:
    _M wormId_;
    _M creationDate_;
    _M state_;
};
// ADDRESS: FIRMWAREEXE 0x0031fb64
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketWormResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketWormResult::~GetBucketWormResult() {}

class GetBucketVersioningResult : public OssResult {
public:
    virtual ~GetBucketVersioningResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031fd20
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketVersioningResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketVersioningResult::~GetBucketVersioningResult() {}

class GetBucketTaggingResult : public OssResult {
public:
    virtual ~GetBucketTaggingResult();
private:
    Tagging tagging_;
};
// ADDRESS: FIRMWAREEXE 0x0031fe40
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketTaggingResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketTaggingResult::~GetBucketTaggingResult() {}

class GetBucketEncryptionResult : public OssResult {
public:
    virtual ~GetBucketEncryptionResult();
private:
    uint8_t p0_[4];
    _M KMSMasterKeyID_;
};
// ADDRESS: FIRMWAREEXE 0x0031fea8
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketEncryptionResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketEncryptionResult::~GetBucketEncryptionResult() {}

class GetBucketPaymentResult : public OssResult {
public:
    virtual ~GetBucketPaymentResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031ff10
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketPaymentResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketPaymentResult::~GetBucketPaymentResult() {}

class GetBucketPolicyResult : public OssResult {
public:
    virtual ~GetBucketPolicyResult();
private:
    _M policy_;
};
// ADDRESS: FIRMWAREEXE 0x0031ff6c
// SYMBOL: _ZN12AlibabaCloud3OSS21GetBucketPolicyResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketPolicyResult::~GetBucketPolicyResult() {}

class GetBucketStorageCapacityResult : public OssResult {
public:
    virtual ~GetBucketStorageCapacityResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031ffd4
// SYMBOL: _ZN12AlibabaCloud3OSS30GetBucketStorageCapacityResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketStorageCapacityResult::~GetBucketStorageCapacityResult() {}

class GetBucketCorsResult : public OssResult {
public:
    virtual ~GetBucketCorsResult();
private:
    std::list<CORSRule> ruleList_;
};
// ADDRESS: FIRMWAREEXE 0x00320030
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketCorsResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketCorsResult::~GetBucketCorsResult() {}

class GetBucketStatResult : public OssResult {
public:
    virtual ~GetBucketStatResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x00320098
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketStatResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketStatResult::~GetBucketStatResult() {}

class GetBucketLifecycleResult : public OssResult {
public:
    virtual ~GetBucketLifecycleResult();
private:
    std::vector<LifecycleRule> lifecycleRuleList_;
};
// ADDRESS: FIRMWAREEXE 0x003200f4
// SYMBOL: _ZN12AlibabaCloud3OSS24GetBucketLifecycleResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketLifecycleResult::~GetBucketLifecycleResult() {}

class GetBucketRefererResult : public OssResult {
public:
    virtual ~GetBucketRefererResult();
private:
    std::vector<std::string> refererList_;
};
// ADDRESS: FIRMWAREEXE 0x0032015c
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketRefererResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketRefererResult::~GetBucketRefererResult() {}

class GetBucketWebsiteResult : public OssResult {
public:
    virtual ~GetBucketWebsiteResult();
private:
    _M indexDocument_;
    _M errorDocument_;
};
// ADDRESS: FIRMWAREEXE 0x003201c4
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketWebsiteResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketWebsiteResult::~GetBucketWebsiteResult() {}

class GetBucketLoggingResult : public OssResult {
public:
    virtual ~GetBucketLoggingResult();
private:
    _M targetBucket_;
    _M targetPrefix_;
};
// ADDRESS: FIRMWAREEXE 0x00320234
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketLoggingResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketLoggingResult::~GetBucketLoggingResult() {}

class GetBucketLocationResult : public OssResult {
public:
    virtual ~GetBucketLocationResult();
private:
    _M location_;
};
// ADDRESS: FIRMWAREEXE 0x00320350
// SYMBOL: _ZN12AlibabaCloud3OSS23GetBucketLocationResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GetBucketLocationResult::~GetBucketLocationResult() {}

class ListBucketsResult : public OssResult {
public:
    virtual ~ListBucketsResult();
private:
    _M prefix_;
    _M marker_;
    _M nextMarker_;
    uint8_t p1_[8];
    std::vector<Bucket> buckets_;
};
// ADDRESS: FIRMWAREEXE 0x003203b8
// SYMBOL: _ZN12AlibabaCloud3OSS17ListBucketsResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::ListBucketsResult::~ListBucketsResult() {}

class VoidResult : public OssResult {
public:
    virtual ~VoidResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0032043c
// SYMBOL: _ZN12AlibabaCloud3OSS10VoidResultD1Ev
__attribute__((weak)) AlibabaCloud::OSS::VoidResult::~VoidResult() {}

class DownloadObjectRequest : public OssResumableBaseRequest {
public:
    virtual ~DownloadObjectRequest();
private:
    uint8_t p0_[20];
    _M modifiedSince_;
    _M unmodifiedSince_;
    std::vector<std::string> matchingETags_;
    std::vector<std::string> nonmatchingETags_;
    _M filePath_;
    _M tempFilePath_;
    IStreamPtr content_;
    std::map<std::string, std::string> responseHeaderParameters_;
    std::wstring filePathW_;
    std::wstring tempFilePathW_;
};
// ADDRESS: FIRMWAREEXE 0x00320498
// SYMBOL: _ZN12AlibabaCloud3OSS21DownloadObjectRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::DownloadObjectRequest::~DownloadObjectRequest() {}

class MultiCopyObjectRequest : public OssResumableBaseRequest {
public:
    virtual ~MultiCopyObjectRequest();
private:
    _M srcBucket_;
    _M srcKey_;
    _M encodingType_;
    ObjectMetaData metaData_; // stock D1 0x320558 calls ObjectMetaData D1 (+0x78)
};
// ADDRESS: FIRMWAREEXE 0x00320558
// SYMBOL: _ZN12AlibabaCloud3OSS22MultiCopyObjectRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::MultiCopyObjectRequest::~MultiCopyObjectRequest() {}

class CompleteMultipartUploadRequest : public OssObjectRequest {
public:
    virtual ~CompleteMultipartUploadRequest();
private:
    std::vector<Part> partList_;
    _M uploadId_;
    _M encodingType_;
    uint8_t p2_[4];
    ObjectMetaData metaData_;
};
// ADDRESS: FIRMWAREEXE 0x003288e4
// SYMBOL: _ZN12AlibabaCloud3OSS30CompleteMultipartUploadRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::CompleteMultipartUploadRequest::~CompleteMultipartUploadRequest() {}

class ListPartsRequest : public OssObjectRequest {
public:
    virtual ~ListPartsRequest();
private:
    _M uploadId_;
    uint8_t p1_[16];
    _M encodingType_;
};
// ADDRESS: FIRMWAREEXE 0x003289d8
// SYMBOL: _ZN12AlibabaCloud3OSS16ListPartsRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::ListPartsRequest::~ListPartsRequest() {}

class HmacSha1Signer : public Signer {
public:
    virtual ~HmacSha1Signer();
private:
};
// ADDRESS: FIRMWAREEXE 0x0034ffb4
// SYMBOL: _ZN12AlibabaCloud3OSS14HmacSha1SignerD1Ev
AlibabaCloud::OSS::HmacSha1Signer::~HmacSha1Signer() {}

// (Signer class def pinned above; VA spot here)
// ADDRESS: FIRMWAREEXE 0x00350124
// SYMBOL: _ZN12AlibabaCloud3OSS6SignerD1Ev
AlibabaCloud::OSS::Signer::~Signer() {}

// --- Http / OutputFormat cluster (VA 0x003503d4..0x0036ac5c) ---
// HttpRequest/HttpResponse class defs + dtors are at
// 0x0032f85b4/0x0032f89e8 above (VA order); no forward
// redeclaration needed here. Client/HttpClient/Executor/
// OutputFormat subclass dtors below stay VA-ordered.
// Client/HttpClient/Executor/OutputFormat slot layout per stock vtables
// (_ZTV...6ClientE 24B, _ZTV...10HttpClientE 20B, _ZTV...8ExecutorE 20B,
// _ZTV...12OutputFormatE 28B): NULL,NULL dtor slots (non-pure
// dtor declarations below, Signer note) + one pure virtual each
// (buildHttpRequest/hasResponseError concrete, makeRequest, execute,
// validate concrete/toXML/Type); only slot count/order affects
// vtable size here. Signatures must still match stock mangling:
// Client::buildHttpRequest is pure slot 4 of _ZTV...6ClientE and
// mangles _ZNK...6Client16buildHttpRequestERKSsRKNS0_14ServiceRequestENS0_4Http6MethodE
// (.symtab; upstream Client.h, cf. lib_batch9_oss_client.cpp OssClientImpl
// override @0x30c641). The former void/int stand-in mangled a
// nonexistent symbol and did not match the vtable slot identity
// (shared_ptr<HttpRequest> returns by value, Http::Method not int).
// HttpRequest is defined above (line ~796) so the signature binds.
namespace Http { enum Method { Method_Default = 0 }; }
class HttpClient;
class ClientConfiguration { // 100B, layout in oss_dtors_w35.cpp
public:
    ~ClientConfiguration();
private:
    std::string userAgent;
    uint32_t rest_[24];
};
class Client {
public:
    // Stock _ZTV...6ClientE 0x69e1c8 24B: offset-to-top/RTTI,NULL,NULL,pure,hasResponseError. Non-pure dtor (Signer note).
    virtual ~Client();
    virtual std::shared_ptr<HttpRequest> buildHttpRequest(const std::string &, const ServiceRequest &, Http::Method) const = 0;
    virtual bool hasResponseError(const std::shared_ptr<HttpResponse> &) const;
private:
    uint32_t p0_[3];                         // +0x04 (requestDateOffset_ u64 at +0x08)
    std::string serviceName_;                // +0x10
    ClientConfiguration configuration_;      // +0x14
    std::shared_ptr<HttpClient> httpClient_; // +0x78
};
// ADDRESS: FIRMWAREEXE 0x003503d4
// SYMBOL: _ZN12AlibabaCloud3OSS6ClientD1Ev
AlibabaCloud::OSS::Client::~Client() {}

class HttpClient {
public:
    // Stock _ZTV...10HttpClientE 0x69e200 20B: offset-to-top/RTTI,NULL,NULL,pure (makeRequest). Non-pure dtor (Signer note).
    virtual ~HttpClient();
    virtual void makeRequest(const std::shared_ptr<HttpRequest> &) = 0;
protected:
    std::atomic<bool> disable_;
    std::mutex requestLock_;
    std::condition_variable requestSignal_;
};
// ADDRESS: FIRMWAREEXE 0x00351fdc
// SYMBOL: _ZN12AlibabaCloud3OSS10HttpClientD1Ev
AlibabaCloud::OSS::HttpClient::~HttpClient() {}

// (HttpMessage class def pinned above; VA spot here)
// ADDRESS: FIRMWAREEXE 0x00352aa4
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpMessageD1Ev
AlibabaCloud::OSS::HttpMessage::~HttpMessage() {}

class Runnable;
class Executor {
public:
    // Stock _ZTV...8ExecutorE 0x69e280 20B: offset-to-top/RTTI,NULL,NULL,pure (execute). Non-pure dtor (Signer note).
    virtual ~Executor();
    virtual void execute(Runnable *) = 0;
private:
};
// ADDRESS: FIRMWAREEXE 0x00355614
// SYMBOL: _ZN12AlibabaCloud3OSS8ExecutorD1Ev
AlibabaCloud::OSS::Executor::~Executor() {}

class SelectObjectRequest : public GetObjectRequest {
public:
    virtual ~SelectObjectRequest();
private:
    uint8_t p0_[4];
    _M expression_;
    uint8_t p1_[24];
    std::shared_ptr<std::streambuf> streamBuffer_;
    IStreamPtr upperContent_;
    IOStreamFactory upperResponseStreamFactory_;
};
// ADDRESS: FIRMWAREEXE 0x00368088
// SYMBOL: _ZN12AlibabaCloud3OSS19SelectObjectRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::SelectObjectRequest::~SelectObjectRequest() {}

class OutputFormat {
public:
    // Stock _ZTV...12OutputFormatE 0x69e490 28B: offset-to-top/RTTI,NULL,NULL,validate,pure,pure. Non-pure dtor (Signer note).
    virtual ~OutputFormat();
    virtual const _M &validate() const;
    virtual const _M &toXML() const = 0;
    virtual const _M &Type() const = 0;
private:
};
// ADDRESS: FIRMWAREEXE 0x0036aba0
// SYMBOL: _ZN12AlibabaCloud3OSS12OutputFormatD1Ev
__attribute__((weak)) AlibabaCloud::OSS::OutputFormat::~OutputFormat() {}

class JSONOutputFormat : public OutputFormat {
public:
    virtual ~JSONOutputFormat();
    // Stock _ZTV...16JSONOutputFormatE 0x69e450 28B: concrete
    // toXML/Type in slots 5-6 (not __cxa_pure_virtual); declaring
    // the overrides keeps those slots concrete. Bodies are
    // undefined here (defined in the JSONOutputFormat TU).
    virtual const _M &toXML() const;
    virtual const _M &Type() const;
private:
    uint8_t p0_[4];
    _M recordDelimiter_;
};
// ADDRESS: FIRMWAREEXE 0x0036abf4
// SYMBOL: _ZN12AlibabaCloud3OSS16JSONOutputFormatD1Ev
__attribute__((weak)) AlibabaCloud::OSS::JSONOutputFormat::~JSONOutputFormat() {}

class CSVOutputFormat : public OutputFormat {
public:
    virtual ~CSVOutputFormat();
    // Stock _ZTV...15CSVOutputFormatE 0x69e470 28B: concrete
    // toXML/Type in slots 5-6 (not __cxa_pure_virtual); see JSON.
    virtual const _M &toXML() const;
    virtual const _M &Type() const;
private:
    uint8_t p0_[4];
    _M recordDelimiter_;
    _M fieldDelimiter_;
};
// ADDRESS: FIRMWAREEXE 0x0036ac5c
// SYMBOL: _ZN12AlibabaCloud3OSS15CSVOutputFormatD1Ev
__attribute__((weak)) AlibabaCloud::OSS::CSVOutputFormat::~CSVOutputFormat() {}

class GenerateRTMPSignedUrlRequest : public LiveChannelRequest {
public:
    virtual ~GenerateRTMPSignedUrlRequest();
private:
    // Per lib_batch7_oss_sdk.cpp (setPlayList/PlayList/setExpires):
    // playList_ string at +0x00 of derived (0x3c past base), then
    // expires_ 8B span. _M keeps the stock D1 call identical.
    _M playList_;
    uint8_t m_expires_[8];
};
// ADDRESS: FIRMWAREEXE 0x00371a18
// SYMBOL: _ZN12AlibabaCloud3OSS28GenerateRTMPSignedUrlRequestD1Ev
__attribute__((weak)) AlibabaCloud::OSS::GenerateRTMPSignedUrlRequest::~GenerateRTMPSignedUrlRequest() {}

} // namespace OSS
} // namespace AlibabaCloud
