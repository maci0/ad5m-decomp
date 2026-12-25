#include <string>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QPixmap>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

static QString ICON_PATH;

namespace Json {
enum ValueType {
    nullValue = 0
};

class Value {
public:
    Value(ValueType type = nullValue);
    Value(const std::string &value);
    Value(const char *value);
    ~Value();
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
private:
    char pad[24];
};

class Writer {
public:
    virtual ~Writer();
    virtual std::string write(const Value &root) = 0;
};

class FastWriter : public Writer {
public:
    FastWriter();
    virtual std::string write(const Value &root);
private:
    std::string document_;
    bool yamlCompatiblityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
};
}

class Config {
public:
    std::string getPrinterSerialNumber();
    std::string getPrinterName();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();
QPixmap createQrenCode(QString text, int size);

class Ui_TestQrencode {
public:
    void *pad0;      // +0x00
    QLabel *l04;     // +0x04

    void setupUi(QDialog *parent);
};

class TestQrencode : public QDialog {
public:
    static TestQrencode *instTestQrencode;

    explicit TestQrencode(QWidget *parent = 0);
    virtual ~TestQrencode();

private:
    Ui_TestQrencode *ui; // +0x14
};

TestQrencode *TestQrencode::instTestQrencode = 0;

// ADDRESS: FIRMWAREEXE 0x002348c0
// SYMBOL: _ZN12TestQrencodeC2EP7QWidget
TestQrencode::TestQrencode(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_TestQrencode)
{
    qCritical() << "../source/dialog/testQrencode.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet("background-color: rgba(0, 0, 0, 30);");
    instTestQrencode = this;
    move(0, 0);

    Json::Value root;
    root["sn"] = getConfigFile()->configFile()->getPrinterSerialNumber();
    root["name"] = getConfigFile()->configFile()->getPrinterName();
    root["modelName"] = "Adventurer 5M Pro";

    Json::FastWriter writer;
    std::string json = writer.write(root);
    QPixmap pixmap = createQrenCode(QString().fromStdString(json), 250);
    pixmap.save("/root/code.bmp");
    ui->l04->setPixmap(pixmap);
}
