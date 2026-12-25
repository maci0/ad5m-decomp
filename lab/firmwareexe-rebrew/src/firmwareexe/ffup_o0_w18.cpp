// Wave 18 (-O0):
//   NetworkManager::post (0x002cac6c, 442 B)
//   threadStatus (0x002c9cb4, 740 B)
//   parseRsp (0x002c930c, 2470 B)
//   status2json (0x002c875c, 2990 B)

#include <stdint.h>
#include <pthread.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <unistd.h>
#include <vector>

// Minimal libcurl declarations matching curl/curl.h ABI on ARM32
typedef void CURL;
enum CURLcode {
    CURLE_OK = 0,
    CURLE_FAILED_INIT = 2
};
struct curl_slist;

enum CURLoption {
    CURLOPT_TIMEOUT = 13,
    CURLOPT_NOPROGRESS = 43,
    CURLOPT_POSTFIELDSIZE = 60,
    CURLOPT_SSL_VERIFYPEER = 64,
    CURLOPT_SSL_VERIFYHOST = 81,
    CURLOPT_WRITEDATA = 10001,
    CURLOPT_URL = 10002,
    CURLOPT_POSTFIELDS = 10015,
    CURLOPT_HTTPHEADER = 10023,
    CURLOPT_PROGRESSDATA = 10057,
    CURLOPT_WRITEFUNCTION = 20011,
    CURLOPT_PROGRESSFUNCTION = 20056,
    CURLOPT_RESUME_FROM_LARGE = 30116
};

extern "C" {
CURL *curl_easy_init(void);
void curl_easy_cleanup(CURL *curl);
CURLcode curl_easy_setopt(CURL *curl, CURLoption option, ...);
CURLcode curl_easy_perform(CURL *curl);
struct curl_slist *curl_slist_append(struct curl_slist *list, const char *data);
void curl_slist_free_all(struct curl_slist *list);
}

// Minimal jsoncpp 1.8.4 ABI declarations (sizeof(Value)=0x18, Reader=0x74, FastWriter=0x0c)
namespace Json {
enum ValueType {
    nullValue = 0
};

class Value {
public:
    union {
        double align_;
        uint8_t pad[0x18];
    };

    Value(ValueType type = nullValue);
    Value(int value);
    Value(double value);
    Value(const std::string &value);
    ~Value();

    Value &operator=(const Value &other);
    Value &operator=(Value &&other);

    Value &operator[](const char *key);
    Value &append(Value &&value);
    bool isMember(const char *key) const;
    bool isInt() const;
    bool isDouble() const;
    bool isString() const;
    bool isObject() const;
    int asInt() const;
    float asFloat() const;
    std::string asString() const;
};

class Reader {
public:
    uint8_t pad[0x74];

    Reader();
    ~Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);
};

class FastWriter {
public:
    uint8_t pad[0x0c];

    FastWriter();
    ~FastWriter();
    std::string write(const Value &root);
};
} // namespace Json

// Canonical 12B MemoryStruct per ff_batch10_o0_sdk2.cpp
struct MemoryStruct {
    char *memory;
    size_t size;
    size_t cap;
};

struct StatusRspData {
    std::string jobId;          // +0x00
    std::string gcodePath;      // +0x04
    std::string gcodeName;      // +0x08
    std::string tmpModel;       // +0x0c
    std::string support;        // +0x10
    float estimateTime;         // +0x14
    float estimateLengthRight;  // +0x18
    float estimateLengthLeft;   // +0x1c (sizeof = 0x20)
    StatusRspData();
    ~StatusRspData();
};

struct StatusRsp {
    std::string registrationCode;  // +0x00
    std::string authToken;         // +0x04
    std::string printerName;       // +0x08
    int errorCode;                 // +0x0c
    std::string message;           // +0x10
    std::string command;           // +0x14
    StatusRspData data;            // +0x18 (0x20 -> sizeof = 0x38)
    StatusRsp();
    ~StatusRsp();
};

