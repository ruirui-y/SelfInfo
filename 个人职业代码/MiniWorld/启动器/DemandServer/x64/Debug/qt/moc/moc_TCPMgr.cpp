/****************************************************************************
** Meta object code from reading C++ file 'TCPMgr.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../../TCPMgr.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'TCPMgr.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_TCPMgr_t {
    QByteArrayData data[19];
    char stringdata0[235];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_TCPMgr_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_TCPMgr_t qt_meta_stringdata_TCPMgr = {
    {
QT_MOC_LITERAL(0, 0, 6), // "TCPMgr"
QT_MOC_LITERAL(1, 7, 11), // "SigSendData"
QT_MOC_LITERAL(2, 19, 0), // ""
QT_MOC_LITERAL(3, 20, 9), // "ReqID_TCP"
QT_MOC_LITERAL(4, 30, 4), // "data"
QT_MOC_LITERAL(5, 35, 16), // "SigNotifyOffline"
QT_MOC_LITERAL(6, 52, 24), // "DisConnectedAndClearUser"
QT_MOC_LITERAL(7, 77, 4), // "name"
QT_MOC_LITERAL(8, 82, 13), // "SigHeartCheck"
QT_MOC_LITERAL(9, 96, 6), // "time_t"
QT_MOC_LITERAL(10, 103, 3), // "now"
QT_MOC_LITERAL(11, 107, 11), // "SigInitSelf"
QT_MOC_LITERAL(12, 119, 18), // "SigCloseConnection"
QT_MOC_LITERAL(13, 138, 18), // "SlotOnDataReceived"
QT_MOC_LITERAL(14, 157, 12), // "SlotSendData"
QT_MOC_LITERAL(15, 170, 16), // "SlotDisconnected"
QT_MOC_LITERAL(16, 187, 18), // "SlotHeartBeatCheck"
QT_MOC_LITERAL(17, 206, 8), // "InitSelf"
QT_MOC_LITERAL(18, 215, 19) // "SlotCloseConnection"

    },
    "TCPMgr\0SigSendData\0\0ReqID_TCP\0data\0"
    "SigNotifyOffline\0DisConnectedAndClearUser\0"
    "name\0SigHeartCheck\0time_t\0now\0SigInitSelf\0"
    "SigCloseConnection\0SlotOnDataReceived\0"
    "SlotSendData\0SlotDisconnected\0"
    "SlotHeartBeatCheck\0InitSelf\0"
    "SlotCloseConnection"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_TCPMgr[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      12,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       6,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    2,   74,    2, 0x06 /* Public */,
       5,    0,   79,    2, 0x06 /* Public */,
       6,    1,   80,    2, 0x06 /* Public */,
       8,    1,   83,    2, 0x06 /* Public */,
      11,    0,   86,    2, 0x06 /* Public */,
      12,    0,   87,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      13,    0,   88,    2, 0x08 /* Private */,
      14,    2,   89,    2, 0x08 /* Private */,
      15,    0,   94,    2, 0x08 /* Private */,
      16,    1,   95,    2, 0x08 /* Private */,
      17,    0,   98,    2, 0x08 /* Private */,
      18,    0,   99,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3, QMetaType::QString,    3,    4,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    7,
    QMetaType::Void, 0x80000000 | 9,   10,
    QMetaType::Void,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 3, QMetaType::QString,    3,    4,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 9,   10,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void TCPMgr::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<TCPMgr *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->SigSendData((*reinterpret_cast< ReqID_TCP(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 1: _t->SigNotifyOffline(); break;
        case 2: _t->DisConnectedAndClearUser((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 3: _t->SigHeartCheck((*reinterpret_cast< time_t(*)>(_a[1]))); break;
        case 4: _t->SigInitSelf(); break;
        case 5: _t->SigCloseConnection(); break;
        case 6: _t->SlotOnDataReceived(); break;
        case 7: _t->SlotSendData((*reinterpret_cast< ReqID_TCP(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 8: _t->SlotDisconnected(); break;
        case 9: _t->SlotHeartBeatCheck((*reinterpret_cast< time_t(*)>(_a[1]))); break;
        case 10: _t->InitSelf(); break;
        case 11: _t->SlotCloseConnection(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (TCPMgr::*)(ReqID_TCP , QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TCPMgr::SigSendData)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (TCPMgr::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TCPMgr::SigNotifyOffline)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (TCPMgr::*)(QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TCPMgr::DisConnectedAndClearUser)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (TCPMgr::*)(time_t );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TCPMgr::SigHeartCheck)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (TCPMgr::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TCPMgr::SigInitSelf)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (TCPMgr::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TCPMgr::SigCloseConnection)) {
                *result = 5;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject TCPMgr::staticMetaObject = { {
    QMetaObject::SuperData::link<Interface::staticMetaObject>(),
    qt_meta_stringdata_TCPMgr.data,
    qt_meta_data_TCPMgr,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *TCPMgr::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *TCPMgr::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_TCPMgr.stringdata0))
        return static_cast<void*>(this);
    return Interface::qt_metacast(_clname);
}

int TCPMgr::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = Interface::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 12)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 12;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 12)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 12;
    }
    return _id;
}

// SIGNAL 0
void TCPMgr::SigSendData(ReqID_TCP _t1, QString _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void TCPMgr::SigNotifyOffline()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void TCPMgr::DisConnectedAndClearUser(QString _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void TCPMgr::SigHeartCheck(time_t _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void TCPMgr::SigInitSelf()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void TCPMgr::SigCloseConnection()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
