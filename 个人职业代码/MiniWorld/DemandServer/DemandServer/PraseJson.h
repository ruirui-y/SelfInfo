#ifndef PRASEJSON_H
#define PRASEJSON_H

#include <QObject>
#include <QString>
#include <QJsonObject>
#include <QJsonArray>
#include <QMap>

#include "singletion.h"
#include "Struct.h"

class PraseJson : public QObject, public Singleton<PraseJson>
{
    Q_OBJECT
    friend class Singleton<PraseJson>;

public:
    explicit PraseJson(QObject* parent = nullptr);
    ~PraseJson();

public:
    void ConversionUserInfoToJson(UserInfo userinfo, QJsonObject& outObj);                      // 将用户数据转化成Json
};

#endif // PRASEJSON_H