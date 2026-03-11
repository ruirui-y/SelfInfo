#include "SqlExec.h"
#include <QDebug>
#include "Macro.h"


MysqlPool::MysqlPool(QObject* parent)
    : QObject(parent)
    , m_driver(nullptr)
{
    initialize(DB_HOST, DB_USER, DB_PASS, DB_NAME);
}

MysqlPool::~MysqlPool()
{
    cleanup();
}

bool MysqlPool::initialize(const QString& host, const QString& user, const QString& password, const QString& database)
{
    QMutexLocker locker(&m_poolMutex);

    if (m_initialized) {
        return true;
    }

    m_host = host;
    m_user = user;
    m_password = password;
    m_database = database;

    // 获取 MySQL 驱动实例
    m_driver = sql::mysql::get_mysql_driver_instance();
    if (!m_driver) {
        qDebug() << "Failed to get MySQL driver instance";
        return false;
    }

    // 创建连接池
    if (!createConnections(m_poolSize)) {
        qDebug() << "Failed to create database connections";
        return false;
    }

    m_initialized = true;
    qDebug() << "MySQL connection pool initialized successfully with" << m_connectionPool.size() << "connections";
    return true;
}

bool MysqlPool::createConnections(size_t poolSize)
{
    for (size_t i = 0; i < poolSize; ++i) {
        auto conn = createNewConnection();
        if (conn) {
            m_connectionPool.enqueue(conn);
        }
        else {
            qDebug() << "Failed to create database connection" << i;
        }
    }

    return !m_connectionPool.isEmpty();
}

std::shared_ptr<sql::Connection> MysqlPool::createNewConnection()
{
    try {
        // 构建连接字符串
        std::string host = m_host.toStdString();
        std::string user = m_user.toStdString();
        std::string password = m_password.toStdString();

        // 创建连接
        sql::Connection* rawConn = m_driver->connect(host, user, password);
        if (!rawConn) {
            qDebug() << "Failed to create raw connection";
            return nullptr;
        }

        // 设置数据库
        rawConn->setSchema(m_database.toStdString());

        // 设置连接选项
        rawConn->setClientOption("characterSetResults", "utf8");
        rawConn->setClientOption("charset", "utf8");

        // 包装为 shared_ptr 并设置自定义删除器
        auto conn = std::shared_ptr<sql::Connection>(rawConn,
            [](sql::Connection* conn) {
                if (conn) {
                    conn->close();
                    delete conn;
                }
            });

        // 测试连接是否有效
        std::unique_ptr<sql::Statement> stmt(conn->createStatement());
        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery("SELECT 1"));

        return conn;

    }
    catch (const sql::SQLException& e) {
        qDebug() << "MySQL error creating connection:"
            << e.what() << ", MySQL error code:" << e.getErrorCode()
            << ", SQLState:" << e.getSQLState().c_str();
        return nullptr;
    }
    catch (const std::exception& e) {
        qDebug() << "Error creating connection:" << e.what();
        return nullptr;
    }
}

std::shared_ptr<sql::Connection> MysqlPool::getConnection()
{
    QMutexLocker locker(&m_poolMutex);

    if (m_connectionPool.isEmpty()) {
        qDebug() << "Connection pool is empty, creating new connection";
        return createNewConnection();
    }

    auto conn = m_connectionPool.dequeue();

    // 检查连接是否仍然有效
    try
    {
        std::unique_ptr<sql::Statement> stmt(conn->createStatement());
        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery("SELECT 1"));
        return conn;
    }
    catch (const sql::SQLException& e)
    {
        qDebug() << "Connection is invalid, creating new one:" << e.what();
        return createNewConnection();
    }
    catch (const std::exception& e)
    {
        qDebug() << "Connection check failed, creating new one:" << e.what();
        return createNewConnection();
    }
}

