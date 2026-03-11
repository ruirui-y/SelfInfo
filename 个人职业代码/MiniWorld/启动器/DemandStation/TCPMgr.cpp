#include "TCPMgr.h"
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkProxy>
#include <QtNetwork>
#include "Macro.h"
#include "JsonTool.h"
#include "UserMgr.h"
#include "SignalSend.h"
#include "DeviceList.h"


static QHostAddress localAddrForRemote(const QString& remoteHost, quint16 remotePort = 80)
{
	// 用 UDP 的 “connect” 不会真正发包，但系统会给 socket 选出路由 & 本地地址
	QUdpSocket sock;
	sock.connectToHost(remoteHost, remotePort);
	if (!sock.waitForConnected(100)) {
		// UDP connectToHost 在很多平台上是即时完成的；这里容错等待一下
	}
	QHostAddress local = sock.localAddress();
	if (local.protocol() == QAbstractSocket::IPv6Protocol) 
	{
		auto v4 = local.toIPv4Address();
		if (v4) return QHostAddress(v4);
	}
	return local;
}

TCPMgr::TCPMgr(QObject* parent)
	: m_Host(""), m_Port(0), m_MessageID(0), m_MessageLen(0), QObject(parent)
{
	InitTcpSocket();
	BindSlots();
	InitHandlers();
	InitHearbeatTimer();
}

void TCPMgr::InitTcpSocket()
{
	m_TcpSocket = new QTcpSocket(this);
	m_TcpSocket->setProxy(QNetworkProxy::NoProxy);
	QNetworkProxy::setApplicationProxy(QNetworkProxy(QNetworkProxy::NoProxy));
	QNetworkProxyFactory::setUseSystemConfiguration(false);
}

void TCPMgr::InitHearbeatTimer()
{
	m_hearbeatTimer = new QTimer(this);
	connect(m_hearbeatTimer, &QTimer::timeout, this, [this]()
		{
			QJsonObject obj;
			obj["user_name"] = UserMgr::Instance()->GetUserName();
			QJsonDocument doc(obj);

			emit SigSendData(ReqID_TCP::ID_USER_HEART_BEAT_REQUEST, doc.toJson(QJsonDocument::Compact));
		});
}

void TCPMgr::BindSlots()
{
	/* 连接成功时 */
	connect(m_TcpSocket, &QTcpSocket::connected, [this]()
		{
			emit SigConnectSuccess(true);
		});

	/* 服务器发来数据时 */
	connect(m_TcpSocket, &QTcpSocket::readyRead, [this]()
		{
			if (m_TcpSocket->bytesAvailable() <= 0)
			{
				/*qDebug() << QString::fromLocal8Bit("接受缓冲区为空!!!");*/
				return;
			}

			m_RecvData.append(m_TcpSocket->readAll());

			QDataStream in(&m_RecvData, QIODevice::ReadOnly);
			in.setVersion(QDataStream::Qt_5_0);

			while (1)
			{
				// 先判断头部长度是否合理
				if (m_RecvData.size() < static_cast<int>(sizeof(quint16) * 2))
				{
					/*qDebug() << QString::fromLocal8Bit("数据小于一个消息头!!!");*/
					return;
				}

				// 判断接受的数据是否完整
				in >> m_MessageID >> m_MessageLen;
				/*qDebug() << QString::fromLocal8Bit("收到消息ID:") << m_MessageID << QString::fromLocal8Bit("长度:") << m_MessageLen;*/
				if (m_RecvData.size() < m_MessageLen)
				{
					qDebug() << QString::fromLocal8Bit("数据不完整!!!");
					return;
				}

				// 解析消息体
				QByteArray messageBody = m_RecvData.mid(2 * sizeof(quint16), m_MessageLen);
				m_RecvData.remove(0, m_MessageLen + 2 * sizeof(quint16));												// 移除本次消息

				HandleMsg((ReqID_TCP)m_MessageID, m_MessageLen, messageBody);
			}
		});

	/* 处理错误 */
	connect(m_TcpSocket, static_cast<void (QTcpSocket::*)(QTcpSocket::SocketError)>(&QTcpSocket::error),
		[this]()
		{
			qDebug() << "Error: " << m_TcpSocket->errorString();
			switch (m_TcpSocket->error())
			{
			case QTcpSocket::ConnectionRefusedError:
				qDebug() << QString::fromLocal8Bit("连接被拒绝!!!");
				emit SigConnectSuccess(false);
				break;
			case QTcpSocket::RemoteHostClosedError:
				qDebug() << QString::fromLocal8Bit("远程主机关闭连接!!!");
				break;
			case QTcpSocket::HostNotFoundError:
				qDebug() << QString::fromLocal8Bit("主机未找到!!!");
				break;
			case QTcpSocket::NetworkError:
				qDebug() << QString::fromLocal8Bit("网络错误!!!");
				break;
			case QTcpSocket::SocketTimeoutError:
				qDebug() << QString::fromLocal8Bit("套接字超时错误!!!");
				emit SigConnectSuccess(false);
				break;
			default:
				qDebug() << QString::fromLocal8Bit("未知错误!!!");
				break;
			}
		});

	/* 连接断开 */
	connect(m_TcpSocket, &QTcpSocket::disconnected, [this]()
		{
			qDebug() << QString::fromLocal8Bit("连接断开!!!");
			StopHeartBeat();																					// 停止心跳检测
			m_TcpSocket->close();

			// 如果不是主动断开连接
			if (!bIsInitiateDisCon)
			{
				emit SigConnectClose();
			}
		});

	/* 发送数据 */
	connect(this, &TCPMgr::SigSendData, this, &TCPMgr::SlotSendData);
}

