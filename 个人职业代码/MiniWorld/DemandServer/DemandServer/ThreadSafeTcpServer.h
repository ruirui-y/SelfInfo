#ifndef THREADSAFETCPSERVER_H
#define THREADSAFETCPSERVER_H

#include <QTcpServer>

class ThreadSafeTcpServer  : public QTcpServer
{
	Q_OBJECT

public:
	ThreadSafeTcpServer(QObject *parent = 0);
	~ThreadSafeTcpServer();

signals:
    void newClientConnected(qintptr socketDescriptor);

protected:
    void incomingConnection(qintptr socketDescriptor) override
    {
        // 只传递socket描述符，不创建QTcpSocket对象
        emit newClientConnected(socketDescriptor);
    }
};
#endif // THREADSAFETCPSERVER_H