/****************************************************************************
** Meta object code from reading C++ file 'SqlExec.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../../SqlExec.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'SqlExec.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_MysqlPool_t {
    QByteArrayData data[1];
    char stringdata0[10];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_MysqlPool_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_MysqlPool_t qt_meta_stringdata_MysqlPool = {
    {
QT_MOC_LITERAL(0, 0, 9) // "MysqlPool"

    },
    "MysqlPool"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_MysqlPool[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       0,    0, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

       0        // eod
};

void MysqlPool::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    Q_UNUSED(_o);
    Q_UNUSED(_id);
    Q_UNUSED(_c);
    Q_UNUSED(_a);
}

QT_INIT_METAOBJECT const QMetaObject MysqlPool::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_MysqlPool.data,
    qt_meta_data_MysqlPool,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *MysqlPool::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MysqlPool::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_MysqlPool.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int MysqlPool::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    return _id;
}
struct qt_meta_stringdata_SqlExec_t {
    QByteArrayData data[14];
    char stringdata0[161];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_SqlExec_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_SqlExec_t qt_meta_stringdata_SqlExec = {
    {
QT_MOC_LITERAL(0, 0, 7), // "SqlExec"
QT_MOC_LITERAL(1, 8, 17), // "executeAsyncQuery"
QT_MOC_LITERAL(2, 26, 0), // ""
QT_MOC_LITERAL(3, 27, 3), // "sql"
QT_MOC_LITERAL(4, 31, 13), // "QueryCallback"
QT_MOC_LITERAL(5, 45, 5), // "query"
QT_MOC_LITERAL(6, 51, 6), // "params"
QT_MOC_LITERAL(7, 58, 18), // "executeAsyncUpdate"
QT_MOC_LITERAL(8, 77, 14), // "UpdateCallback"
QT_MOC_LITERAL(9, 92, 6), // "update"
QT_MOC_LITERAL(10, 99, 16), // "executeSyncQuery"
QT_MOC_LITERAL(11, 116, 17), // "executeSyncUpdate"
QT_MOC_LITERAL(12, 134, 12), // "processQuery"
QT_MOC_LITERAL(13, 147, 13) // "processUpdate"

    },
    "SqlExec\0executeAsyncQuery\0\0sql\0"
    "QueryCallback\0query\0params\0"
    "executeAsyncUpdate\0UpdateCallback\0"
    "update\0executeSyncQuery\0executeSyncUpdate\0"
    "processQuery\0processUpdate"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_SqlExec[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      10,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    3,   64,    2, 0x0a /* Public */,
       1,    2,   71,    2, 0x2a /* Public | MethodCloned */,
       7,    3,   76,    2, 0x0a /* Public */,
       7,    2,   83,    2, 0x2a /* Public | MethodCloned */,
      10,    3,   88,    2, 0x0a /* Public */,
      10,    2,   95,    2, 0x2a /* Public | MethodCloned */,
      11,    3,  100,    2, 0x0a /* Public */,
      11,    2,  107,    2, 0x2a /* Public | MethodCloned */,
      12,    3,  112,    2, 0x08 /* Private */,
      13,    3,  119,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void, QMetaType::QString, 0x80000000 | 4, QMetaType::QVariantList,    3,    5,    6,
    QMetaType::Void, QMetaType::QString, 0x80000000 | 4,    3,    5,
    QMetaType::Void, QMetaType::QString, 0x80000000 | 8, QMetaType::QVariantList,    3,    9,    6,
    QMetaType::Void, QMetaType::QString, 0x80000000 | 8,    3,    9,
    QMetaType::Void, QMetaType::QString, 0x80000000 | 4, QMetaType::QVariantList,    3,    5,    6,
    QMetaType::Void, QMetaType::QString, 0x80000000 | 4,    3,    5,
    QMetaType::Void, QMetaType::QString, 0x80000000 | 8, QMetaType::QVariantList,    3,    9,    6,
    QMetaType::Void, QMetaType::QString, 0x80000000 | 8,    3,    9,
    QMetaType::Void, QMetaType::QString, 0x80000000 | 4, QMetaType::QVariantList,    3,    5,    6,
    QMetaType::Void, QMetaType::QString, 0x80000000 | 8, QMetaType::QVariantList,    3,    9,    6,

       0        // eod
};

void SqlExec::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<SqlExec *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->executeAsyncQuery((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< QueryCallback(*)>(_a[2])),(*reinterpret_cast< const QList<QVariant>(*)>(_a[3]))); break;
        case 1: _t->executeAsyncQuery((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< QueryCallback(*)>(_a[2]))); break;
        case 2: _t->executeAsyncUpdate((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< UpdateCallback(*)>(_a[2])),(*reinterpret_cast< const QList<QVariant>(*)>(_a[3]))); break;
        case 3: _t->executeAsyncUpdate((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< UpdateCallback(*)>(_a[2]))); break;
        case 4: _t->executeSyncQuery((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< QueryCallback(*)>(_a[2])),(*reinterpret_cast< const QList<QVariant>(*)>(_a[3]))); break;
        case 5: _t->executeSyncQuery((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< QueryCallback(*)>(_a[2]))); break;
        case 6: _t->executeSyncUpdate((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< UpdateCallback(*)>(_a[2])),(*reinterpret_cast< const QList<QVariant>(*)>(_a[3]))); break;
        case 7: _t->executeSyncUpdate((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< UpdateCallback(*)>(_a[2]))); break;
        case 8: _t->processQuery((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< QueryCallback(*)>(_a[2])),(*reinterpret_cast< const QList<QVariant>(*)>(_a[3]))); break;
        case 9: _t->processUpdate((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< UpdateCallback(*)>(_a[2])),(*reinterpret_cast< const QList<QVariant>(*)>(_a[3]))); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject SqlExec::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_SqlExec.data,
    qt_meta_data_SqlExec,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *SqlExec::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *SqlExec::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_SqlExec.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int SqlExec::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 10)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 10;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
