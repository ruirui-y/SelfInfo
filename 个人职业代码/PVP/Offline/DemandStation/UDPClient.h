#ifndef UDPCLIENT_H
#define UDPCLIENT_H

#include <QObject>
#include <QHostAddress>
#include <QDateTime>
#include <QTimer>


class UDPClient  : public QObject
{
	Q_OBJECT

public:
	UDPClient(QObject *parent = 0);
	~UDPClient();

public:
	QHostAddress Addr;
	quint16 Port;
	QString DeviceStr;
	
	qint64 m_timeout;
};

#endif // UDPCLIENT_H