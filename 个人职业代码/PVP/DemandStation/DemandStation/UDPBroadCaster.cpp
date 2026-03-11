#include "UDPBroadCaster.h"
#include <QDebug>
#include <QDataStream>
#include <QNetworkDatagram>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include "UDPClient.h"
#include "Enum.h"
#include "SignalSend.h"
#include "Macro.h"
#include "DeviceList.h"
#include "UserMgr.h"
#include "TCPMgr.h"


UDPBroadCaster::UDPBroadCaster(QObject *parent)
	: QObject(parent), bIsHeartBeat(false)
{
	connect(SignalSend::Instance().get(), &SignalSend::SigSendMessage, this, &UDPBroadCaster::SlotSendMessage);
	connect(SignalSend::Instance().get(), &SignalSend::SigNotifyClientStartGame, this, &UDPBroadCaster::SlotClientStartGame);
	connect(SignalSend::Instance().get(), &SignalSend::SigNotifyClientStopGame, this, &UDPBroadCaster::SlotClientStopGame);
	connect(SignalSend::Instance().get(), &SignalSend::SigNotifyDeviceRename, this, &UDPBroadCaster::SlotClientTextChange);
	connect(SignalSend::Instance().get(), &SignalSend::SigNotifyDevicePlayTime, this, &UDPBroadCaster::SlotClientPlayTime);
	connect(SignalSend::Instance().get(), &SignalSend::SigStopHearBeat, this, &UDPBroadCaster::SlotStopHearBeat);
	connect(SignalSend::Instance().get(), &SignalSend::SigTeamChange, this, &UDPBroadCaster::SlotTeamChange);
}

UDPBroadCaster::~UDPBroadCaster()
{
	Stop();
}

void UDPBroadCaster::removeClient(QString id)
{
	auto it = Clients.find(id);
	if (it != Clients.end())
	{
		qDebug() << QString::fromLocal8Bit("移除客户端 ") << id;
		Clients.remove(id);
	}
}

void UDPBroadCaster::Start()
{
	sock = new QUdpSocket(this);
	// 绑定端口（允许复用，支持收发）
	sock->bind(QHostAddress::AnyIPv4, UDP_BROADCASTER_PORT,
		QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint);
	connect(sock, &QUdpSocket::readyRead, this, &UDPBroadCaster::OnReadyRead);

	// 广播定时器
	timer = new QTimer(this);
	connect(timer, &QTimer::timeout, this, &UDPBroadCaster::OnTimeout);

	// 心跳包定时器
	HeartTimer = new QTimer(this);
	connect(HeartTimer, &QTimer::timeout, this, &UDPBroadCaster::OnHeartTimeout);

	// 初始化发送消息
	connect(this, &UDPBroadCaster::SigSendMessage, this, &UDPBroadCaster::SlotSendMessage);

	InitHandler();

	timer->start(1000);
}

void UDPBroadCaster::Stop()
{
	if (sock) 
		sock->close();
}

void UDPBroadCaster::OnTimeout()
{
	UDPSendMessage Msg;
	Msg.Addr = QHostAddress::Broadcast;
	Msg.Port = UDP_BROADCASTER_PORT;
	Msg.ID = ReqID_VR::ID_VR_BROCAST_MSG_REQUEST;
	Msg.Msg = "hello";
	Msg.MsgLen = Msg.Msg.length();

	emit SigSendMessage(Msg);
}

void UDPBroadCaster::OnHeartTimeout()
{
	for (auto client : Clients)
	{
		if (client)
		{
			UDPSendMessage Msg;
			Msg.Addr = client->Addr;
			Msg.Port = client->Port;
			Msg.ID = ReqID_VR::ID_HEART_BEAT_REQUEST;
			Msg.Msg = "hello";
			Msg.MsgLen = Msg.Msg.length();

			emit SigSendMessage(Msg);
			qDebug() << u8"发送心跳包";
		}
	}
}

