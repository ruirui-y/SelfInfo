#include "TCPMgr.h"
#include <QDebug>
#include <QJsonDocument>
#include <QTimer>
#include <QDataStream>
#include <QJsonObject>
#include <QPointer>
#include <QDateTime>
#include "Macro.h"
#include "PraseJson.h"
#include "DemandServer.h"
#include "Global.h"
#include "SqlExec.h"
#include "UserMgr.h"
#include "MysqlMgr.h"


TCPMgr::TCPMgr(qintptr socketDescriptor, QObject* parent)
	:m_SocketDescriptor(socketDescriptor),
	m_MessageID(0), m_MessageLen(0), Interface(parent)
{
	connect(this, &TCPMgr::SigInitSelf, this, &TCPMgr::InitSelf);
}

TCPMgr::~TCPMgr()
{
	qDebug() << "~TCPMgr()";
}

void TCPMgr::InitSelf()
{
	m_TcpSocket = new QTcpSocket(this);
	m_TcpSocket->setSocketDescriptor(m_SocketDescriptor);

	BindSlots();
	InitHandlers();
}

void TCPMgr::BindSlots()
{
	/* 客户端发来数据时 */
	connect(m_TcpSocket, &QTcpSocket::readyRead, this, &TCPMgr::SlotOnDataReceived);

	/* 发送数据 */
	connect(this, &TCPMgr::SigSendData, this, &TCPMgr::SlotSendData);

	/* 心跳检测 */
	connect(this, &TCPMgr::SigHeartCheck, this, &TCPMgr::SlotHeartBeatCheck, Qt::BlockingQueuedConnection);				// 同步执行

	/* 断开连接时 */
	connect(m_TcpSocket, &QTcpSocket::disconnected, this, &TCPMgr::SlotDisconnected);

	/* 关闭连接 */
	connect(this, &TCPMgr::SigCloseConnection, this, &TCPMgr::SlotCloseConnection);
}

void TCPMgr::SlotOnDataReceived()
{
	if (m_TcpSocket->bytesAvailable() <= 0)
	{
		qDebug() << QString::fromLocal8Bit("接受缓冲区为空!!!");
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
			qDebug() << QString::fromLocal8Bit("数据小于一个消息头!!!");
			return;
		}

		// 判断接受的数据是否完整
		in >> m_MessageID >> m_MessageLen;
		qDebug() << QString::fromLocal8Bit("收到消息ID:") << m_MessageID << QString::fromLocal8Bit("长度:") << m_MessageLen;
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
}

void TCPMgr::SlotDisconnected()
{
	qDebug() << QString::fromLocal8Bit("客户端断开连接, UserId:") << UserId;

	// 标记对象即将销毁
	setProperty("destroying", true);

	// 延迟删除，确保所有事件处理完成
	QTimer::singleShot(0, [this]() {
		DemandServer::Instance()->RemoveClient(UserId);
		});
}

void TCPMgr::SlotCloseConnection()
{
	m_TcpSocket->close();
}

void TCPMgr::GetUserInfo(const QList<QVariantMap>& results)
{
	qDebug() << QString::fromLocal8Bit("获取用户信息成功!!!");
	m_userInfo = UserMgr::Instance()->ParseUserInfo(results);
}

void TCPMgr::DisLoginReq(const QList<QVariantMap>& results)
{
	QJsonObject userObj;
	userObj["error"] = ErrorCodes::SUCCESS;

	Defer defer([this, &userObj]()
		{
			QJsonDocument doc(userObj);
			QByteArray senddata = doc.toJson(QJsonDocument::Compact);
			qDebug() << QString::fromLocal8Bit("发送登录响应, 错误码:") << userObj["error"].toInt();
			emit SigSendData(ReqID_TCP::ID_LOGIN_RESPONSE, senddata);
		}
	);

	// 获取用户信息
	m_userInfo = UserMgr::Instance()->ParseUserInfo(results);
	
	// 判断用户是否存在
	if (m_userInfo.UserName != UserName)
	{
		userObj["error"] = ErrorCodes::LOGIN_USER_NOT_EXIST_ERR;
		return;
	}

	// 检查密码是否正确
	if (m_userInfo.Password != Password)
	{
		userObj["error"] = ErrorCodes::LOGIN_PWD_ERR;
		return;
	}

	// 用户存在检查是否在线, 如果在线则将原有连接断开
	QSharedPointer<TCPMgr> client;
	if (DemandServer::Instance()->ClientOnline(UserName, client))
	{
		qDebug() << QString::fromLocal8Bit("该账号已登录!!!");
		emit client->SigCloseConnection();
	}

	// 将用户数据转化为Json
	PraseJson::Instance()->ConversionUserInfoToJson(m_userInfo, userObj);
	userObj["error"] = ErrorCodes::SUCCESS;

	// 插入到在线用户列表中
	DemandServer::Instance()->InsertClient(UserId, this);
}

