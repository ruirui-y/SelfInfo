#include "ThreadSafeTcpServer.h"

ThreadSafeTcpServer::ThreadSafeTcpServer(QObject *parent)
	: QTcpServer(parent)
{}

ThreadSafeTcpServer::~ThreadSafeTcpServer()
{}

