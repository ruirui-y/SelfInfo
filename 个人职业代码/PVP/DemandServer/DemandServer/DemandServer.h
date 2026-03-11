#ifndef DEMANDSERVER_H
#define DEMANDSERVER_H

#include <QObject>
#include <QVector>
#include <QSharedPointer>
#include <QMutex>
#include "TCPMgr.h"
#include "singletion.h"
#include "ThreadPool.h"

class ThreadSafeTcpServer;


class DemandServer  : public QObject, public Singleton<DemandServer>
{
	Q_OBJECT
	friend class Singleton<DemandServer>;

public:
	DemandServer(QObject *parent = 0);
	~DemandServer();

public:
	void InitTcpServer();
	void InitCheckClientIsAliveTimer();															// 初始化定时器，用于检查客户端是否存活
	void StartCheckClientIsAliveTimer();														// 启动定时器，用于检查客户端是否存活
	void StopCheckClientIsAliveTimer();															// 停止定时器，用于检查客户端是否存活
	void StartListening();

	void InsertClient(QString UserId, QSharedPointer<TCPMgr> pClient);
	void InsertClient(QString UserId, TCPMgr* pClient);
	void RemoveClient(QString UserId);
	bool ClientOnline(QString UserName, QSharedPointer<TCPMgr>& pClient);						// 检查客户端是否在线
	QSharedPointer<TCPMgr> GetClient(QString UserId);											// 获取客户端对象

private slots:
	void onNewConnection(qintptr socketDescriptor);
	void CheckClientIsAlive();																	// 检查客户端是否存活

private:
	ThreadSafeTcpServer*tcpServer;
	QMap<QString, QSharedPointer<TCPMgr>> clientMap;
	QMutex clientMapMutex;																		// 客户端map的互斥锁
	QTimer* timer;																				// 定时器，用于检查客户端是否存活
	ThreadPool* threadPool;																		// 线程池
};

#endif // DEMANDSERVER_H