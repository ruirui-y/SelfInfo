#ifndef USERMGR_H
#define USERMGR_H

#include <QObject>
#include "singletion.h"
#include "Struct.h"

class UserMgr  : public QObject, public Singleton<UserMgr>
{
	Q_OBJECT
	friend class Singleton<UserMgr>;

public:
	~UserMgr();

public:
	void setUserInfo(const UserInfo& info);
	UserInfo getUserInfo();

	// 设备 增删改
	bool AddUserDevice(const QString& deviceId, const QString& nick);
	void RemoveUserDevice(const QString& deviceId);
	void UpdateUserDevice(const QString& deviceId, const QString& nick);
	QList<QString> GetUserDevices();

	void SetUserName(QString name);
	void SetUserPassword(QString password);

	QString GetUserName();
	QString GetUserPassword();

	void ClearUser();

private:
	UserMgr(QObject* parent = 0);

private:
	UserInfo m_userinfo;
	QString m_userName;
	QString m_userPassword;
};

#endif // USERMGR_H