void TCPMgr::InitHandlers()
{
	// 登录响应
	_handlers.insert(ReqID_TCP::ID_LOGIN_RESPONSE, [this](ReqID_TCP id, int len, QByteArray data)
		{
			QJsonObject jsonObj;
			bool ret = PraseJsonData(jsonObj, "LoginResponse", id, len, data);
			if (!ret)
			{
				int error = jsonObj["error"].toInt();
				emit SigLoginFailed(error);
				return;
			}

			// 解析用户数据
			UserInfo userinfo;
			ret = JsonTool::Instance()->ConversionJsonToUserInfo(jsonObj, userinfo);
			if (!ret)
			{
				qDebug() << QString::fromLocal8Bit("用户数据解析失败!!!");
				emit SigLoginFailed(ErrorCodes::JSON_ERR);
				return;
			}

			// 保存用户数据
			UserMgr::Instance()->setUserInfo(userinfo);
			DeviceList::Instance()->addDeviceIDList(userinfo.DeviceList);

			// 启动心跳定时器
			StartHeartBeat();

			emit SigLoginSuccess();
		});

	/* 客户端处理服务器发来的添加设备响应 */
	_handlers.insert(ReqID_TCP::ID_ADD_USER_VR_DEVICE_RESPONSE, [this](ReqID_TCP id, int len, QByteArray data)
		{
			QJsonObject jsonObj;
			bool ret = PraseJsonData(jsonObj, "AddUserDeviceResponse", id, len, data);
			if (!ret)
			{
				emit SignalSend::Instance()->SigAddDeviceRet(false);
				return;
			}

			QString device_id = jsonObj["device_id"].toString();
			QString device_nick = jsonObj["device_nick"].toString();
			ret = UserMgr::Instance()->AddUserDevice(device_id, device_nick);
			if (ret)
			{
				qDebug() << QString::fromLocal8Bit("添加设备成功!!!") << device_id << device_nick;
				DeviceList::Instance()->addDeviceID(device_id, device_nick);
				emit SignalSend::Instance()->SigAddDeviceRet(true);
			}
		});

	/* 客户端处理服务器发来的删除设备响应 */
	_handlers.insert(ReqID_TCP::ID_DEL_USER_VR_DEVICE_RESPONSE, [this](ReqID_TCP id, int len, QByteArray data)
		{
			QJsonObject jsonObj;
			bool ret = PraseJsonData(jsonObj, "DelUserDeviceResponse", id, len, data);
			if (!ret)
			{
				emit SignalSend::Instance()->SigRemoveDeviceRet(false);
				return;
			}

			QString device_id = jsonObj["device_id"].toString();
			UserMgr::Instance()->RemoveUserDevice(device_id);													// 用户数据中移除设备
			DeviceList::Instance()->removeDeviceByID(device_id);												// 设备列表中移除设备

			emit SignalSend::Instance()->SigRemoveDeviceRet(true);
			emit SignalSend::Instance()->SigStopHearBeat(device_id);
		});

	/* 客户端处理服务器发来的心跳响应 */
	_handlers.insert(ReqID_TCP::ID_USER_HEART_BEAT_RESPONSE, [this](ReqID_TCP id, int len, QByteArray data)
		{
			QJsonObject jsonObj;
			bool ret = PraseJsonData(jsonObj, "UserHeartBeatResponse", id, len, data);
			if (!ret)
			{
				return;
			}

			// 心跳响应不需要处理
		});
}

