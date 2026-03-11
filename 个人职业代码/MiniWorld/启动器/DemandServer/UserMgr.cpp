#include "UserMgr.h"
#include <QVariantMap>
#include <QDebug>


UserMgr::UserMgr(QObject *parent)
	: QObject(parent)
{}

UserMgr::~UserMgr()
{}

UserInfo UserMgr::ParseUserInfo(const QList<QVariantMap>&data)
{
	UserInfo userInfo;
	userInfo.DeviceList.clear();
	bool bIsFirst = false;
	for (QVariantMap vmap : data)
	{
		if (!bIsFirst)
		{
			bIsFirst = true;
			userInfo.UserID = vmap["Id"].toInt();
			userInfo.UserName = vmap["Name"].toString();
			userInfo.Password = vmap["PassWord"].toString();
			userInfo.MaxDeviceCount = vmap["MaxDeviceCount"].toInt();
			qDebug() << "UserID:" << userInfo.UserID << "UserName:" << userInfo.UserName << "Password:" 
				<< userInfo.Password << "CurrDeviceCount:" << "MaxDeviceCount:" << userInfo.MaxDeviceCount;
		}
		if (vmap.contains("DeviceID"))
		{
			userInfo.DeviceList.insert(vmap["DeviceID"].toString(), vmap["DeviceNick"].toString());
			qDebug() << "DeviceID:" << vmap["DeviceId"] << "DeviceNick:" << vmap["DeviceNick"];
		}
	}

	userInfo.CurrDeviceCount = userInfo.DeviceList.size();
	qDebug() << "CurrDeviceCount:" << userInfo.CurrDeviceCount;
	return userInfo;
}