#ifndef SQLEXEC_H
#define SQLEXEC_H

#include <QObject>
#include <QThread>
#include <QVariant>
#include <QList>
#include <mysql/jdbc.h>
#include <QMutex>
#include <QQueue>
#include <memory>
#include <QPointer>
#include "singletion.h"
#include "Enum.h"
#include "Global.h"


/* Mysql连接池 */
class MysqlPool : public QObject
{
    Q_OBJECT

public:
    std::shared_ptr<sql::Connection> getConnection();
    void returnConnection(std::shared_ptr<sql::Connection> conn);

    void cleanup();

public:
    MysqlPool(QObject* parent = nullptr);
    ~MysqlPool();

private:
    bool initialize(const QString& host, const QString& user, const QString& password, const QString& database);
    bool createConnections(size_t poolSize);
    std::shared_ptr<sql::Connection> createNewConnection();

private:
    QString m_host;
    QString m_user;
    QString m_password;
    QString m_database;

    sql::Driver* m_driver;
    QQueue<std::shared_ptr<sql::Connection>> m_connectionPool;
    QMutex m_poolMutex;
    bool m_initialized = false;
    size_t m_poolSize = 5;
};

/* SqlExec类，负责执行SQL语句，包括异步查询、异步更新、同步查询、同步更新等操作 */
class SqlExec : public QObject
{
    Q_OBJECT

public:
    explicit SqlExec(QObject* parent = nullptr);
    ~SqlExec();

public slots:
    // 异步查询（SELECT），返回结果集
    void executeAsyncQuery(const QString& sql, QueryCallback query, const QList<QVariant>& params = QList<QVariant>());
    // 异步执行更新
    void executeAsyncUpdate(const QString& sql, UpdateCallback update, const QList<QVariant>& params = QList<QVariant>());

    // 同步操作
    void executeSyncQuery(const QString& sql, QueryCallback query, const QList<QVariant>& params = QList<QVariant>());
    void executeSyncUpdate(const QString& sql, UpdateCallback update, const QList<QVariant>& params = QList<QVariant>());

private slots:
    void processQuery(const QString& sql, QueryCallback query, const QList<QVariant>& params);
    void processUpdate(const QString& sql, UpdateCallback update, const QList<QVariant>& params);

private:
    void bindValue(sql::PreparedStatement* pstmt, int index, const QVariant& value);
    QVariant praseResult(sql::ResultSet* result, const std::string& columnName);

private:
    QThread* m_workerThread;
    std::unique_ptr<MysqlPool> m_mysqlPool;
};

#endif // SQLEXEC_H