void TCPMgr::HandleMsg(ReqID_TCP id, int len, QByteArray data)
{
	auto it = _handlers.find(id);
	if (it != _handlers.end())
	{
		it.value()(id, len, data);
	}
	else
	{
		qDebug() << QString::fromLocal8Bit("该id所对应的Func没有被发现");
	}
}

bool TCPMgr::PraseJsonData(QJsonObject& jsonObj, QString PrintInfo, ReqID_TCP id, int len, QByteArray data)
{
	//qDebug() << "handle id is" << id << "len is" << len << "data is" << data;

	// 解析消息体
	QJsonDocument jsonDoc = QJsonDocument::fromJson(data);
	if (jsonDoc.isNull())
	{
		qDebug() << QString::fromLocal8Bit("Json解析失败!!!");
		return false;
	}

	// 如果解析失败，则返回空指针
	jsonObj = jsonDoc.object();
	if (!jsonObj.contains("error"))
	{
		int err = ErrorCodes::JSON_ERR;
		qDebug() << PrintInfo << " err is Json Parse Err" << err;
		return false;
	}

	// 如果服务器返回错误码，则返回空指针
	int error = jsonObj["error"].toInt();
	if (error != ErrorCodes::SUCCESS)
	{
		qDebug() << PrintInfo << " err is" << error;
		return false;
	}

	return true;
}

TCPMgr::~TCPMgr()
{
}

void TCPMgr::AccountLoginOut()
{
	qDebug() << QString::fromLocal8Bit("发送用户下线请求...");
	QJsonObject obj;
	obj["user_name"] = UserMgr::Instance()->GetUserName();
	QJsonDocument doc(obj);

	emit SigSendData(ReqID_TCP::ID_USER_OFF_LINE_REQUEST, doc.toJson(QJsonDocument::Compact));
}

void TCPMgr::StartHeartBeat()
{
	qDebug() << QString::fromLocal8Bit("启动心跳定时器...");
	m_hearbeatTimer->start(HEART_BEAT_INTERVAL);
}

void TCPMgr::StopHeartBeat()
{
	m_hearbeatTimer->stop();
}

void TCPMgr::SlotTcpConnect()
{
	qDebug() << QString::fromLocal8Bit("开始连接服务器...");
	QHostAddress bindIP = localAddrForRemote(IP_ADDRESS, TCP_SERVER_PORT);
	qDebug() << bindIP.toString();
	m_TcpSocket->setProxy(QNetworkProxy::NoProxy);
	if (!bindIP.isNull()) m_TcpSocket->bind(bindIP);
	m_TcpSocket->connectToHost(IP_ADDRESS, TCP_SERVER_PORT);
}

/* 在多线程的情况下使用单例，进行写操作，需要加锁，如果不加锁则采用信号槽来自动排队，保障线程安全 */
void TCPMgr::SlotSendData(ReqID_TCP ReqID_TCP, QString data)
{
	uint16_t ID = ReqID_TCP;

	// 将字符数组转换成UTF-8编码的字节数组
	QByteArray message = data.toUtf8();

	//qDebug() << QString::fromLocal8Bit("发送消息ID:") << ID << QString::fromLocal8Bit("长度:") << message.size();

	// 计算消息体的长度
	quint16 len = static_cast<quint16>(message.size());

	// 创建一个QByteArray用于存储要发送的所有数据
	QByteArray sendData;
	QDataStream out(&sendData, QIODevice::WriteOnly);

	// 设置数据流使用网络字节序
	out.setByteOrder(QDataStream::BigEndian);

	out << ID << len;
	sendData.append(message);

	// 发送数据
	m_TcpSocket->write(sendData);
}