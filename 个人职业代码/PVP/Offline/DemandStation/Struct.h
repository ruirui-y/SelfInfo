#ifndef STRUCT_H
#define STRUCT_H

#include <QPixmap>
#include <QString>
#include <QHostAddress>
#include <QByteArray>

/* 服务器信息 */
struct ServerInfo {
	QString Host;
	QString Port;
};

/* 聊天信息 */
struct MsgInfo {
	QString MsgType;					// 文件，图片，文本
	QString MsgContent;					// 文本内容
	QPixmap MsgPicture;					// 图片内容
	QString Msg_Image_Data;				// 图片二进制数据
};

/* UDP信息 */
struct UDPMessage
{
public:
	uint16_t ID;						// 消息ID
	uint16_t MsgLen;
	QString Msg;						// 发送时使用
	QByteArray Data;					// 数据
	QHostAddress Addr;
	int Port;
};

/* 发送消息 */
struct UDPSendMessage : public UDPMessage
{

};

/* 接收消息 */
struct UDPRecvMessage : public UDPMessage
{

};

/* 游戏信息 */
struct GameInfo
{
	QString id;
	QString title;
	QString coverPath;
	int minPlayers = 1;
	int maxPlayers = 4;
	bool installed = true;
	bool comingSoon = false;
};

/* 设备数据信息 */
struct DeviceInfo 
{
	QString id;													// 设备唯一ID（IP/序列号均可）
	QString name;												// 显示名称（可编辑）
	QString play_time;											// 玩家可游玩时间
	QString team_name;											// 队伍名称
	bool is_installed;											// 是否安装了游戏
	bool selected = true;										// 是否被选中
	bool online = false;										// 在线状态
	qint64 game_total_time = 0;									// 游戏累计时间
};

Q_DECLARE_METATYPE(DeviceInfo)									// 声明为元类型
Q_DECLARE_METATYPE(QVector<DeviceInfo>)							// 如果信号/槽里用到了 QVector<DeviceInfo>

/* 供传入展示的数据 */
struct DeviceView
{
	QString deviceId;											// 头显ID(序列号)
	QString name;												// 可编辑名称
	QString gameVersion;										// 例如 "2.11.2"；未安装时可空
	QColor  color{ 255,80,80 };									// 行内颜色方块
	bool    online = false;
	bool    installed = false;									// 只渲染 installed==true 的项
};

Q_DECLARE_METATYPE(DeviceView)									// 声明为元类型
Q_DECLARE_METATYPE(QVector<DeviceView>)							// 如果信号/槽里用到了 QVector<DeviceInfo>

/* 游戏数据 */
struct GameData
{
	QString GameName;											// 游戏名字
	int MinPlayers;												// 最少玩家人数
	int MaxPlayers;												// 支持最大玩家人数
};

/* 用户信息 */
struct UserInfo
{
	int UserID;													// 用户ID
	QString UserName;											// 用户名
	QString Password;											// 密码
	QMap<QString, QString> DeviceList;							// 设备列表
	int CurrDeviceCount;										// 当前设备数量
	int MaxDeviceCount;											// 最大设备数量

public:
	void ResetData()
	{
		UserID = 0;
		UserName.clear();
		Password.clear();
		DeviceList.clear();
		CurrDeviceCount = 0;
		MaxDeviceCount = 0;
	}
};


/* 游戏海报 */
struct GamePoster
{
	QString cover;												// 大图
	QString thumb;												// 缩略图
};

#endif // STRUCT_H