void TCPMgr::DisUpdateDeviceNickReq(int ret, QString DeviceID, QString DeviceNick)
{
	QJsonObject jsonObjRet;

	Defer defer([this, &jsonObjRet]()
		{
			QJsonDocument doc(jsonObjRet);
			QByteArray senddata = doc.toJson(QJsonDocument::Compact);
			emit SigSendData(ReqID_TCP::ID_UPDATE_DEVICE_NICK_RESPONSE, senddata);
		});

	if (ret == 0)
	{
		jsonObjRet["error"] = ErrorCodes::UPDATE_DEVICE_NICK_ERR;
		qDebug() << QString::fromLocal8Bit("更新设备昵称失败, UserName:") << UserName << "DeviceID: " << DeviceID;
		return;
	}

	// 回包
	jsonObjRet["error"] = ErrorCodes::SUCCESS;
	qDebug() << QString::fromLocal8Bit("更新设备昵称成功, UserName:") << UserName << "DeviceID:" << DeviceID;
	m_userInfo.DeviceList[DeviceID] = DeviceNick;
}

void TCPMgr::DisInsertDeviceReq(int ret, QString DeviceID, QString DeviceNick)
{
	QJsonObject jsonObjRet;

	Defer defer([this, &jsonObjRet]()
		{
			QJsonDocument doc(jsonObjRet);
			QByteArray senddata = doc.toJson(QJsonDocument::Compact);
			emit SigSendData(ReqID_TCP::ID_ADD_USER_VR_DEVICE_RESPONSE, senddata);
		});

	if (ret == 0)
	{
		jsonObjRet["error"] = ErrorCodes::ADD_DEVICE_ERR;
		if (m_userInfo.DeviceList.contains(DeviceID))
		{
			qDebug() << QString::fromLocal8Bit("设备已存在, UserName:") << UserName << "DeviceID: " << DeviceID;
			return;
		}
		qDebug() << QString::fromLocal8Bit("添加设备失败, UserName:") << UserName << "DeviceID: " << DeviceID;
		return;
	}

	// 回包
	jsonObjRet["error"] = ErrorCodes::SUCCESS;
	jsonObjRet["device_id"] = DeviceID;
	jsonObjRet["device_nick"] = DeviceNick;
	qDebug() << QString::fromLocal8Bit("添加设备成功, UserName:") << UserName << "DeviceID:" << DeviceID;
	m_userInfo.DeviceList.insert(DeviceID, DeviceNick);
}

void TCPMgr::DisDeleteDeviceReq(int ret, QString DeviceID)
{
	QJsonObject jsonObjRet;

	Defer defer([this, &jsonObjRet]()
		{
			QJsonDocument doc(jsonObjRet);
			QByteArray senddata = doc.toJson(QJsonDocument::Compact);
			emit SigSendData(ReqID_TCP::ID_DEL_USER_VR_DEVICE_RESPONSE, senddata);
		});

	if (ret == 0)
	{
		jsonObjRet["error"] = ErrorCodes::DEL_DEVICE_ERR;
		qDebug() << QString::fromLocal8Bit("删除设备失败, UserName:") << UserName << "DeviceID: " << DeviceID;
		return;
	}

	// 回包
	jsonObjRet["error"] = ErrorCodes::SUCCESS;
	jsonObjRet["device_id"] = DeviceID;
	qDebug() << QString::fromLocal8Bit("删除设备成功, UserName:") << UserName << "DeviceID:" << DeviceID;
	m_userInfo.DeviceList.remove(DeviceID);
}