void MysqlPool::returnConnection(std::shared_ptr<sql::Connection> conn)
{
    if (!conn) {
        return;
    }

    QMutexLocker locker(&m_poolMutex);

    // 检查连接是否仍然有效
    try {
        std::unique_ptr<sql::Statement> stmt(conn->createStatement());
        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery("SELECT 1"));

        // 如果池子未满，归还连接
        if (m_connectionPool.size() < m_poolSize) {
            m_connectionPool.enqueue(conn);
        }
        else {
            // 池子已满，关闭连接（通过 shared_ptr 的删除器自动处理）
        }
    }
    catch (const sql::SQLException& e) {
        qDebug() << "Returned connection is invalid, closing:" << e.what();
        // 连接会自动关闭，因为我们在创建时设置了删除器
    }
    catch (const std::exception& e) {
        qDebug() << "Connection check failed on return, closing:" << e.what();
    }
}

void MysqlPool::cleanup()
{
    QMutexLocker locker(&m_poolMutex);

    // 清空连接池，连接会自动关闭
    m_connectionPool.clear();

    m_initialized = false;
}


/*                                          --------------------------------------------------- SQLEXEC -----------------------------------------------                                             */
SqlExec::SqlExec(QObject* parent)
    : QObject(parent)
    , m_workerThread(new QThread)
{
    m_mysqlPool = std::make_unique<MysqlPool>();

    // 移动到工作线程
    moveToThread(m_workerThread);

    // 连接信号槽
    connect(this, &SqlExec::destroyed, m_workerThread, &QThread::quit);

    m_workerThread->setObjectName("SqlExecThread");
    m_workerThread->start();
}

SqlExec::~SqlExec()
{
    // 工作线程会在对象销毁时自动停止
}

void SqlExec::executeAsyncQuery(const QString& sql, QueryCallback query, const QList<QVariant>& params)
{
    QMetaObject::invokeMethod(this, "processQuery", Qt::QueuedConnection,
        Q_ARG(QString, sql),
        Q_ARG(QueryCallback, query),
        Q_ARG(QList<QVariant>, params));
}

void SqlExec::executeAsyncUpdate(const QString& sql, UpdateCallback update, const QList<QVariant>& params)
{
    QMetaObject::invokeMethod(this, "processUpdate", Qt::QueuedConnection,
        Q_ARG(QString, sql),
        Q_ARG(UpdateCallback, update),
        Q_ARG(QList<QVariant>, params));
}

void SqlExec::executeSyncQuery(const QString& sql, QueryCallback query, const QList<QVariant>& params)
{
    QMetaObject::invokeMethod(this, "processQuery", Qt::BlockingQueuedConnection,
        Q_ARG(QString, sql),
        Q_ARG(QueryCallback, query),
        Q_ARG(QList<QVariant>, params));
}

void SqlExec::executeSyncUpdate(const QString& sql, UpdateCallback update, const QList<QVariant>& params)
{
    QMetaObject::invokeMethod(this, "processUpdate", Qt::BlockingQueuedConnection,
        Q_ARG(QString, sql),
        Q_ARG(UpdateCallback, update),
        Q_ARG(QList<QVariant>, params));
}

