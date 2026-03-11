#ifndef DEVICEOPERATION_H
#define DEVICEOPERATION_H

#include <QObject>
#include "singletion.h"

class DeviceOperation  : public QObject, public Singleton<DeviceOperation>
{
	Q_OBJECT
		friend class Singleton<DeviceOperation>;

public:
	~DeviceOperation();

public:

private:
	DeviceOperation(QObject* parent = 0);
};

#endif // DEVICEOPERATION_H