void TCPMgr::InitHandlers()
{
	// 登录请求
	_handlers.insert(ReqID_TCP::ID_LOGIN_REQUEST, [this](ReqID_TCP id, int len, QByteArray data)
		{
			QJsonObject jsonObj;

			bool ret = PraseJsonData(jsonObj, "LoginRequest", id, len, data);
			if (!ret)
			{
				int error = jsonObj["error"].toInt();
				return;
			}

			// 存储用户信息到全局静态实例中
			auto Account = jsonObj["Account"].toString();
			auto icon = jsonObj["icon"].toString();
			UserId = GenerateId(Account);
			UserName = Account;
			Password = jsonObj["Password"].toString();

			// 异步处理登录请求
			MysqlMgr::Instance()->getUserInfo(UserName, [this](const QList<QVariantMap>& results)
				{
					QMetaObject::invokeMethod(this, "DisLoginReq", Qt::QueuedConnection, Q_ARG(QList<QVariantMap>, results));
				});

			qDebug() << QString::fromLocal8Bit("收到登录请求, Account:") << Account << QString::fromLocal8Bit("Password:") << Password;
			return;
		});

	/* 服务器处理客户端发来的添加设备请求 */
	_handlers.insert(ReqID_TCP::ID_ADD_USER_VR_DEVICE_REQUEST, [this](ReqID_TCP id, int len, QByteArray data)
		{
			QJsonObject jsonObj;
			bool success = PraseJsonData(jsonObj, "NotifyOfflineRequest", id, len, data);
			if (!success)
			{
				return;
			}

			QString DeviceID = jsonObj["device_id"].toString();
			QString DeviceNick = jsonObj["device_nick"].toString();

			// 避免重复添加设备
			if (m_userInfo.DeviceList.contains(DeviceID))
			{
				qDebug() << QString::fromLocal8Bit("设备已存在, UserName:") << UserName << "DeviceID: " << DeviceID;

				QJsonObject jsonObjRet;
				jsonObjRet["error"] = ErrorCodes::ADD_DEVICE_ERR;
				jsonObjRet["device_id"] = DeviceID;
				jsonObjRet["device_nick"] = DeviceNick;

				QJsonDocument doc(jsonObjRet);
				QByteArray senddata = doc.toJson(QJsonDocument::Compact);
				emit SigSendData(ReqID_TCP::ID_ADD_USER_VR_DEVICE_RESPONSE, senddata);
				return;
			}

			/* 插入设备到devicelist表中 */
			MysqlMgr::Instance()->insertDevice(m_userInfo.UserID, DeviceID, DeviceNick, [this, DeviceID, DeviceNick](int ret)
				{
					QMetaObject::invokeMethod(this, "DisInsertDeviceReq", Qt::QueuedConnection, 
						Q_ARG(int, ret),
						Q_ARG(QString, DeviceID),
						Q_ARG(QString, DeviceNick));
				});
		});

	/* 服务器处理客户端发来的删除设备请求 */
	_handlers.insert(ReqID_TCP::ID_DEL_USER_VR_DEVICE_REQUEST, [this](ReqID_TCP id, int len, QByteArray data)
		{
			QJsonObject jsonObj;
			bool success = PraseJsonData(jsonObj, "NotifyOfflineRequest", id, len, data);
			if (!success)
			{
				return;
			}

			QString DeviceID = jsonObj["device_id"].toString();

			MysqlMgr::Instance()->removeDevice(m_userInfo.UserID, DeviceID, [this, DeviceID](int ret)
				{
					QMetaObject::invokeMethod(this, "DisDeleteDeviceReq", Qt::QueuedConnection,
						Q_ARG(int, ret),
						Q_ARG(QString, DeviceID));
				});
		});

	/* 服务器处理客户端发来的更新设备昵称请求 */
	_handlers.insert(ReqID_TCP::ID_UPDATE_DEVICE_NICK_REQUEST, [this](ReqID_TCP id, int len, QByteArray data)
		{
			QJsonObject jsonObj;
			bool success = PraseJsonData(jsonObj, "UpdateDeviceNickRequest", id, len, data);
			if (!success)
			{
				return;
			}

			QString DeviceID = jsonObj["device_id"].toString();
			QString DeviceNick = jsonObj["device_nick"].toString();

			/* 更新设备昵称 */
			MysqlMgr::Instance()->updateDeviceNick(m_userInfo.UserID, DeviceID, DeviceNick, [this, DeviceID, DeviceNick](int ret)
				{
					QMetaObject::invokeMethod(this, "DisInsertDeviceReq", Qt::QueuedConnection,
						Q_ARG(int, ret),
						Q_ARG(QString, DeviceID),
						Q_ARG(QString, DeviceNick));
				});
		});

	/* 服务器处理客户端发来的心跳请求 */
	_handlers.insert(ReqID_TCP::ID_USER_HEART_BEAT_REQUEST, [this](ReqID_TCP id, int len, QByteArray data)
		{
			QJsonObject jsonObj;
			bool ret = PraseJsonData(jsonObj, "UserHeartBeatRequest", id, len, data);
			if (!ret)
			{
				return;
			}

			QJsonObject jsonObjRet;
			jsonObjRet["error"] = ErrorCodes::SUCCESS;
			QJsonDocument doc(jsonObjRet);
			QByteArray senddata = doc.toJson(QJsonDocument::Compact);
			emit SigSendData(ReqID_TCP::ID_USER_HEART_BEAT_RESPONSE, senddata);
		});

	/* 服务器处理客户端主动发来的下线请求 */
	_handlers.insert(ReqID_TCP::ID_USER_OFF_LINE_REQUEST, [this](ReqID_TCP id, int len, QByteArray data)
		{
			QJsonObject jsonObj;
			bool ret = PraseJsonData(jsonObj, "UserHeartBeatRequest", id, len, data);
			if (!ret)
			{
				return;
			}

			SlotCloseConnection();																							// 断开连接
		});
}

