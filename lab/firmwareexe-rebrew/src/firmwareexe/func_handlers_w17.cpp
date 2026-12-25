#include <cstdio>
#include <functional>
#include <memory>
#include <string>

namespace httplib {
struct Request;
struct Response;
struct ContentReader;
struct MultipartFormData;
}

class OrcaServer {
public:
    void request_check_code(const httplib::Request &, httplib::Response &);
    void request_detail(const httplib::Request &, httplib::Response &);
    void request_product(const httplib::Request &, httplib::Response &);
    void request_control(const httplib::Request &, httplib::Response &);
    void request_gcode_list(const httplib::Request &, httplib::Response &);
    void request_gcode_thumb(const httplib::Request &, httplib::Response &);
    void request_print_gcode(const httplib::Request &, httplib::Response &);
    void request_get_thum(const httplib::Request &, httplib::Response &);
    void request_notifyWanBind(const httplib::Request &, httplib::Response &);
    void request_upload_gcode(const httplib::Request &, httplib::Response &, const httplib::ContentReader &);
    void setUploadProgress(int cur, int total);
};

class MqttManager {
public:
    void onReconnectedSuccess();
};

namespace ffupserver {
enum PackageType { Pkg0 = 0 };
}

class UpdateManager {
public:
    virtual ~UpdateManager();
    void onIntStr(int, const std::string &);
    void onProgress(ffupserver::PackageType, double, double);
};

namespace ssio {
struct message;
struct list;
namespace client {
struct close_reason;
}
}

class PolarClient {
public:
    virtual ~PolarClient();
    void onVoid();
    void onClose(const ssio::client::close_reason &);
    void onStr(const std::string &);
    void onMsg(const std::string &, const std::shared_ptr<ssio::message> &, bool, ssio::list &);
};

void _dummy_cb_ii(int, int);
void _dummy_cb_jxxp(unsigned int, long long, long long, void *);

// OrcaServer::doOrcaServer lambdas, in the order of the stock numbers
// (EUl..E_, E0_ .. E9_): ten [this] handlers, then an empty one.
void _emit_orca_lambdas(OrcaServer *self) {
    typedef std::function<void(const httplib::Request &, httplib::Response &)> Handler;
    Handler f0 = [self](const httplib::Request &req, httplib::Response &res) { self->request_check_code(req, res); };
    Handler f1 = [self](const httplib::Request &req, httplib::Response &res) { self->request_detail(req, res); };
    Handler f2 = [self](const httplib::Request &req, httplib::Response &res) { self->request_product(req, res); };
    std::function<void(const httplib::Request &, httplib::Response &, const httplib::ContentReader &)> f3 =
        [self](const httplib::Request &req, httplib::Response &res, const httplib::ContentReader &cr) {
            self->request_upload_gcode(req, res, cr);
        };
    Handler f4 = [self](const httplib::Request &req, httplib::Response &res) { self->request_control(req, res); };
    Handler f5 = [self](const httplib::Request &req, httplib::Response &res) { self->request_gcode_list(req, res); };
    Handler f6 = [self](const httplib::Request &req, httplib::Response &res) { self->request_gcode_thumb(req, res); };
    Handler f7 = [self](const httplib::Request &req, httplib::Response &res) { self->request_print_gcode(req, res); };
    Handler f8 = [self](const httplib::Request &req, httplib::Response &res) { self->request_get_thum(req, res); };
    Handler f9 = [self](const httplib::Request &req, httplib::Response &res) { self->request_notifyWanBind(req, res); };
    std::function<void(const httplib::Request &, const httplib::Response &)> f10 =
        [](const httplib::Request &, const httplib::Response &) {};
    (void)f0; (void)f1; (void)f2; (void)f3; (void)f4; (void)f5; (void)f6; (void)f7; (void)f8; (void)f9; (void)f10;
}

// MqttManager::mqttInit lambda: only its _Base_manager is taken from here;
// the _M_invoke body is in other_w28.cpp.
void _emit_mqtt_lambda(MqttManager *self) {
    std::function<void(const std::string &)> f = [self](const std::string &) { self->onReconnectedSuccess(); };
    (void)f;
}

