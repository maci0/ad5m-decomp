#include <QtCore/QByteArray>
#include <QtCore/QString>

class Tool {
public:
    static bool isDigitStr(QString src);
};

// ADDRESS: FIRMWAREEXE 0x0015bc40
// SYMBOL: _ZN4Tool10isDigitStrE7QString
bool Tool::isDigitStr(QString src)
{
    QByteArray ba = src.toLatin1();
    const char *s = ba.data();
    while (*s && ((*s >= '0' && *s <= '9') || *s == '.')) {
        ++s;
    }
    return (*s == '\0');
}
