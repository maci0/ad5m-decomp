#include <QtCore/qglobal.h>

// Placeholder bytes at the stock sizes: the real tables are rcc output of
// vendor files, which are not in this repository.
static const unsigned char qt_resource_data[0x7267a] = { 1 };
static const unsigned char qt_resource_name[0x298] = { 1 };
static const unsigned char qt_resource_struct[0xee] = { 1 };

QT_BEGIN_NAMESPACE
extern Q_CORE_EXPORT bool qRegisterResourceData(int, const unsigned char *, const unsigned char *, const unsigned char *);
extern Q_CORE_EXPORT bool qUnregisterResourceData(int, const unsigned char *, const unsigned char *, const unsigned char *);
QT_END_NAMESPACE

// ADDRESS: FIRMWAREEXE 0x0003adb8
// SYMBOL: _GLOBAL__sub_I__Z23qInitResources_languagev
int qInitResources_language()
{
    QT_PREPEND_NAMESPACE(qRegisterResourceData)
        (0x01, qt_resource_struct, qt_resource_name, qt_resource_data);
    return 1;
}
Q_CONSTRUCTOR_FUNCTION(qInitResources_language)

int qCleanupResources_language()
{
    QT_PREPEND_NAMESPACE(qUnregisterResourceData)
        (0x01, qt_resource_struct, qt_resource_name, qt_resource_data);
    return 1;
}
Q_DESTRUCTOR_FUNCTION(qCleanupResources_language)
