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
	UserInfo ParseUserInfo(const QList<QVariantMap>& data);

private:
	UserMgr(QObject* parent = 0);

private:
};

#endif // USERMGR_H