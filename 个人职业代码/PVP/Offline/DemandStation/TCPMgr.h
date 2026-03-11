#ifndef TCPMGR_H
#define TCPMGR_H

#include <QObject>
#include <QTcpSocket>
#include "Struct.h"
#include "Enum.h"
#include "singletion.h"
#include <functional>
#include <QSharedPointer>

using CallBack = std::function<void(ReqID_TCP id, int len, QByteArray data)>;

class TCPMgr : public QObject, public Singleton<TCPMgr>
{
	Q_OBJECT

public:
	friend class Singleton<TCPMgr>;

public:
	~TCPMgr();
	void StartHeartBeat();
	void StopHeartBeat();
	void SetInitiateDisCon(bool bDisCon) { bIsInitiateDisCon = bDisCon; }
	void AccountLoginOut();

public slots:
	void SlotTcpConnect();

signals:
	void SigConnectSuccess(bool bSuccess);																	// 连接成功，用于发送登录请求
	void SigSendData(ReqID_TCP ReqID_TCP, QString data);													// 采用信号槽的方式发送信息，用于处理多线程的互斥
	void SigLoginFailed(int);																				// 登陆失败
	void SigSwitchChatWnd();																				// 切换到聊天界面
	void SigConnectClose();																					// 连接断开
	void SigLoginSuccess();																					// 登陆成功

private:
	TCPMgr(QObject* parent = 0);
	void BindSlots();
	void InitHandlers();
	void InitTcpSocket();																					// 初始化TCP套接字
	void InitHearbeatTimer();																				// 初始化心跳定时器
	void HandleMsg(ReqID_TCP id, int len, QByteArray data);

	bool PraseJsonData(QJsonObject &jsonObj, QString PrintInfo, ReqID_TCP id, int len, QByteArray data);	// 解析Json数据

private slots:
	void SlotSendData(ReqID_TCP ReqID_TCP, QString data);

private:
	QTcpSocket* m_TcpSocket = nullptr;
	bool bIsInitiateDisCon = false;																			// 是否主动断开连接
	QString m_Host;
	int m_Port;
	QByteArray m_RecvData;
	quint16 m_MessageID;
	quint16 m_MessageLen;

	QTimer* m_hearbeatTimer = nullptr;																		// 心跳定时器

	QMap<ReqID_TCP, CallBack> _handlers;
};

#endif // TCPMGR_H