// Emit request_upload_gcode lambdas (28B/20B capture _Base_manager + 44B _M_invoke)
void _emit_upload_lambdas(OrcaServer *self, bool *hasErr, int *curBytes, FILE *fp, int *totalBytes, int a, int b) {
    // 28B capture -> 78B _Base_manager (0x1e79f0)
    std::function<bool(const httplib::MultipartFormData &)> f_mp =
        [self, hasErr, curBytes, fp, totalBytes, a, b](const httplib::MultipartFormData &) {
            (void)self; (void)hasErr; (void)curBytes; (void)fp; (void)totalBytes; (void)a; (void)b;
            return true;
        };
    (void)f_mp;

    // 20B capture -> 72B _Base_manager (0x1e7a40) and 44B _M_invoke (0x1e826c)
    std::function<bool(const char *, unsigned int)> f_chunk =
        [hasErr, curBytes, fp, totalBytes, self](const char *, unsigned int len) {
            if (!*hasErr) {
                *curBytes += (int)len;
                fflush(fp);
                self->setUploadProgress(*curBytes, *totalBytes);
            }
            return true;
        };
    (void)f_chunk;
}

// Emit UpdateManager std::_Bind<std::_Mem_fn<...>>
void _emit_update_mgr_binds(UpdateManager *um) {
    std::function<void(int, const std::string &)> f1 =
        std::bind(&UpdateManager::onIntStr, um, std::placeholders::_1, std::placeholders::_2);
    std::function<void(ffupserver::PackageType, double, double)> f2 =
        std::bind(&UpdateManager::onProgress, um, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3);
    (void)f1; (void)f2;
}

// Emit PolarClient std::_Bind<std::_Mem_fn<...>>
void _emit_polar_binds(PolarClient *pc) {
    std::function<void()> f0 = std::bind(&PolarClient::onVoid, pc);
    std::function<void(unsigned int, unsigned int)> f0_jj = std::bind(&PolarClient::onVoid, pc);
    std::function<void(const ssio::client::close_reason &)> f1 =
        std::bind(&PolarClient::onClose, pc, std::placeholders::_1);
    std::function<void(const std::string &)> f2 =
        std::bind(&PolarClient::onStr, pc, std::placeholders::_1);
    std::function<void(const std::string &, const std::shared_ptr<ssio::message> &, bool, ssio::list &)> f3 =
        std::bind(&PolarClient::onMsg, pc, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4);
    (void)f0; (void)f0_jj; (void)f1; (void)f2; (void)f3;
}

// Emit plain fn ptr wrappers
void _emit_fnptr_wrappers() {
    std::function<void(int, int)> f_ii =
        std::bind(_dummy_cb_ii, std::placeholders::_1, std::placeholders::_2);
    std::function<void(unsigned int, long long, long long, void *)> f_jxxp = _dummy_cb_jxxp;
    (void)f_ii; (void)f_jxxp;
}

// Verified matches (42 total: 10 EXACT + 32 RELOC)
// ADDRESS: FIRMWAREEXE 0x000725ec
// SYMBOL: _ZNSt17_Function_handlerIFviiESt5_BindIFPS0_St12_PlaceholderILi1EES3_ILi2EEEEE9_M_invokeERKSt9_Any_dataii
static void _anchor_000725ec() {}

// ADDRESS: FIRMWAREEXE 0x000725f8
// SYMBOL: _ZNSt14_Function_base13_Base_managerISt5_BindIFPFviiESt12_PlaceholderILi1EES4_ILi2EEEEE10_M_managerERSt9_Any_dataRKSA_St18_Manager_operation
static void _anchor_000725f8() {}

// ADDRESS: FIRMWAREEXE 0x001d0760
// SYMBOL: _ZNSt17_Function_handlerIFvjxxPvEPS1_E9_M_invokeERKSt9_Any_datajxxS0_
static void _anchor_001d0760() {}

// ADDRESS: FIRMWAREEXE 0x001d076c
// SYMBOL: _ZNSt14_Function_base13_Base_managerIPFvjxxPvEE10_M_managerERSt9_Any_dataRKS5_St18_Manager_operation
static void _anchor_001d076c() {}

