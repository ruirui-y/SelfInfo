// devicelistwidget.h
#ifndef DEVICELISTWIDGET_H
#define DEVICELISTWIDGET_H

#include <QWidget>
#include "Struct.h"
#include <functional>

class QLabel;
class QVBoxLayout;
class DeviceRowWidget;

/* 列表容器 */
class DeviceListWidget : public QWidget 
{
    Q_OBJECT

public:
    explicit DeviceListWidget(QWidget* parent = nullptr);

public:
    void upsertDevice(const DeviceInfo& device);                                                        // 新增或更新（去重靠 d.id）
    void removeDevice(const QString& id);                                                               // 移除
    void removeAllDevices();                                                                            // 移除所有设备
    void setOnline(const QString& id, bool on);                                                         // 仅改在线状态
    void setDeviceOffline(QString DeviceID);                                                            // 设置设备离线
    void renameDevice(const QString& id, const QString& name);
    
    void setSelected(const QString& id, bool sel);
    void updataDevice(const DeviceInfo& device);                                                        // 更新设备状态

    void setDevices(const QVector<DeviceInfo>& devices);                                                // 设置设备列表
    QVector<DeviceInfo> currentDevices() const;                                                         // 获取当前设备列表
    QVector<DeviceInfo> selectedDevices() const;                                                        // 获取选中的设备列表
    QVector<QString> currentDeviceIds() const;                                                          // 获取当前设备ID列表
    QVector<DeviceInfo> onlineDevices() const;                                                          // 获取在线设备列表

    int DeviceCount() const;                                                                            // 设备数量

    DeviceRowWidget* findRowById(const QString& id) const;

signals:
    void deviceToggled(QString deviceId, bool on);
    void deviceRenamed(DeviceInfo device);
    void sigUpdataDeviceCount();                                                                        // 更新设备数量

private slots:
    void SlotDeviceRenamed(DeviceInfo device);
    void SlotDeviceEditFinished(std::function<void(QString)> callback);                                 // 当编辑完成时
    void SlotStartGame(bool GameStartResult, QString DeviceID);                                         // 启动游戏
    void SlotUpdataDevice(DeviceInfo device);                                                           // 更新设备信息
    void SlotAddDevice(bool ret);                                                                       // 新增设备
    void SlotRemoveDevice(bool ret);                                                                    // 移除设备

private:
    void insertRow(const DeviceInfo& d);
    void LoadDeviceList();                                                                              // 加载设备列表
    void Server_RemoveDevice(QString DeviceID);                                                         // 服务器移除设备

private:
    QWidget* m_rowsHost = nullptr;
    QVBoxLayout* m_rows = nullptr;

    QHash<QString, DeviceRowWidget*> m_rowById;
};

#endif // DEVICELISTWIDGET_H