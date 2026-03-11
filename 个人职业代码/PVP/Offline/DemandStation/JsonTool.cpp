#include "JsonTool.h"
#include <QFile>
#include <QSaveFile>
#include <QDir>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QString>
#include <QStringList>
#include "Global.h"


JsonTool::JsonTool(QObject *parent)
	: QObject(parent)
{}


JsonTool::~JsonTool()
{
}

bool JsonTool::readJsonFile(const QString & path, QJsonDocument & outDoc, QString * err)
{
    QFile f(path);
    if (!f.exists()) 
    {
        // 文件不存在：返回空对象，视需求也可以返回 false
        outDoc = QJsonDocument(QJsonObject{});
        return true;
    }

    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) 
    {
        if (err) *err = QStringLiteral("Open failed: %1").arg(f.errorString());
        return false;
    }

    QByteArray data = f.readAll();
    f.close();

    QJsonParseError pe;
    outDoc = QJsonDocument::fromJson(data, &pe);
    if (pe.error != QJsonParseError::NoError) 
    {
        if (err) 
            *err = QStringLiteral("Parse error at %1: %2").arg(pe.offset).arg(pe.errorString());
        return false;
    }
    return true;
}

bool JsonTool::writeJsonFile(const QString& path, const QJsonDocument& inDoc, QString* err)
{
    // 确保目录存在
    const QString dir = QFileInfo(path).dir().absolutePath();
    if (!dir.isEmpty()) 
        QDir().mkpath(dir);

    QSaveFile sf(path);                             // 原子写入，避免半写文件
    if (!sf.open(QIODevice::WriteOnly | QIODevice::Text)) {
        if (err) 
            *err = QStringLiteral("Open for write failed: %1").arg(sf.errorString());
        return false;
    }

    const QByteArray json = inDoc.toJson(QJsonDocument::Compact);
    if (sf.write(json) != json.size()) 
    {
        if (err) 
            *err = QStringLiteral("Write failed");
        sf.cancelWriting();
        return false;
    }

    if (!sf.commit()) 
    {
        if (err) 
            *err = QStringLiteral("Commit failed: %1").arg(sf.errorString());
        return false;
    }
    return true;
}

bool JsonTool::ConversionJsonToUserInfo(const QJsonObject& jsonObj, UserInfo& userinfo)
{
    // 解析基本用户信息
    if (jsonObj.contains("UserID")) {
        userinfo.UserID = jsonObj["UserID"].toInt();
    }

    if (jsonObj.contains("UserName")) {
        userinfo.UserName = jsonObj["UserName"].toString();
    }

    if (jsonObj.contains("Password")) {
        userinfo.Password = jsonObj["Password"].toString();
    }

    if (jsonObj.contains("CurrDeviceCount")) {
        userinfo.CurrDeviceCount = jsonObj["CurrDeviceCount"].toInt();
    }

    if (jsonObj.contains("MaxDeviceCount")) {
        userinfo.MaxDeviceCount = jsonObj["MaxDeviceCount"].toInt();
    }

    // 解析设备列表
    if (jsonObj.contains("DeviceList") && jsonObj["DeviceList"].isArray()) {
        QJsonArray deviceArray = jsonObj["DeviceList"].toArray();
        userinfo.DeviceList.clear();                                                // 清空现有设备列表

        for (const QJsonValue& deviceValue : deviceArray) {
            if (deviceValue.isObject()) {
                QJsonObject deviceObj = deviceValue.toObject();

                QString deviceID = deviceObj["DeviceID"].toString();
                QString deviceNick = deviceObj["DeviceNick"].toString();

                // 只有当DeviceID不为空时才添加
                if (!deviceID.isEmpty()) {
                    userinfo.DeviceList[deviceID] = deviceNick;
                }
            }
        }
    }

    return true;
}