// ADDRESS: FIRMWAREEXE 0x0015a264
// SYMBOL: _ZNSt14_Function_base13_Base_managerISt5_BindIFSt7_Mem_fnIM13UpdateManagerFviRKSsEEPS3_St12_PlaceholderILi1EESA_ILi2EEEEE10_M_managerERSt9_Any_dataRKSG_St18_Manager_operation
static void _anchor_0015a264() {}

// ADDRESS: FIRMWAREEXE 0x0015a2f4
// SYMBOL: _ZNSt14_Function_base13_Base_managerISt5_BindIFSt7_Mem_fnIM13UpdateManagerFvN10ffupserver11PackageTypeEddEEPS3_St12_PlaceholderILi1EESA_ILi2EESA_ILi3EEEEE10_M_managerERSt9_Any_dataRKSH_St18_Manager_operation
static void _anchor_0015a2f4() {}

// ADDRESS: FIRMWAREEXE 0x0015a33c
// SYMBOL: _ZNSt17_Function_handlerIFviRKSsESt5_BindIFSt7_Mem_fnIM13UpdateManagerFviS1_EEPS5_St12_PlaceholderILi1EESA_ILi2EEEEE9_M_invokeERKSt9_Any_dataiS1_
static void _anchor_0015a33c() {}

// ADDRESS: FIRMWAREEXE 0x0015a360
// SYMBOL: _ZNSt17_Function_handlerIFvN10ffupserver11PackageTypeEddESt5_BindIFSt7_Mem_fnIM13UpdateManagerFvS1_ddEEPS5_St12_PlaceholderILi1EESA_ILi2EESA_ILi3EEEEE9_M_invokeERKSt9_Any_dataS1_dd
static void _anchor_0015a360() {}

// ADDRESS: FIRMWAREEXE 0x0016b188
// SYMBOL: _ZNSt14_Function_base13_Base_managerISt5_BindIFSt7_Mem_fnIM11PolarClientFvRKSsRKSt10shared_ptrIN4ssio7messageEEbRNS7_4listEEEPS3_St12_PlaceholderILi1EESI_ILi2EESI_ILi3EESI_ILi4EEEEE10_M_managerERSt9_Any_dataRKSQ_St18_Manager_operation
static void _anchor_0016b188() {}

// ADDRESS: FIRMWAREEXE 0x0016b1d0
// SYMBOL: _ZNSt14_Function_base13_Base_managerISt5_BindIFSt7_Mem_fnIM11PolarClientFvvEEPS3_EEE10_M_managerERSt9_Any_dataRKSB_St18_Manager_operation
static void _anchor_0016b1d0() {}

// ADDRESS: FIRMWAREEXE 0x0016b218
// SYMBOL: _ZNSt14_Function_base13_Base_managerISt5_BindIFSt7_Mem_fnIM11PolarClientFvRKN4ssio6client12close_reasonEEEPS3_St12_PlaceholderILi1EEEEE10_M_managerERSt9_Any_dataRKSI_St18_Manager_operation
static void _anchor_0016b218() {}

// ADDRESS: FIRMWAREEXE 0x0016b260
// SYMBOL: _ZNSt14_Function_base13_Base_managerISt5_BindIFSt7_Mem_fnIM11PolarClientFvRKSsEEPS3_St12_PlaceholderILi1EEEEE10_M_managerERSt9_Any_dataRKSF_St18_Manager_operation
static void _anchor_0016b260() {}

// ADDRESS: FIRMWAREEXE 0x0016b2a8
// SYMBOL: _ZNSt17_Function_handlerIFvRKN4ssio6client12close_reasonEESt5_BindIFSt7_Mem_fnIM11PolarClientFvS4_EEPS8_St12_PlaceholderILi1EEEEE9_M_invokeERKSt9_Any_dataS4_
static void _anchor_0016b2a8() {}

// ADDRESS: FIRMWAREEXE 0x0016b2cc
// SYMBOL: _ZNSt17_Function_handlerIFvRKSsESt5_BindIFSt7_Mem_fnIM11PolarClientFvS1_EEPS5_St12_PlaceholderILi1EEEEE9_M_invokeERKSt9_Any_dataS1_
static void _anchor_0016b2cc() {}