void UDPBroadCaster::OnReadyRead()
{
	while (sock->hasPendingDatagrams()) 
	{
		QNetworkDatagram datagram = sock->receiveDatagram();

		QByteArray msgData = datagram.data();
		if (msgData.size() < 2) 
		{
			qWarning() << "Invalid datagram size:" << msgData.size();
			continue;
		}

		// 解析前2字节为ID (小端序)
		QDataStream stream(msgData);
		stream.setByteOrder(QDataStream::LittleEndian);

		// 消息头
		quint16 msgId, msgLen;
		stream >> msgId >> msgLen;

		if (msgId == ReqID_VR::ID_VR_BROCAST_MSG_REQUEST || msgData.size() < 4 + msgLen)
		{
			continue;
		}

		// 解析消息
		msgData = msgData.mid(4, msgLen);													// 消息体

		// 处理消息
		UDPRecvMessage recvMsg;
		recvMsg.ID = msgId;
		recvMsg.MsgLen = msgLen;
		recvMsg.Data = msgData;
		recvMsg.Addr = datagram.senderAddress();
		recvMsg.Port = datagram.senderPort();

		DisMessageHandler(recvMsg);
	}
}

void UDPBroadCaster::SlotSendMessage(UDPSendMessage Msg)
{
	QByteArray data;
	QDataStream stream(&data, QIODevice::WriteOnly);
	stream.setByteOrder(QDataStream::LittleEndian);

	// 写入 ID
	stream << Msg.ID;

	// 写入消息长度
	stream << Msg.MsgLen;

	// 写入消息体（UTF8）
	QByteArray utf8 = Msg.Msg.toUtf8();
	data.append(utf8);

	// 发送
	sock->writeDatagram(data, Msg.Addr, Msg.Port);
}

void UDPBroadCaster::SlotClientStartGame(DeviceInfo deviceInfo, QString GameName)
{
	StartGame(deviceInfo, GameName);
}

void UDPBroadCaster::SlotClientStopGame(DeviceInfo deviceInfo, QString GameName)
{
	//qDebug() << QString::fromLocal8Bit("停止游戏请求：") << deviceInfo.id << GameName;
	auto it = Clients.find(deviceInfo.id);
	if (it != Clients.end())
	{
		auto client = it.value();
		UDPSendMessage Msg;
		Msg.Addr = client->Addr;
		Msg.Port = client->Port;
		Msg.ID = ReqID_VR::ID_VR_STOP_GAME_REQUEST;

		Msg.Msg = INFINITE_WAR_GAME_NAME;
		Msg.MsgLen = Msg.Msg.length();

		emit SigSendMessage(Msg);
		//qDebug() << QString::fromLocal8Bit("停止游戏请求发送成功");
		return;
	}
	return;
}

void UDPBroadCaster::SlotClientTextChange(QString id, QString newName)
{
	auto it = Clients.find(id);
	if (it == Clients.end())
	{
		qDebug() << QString::fromLocal8Bit("设备不存在 ") << id;
		return;
	}

	auto client = it.value();											
	// 业务通知
	UDPSendMessage Msg;
	Msg.Addr = client->Addr;
	Msg.Port = client->Port;
	Msg.ID = ReqID_VR::ID_VR_MODIFY_USER_NICK_REQUEST;
	Msg.Msg = newName;
	Msg.MsgLen = Msg.Msg.length();

	qDebug() << u8"修改昵称：id = " << id << " nick = " << newName;
	emit SigSendMessage(Msg);
}

void UDPBroadCaster::SlotClientPlayTime(QString id, QString playTime)
{
	auto it = Clients.find(id);
	if (it == Clients.end())
	{
		qDebug() << QString::fromLocal8Bit("设备不存在 ") << id;
		return;
	}

	int time = playTime.toInt();
	time *= 60;

	auto client = it.value();											
	// 业务通知
	UDPSendMessage Msg;
	Msg.Addr = client->Addr;
	Msg.Port = client->Port;
	Msg.ID = ReqID_VR::ID_VR_MODIFY_USER_PLAY_TIME_REQUEST;
	Msg.Msg = QString::number(time);
	Msg.MsgLen = Msg.Msg.length();

	emit SigSendMessage(Msg);
}

