#include "MysqlMgr.h"

MysqlMgr::MysqlMgr()
{
    m_sqlExec = std::make_unique<SqlExec>();
}

MysqlMgr::~MysqlMgr()
{
}

void MysqlMgr::getUserInfo(const QString& username, QueryCallback query, bool isAsync)
{
    QString sql = R"(
    SELECT 
        u.Id,
        u.Name, 
        u.PassWord,
        u.MaxDeviceCount,
        d.DeviceID,
        d.DeviceNick
    FROM user u
    LEFT JOIN devicelist d ON u.Id = d.User_Id
    WHERE u.Name = ?
)";
    if (isAsync) {
        // 异步处理获取用户信息请求
        m_sqlExec->executeAsyncQuery(sql, query, { username });
    }
    else {
        // 同步处理获取用户信息请求
        m_sqlExec->executeSyncQuery(sql, query, { username });
    }
}

void MysqlMgr::insertDevice(int userId, const QString& deviceId, const QString& deviceNick, UpdateCallback update, bool isAsync)
{
    QString sql = R"(
        INSERT IGNORE INTO devicelist (DeviceID, DeviceNick, User_Id)
        VALUES (?, ?, ?)
    )";

    if (isAsync) {
        // 异步处理插入设备请求
        m_sqlExec->executeAsyncUpdate(sql, update, { deviceId, deviceNick, userId });
    }
    else {
        // 同步处理插入设备请求
        m_sqlExec->executeSyncUpdate(sql, update, { deviceId, deviceNick, userId });
    }
}

void MysqlMgr::removeDevice(int userId, const QString& deviceId, UpdateCallback update, bool isAsync)
{
    QString sql = R"(
        DELETE FROM devicelist
        WHERE User_Id = ? AND DeviceID = ?
    )";

    if (isAsync) {
        // 异步处理删除设备请求
        m_sqlExec->executeAsyncUpdate(sql, update, { userId, deviceId });
    }
    else {
        // 同步处理删除设备请求
        m_sqlExec->executeSyncUpdate(sql, update, { userId, deviceId });
    }
}

void MysqlMgr::updateDeviceNick(int userId, const QString& deviceId, const QString& deviceNick, UpdateCallback update, bool isAsync)
{
    QString sql = R"(
        UPDATE devicelist
        SET DeviceNick = ?
        WHERE User_Id = ? AND DeviceID = ?
    )";
    if (isAsync) {
        // 异步处理更新设备昵称请求
        m_sqlExec->executeAsyncUpdate(sql, update, { deviceNick, userId, deviceId });
    }
    else {
        // 同步处理更新设备昵称请求
        m_sqlExec->executeSyncUpdate(sql, update, { deviceNick, userId, deviceId });
    }
}