bool JsonTool::clearJsonFile(const QString& path)
{
    QFile f(path);
    if (!f.exists())
    {
        return true;
    }

    if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        return false;
    }

    QByteArray data = f.readAll();
    f.close();

    QJsonParseError pe;
    QJsonDocument doc = QJsonDocument::fromJson(data, &pe);
    if (pe.error != QJsonParseError::NoError)
    {
        return false;
    }

    QJsonObject obj = doc.object();
    obj["Account"] = QString("");
    obj["Password"] = QString("");
    obj["icon"] = QString("");

    QJsonDocument jsonDoc = QJsonDocument(obj);
    return writeJsonFile(path, jsonDoc, nullptr);
}

bool JsonTool::AddDevice(QString deviceID, QString deviceNick)
{
    QJsonDocument doc;
    JsonTool::Instance()->readJsonFile(DevicesConfigPath, doc);
    QJsonObject rootObj = doc.object();

    // 获取现有的devices数组
    QJsonArray devicesArray = rootObj["devices"].toArray();

    // 创建新的设备对象（符合您的JSON结构）
    QJsonObject newDevice;
    newDevice[deviceID] = deviceNick;                                               // 键：设备ID，值：设备昵称

    // 将新设备对象添加到数组中
    devicesArray.append(newDevice);

    // 更新根对象中的devices数组
    rootObj["devices"] = devicesArray;
    rootObj["CurrDeviceCount"] = devicesArray.size();

    // 写回文件
    QJsonDocument newDoc(rootObj);
    return JsonTool::Instance()->writeJsonFile(DevicesConfigPath, newDoc);
}

bool JsonTool::DeleteDevice(QString deviceID)
{
    QJsonDocument doc;
    JsonTool::Instance()->readJsonFile(DevicesConfigPath, doc);
    QJsonObject rootObj = doc.object();

    // 获取现有的devices数组
    QJsonArray devicesArray = rootObj["devices"].toArray();

    // 遍历数组，删除指定设备对象
    for (int i = 0; i < devicesArray.size(); i++)
    {
        QJsonObject deviceObj = devicesArray[i].toObject();
        if (deviceObj.contains(deviceID))
        {
            devicesArray.removeAt(i);
            break;
        }
    }

    // 更新根对象中的devices数组
    rootObj["devices"] = devicesArray;

    rootObj["CurrDeviceCount"] = devicesArray.size();

    // 写回文件
    QJsonDocument newDoc(rootObj);
    return JsonTool::Instance()->writeJsonFile(DevicesConfigPath, newDoc);
}

bool JsonTool::UpdateDevice(QString deviceID, QString deviceNick)
{
    QJsonDocument doc;
    JsonTool::Instance()->readJsonFile(DevicesConfigPath, doc);
    QJsonObject rootObj = doc.object();

    // 获取现有的devices数组
    QJsonArray devicesArray = rootObj["devices"].toArray();

    // 遍历数组，更新指定设备对象
    for (int i = 0; i < devicesArray.size(); i++)
    {
        QJsonObject deviceObj = devicesArray[i].toObject();
        if (deviceObj.contains(deviceID))
        {
            deviceObj[deviceID] = deviceNick;
            devicesArray[i] = deviceObj;
            break;
        }
    }

    // 更新根对象中的devices数组
    rootObj["devices"] = devicesArray;

    // 写回文件
    QJsonDocument newDoc(rootObj);
    return JsonTool::Instance()->writeJsonFile(DevicesConfigPath, newDoc);
}

bool JsonTool::ParseGameObject(const QJsonObject& obj, GameData& outGame, QString* warn)
{
    const QString name = obj.value(QStringLiteral("name")).toString().trimmed();
    if (name.isEmpty())
    {
        if (warn) *warn = QStringLiteral("存在缺少 name 的游戏条目，已跳过");
        return false;
    }

    int minp = obj.value(QStringLiteral("min_players")).toInt(1);

    int maxp = obj.value(QStringLiteral("max_players")).toInt(1);
    if (maxp < 1) maxp = 1;

    outGame.GameName = name;
    outGame.MinPlayers = minp;
    outGame.MaxPlayers = maxp;
    return true;
}
