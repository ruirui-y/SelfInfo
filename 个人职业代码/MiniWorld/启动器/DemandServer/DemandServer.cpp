#include "DemandServer.h"
#include <QTcpServer>
#include <QDebug>
#include <QTimer>
#include <QSharedPointer>
#include "Macro.h"
#include "ThreadSafeTcpServer.h"

// IP地址
#define IP_ADDRESS										"0.0.0.0"

// TCP端口
#define TCP_SERVER_PORT									5482

DemandServer::DemandServer(QObject *parent)
	: QObject(parent)
{
	InitTcpServer();
	InitCheckClientIsAliveTimer();
	threadPool = new ThreadPool(5, this);
}

DemandServer::~DemandServer()
{}

void DemandServer::InitTcpServer()
{
	// 创建 TCP 服务器
	tcpServer = new ThreadSafeTcpServer(this);

	// 连接新连接信号
	connect(tcpServer, &ThreadSafeTcpServer::newClientConnected, this, &DemandServer::onNewConnection);
}

void DemandServer::InitCheckClientIsAliveTimer()
{
	timer = new QTimer(this);
	connect(timer, &QTimer::timeout, this, &DemandServer::CheckClientIsAlive);
	StartCheckClientIsAliveTimer();
}

void DemandServer::StartCheckClientIsAliveTimer()
{
	timer->start(HEART_BEAT_INTERVAL);
}

void DemandServer::StopCheckClientIsAliveTimer()
{
	timer->stop();
}

void DemandServer::StartListening()
{
	QHostAddress address = QHostAddress(IP_ADDRESS);
	quint16 port = TCP_SERVER_PORT;

	if (tcpServer->listen(address, port))
	{
		qDebug() << "Server is listening on" << address.toString() << ":" << port;
	}
	else 
	{
		qDebug() << "Failed to start server:" << tcpServer->errorString();
	}
}

void DemandServer::InsertClient(QString UserId, QSharedPointer<TCPMgr> pClient)
{
	// 加锁
	QMutexLocker locker(&clientMapMutex);
	if (pClient.isNull())
	{
		qDebug() << "InsertClient failed, pClient is null";
	}
	clientMap.insert(UserId, pClient);
}

void DemandServer::InsertClient(QString UserId, TCPMgr* pClient)
{
	// 加锁
	QMutexLocker locker(&clientMapMutex);
	QSharedPointer<TCPMgr> pClientShared(pClient);
	clientMap.insert(UserId, pClientShared);
}

void DemandServer::RemoveClient(QString UserId)
{
	QMutexLocker locker(&clientMapMutex);
	if (clientMap.contains(UserId))
	{
		// 由于没有裸指针遗留在外，在这里移除时会自动析构
		clientMap.remove(UserId);
	}
}

bool DemandServer::ClientOnline(QString UserName, QSharedPointer<TCPMgr>& pClient)
{
	QList<QSharedPointer<TCPMgr>> clients;
	{
		QMutexLocker locker(&clientMapMutex);
		clients = clientMap.values();
	}

	for (QSharedPointer<TCPMgr> client : clients)
	{
		if (client && client->GetUserName() == UserName)
		{
			pClient = client;
			return true;
		}
	}

	pClient = nullptr;
	return false;
}

QSharedPointer<TCPMgr> DemandServer::GetClient(QString UserId)
{
	if (clientMap.contains(UserId))
	{
		return clientMap[UserId];
	}
	return nullptr;
}

void DemandServer::onNewConnection(qintptr socketDescriptor)
{
	TCPMgr* client = new TCPMgr(socketDescriptor);
	threadPool->moveToThreadPool(client);

	emit client->SigInitSelf();
}

void DemandServer::CheckClientIsAlive()
{
	QList<QSharedPointer<TCPMgr>> clients;
	{
		QMutexLocker locker(&clientMapMutex);
		clients = clientMap.values();
	}

	if (clients.empty())
		return;

	for (QSharedPointer<TCPMgr> client : clients)
	{
		if (client)
		{
			emit client->SigHeartCheck(time(nullptr));
		}
	}
}