#ifndef DEVICE_LIST_H
#define DEVICE_LIST_H

#include <QObject>
#include <QVector>
#include <QList>
#include "Struct.h"
#include "singletion.h"

class DeviceList  : public QObject, public Singleton<DeviceList>
{
	Q_OBJECT
	friend class Singleton<DeviceList>;

public:
	~DeviceList();

public:
	// 设备的添加、删除
	void addDevice(DeviceInfo device);
	void addDeviceID(QString deviceID, QString deviceNick);
	void addDeviceIDList(QMap<QString, QString> deviceIDList);
	void removeDevice(DeviceInfo device);
	void removeDeviceByID(QString deviceID);

	// 更新设备信息
	void updateDeviceNick(QString id, QString nick);
	void updateDeviceOnlineStatus(QString id, bool online);
	void updateDeviceSelected(QString id, bool selected);

	QVector<DeviceInfo> getDeviceList();
	QList<QString> getDeviceIDList();
	DeviceInfo getDeviceByID(QString deviceID);

	void ClearDeviceList();

private:
	DeviceList(QObject* parent = 0);

private:
	QVector<DeviceInfo> m_deviceList;
	QList<QString> m_deviceIDList;
};

#endif // DEVICE_LIST_H