void UDPBroadCaster::SlotTeamChange(QString id, QString teamName)
{
	auto it = Clients.find(id);
	if (it == Clients.end())
	{
		qDebug() << QString::fromLocal8Bit("设备不存在 ") << id;
		return;
	}

	// 业务通知
	UDPSendMessage Msg;
	Msg.Addr = it.value()->Addr;
	Msg.Port = it.value()->Port;
	Msg.ID = ReqID_VR::ID_VR_MODIFY_USER_TEAM_REQUEST;
	Msg.Msg = teamName;
	Msg.MsgLen = Msg.Msg.length();

	emit SigSendMessage(Msg);
}

void UDPBroadCaster::SlotStopHearBeat(QString deviceID)
{
	auto heartTime = m_heartTimers[deviceID];
	if (heartTime)
	{
		heartTime->stop();
	}
}

void UDPBroadCaster::InitHandler()
{
	/* 广播消息回包 */
	Callbacks.insert(ReqID_VR::ID_VR_BROCAST_MSG_RESPONSE, [this](const UDPRecvMessage& msg)
		{
			// 1.解析消息
			QJsonObject jsonObj;
			bool ret = PraseJsonData(jsonObj, QString::fromLocal8Bit("广播消息回包"),
				ReqID_VR::ID_VR_BROCAST_MSG_RESPONSE, msg.MsgLen, msg.Data);
			if (!ret)
			{
				return;
			}

			QString DeviceID = jsonObj["device_id"].toString();
			QString DeviceName = jsonObj["nick"].toString();
			QString DeviceTeam = jsonObj["team"].toString();
			QString PlayTime = jsonObj["play_time"].toString();
			bool is_installed = jsonObj["is_installed"].toString() == YES;

			// 2.插入用户
			bool bIsContain = UserMgr::Instance()->GetUserDevices().contains(DeviceID);
			if (!bIsContain)
			{
				qDebug() << u8"该设备未添加到设备列表中，不允许使用";
				return;
			}
			auto it = Clients.find(DeviceID);
			if (it != Clients.end())
			{
				return;
			}

			// 3.在10s后停止广播, 并开启心跳检测
			if (!bIsHeartBeat)
			{
				bIsHeartBeat = true;

				QTimer::singleShot(10000, [this, DeviceID]()
					{
						// qDebug() << QString::fromLocal8Bit("开始发送心跳包");
						HeartTimer->start(HEART_BEAT_INTERVAL);
					});
			}

			// 4.插入用户
			std::shared_ptr<UDPClient> client = std::make_shared<UDPClient>(new UDPClient);
			client->Addr = msg.Addr;
			client->Port = msg.Port;
			client->DeviceStr = DeviceID;
			qDebug() << u8"插入用户 " << "DeviceID = " << DeviceID;
			Clients.insert(client->DeviceStr, client);
			
			// windows设备不需要心跳
			if (DeviceID == WINDOWS_DEVICE_ID)
			{
				return;
			}

			// 5.插入管理用户心跳的定时器
			std::shared_ptr<QTimer> heart = std::make_shared<QTimer>(new QTimer);
			m_heartTimers.insert(DeviceID, heart);
			connect(heart.get(), &QTimer::timeout, this, [this, DeviceID]()
				{
					m_heartTimers[DeviceID]->stop();
					qDebug() << QString::fromLocal8Bit("用户超时: ") << DeviceID;

					// 更新设备状态
					DeviceList::Instance()->updateDeviceOnlineStatus(DeviceID, false);

					// 移除客户端和定时器
					removeClient(DeviceID);
					m_heartTimers.remove(DeviceID);
				});
			
			// 6.刷新设备状态
			DeviceList::Instance()->updateDeviceOnlineStatus(DeviceID, true);
			DeviceList::Instance()->updateDeviceNick(DeviceID, DeviceName);
			DeviceList::Instance()->updateDeviceTeam(DeviceID, DeviceTeam);
			DeviceList::Instance()->updateDevicePlayTime(DeviceID, PlayTime.toInt());

			qDebug() << QString::fromLocal8Bit("收到广播回包：%1").arg(DeviceName);
		});

	/* 心跳回包 */
	Callbacks.insert(ReqID_VR::ID_HEART_BEAT_RESPONSE, [this](const UDPRecvMessage& msg)
		{	
			// 1.解析消息
			QJsonObject jsonObj;
			bool ret = PraseJsonData(jsonObj, QString::fromLocal8Bit("心跳回包"),
				ReqID_VR::ID_HEART_BEAT_RESPONSE, msg.MsgLen, msg.Data);
			if (!ret)
			{
				return;
			}

			QString DeviceID = jsonObj["device_id"].toString();
			QString DeviceName = jsonObj["nick"].toString();
			int BatteryLevel = jsonObj["battery"].toInt();
			//qDebug() << u8"设备电量 = " << BatteryLevel;

			// 2.更新心跳定时器
			auto heartTime = m_heartTimers[DeviceID];
			if (heartTime)
			{
				heartTime->start(HEARTBEAT_TIMEOUT);
			}

			// 3.刷新设备状态
			DeviceList::Instance()->updateDeviceOnlineStatus(DeviceID, true);
			DeviceList::Instance()->updateDeviceNick(DeviceID, DeviceName);

			qDebug() << QString::fromLocal8Bit("收到心跳回包：%1").arg(DeviceName);
		});

	/* 启动游戏回包*/
	Callbacks.insert(ReqID_VR::ID_VR_START_GAME_RESPONSE, [this](const UDPRecvMessage& msg)
		{
			// 1.解析消息
			QJsonObject jsonObj;
			bool ret = PraseJsonData(jsonObj, QString::fromLocal8Bit("启动游戏回包"),
				ReqID_VR::ID_VR_START_GAME_RESPONSE, msg.MsgLen, msg.Data);
			if (!ret)
			{
				return;
			}

			QString DeviceID = jsonObj["device_id"].toString();
			bool startResult = jsonObj["start_result"].toBool();

			if (startResult)
			{
				qDebug() << QString::fromLocal8Bit("启动游戏成功");
				emit SignalSend::Instance()->SigGameStartResult(true, DeviceID);
			}
			else
			{
				qDebug() << QString::fromLocal8Bit("启动游戏失败");
				emit SignalSend::Instance()->SigGameStartResult(false, DeviceID);
			}
		});

	/* 停止游戏回包 */
	Callbacks.insert(ReqID_VR::ID_VR_STOP_GAME_RESPONSE, [this](const UDPRecvMessage& msg)
		{
			// 1.解析消息
			QJsonObject jsonObj;
			bool ret = PraseJsonData(jsonObj, QString::fromLocal8Bit("停止游戏回包"),
				ReqID_VR::ID_VR_STOP_GAME_RESPONSE, msg.MsgLen, msg.Data);
			if (!ret)
			{
				return;
			}

			QString DeviceID = jsonObj["device_id"].toString();
			bool stopResult = jsonObj["stop_result"].toBool();

			if (stopResult)
			{
				qDebug() << QString::fromLocal8Bit("停止游戏成功");
				//emit SignalSend::Instance()->SigGameStopResult(true, DeviceID);
			}
			else
			{
				qDebug() << QString::fromLocal8Bit("停止游戏失败");
				//emit SignalSend::Instance()->SigGameStopResult(false, DeviceID);
			}
		});

	/* 修改昵称回包 */
	Callbacks.insert(ReqID_VR::ID_VR_MODIFY_USER_NICK_RESPONSE, [this](const UDPRecvMessage& msg)
		{
			// 1.解析消息
			QJsonObject jsonObj;
			bool ret = PraseJsonData(jsonObj, QString::fromLocal8Bit("修改昵称回包"),
				ReqID_VR::ID_VR_MODIFY_USER_NICK_RESPONSE, msg.MsgLen, msg.Data);
			if (!ret)
			{
				return;
			}

			QString DeviceID = jsonObj["device_id"].toString();
			QString DeviceName = jsonObj["nick"].toString();

			qDebug() << QString::fromLocal8Bit("收到修改昵称回包：%1").arg(DeviceName);
			
			// 修改设备昵称
			QJsonObject sendObj;
			sendObj["device_id"] = DeviceID;
			sendObj["device_nick"] = DeviceName;

			QJsonDocument sendDoc(sendObj);
			QByteArray sendData = sendDoc.toJson(QJsonDocument::Compact);

			emit TCPMgr::Instance()->SigSendData(ReqID_TCP::ID_UPDATE_DEVICE_NICK_REQUEST, sendData);

			// 更新设备昵称
			UserMgr::Instance()->UpdateUserDevice(DeviceID, DeviceName);
			DeviceList::Instance()->updateDeviceNick(DeviceID, DeviceName);
		});

	/* 修改玩家时间回包 */
	Callbacks.insert(ReqID_VR::ID_VR_MODIFY_USER_PLAY_TIME_RESPONSE, [this](const UDPRecvMessage& msg)
		{
			// 1.解析消息
			QJsonObject jsonObj;
			bool ret = PraseJsonData(jsonObj, QString::fromLocal8Bit("修改玩家时间回包"),
				ReqID_VR::ID_VR_MODIFY_USER_PLAY_TIME_RESPONSE, msg.MsgLen, msg.Data);
			if (!ret)
			{
				return;
			}

			QString DeviceID = jsonObj["device_id"].toString();
			QString PlayTime = jsonObj["play_time"].toString();

			qDebug() << QString::fromLocal8Bit("收到修改玩家时间回包：%1").arg(PlayTime);

			// 更新设备时间
			DeviceList::Instance()->updateDevicePlayTime(DeviceID, PlayTime.toInt());
		});

	/* 修改玩家队伍回包 */
	Callbacks.insert(ReqID_VR::ID_VR_MODIFY_USER_TEAM_RESPONSE, [this](const UDPRecvMessage& msg)
		{
			// 1.解析消息
			QJsonObject jsonObj;
			bool ret = PraseJsonData(jsonObj, QString::fromLocal8Bit("修改玩家队伍回包"),
				ReqID_VR::ID_VR_MODIFY_USER_TEAM_RESPONSE, msg.MsgLen, msg.Data);
			if (!ret)
			{
				return;
			}

			QString DeviceID = jsonObj["device_id"].toString();
			QString TeamName = jsonObj["team"].toString();

			qDebug() << QString::fromLocal8Bit("收到修改玩家队伍回包：%1").arg(TeamName);

			// 更新设备队伍
			DeviceList::Instance()->updateDeviceTeam(DeviceID, TeamName);
		});
}

void UDPBroadCaster::DisMessageHandler(const UDPRecvMessage& msg)
{
	if (Callbacks.contains(msg.ID))
	{
		Callbacks[msg.ID](msg);
	}
}

void UDPBroadCaster::StartGame(DeviceInfo deviceInfo, QString GameName)
{
	auto it = Clients.find(deviceInfo.id);
	if (it != Clients.end())
	{
		auto client = it.value();
		UDPSendMessage Msg;
		Msg.Addr = client->Addr;
		Msg.Port = client->Port;
		Msg.ID = ReqID_VR::ID_VR_START_GAME_REQUEST;

		Msg.Msg = GameName;
		Msg.MsgLen = Msg.Msg.length();

		emit SigSendMessage(Msg);
	}
}

bool UDPBroadCaster::PraseJsonData(QJsonObject& jsonObj, QString PrintInfo, ReqID_VR id, int len, QByteArray data)
{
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