struct PrinterInfo {
    std::string registrationCode;  // +0x00
    std::string printerName;       // +0x04
    std::string vid;               // +0x08
    std::string pid;               // +0x0c
    std::string sn;                // +0x10
    std::string mac;               // +0x14
    std::string printerType;       // +0x18
    std::string measure;           // +0x1c
    int extruderCount;             // +0x20
    int extruderSepCount;          // +0x24
    std::string version;           // +0x28
    std::string authToken;         // +0x2c (sizeof = 0x30)
    PrinterInfo();
    ~PrinterInfo();
};

struct StatusDetail {
    std::string printerName;       // +0x00
    std::string registrationCode;  // +0x04
    std::string firmwareVersion;   // +0x08
    std::string printerType;       // +0x0c
    std::string measure;           // +0x10
    std::string ipAddress;         // +0x14
    int door;                      // +0x18
    int filament;                  // +0x1c
    float cumulativeFilament;      // +0x20
    std::string jobId;             // +0x24
    std::string jobStatus;         // +0x28
    int jobErrorCode;              // +0x2c
    std::string gcodePath;         // +0x30
    std::string gcodeName;         // +0x34
    std::string tmpModel;          // +0x38
    std::string support;           // +0x3c
    float printProgress;           // +0x40
    int duration;                  // +0x44
    int curTemps[2];               // +0x48
    int targetTemps[2];            // +0x50
    int platformCurTemp;           // +0x58
    int platformTargetTemp;        // +0x5c
    float downloadProgress;        // +0x60
    float estimateTime;            // +0x64
    float estimateLengthRight;     // +0x68
    float estimateLengthLeft;      // +0x6c (sizeof = 0x70)
};

struct PrinterStatus {
    std::string registrationCode;  // +0x00
    std::string sn;                // +0x04
    std::string mac;               // +0x08
    std::string authToken;         // +0x0c
    std::string status;            // +0x10
    int errorCode;                 // +0x14
    std::string message;           // +0x18
    StatusDetail detail;           // +0x1c (0x70)
    std::string snapshot;          // +0x8c (sizeof = 0x90)
    PrinterStatus();
    PrinterStatus(const PrinterStatus &other);
    ~PrinterStatus();
};

class NetworkManager {
public:
    long m_timeout;          // +0x00
    pthread_mutex_t m_mutex; // +0x04

    static size_t write_func_common(void *ptr, size_t size, size_t nmemb, void *stream);
    int post(const std::string &url,
             const std::vector<std::string> &headers,
             const std::string &data,
             std::string &response);
};

int status2json(const PrinterStatus &status, std::string &out);
int parseRsp(std::string &rsp, StatusRsp &out);

class CloudClient {
public:
    NetworkManager *m_netMgr;  // +0x00
    std::string m_baseUrl;     // +0x04

    int getPrinterInfo(PrinterInfo &info);
    int setPrinterInfo(PrinterInfo &info);
    int doNotify(StatusRsp *rsp);
    int getConnectionStatus(bool &status);
    int setConnectionStatus(bool status);
    int doConnectionStatusNotify();
    int getStatus(PrinterStatus &status);
    int setStatus(const PrinterStatus &status);
    int getInterval();
    int generateSnapshot();
    std::string snapshot();
};

