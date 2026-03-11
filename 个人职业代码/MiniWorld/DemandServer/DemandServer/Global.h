#ifndef GLOBAL_H
#define GLOBAL_H
#include <functional>
#include <memory>
#include <iostream>
#include <mutex>
#include <QSettings>
#include <vector>
#include <QDebug>

using namespace std;

using DeferFunc = std::function<void()>;
class Defer
{
public:
    Defer(DeferFunc func) : m_func(func) {}
    ~Defer() { qDebug() << "~Defer"; m_func(); }
private:
    DeferFunc m_func;
};

// 查询回调函数
using QueryCallback = std::function<void(const QList<QVariantMap>&)>;

// Update回调函数
using UpdateCallback = std::function<void(int)>;
#endif // GLOBAL_H