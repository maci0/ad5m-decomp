// Wave 41 prebuild-cloud-w41 (-O0 -std=gnu++11)
// Target:
//   0x002c7534 (2366 B) _ZN11CloudClient15registerPrinterER11PrinterInfo

#include <stdint.h>
#include <iostream>
#include <string>
#include <vector>

struct PrinterInfo {
    std::string registrationCode; // +0x00
    std::string printerName;      // +0x04
    std::string vid;              // +0x08
    std::string pid;              // +0x0c
    std::string sn;               // +0x10
    std::string mac;              // +0x14
    std::string printerType;      // +0x18
    std::string measure;          // +0x1c
    int extruderCount;            // +0x20
    int extruderSepCount;         // +0x24
    std::string version;          // +0x28
    std::string authToken;        // +0x2c
};

class NetworkManager {
public:
    int post(const std::string &url,
             const std::vector<std::string> &headers,
             const std::string &body,
             std::string &response);
};

class CloudClient {
public:
    int registerPrinter(PrinterInfo &info);
    void setPrinterInfo(PrinterInfo &info);
    void setConnectionStatus(bool status);
    void doConnectionStatusNotify();

private:
    NetworkManager *m_net; // +0x00
    std::string m_baseUrl; // +0x04
};

namespace Json {
enum ValueType {
    nullValue = 0
};

class Value {
public:
    Value(ValueType type = nullValue);
    Value(int value);
    Value(const std::string &value);
    ~Value();

    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    bool isMember(const char *key) const;
    bool isInt() const;
    bool isString() const;
    int asInt() const;
    std::string asString() const;

private:
    uint64_t pad_[3]; // 24 bytes
};

class FastWriter {
public:
    FastWriter();
    ~FastWriter();
    std::string write(const Value &root);

private:
    void *vptr_pad_; // +0x00 (total 12 bytes)
    uint32_t pad_[2];
};

class Reader {
public:
    Reader();
    ~Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);

private:
    uint8_t pad_[0x74]; // 116 bytes
};
} // namespace Json

// ADDRESS: FIRMWAREEXE 0x002c7534
// SYMBOL: _ZN11CloudClient15registerPrinterER11PrinterInfo
int CloudClient::registerPrinter(PrinterInfo &info)
{
    if (info.vid.empty() || info.pid.empty() ||
        (info.sn.empty() && info.mac.empty()) ||
        info.version.empty() || info.printerType.empty() ||
        info.measure.empty() || info.extruderCount <= 0 ||
        info.extruderSepCount <= 0 || info.extruderSepCount > info.extruderCount) {
        std::cout << "invalid printer info" << std::endl;
        return -1;
    }

    Json::Value root;
    root["RegistrationCode"] = info.registrationCode;
    root["PrinterName"] = info.printerName;
    root["Vid"] = info.vid;
    root["Pid"] = info.pid;
    root["SN"] = info.sn;
    root["MAC"] = info.mac;
    root["PrinterType"] = info.printerType;
    root["Measure"] = info.measure;
    root["ExtruderCount"] = info.extruderCount;
    root["ExtruderSepCount"] = info.extruderSepCount;
    root["Version"] = info.version;
    root["AuthToken"] = info.authToken;

    Json::FastWriter writer;
    std::string reqBody = writer.write(root);

    std::vector<std::string> headers;
    headers.push_back("Content-Type: application/json");

    std::string response;
    std::string url = m_baseUrl + "/printer/register";
    int ret = m_net->post(url, headers, reqBody, response);
    if (ret < 0) {
        std::cout << "register printer failed" << std::endl;
        return -1;
    }

    Json::Reader reader;
    if (!reader.parse(response, root, true)) {
        return -1;
    }

    if (root.isMember("ErrorCode") && root["ErrorCode"].isInt()) {
        int errorCode = root["ErrorCode"].asInt();
        if (errorCode != 200) {
            if (root.isMember("Message") && root["Message"].isString()) {
                std::string msg = root["Message"].asString();
                std::cout << "message: " << msg << std::endl;
            }
            return -1;
        }
    }

    if (!root.isMember("RegistrationCode") || !root["RegistrationCode"].isString()) {
        std::cout << "regisgter: no RegistrationCode" << std::endl;
        return -1;
    }

    info.registrationCode = root["RegistrationCode"].asString();
    if (root.isMember("AuthToken") && root["AuthToken"].isString()) {
        info.authToken = root["AuthToken"].asString();
    }
    if (root.isMember("PrinterName") && root["PrinterName"].isString()) {
        info.printerName = root["PrinterName"].asString();
    }

    setPrinterInfo(info);
    setConnectionStatus(true);
    doConnectionStatusNotify();
    return 0;
}