// ADDRESS: FIRMWAREEXE 0x002cac6c
// SYMBOL: _ZN14NetworkManager4postERKSsRKSt6vectorISsSaISsEES1_RSs
int NetworkManager::post(const std::string &url,
                         const std::vector<std::string> &headers,
                         const std::string &data,
                         std::string &response)
{
    int ret = 0;
    MemoryStruct chunk;
    chunk.memory = 0;
    chunk.size = 0;

    CURL *curl = curl_easy_init();
    if (!curl) {
        std::cerr << "curl_easy_init failed" << std::endl;
        return ret;
    }

    struct curl_slist *slist = 0;
    std::vector<std::string>::const_iterator it;
    for (it = headers.begin(); it != headers.end(); it++) {
        slist = curl_slist_append(slist, it->c_str());
    }

    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    if (slist != 0) {
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, slist);
    }
    if (m_timeout > 0) {
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, m_timeout);
    }
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, &NetworkManager::write_func_common);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, data.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, (long long)data.size());
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);

    CURLcode res = curl_easy_perform(curl);
    if (res == 0) {
        chunk.memory[chunk.size] = '\0';
        response = chunk.memory;
    } else {
        response = "";
        ret = -1;
        goto cleanup;
    }

cleanup:
    if (chunk.memory != 0) {
        free(chunk.memory);
    }
    if (slist != 0) {
        curl_slist_free_all(slist);
    }
    if (curl != 0) {
        curl_easy_cleanup(curl);
    }
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002c875c
// SYMBOL: _Z11status2jsonRK13PrinterStatusRSs
int status2json(const PrinterStatus &status, std::string &out)
{
    Json::Value curTemps;
    curTemps.append(status.detail.curTemps[0]);
    curTemps.append(status.detail.curTemps[1]);

    Json::Value targetTemps;
    targetTemps.append(status.detail.targetTemps[0]);
    targetTemps.append(status.detail.targetTemps[1]);

    Json::Value detail;
    detail["PrinterName"] = status.detail.printerName;
    detail["RegistrationCode"] = status.detail.registrationCode;
    detail["FirmwareVersion"] = status.detail.firmwareVersion;
    detail["PrinterType"] = status.detail.printerType;
    detail["Measure"] = status.detail.measure;
    detail["IPAddress"] = status.detail.ipAddress;
    detail["Door"] = status.detail.door;
    detail["Filament"] = status.detail.filament;
    detail["CumulativeFilament"] = status.detail.cumulativeFilament;
    detail["JobID"] = status.detail.jobId;
    detail["JobStatus"] = status.detail.jobStatus;
    detail["JobErrorCode"] = status.detail.jobErrorCode;
    detail["GcodePath"] = status.detail.gcodePath;
    detail["GcodeName"] = status.detail.gcodeName;
    detail["TmpModel"] = status.detail.tmpModel;
    detail["Support"] = status.detail.support;
    detail["PrintProgress"] = status.detail.printProgress;
    detail["Duration"] = status.detail.duration;
    detail["PlatformCurTemp"] = status.detail.platformCurTemp;
    detail["PlatformTargetTemp"] = status.detail.platformTargetTemp;
    detail["DownloadProgress"] = status.detail.downloadProgress;
    detail["EstimateTime"] = status.detail.estimateTime;
    detail["EstimateLengthRight"] = status.detail.estimateLengthRight;
    detail["EstimateLengthLeft"] = status.detail.estimateLengthLeft;
    detail["CurTemps"] = curTemps;
    detail["TargetTemps"] = targetTemps;

    Json::Value root;
    root["RegistrationCode"] = status.registrationCode;
    root["SN"] = status.sn;
    root["MAC"] = status.mac;
    root["AuthToken"] = status.authToken;
    root["Status"] = status.status;
    root["ErrorCode"] = status.errorCode;
    root["Message"] = status.message;
    root["Detail"] = detail;
    root["Snapshot"] = status.snapshot;

    Json::FastWriter writer;
    out = writer.write(root);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002c930c
// SYMBOL: _Z8parseRspRSsR9StatusRsp
int parseRsp(std::string &rsp, StatusRsp &out)
{
    out.errorCode = 0;
    out.message = "";
    out.authToken = "";
    out.registrationCode = "";
    out.command = "";
    out.data.jobId = "";
    out.data.gcodePath = "";

    Json::Value root;
    Json::Reader reader;
    if (!reader.parse(rsp, root)) {
        puts("parse json error");
        return -1;
    }

    if (root.isMember("ErrorCode") && root["ErrorCode"].isInt()) {
        out.errorCode = root["ErrorCode"].asInt();
    }
    if (root.isMember("Message") && root["Message"].isString()) {
        out.message = root["Message"].asString();
    }
    if (root.isMember("AuthToken") && root["AuthToken"].isString()) {
        out.authToken = root["AuthToken"].asString();
    }
    if (root.isMember("PrinterName") && root["PrinterName"].isString()) {
        out.printerName = root["PrinterName"].asString();
    }
    if (root.isMember("RegistrationCode") && root["RegistrationCode"].isString()) {
        out.registrationCode = root["RegistrationCode"].asString();
    }
    if (root.isMember("Command") && root["Command"].isString()) {
        out.command = root["Command"].asString();
    }
    if (root.isMember("Data") && root["Data"].isObject()) {
        if (root["Data"].isMember("JobID") && root["Data"]["JobID"].isString()) {
            out.data.jobId = root["Data"]["JobID"].asString();
        }
        if (root["Data"].isMember("GcodePath") && root["Data"]["GcodePath"].isString()) {
            out.data.gcodePath = root["Data"]["GcodePath"].asString();
        }
        if (root["Data"].isMember("GcodeName") && root["Data"]["GcodeName"].isString()) {
            out.data.gcodeName = root["Data"]["GcodeName"].asString();
        }
        if (root["Data"].isMember("TmpModel") && root["Data"]["TmpModel"].isString()) {
            out.data.tmpModel = root["Data"]["TmpModel"].asString();
        }
        if (root["Data"].isMember("Support") && root["Data"]["Support"].isString()) {
            out.data.support = root["Data"]["Support"].asString();
        }
        if (root["Data"].isMember("EstimateTime") && root["Data"]["EstimateTime"].isDouble()) {
            out.data.estimateTime = root["Data"]["EstimateTime"].asFloat();
        }
        if (root["Data"].isMember("EstimateLengthRight") && root["Data"]["EstimateLengthRight"].isDouble()) {
            out.data.estimateLengthRight = root["Data"]["EstimateLengthRight"].asFloat();
        }
        if (root["Data"].isMember("EstimateLengthLeft") && root["Data"]["EstimateLengthLeft"].isDouble()) {
            out.data.estimateLengthLeft = root["Data"]["EstimateLengthLeft"].asFloat();
        }
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002c9cb4
// SYMBOL: _Z12threadStatusPv
void *threadStatus(void *arg)
{
    CloudClient *client = (CloudClient *)arg;
    std::vector<std::string> headers;
    headers.push_back("Content-Type: application/json");
    std::string url = client->m_baseUrl + "/printer/status";
    PrinterStatus status;
    StatusRsp rsp;
    std::string body;
    std::string rspStr;
    while (true) {
        client->getStatus(status);
        if (client->generateSnapshot() == 0) {
            status.snapshot = client->snapshot();
        }
        status2json(status, body);
        int ret = client->m_netMgr->post(url, headers, body, rspStr);
        if (ret == 0) {
            bool connStatus;
            client->getConnectionStatus(connStatus);
            if (!connStatus) {
                client->setConnectionStatus(true);
                client->doConnectionStatusNotify();
            }
            parseRsp(rspStr, rsp);
        } else {
            bool connStatus;
            client->getConnectionStatus(connStatus);
            if (connStatus) {
                client->setConnectionStatus(false);
                client->doConnectionStatusNotify();
            }
        }
        if (status.detail.printerName != rsp.printerName) {
            PrinterInfo info;
            client->getPrinterInfo(info);
            info.printerName = rsp.printerName;
            client->setPrinterInfo(info);
            status.detail.printerName = rsp.printerName;
        }
        if (status.authToken != rsp.authToken) {
            status.authToken = rsp.authToken;
            client->setStatus(status);
        } else {
            client->doNotify(&rsp);
            sleep(client->getInterval());
        }
    }
}
