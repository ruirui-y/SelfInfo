#include "UserMgr.h"

UserMgr::UserMgr(QObject *parent)
	: QObject(parent)
{}

UserMgr::~UserMgr()
{}

void UserMgr::setUserInfo(const UserInfo & info)
{
	m_userinfo = info;
	//m_userinfo.UserName = m_userName;
	//m_userinfo.Password = m_userPassword;
}

UserInfo UserMgr::getUserInfo()
{
	return m_userinfo;
}

bool UserMgr::AddUserDevice(const QString& deviceId, const QString& nick)
{
	if (!m_userinfo.DeviceList.contains(deviceId))
	{
		m_userinfo.DeviceList.insert(deviceId, nick);
		m_userinfo.CurrDeviceCount = m_userinfo.DeviceList.size();
		qDebug() << "User device added: " << deviceId << " with nick: " << nick;
		return true;
	}
	return false;
}

void UserMgr::RemoveUserDevice(const QString& deviceId)
{
	m_userinfo.DeviceList.remove(deviceId);
	qDebug() << "User device removed: " << deviceId;
}

void UserMgr::UpdateUserDevice(const QString& deviceId, const QString& nick)
{
	if (m_userinfo.DeviceList.contains(deviceId))
	{
		m_userinfo.DeviceList[deviceId] = nick;
		qDebug() << "User device updated: " << deviceId << " with nick: " << nick;
	}
}

QList<QString> UserMgr::GetUserDevices()
{
	if (m_userinfo.DeviceList.size() > 0)
	{
		return m_userinfo.DeviceList.keys();
	}
	return QList<QString>();
}

void UserMgr::SetUserName(QString name)
{
	m_userName = name;
}

void UserMgr::SetUserPassword(QString password)
{
	m_userPassword = password;
}

QString UserMgr::GetUserName()
{
	return m_userName;
}

QString UserMgr::GetUserPassword()
{
	return m_userPassword;
}

void UserMgr::ClearUser()
{
	m_userinfo.ResetData();
	m_userName.clear();
	m_userPassword.clear();
}