// ADDRESS: FIRMWAREEXE 0x0016b2f0
// SYMBOL: _ZNSt17_Function_handlerIFvRKSsRKSt10shared_ptrIN4ssio7messageEEbRNS3_4listEESt5_BindIFSt7_Mem_fnIM11PolarClientFvS1_S7_bS9_EEPSD_St12_PlaceholderILi1EESI_ILi2EESI_ILi3EESI_ILi4EEEEE9_M_invokeERKSt9_Any_dataS1_S7_bS9_
static void _anchor_0016b2f0() {}

// ADDRESS: FIRMWAREEXE 0x0016b318
// SYMBOL: _ZNSt17_Function_handlerIFvvESt5_BindIFSt7_Mem_fnIM11PolarClientFvvEEPS3_EEE9_M_invokeERKSt9_Any_data
static void _anchor_0016b318() {}

// ADDRESS: FIRMWAREEXE 0x0016b338
// SYMBOL: _ZNSt17_Function_handlerIFvjjESt5_BindIFSt7_Mem_fnIM11PolarClientFvvEEPS3_EEE9_M_invokeERKSt9_Any_datajj
static void _anchor_0016b338() {}

// ADDRESS: FIRMWAREEXE 0x001e79e0
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERKNS0_8ResponseEEZ18_emit_orca_lambdasP10OrcaServerEUlS3_S6_E9_E9_M_invokeERKSt9_Any_dataS3_S6_
static void _anchor_001e79e0() {}

// ADDRESS: FIRMWAREEXE 0x001e7d58
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZ18_emit_orca_lambdasP10OrcaServerEUlRKN7httplib7RequestERKNS3_8ResponseEE9_E10_M_managerERSt9_Any_dataRKSC_St18_Manager_operation
static void _anchor_001e7d58() {}

// ADDRESS: FIRMWAREEXE 0x001e79f0
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZ20_emit_upload_lambdasP10OrcaServerPbPiP8_IO_FILES4_iiEUlRKN7httplib17MultipartFormDataEE_E10_M_managerERSt9_Any_dataRKSD_St18_Manager_operation
static void _anchor_001e79f0() {}

// ADDRESS: FIRMWAREEXE 0x001e7a40
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZ20_emit_upload_lambdasP10OrcaServerPbPiP8_IO_FILES4_iiEUlPKcjE0_E10_M_managerERSt9_Any_dataRKSB_St18_Manager_operation
static void _anchor_001e7a40() {}

// ADDRESS: FIRMWAREEXE 0x001e7ad8
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZ18_emit_orca_lambdasP10OrcaServerEUlRKN7httplib7RequestERNS3_8ResponseEE_E10_M_managerERSt9_Any_dataRKSB_St18_Manager_operation
static void _anchor_001e7ad8() {}

// ADDRESS: FIRMWAREEXE 0x001e7b18
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZ18_emit_orca_lambdasP10OrcaServerEUlRKN7httplib7RequestERNS3_8ResponseEE0_E10_M_managerERSt9_Any_dataRKSB_St18_Manager_operation
static void _anchor_001e7b18() {}

// ADDRESS: FIRMWAREEXE 0x001e7b58
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZ18_emit_orca_lambdasP10OrcaServerEUlRKN7httplib7RequestERNS3_8ResponseEE1_E10_M_managerERSt9_Any_dataRKSB_St18_Manager_operation
static void _anchor_001e7b58() {}

// ADDRESS: FIRMWAREEXE 0x001e7b98
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZ18_emit_orca_lambdasP10OrcaServerEUlRKN7httplib7RequestERNS3_8ResponseERKNS3_13ContentReaderEE2_E10_M_managerERSt9_Any_dataRKSE_St18_Manager_operation
static void _anchor_001e7b98() {}

// ADDRESS: FIRMWAREEXE 0x001e7bd8
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZ18_emit_orca_lambdasP10OrcaServerEUlRKN7httplib7RequestERNS3_8ResponseEE3_E10_M_managerERSt9_Any_dataRKSB_St18_Manager_operation
static void _anchor_001e7bd8() {}

// ADDRESS: FIRMWAREEXE 0x001e7c18
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZ18_emit_orca_lambdasP10OrcaServerEUlRKN7httplib7RequestERNS3_8ResponseEE4_E10_M_managerERSt9_Any_dataRKSB_St18_Manager_operation
static void _anchor_001e7c18() {}

