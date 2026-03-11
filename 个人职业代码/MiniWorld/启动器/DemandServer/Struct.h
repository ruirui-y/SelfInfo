#ifndef STRUCT_H
#define STRUCT_H

#include <QPixmap>
#include <QString>
#include <QVector>
#include <QMap>

/* 服务器信息 */
struct ServerInfo 
{
	QString Host;
	QString Port;
	QString Token;
	int Uid;
};

/* 聊天信息 */
struct MsgInfo 
{
	QString MsgType;					// 文件，图片，文本
	QString MsgContent;					// 文本内容
	QPixmap MsgPicture;					// 图片内容
	QString Msg_Image_Data;				// 图片二进制数据
};

/* 游戏数据 */
struct GameData
{
	QString GameName;					// 游戏名字
	int MinPlayers;						// 最少玩家人数
	int MaxPlayers;						// 支持最大玩家人数
};

/* 用户数据 */
struct UserData
{
	QString Password;					// 密码
	QVector<GameData> GameList;			// 游戏数据
	QVector<QString> VR_Devices;		// VR设备列表(存储设备ID)
	int MAX_VR_Devices;					// VR设备最大数量
};

/* 用户信息 */
struct UserInfo
{
	int UserID;							// 用户ID
	QString UserName;					// 用户名
	QString Password;					// 密码
	QMap<QString, QString> DeviceList;	// 设备列表
	int CurrDeviceCount;				// 当前设备数量
	int MaxDeviceCount;					// 最大设备数量
};

#endif // STRUCT_H
