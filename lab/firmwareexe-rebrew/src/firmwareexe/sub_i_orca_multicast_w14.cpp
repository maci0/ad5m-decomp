#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

#include <string>

class OrcaMulticast {
public:
    OrcaMulticast(const std::string &a, unsigned short b, unsigned short c,
                  unsigned short d, unsigned short e, unsigned short f,
                  unsigned short g, unsigned char h, unsigned short i,
                  unsigned char j, const std::string &k);
};

// ADDRESS: FIRMWAREEXE 0x00038cbc
// SYMBOL: _GLOBAL__sub_I__ZN13OrcaMulticastC2ERKSstttttththS1_
OrcaMulticast::OrcaMulticast(const std::string &a, unsigned short b, unsigned short c,
                             unsigned short d, unsigned short e, unsigned short f,
                             unsigned short g, unsigned char h, unsigned short i,
                             unsigned char j, const std::string &k) {
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
    (void)g; (void)h; (void)i; (void)j; (void)k;
}
