#include "DeviceList.h"
#include "SignalSend.h"
#include "Macro.h"


DeviceList::DeviceList(QObject *parent)
	: QObject(parent)
{}

DeviceList::~DeviceList()
{}

void DeviceList::addDevice(DeviceInfo device)
{
	if (!m_deviceIDList.contains(device.id))
	{
		return;
	}

	for (int i = 0; i < m_deviceList.size(); i++)
	{
		if (m_deviceList[i].id == device.id)
		{
			m_deviceList[i] = device;
			return;
		}
	}

	m_deviceList.append(device);
	qDebug() << "add device:" << device.id << device.name;
}

void DeviceList::addDeviceID(QString deviceID, QString deviceNick)
{
	m_deviceIDList.append(deviceID);
	DeviceInfo device;
	device.id = deviceID;
	device.name = deviceNick;
	device.online = false;
	device.team_name = "Red";																	// 默认为红队
	device.play_time = "5";																		// 默认为5分钟
	m_deviceList.append(device);
}

void DeviceList::addDeviceIDList(QMap<QString, QString> deviceIDList)
{
	m_deviceIDList.append(deviceIDList.keys());

	for (auto it = deviceIDList.begin(); it != deviceIDList.end(); it++)
	{
		DeviceInfo device;
		device.id = it.key();
		device.name = it.value();
		device.online = false;
		device.team_name = "Red";																	// 默认为红队
		device.play_time = "5";																		// 默认为5分钟
		m_deviceList.append(device);
	}
}

void DeviceList::removeDevice(DeviceInfo device)
{
	for (int i = 0; i < m_deviceList.size(); i++)
	{
		if (m_deviceList[i].id == device.id)
		{
			m_deviceList.remove(i);
			break;
		}
	}
	m_deviceIDList.removeAll(device.id);
}

void DeviceList::removeDeviceByID(QString deviceID)
{
	for (int i = 0; i < m_deviceList.size(); i++)
	{
		if (m_deviceList[i].id == deviceID)
		{
			m_deviceList.remove(i);
			break;
		}
	}
	m_deviceIDList.removeAll(deviceID);
}

void DeviceList::updateDeviceNick(QString id, QString nick)
{
	for (int i = 0; i < m_deviceList.size(); i++)
	{
		if (m_deviceList[i].id == id)
		{
			m_deviceList[i].name = nick;
			
			// 发送设备信息更新信号
			emit SignalSend::Instance()->SigUpdataDeviceInfo(m_deviceList[i]);
			break;
		}
	}
}

void DeviceList::updateDeviceOnlineStatus(QString id, bool online)
{
	for (int i = 0; i < m_deviceList.size(); i++)
	{
		if (m_deviceList[i].id == id)
		{
			m_deviceList[i].online = online;
			emit SignalSend::Instance()->SigUpdataDeviceInfo(m_deviceList[i]);
			break;
		}
	}
}

void DeviceList::updateDeviceTeam(QString id, QString team)
{
	for (int i = 0; i < m_deviceList.size(); i++)
	{
		if (m_deviceList[i].id == id)
		{
			m_deviceList[i].team_name = team;
			emit SignalSend::Instance()->SigUpdataDeviceInfo(m_deviceList[i]);
			break;
		}
	}
}

void DeviceList::updateDevicePlayTime(QString id, int playTime)
{
	for (int i = 0; i < m_deviceList.size(); i++)
	{
		if (m_deviceList[i].id == id)
		{
			int time = playTime / 60;
			QString timeStr = QString::number(time);
			m_deviceList[i].play_time = timeStr;
			emit SignalSend::Instance()->SigUpdataDeviceInfo(m_deviceList[i]);
			break;
		}
	}
}

void DeviceList::updateDeviceSelected(QString id, bool selected)
{
	for (int i = 0; i < m_deviceList.size(); i++)
	{
		if (m_deviceList[i].id == id)
		{
			m_deviceList[i].selected = selected;
			break;
		}
	}
}

QVector<DeviceInfo> DeviceList::getDeviceList()
{
	return m_deviceList;
}

QList<QString> DeviceList::getDeviceIDList()
{
	return m_deviceIDList;
}

DeviceInfo DeviceList::getDeviceByID(QString deviceID)
{
	for (int i = 0; i < m_deviceList.size(); i++)
	{
		if (m_deviceList[i].id == deviceID)
		{
			return m_deviceList[i];
		}
	}
	return DeviceInfo();
}

void DeviceList::ClearDeviceList()
{
	m_deviceList.clear();
	m_deviceIDList.clear();
}