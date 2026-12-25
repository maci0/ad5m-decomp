#include <QtCore/QBasicAtomicInt>

struct QListData {
    struct Data {
        QBasicAtomicInt ref;
        int alloc;
        int begin;
        int end;
        void *array[1];
    };
    Data *d;
};

struct QStringList {
    QListData p;
    ~QStringList();
};

extern void _ZN5QListI7QStringE4freeEPN9QListData4DataE(QListData::Data *d);

// ADDRESS: FIRMWAREEXE 0x000cf9f0
// SYMBOL: _ZN11QStringListD1Ev
QStringList::~QStringList()
{
    if (!p.d->ref.deref())
        _ZN5QListI7QStringE4freeEPN9QListData4DataE(p.d);
}
