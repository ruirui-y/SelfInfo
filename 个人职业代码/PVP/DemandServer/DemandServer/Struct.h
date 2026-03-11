#ifndef STRUCT_H
#define STRUCT_H
#include <QString>
#include <QVector>
#include <QMap>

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
