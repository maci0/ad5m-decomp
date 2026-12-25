#include <QtCore/qglobal.h>

// Placeholder bytes at the stock sizes: the real tables are rcc output of
// vendor files, which are not in this repository.
static const unsigned char qt_resource_data[0x1ab756] = { 1 };
static const unsigned char qt_resource_name[0x2aca] = { 1 };
static const unsigned char qt_resource_struct[0x18d4] = { 1 };

QT_BEGIN_NAMESPACE
extern Q_CORE_EXPORT bool qRegisterResourceData(int, const unsigned char *, const unsigned char *, const unsigned char *);
extern Q_CORE_EXPORT bool qUnregisterResourceData(int, const unsigned char *, const unsigned char *, const unsigned char *);
QT_END_NAMESPACE

// ADDRESS: FIRMWAREEXE 0x0003ad74
// SYMBOL: _GLOBAL__sub_I__Z23qInitResources_resourcev
int qInitResources_resource()
{
    QT_PREPEND_NAMESPACE(qRegisterResourceData)
        (0x01, qt_resource_struct, qt_resource_name, qt_resource_data);
    return 1;
}
Q_CONSTRUCTOR_FUNCTION(qInitResources_resource)

int qCleanupResources_resource()
{
    QT_PREPEND_NAMESPACE(qUnregisterResourceData)
        (0x01, qt_resource_struct, qt_resource_name, qt_resource_data);
    return 1;
}
Q_DESTRUCTOR_FUNCTION(qCleanupResources_resource)