// ADDRESS: FIRMWAREEXE 0x001e7c58
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZ18_emit_orca_lambdasP10OrcaServerEUlRKN7httplib7RequestERNS3_8ResponseEE5_E10_M_managerERSt9_Any_dataRKSB_St18_Manager_operation
static void _anchor_001e7c58() {}

// ADDRESS: FIRMWAREEXE 0x001e7c98
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZ18_emit_orca_lambdasP10OrcaServerEUlRKN7httplib7RequestERNS3_8ResponseEE6_E10_M_managerERSt9_Any_dataRKSB_St18_Manager_operation
static void _anchor_001e7c98() {}

// ADDRESS: FIRMWAREEXE 0x001e7cd8
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZ18_emit_orca_lambdasP10OrcaServerEUlRKN7httplib7RequestERNS3_8ResponseEE7_E10_M_managerERSt9_Any_dataRKSB_St18_Manager_operation
static void _anchor_001e7cd8() {}

// ADDRESS: FIRMWAREEXE 0x001e7d18
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZ18_emit_orca_lambdasP10OrcaServerEUlRKN7httplib7RequestERNS3_8ResponseEE8_E10_M_managerERSt9_Any_dataRKSB_St18_Manager_operation
static void _anchor_001e7d18() {}

// ADDRESS: FIRMWAREEXE 0x001ea820
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseEEZ18_emit_orca_lambdasP10OrcaServerEUlS3_S5_E_E9_M_invokeERKSt9_Any_dataS3_S5_
static void _anchor_001ea820() {}

// ADDRESS: FIRMWAREEXE 0x001eb7e8
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseEEZ18_emit_orca_lambdasP10OrcaServerEUlS3_S5_E3_E9_M_invokeERKSt9_Any_dataS3_S5_
static void _anchor_001eb7e8() {}

// ADDRESS: FIRMWAREEXE 0x001ec938
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseEEZ18_emit_orca_lambdasP10OrcaServerEUlS3_S5_E1_E9_M_invokeERKSt9_Any_dataS3_S5_
static void _anchor_001ec938() {}

// ADDRESS: FIRMWAREEXE 0x001ed880
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseEEZ18_emit_orca_lambdasP10OrcaServerEUlS3_S5_E7_E9_M_invokeERKSt9_Any_dataS3_S5_
static void _anchor_001ed880() {}

// ADDRESS: FIRMWAREEXE 0x001ee964
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseEEZ18_emit_orca_lambdasP10OrcaServerEUlS3_S5_E4_E9_M_invokeERKSt9_Any_dataS3_S5_
static void _anchor_001ee964() {}

// ADDRESS: FIRMWAREEXE 0x001eee94
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseEEZ18_emit_orca_lambdasP10OrcaServerEUlS3_S5_E8_E9_M_invokeERKSt9_Any_dataS3_S5_
static void _anchor_001eee94() {}

// ADDRESS: FIRMWAREEXE 0x001f0b28
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseEEZ18_emit_orca_lambdasP10OrcaServerEUlS3_S5_E0_E9_M_invokeERKSt9_Any_dataS3_S5_
static void _anchor_001f0b28() {}

// ADDRESS: FIRMWAREEXE 0x001f1318
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseEEZ18_emit_orca_lambdasP10OrcaServerEUlS3_S5_E6_E9_M_invokeERKSt9_Any_dataS3_S5_
static void _anchor_001f1318() {}

// ADDRESS: FIRMWAREEXE 0x001f25f8
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseERKNS0_13ContentReaderEEZ18_emit_orca_lambdasP10OrcaServerEUlS3_S5_S8_E2_E9_M_invokeERKSt9_Any_dataS3_S5_S8_
static void _anchor_001f25f8() {}

// ADDRESS: FIRMWAREEXE 0x001f3368
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseEEZ18_emit_orca_lambdasP10OrcaServerEUlS3_S5_E5_E9_M_invokeERKSt9_Any_dataS3_S5_
static void _anchor_001f3368() {}

// ADDRESS: FIRMWAREEXE 0x0003d1cc
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZ17_emit_mqtt_lambdaP11MqttManagerEUlRKSsE_E10_M_managerERSt9_Any_dataRKS7_St18_Manager_operation
static void _anchor_0003d1cc() {}