void TCPMgr::HandleMsg(ReqID_TCP id, int len, QByteArray data)
{
	auto it = _handlers.find(id);
	if (it != _handlers.end())
	{
		UpdateHeartBeat();																			// 更新心跳时间
		it.value()(id, len, data);
	}
	else
	{
		qDebug() << QString::fromLocal8Bit("该id所对应的Func没有被发现");
	}
}

bool TCPMgr::PraseJsonData(QJsonObject& jsonObj, QString PrintInfo, ReqID_TCP id, int len, QByteArray data)
{
	qDebug() << "handle id is" << id << "len is" << len << "data is" << data;

	// 解析消息体
	QJsonDocument jsonDoc = QJsonDocument::fromJson(data);
	if (jsonDoc.isNull())
	{
		qDebug() << QString::fromLocal8Bit("Json解析失败!!!");
		return false;
	}

	// 如果解析失败，则返回空指针
	jsonObj = jsonDoc.object();

	return true;
}

#pragma region /* 心跳检测 */

void TCPMgr::SlotHeartBeatCheck(time_t now)
{
	double diff = difftime(now, _last_heart_beat);
	if (diff > CHECK_USER_TIMEOUT)
	{
		emit SigSendData(ReqID_TCP::ID_NOTIFY_OFF_LINE_REQUEST, QByteArray());
		DemandServer::Instance()->RemoveClient(UserName);
	}
}

void TCPMgr::UpdateHeartBeat()
{
	time_t now = time(nullptr);
	_last_heart_beat = now;
}

QString TCPMgr::GenerateId(QString Account)
{
	return QString("%1_%2").arg(Account).arg(QDateTime::currentMSecsSinceEpoch());
}

#pragma endregion

/* 在多线程的情况下使用单例，进行写操作，需要加锁，如果不加锁则采用信号槽来自动排队，保障线程安全 */
void TCPMgr::SlotSendData(ReqID_TCP ReqID_TCP, QString data)
{
	uint16_t ID = ReqID_TCP;

	// 将字符数组转换成UTF-8编码的字节数组
	QByteArray message = data.toUtf8();

	qDebug() << QString::fromLocal8Bit("发送消息ID:") << ID << QString::fromLocal8Bit("长度:") << message.size();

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