void SqlExec::processQuery(const QString& sql, QueryCallback query, const QList<QVariant>& params)
{
    // 从 MysqlPool 获取连接
    auto conn = m_mysqlPool->getConnection();
    if (!conn) 
    {
        qDebug() << "Failed to get database connection from pool";
        return;
    }

    try 
    {
        std::unique_ptr<sql::PreparedStatement> pstmt;
        std::unique_ptr<sql::ResultSet> res;

        if (params.isEmpty()) 
        {
            // 没有参数，使用普通 Statement
            std::unique_ptr<sql::Statement> stmt(conn->createStatement());
            res.reset(stmt->executeQuery(sql.toStdString()));                                   // 如果res已经指向一个查询结果，会释放旧的结果绑定这个新的
        }
        else 
        {
            // 有参数，使用 PreparedStatement
            pstmt.reset(conn->prepareStatement(sql.toStdString()));

            // 绑定参数
            for (int i = 0; i < params.size(); ++i) 
            {
                const QVariant& param = params[i];
                if (param.isNull()) 
                {
                    pstmt->setNull(i + 1, 0);
                }
                else 
                {
                    // 绑定参数
                    bindValue(pstmt.get(), i + 1, param);
                }
            }

            res.reset(pstmt->executeQuery());
        }

        QList<QVariantMap> results;

        // 获取列信息
        sql::ResultSetMetaData* meta = res->getMetaData();
        int columnCount = meta->getColumnCount();                                                       // 获取列数

        // 处理结果集
        while (res->next()) 
        {
            QVariantMap record;
            for (int i = 1; i <= columnCount; ++i) 
            {
                QString columnName = QString::fromStdString(meta->getColumnName(i));

                if (!res->isNull(i)) 
                {
                    // 转换成对应的值
                    QVariant value = praseResult(res.get(), columnName.toStdString());
                    record[columnName] = value;
                    qDebug() << columnName << value;
                }
            }
            results.append(record);
        }

        // 调用回调函数
        query(results);
    }
    catch (const sql::SQLException& e) {
        qDebug() << "MySQL error executing query:"
            << e.what() << ", MySQL error code:" << e.getErrorCode()
            << ", SQLState:" << e.getSQLState().c_str();
    }
    catch (const std::exception& e) {
        qDebug() << "Error executing query:" << e.what();
    }

    // 归还连接到连接池
    m_mysqlPool->returnConnection(conn);
}

void SqlExec::processUpdate(const QString& sql, UpdateCallback update, const QList<QVariant>& params)
{
    // 从 MysqlPool 获取连接
    auto conn = m_mysqlPool->getConnection();
    if (!conn) {
        qDebug() << "Failed to get database connection from pool";
        return;
    }

    try {
        int affectedRows = 0;

        if (params.isEmpty()) {
            // 没有参数，使用普通 Statement
            std::unique_ptr<sql::Statement> stmt(conn->createStatement());
            affectedRows = stmt->executeUpdate(sql.toStdString());
        }
        else {
            // 有参数，使用 PreparedStatement
            std::unique_ptr<sql::PreparedStatement> pstmt(conn->prepareStatement(sql.toStdString()));

            // 绑定参数
            for (int i = 0; i < params.size(); ++i) {
                const QVariant& param = params[i];
                if (param.isNull()) {
                    pstmt->setNull(i + 1, 0);
                }
                else {
                    bindValue(pstmt.get(), i + 1, param);
                }
            }

            affectedRows = pstmt->executeUpdate();
        }

        qDebug() << "Affected rows:" << affectedRows;
        // 调用回调函数
        update(affectedRows);
    }
    catch (const sql::SQLException& e) {
        qDebug() << "MySQL error executing query:"
            << e.what() << ", MySQL error code:" << e.getErrorCode()
            << ", SQLState:" << e.getSQLState().c_str();
    }
    catch (const std::exception& e) {
        qDebug() << "Error executing query:" << e.what();
    }

    // 归还连接到连接池
    m_mysqlPool->returnConnection(conn);
}

void SqlExec::bindValue(sql::PreparedStatement* pstmt, int index, const QVariant& value)
{
    if (value.isNull()) {
        pstmt->setNull(index, 0);
        return;
    }

    // 根据 QVariant 类型调用对应的绑定方法
    switch (value.type()) {
    case QVariant::Int:
        pstmt->setInt(index, value.toInt());
        break;
    case QVariant::Bool:
        pstmt->setBoolean(index, value.toBool());
        break;
    case QVariant::String:
    default:  // 其他类型（如 QString）按字符串处理
        pstmt->setString(index, value.toString().toStdString());
    }
}

QVariant SqlExec::praseResult(sql::ResultSet* result, const std::string& columnName)
{
    if (result->isNull(columnName)) 
    {
        return QVariant();
    }

    sql::ResultSetMetaData* meta = result->getMetaData();
    int columnType = meta->getColumnType(result->findColumn(columnName));

    switch (columnType) {
    case sql::DataType::INTEGER:
        return QVariant(result->getInt(columnName));
    case sql::DataType::BIT:
        return QVariant(result->getBoolean(columnName));
    case sql::DataType::VARCHAR:
    default:
        return QVariant(QString::fromStdString(result->getString(columnName)));
    }
}