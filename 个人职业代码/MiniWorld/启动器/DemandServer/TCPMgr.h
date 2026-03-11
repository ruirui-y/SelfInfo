#ifndef TCPMGR_H
#define TCPMGR_H

#include <QObject>
#include <QTcpSocket>
#include "Struct.h"
#include "Enum.h"
#include "singletion.h"
#include <functional>
#include <QSharedPointer>
#include <QTcpServer>
#include "Interface.h"
#include "Global.h"

using CallBack = std::function<void(ReqID_TCP id, int len, QByteArray data)>;


class TCPMgr : public Interface
{
	Q_OBJECT

public:
	~TCPMgr();
	TCPMgr(qintptr socketDescriptor, QObject* parent = 0);

	QString GetUserName() const { return UserName; }														// 获取用户名
	QString GetUserId() const { return UserId; }															// 获取用户ID

public:
	bool bIsAlive = true;																					// 是否存活

public slots:
	void GetUserInfo(const QList<QVariantMap>& results);
	void DisLoginReq(const QList<QVariantMap>& results);													// 处理登录请求
	void DisUpdateDeviceNickReq(int ret, QString DeviceID, QString DeviceNick);								// 处理设备更新昵称请求
	void DisInsertDeviceReq(int ret, QString DeviceID, QString DeviceNick);									// 处理设备插入请求
	void DisDeleteDeviceReq(int ret, QString DeviceID);														// 处理设备删除请求

signals:
	void SigSendData(ReqID_TCP ReqID_TCP, QString data);													// 采用信号槽的方式发送信息，用于处理多线程的互斥
	void SigNotifyOffline();																				// 客户端下线
	void DisConnectedAndClearUser(QString name);															// 客户端断开连接并清除用户信息
	void SigHeartCheck(time_t now);
	void SigInitSelf();																						// 初始化自身
	void SigCloseConnection();

private:	
	void BindSlots();
	void InitHandlers();
	void HandleMsg(ReqID_TCP id, int len, QByteArray data);
	bool PraseJsonData(QJsonObject &jsonObj, QString PrintInfo, ReqID_TCP id, int len, QByteArray data);	// 解析Json数据
	void UpdateHeartBeat();																					// 更新心跳时间
	QString GenerateId(QString Account);																	// 生成唯一ID

private slots:
	void SlotOnDataReceived();																				// 接收到数据
	void SlotSendData(ReqID_TCP ReqID_TCP, QString data);
	void SlotDisconnected();
	/* 心跳检测 */
	void SlotHeartBeatCheck(time_t now);

	void InitSelf() override;
	void SlotCloseConnection();																				// 关闭连接

private:
	qintptr m_SocketDescriptor;																				// 套接字描述符
	QTcpSocket* m_TcpSocket;
	QByteArray m_RecvData;
	quint16 m_MessageID;
	quint16 m_MessageLen;

	QString UserName;
	QString Password;
	QString UserId;																							// 用户唯一ID(临时的)
	QMap<ReqID_TCP, CallBack> _handlers;
	std::atomic<time_t> _last_heart_beat;																	// 最后心跳时间

	UserInfo m_userInfo;																					// 用户信息
};

#endif // TCPMGR_H