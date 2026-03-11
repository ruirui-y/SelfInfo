#ifndef MYSQLMGR_H
#define MYSQLMGR_H

#include <QObject>
#include <QString>
#include <QMutex>
#include <QQueue>
#include <QVariant>
#include <memory>
#include "singletion.h"
#include "Struct.h"
#include "SqlExec.h"
#include "Global.h"


class MysqlMgr : public QObject, public Singleton<MysqlMgr>
{
    Q_OBJECT
    friend class Singleton<MysqlMgr>;

public:
    ~MysqlMgr();

public:
    void getUserInfo(const QString& username, QueryCallback query, bool isAsync = true);                                 // 获取用户信息
    void updateDeviceNick(int userId, const QString& deviceId, 
        const QString& deviceNick, UpdateCallback update, bool isAsync = true);                                          // 更新设备昵称
    void insertDevice(int userId, const QString& deviceId,
        const QString& deviceNick, UpdateCallback update, bool isAsync = true);                                          // 插入设备信息
    void removeDevice(int userId, const QString& deviceId, UpdateCallback update, bool isAsync = true);                  // 删除设备信息
private:
    MysqlMgr();

private:
    std::unique_ptr<SqlExec> m_sqlExec;
};

#endif // MYSQLMGR_H