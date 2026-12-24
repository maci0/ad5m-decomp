#include <functional>
#include <string>

namespace httplib {
struct Request {};
struct Response {};
struct ContentReader {};
struct MultipartFormData {};
}

class ErrorDialog {
public:
    static ErrorDialog *instErrorDialog;
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    int getMainMachineStatus();
};

class QIODevice {
public:
    long long write(const char *data, long long len);
};

class QFile : public QIODevice {};

class OrcaServer {
public:
    void setUploadProgress(int received, int total);
    void request_upload_gcode(const httplib::Request &req, httplib::Response &res, const httplib::ContentReader &content_reader);
    std::string getStatusString();
};

class AppClient {
public:
    std::string getStatusString();
};

// UNPROMOTED: FIRMWAREEXE 0x001e82d8
// UNPROMOTED_SYMBOL: _ZN10OrcaServer15getStatusStringEv
std::string OrcaServer::getStatusString() {
    if (ErrorDialog::instErrorDialog) {
        return "error";
    }
    std::string status;
    switch (MainWindow::instMainWindow->getMainMachineStatus()) {
    case 0:
    case 11:
    case 12:
        status = "ready";
        break;
    case 1:
        status = "busy";
        break;
    case 2:
        status = "pause";
        break;
    case 3:
        status = "pausing";
        break;
    case 4:
        status = "canceling";
        break;
    case 5:
    case 7:
        status = "printing";
        break;
    case 6:
        status = "heating";
        break;
    case 8:
        status = "error";
        break;
    case 9:
        status = "cancel";
        break;
    case 10:
        status = "calibrate_doing";
        break;
    case 13:
        status = "completed";
        break;
    case 14:
        status = "downloading";
        break;
    case 15:
        status = "cloud_slicing";
        break;
    case 16:
        status = "sending";
        break;
    case 17:
        status = "unzipping";
        break;
    default:
        status = "ready";
        break;
    }
    return status;
}

// UNPROMOTED: FIRMWAREEXE 0x001b1fe8
// UNPROMOTED_SYMBOL: _ZN9AppClient15getStatusStringEv
std::string AppClient::getStatusString() {
    if (ErrorDialog::instErrorDialog) {
        return "error";
    }
    std::string status;
    switch (MainWindow::instMainWindow->getMainMachineStatus()) {
    case 0:
    case 11:
    case 12:
        status = "ready";
        break;
    case 1:
        status = "busy";
        break;
    case 2:
        status = "pause";
        break;
    case 3:
        status = "pausing";
        break;
    case 4:
        status = "canceling";
        break;
    case 5:
    case 7:
        status = "printing";
        break;
    case 6:
        status = "heating";
        break;
    case 8:
        status = "error";
        break;
    case 9:
        status = "cancel";
        break;
    case 10:
        status = "calibrate_doing";
        break;
    case 13:
        status = "completed";
        break;
    case 14:
        status = "downloading";
        break;
    case 15:
        status = "cloud_slicing";
        break;
    case 16:
        status = "sending";
        break;
    case 17:
        status = "unzipping";
        break;
    default:
        status = "ready";
        break;
    }
    return status;
}

// ADDRESS: FIRMWAREEXE 0x001e826c
// SYMBOL: _ZNSt17_Function_handlerIFbPKcjEZN10OrcaServer20request_upload_gcodeERKN7httplib7RequestERNS4_8ResponseERKNS4_13ContentReaderEEUlS1_jE0_E9_M_invokeERKSt9_Any_dataS1_j
void OrcaServer::request_upload_gcode(const httplib::Request &, httplib::Response &, const httplib::ContentReader &) {
    bool is_error = false;
    int received = 0;
    QFile file;
    int total = 0;
    auto f1 = [](const httplib::MultipartFormData &) { return true; };
    std::function<bool(const httplib::MultipartFormData &)> cb1 = f1;
    std::function<bool(const char *, unsigned int)> cb2 = [&](const char *data, unsigned int data_length) {
        if (!is_error) {
            received += data_length;
            file.write(data, data_length);
            setUploadProgress(received, total);
        }
        return true;
    };
    (void)cb1;
    (void)cb2;
}
