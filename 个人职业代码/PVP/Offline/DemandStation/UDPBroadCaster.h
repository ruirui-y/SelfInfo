#ifndef UDPBROADCASHER_H
#define UDPBROADCASHER_H

#include <QObject>
#include <QTimer>
#include <QUdpSocket>
#include <functional>
#include <memory>
#include <QMap>
#include "Struct.h"
#include "Enum.h"



class UDPClient;

using Func = std::function<void(const UDPRecvMessage&)>;

class UDPBroadCaster  : public QObject
{
	Q_OBJECT

public:
	UDPBroadCaster(QObject *parent = 0);
	~UDPBroadCaster();

public:
	void removeClient(QString ip);

signals:
	void SigSendMessage(UDPSendMessage Msg);

public slots:
	void Start();
	void Stop();

private slots:
	void OnTimeout();
	void OnHeartTimeout();
	void OnReadyRead();
	void SlotSendMessage(UDPSendMessage Msg);
	void SlotClientStartGame(DeviceInfo deviceInfo, QString GameName);
	void SlotClientStopGame(DeviceInfo deviceInfo, QString GameName);
	void SlotClientTextChange(QString id, QString newName);															// 修改玩家的昵称
	void SlotClientPlayTime(QString id, QString playTime);															// 修改玩家游玩时间
	void SlotTeamChange(QString id, QString teamName);																// 修改队伍名称
	void SlotStopHearBeat(QString deviceID);

private:
	void InitHandler();
	void DisMessageHandler(const UDPRecvMessage& msg);
	void StartGame(DeviceInfo deviceInfo, QString GameName);

	bool PraseJsonData(QJsonObject& jsonObj, QString PrintInfo, ReqID_VR id, int len, QByteArray data);				// 解析Json数据

private:
	QUdpSocket* sock = nullptr;
	QTimer* timer = nullptr;
	QTimer* HeartTimer = nullptr;
	QMap<quint16, Func> Callbacks;
	QMap<QString, std::shared_ptr<UDPClient>> Clients;
	QHash<QString, std::shared_ptr<QTimer>> m_heartTimers;

	bool bIsHeartBeat = false;
};

#endif // UDPBROADCASHER_H