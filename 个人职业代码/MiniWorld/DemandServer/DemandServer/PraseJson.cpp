#include "PraseJson.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include <QDir>


PraseJson::PraseJson(QObject* parent)
    : QObject(parent)
{
}

PraseJson::~PraseJson()
{
}

void PraseJson::ConversionUserInfoToJson(UserInfo userinfo, QJsonObject& outObj)
{
    // 基本用户信息
    outObj["UserID"] = userinfo.UserID;
    outObj["UserName"] = userinfo.UserName;
    outObj["Password"] = userinfo.Password;
    
    outObj["MaxDeviceCount"] = userinfo.MaxDeviceCount;

    // 设备列表转换为JSON数组
    QJsonArray deviceArray;
    for (auto it = userinfo.DeviceList.begin(); it != userinfo.DeviceList.end(); ++it) 
    {
        QJsonObject deviceObj;
        deviceObj["DeviceID"] = it.key();                                                                   // 设备ID作为键
        deviceObj["DeviceNick"] = it.value();                                                               // 设备昵称作为值
        deviceArray.append(deviceObj);
    }
    outObj["DeviceList"] = deviceArray;

    // 当前设备数量
    outObj["CurrDeviceCount"] = userinfo.DeviceList.size();
}