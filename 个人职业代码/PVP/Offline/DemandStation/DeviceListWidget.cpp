#include "DeviceListWidget.h"
#include "DeviceRowWidget.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include <QMessageBox>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include "SignalSend.h"
#include "Macro.h"
#include "TipWidget.h"
#include "TCPMgr.h"
#include "DeviceList.h"
#include "UserMgr.h"
#include "JsonTool.h"
#include "Global.h"


DeviceListWidget::DeviceListWidget(QWidget* parent) : QWidget(parent) 
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(10, 8, 10, 10);
    root->setSpacing(6);

    /* 头显设备 */
    m_rowsHost = new QWidget(this);
    m_rows = new QVBoxLayout(m_rowsHost);
    m_rows->setContentsMargins(6, 6, 6, 6);
    m_rows->setSpacing(6);
    m_rows->addStretch();                                                                                           // 占位

    root->addWidget(m_rowsHost, 1);

    // 加载设备列表
    LoadDeviceList();

    connect(SignalSend::Instance().get(), &SignalSend::SigGameStartResult, this, &DeviceListWidget::SlotStartGame);
    connect(SignalSend::Instance().get(), &SignalSend::SigUpdataDeviceInfo, this, &DeviceListWidget::SlotUpdataDevice);
    connect(SignalSend::Instance().get(), &SignalSend::SigRemoveDeviceRet, this, &DeviceListWidget::SlotRemoveDevice);
    connect(SignalSend::Instance().get(), &SignalSend::SigAddDeviceRet, this, &DeviceListWidget::SlotAddDevice);
}

void DeviceListWidget::insertRow(const DeviceInfo& d)
{
    auto* row = new DeviceRowWidget(m_rowsHost);
    row->setInfo(d);
    // 插在 stretch 前面
    int pos = qMax(0, m_rows->count() - 1);
    m_rows->insertWidget(pos, row);

    m_rowById.insert(d.id, row);

    connect(row, &DeviceRowWidget::toggled, this, &DeviceListWidget::deviceToggled);
    connect(row, &DeviceRowWidget::editFinished, this, &DeviceListWidget::SlotDeviceEditFinished);
    connect(row, &DeviceRowWidget::SigRemoveDeviceRequest, this, &DeviceListWidget::Server_RemoveDevice);

    emit sigUpdataDeviceCount();
}

void DeviceListWidget::LoadDeviceList()
{
    // 1.获取设备列表
    QVector<DeviceInfo> devices = DeviceList::Instance()->getDeviceList();

    // 2.插入设备
    setDevices(devices);
}

void DeviceListWidget::Server_RemoveDevice(QString DeviceID)
{
    qDebug() << u8"移除设备:" << DeviceID;
    JsonTool::Instance()->DeleteDevice(DeviceID);

    // 刷新UI
    UserMgr::Instance()->RemoveUserDevice(DeviceID);													// 用户数据中移除设备
    DeviceList::Instance()->removeDeviceByID(DeviceID);												    // 设备列表中移除设备

    emit SignalSend::Instance()->SigRemoveDeviceRet(true);
    emit SignalSend::Instance()->SigStopHearBeat(DeviceID);
}

void DeviceListWidget::SlotDeviceEditFinished(std::function<void(QString)> callback)
{
    DeviceRowWidget* currRow = qobject_cast<DeviceRowWidget*>(sender());
    if (currRow)
    {
        QString deviceID = currRow->info().id;
        callback(deviceID);
    }
}

void DeviceListWidget::SlotDeviceRenamed(DeviceInfo device)
{
    DeviceRowWidget* currRow = m_rowById[device.id];

    for (DeviceRowWidget* row : m_rowById)
    {
        if (row)
        {
            // 发现已经有设备重名
            if (row->info().name == device.name && row->info().id != device.id)
            {
                device.name = DEVICE_DEFAULT_NAME;
                currRow->setInfo(device);
                break;
            }
        }
    }
    emit SignalSend::Instance()->SigNotifyDeviceRename(device.id, device.name);
}

void DeviceListWidget::setDeviceOffline(QString DeviceID)
{
    setOnline(DeviceID, false);
    
    // 重置计时器
    if (auto* row = m_rowById.value(DeviceID))
    {
        row->resetTiming();
    }
}

void DeviceListWidget::SlotStartGame(bool GameStartResult, QString DeviceID)
{
    DeviceRowWidget* row = m_rowById[DeviceID];
    if (row)
    {
        QString nick = row->info().name;
        if (!GameStartResult)
        {
            QString PrintInfo = QString("Failed to start game on %1").arg(nick);
            TipWidget::showTip(row, PrintInfo);
            return;
        }
        row->startTiming();
    }
}

// 更新设备信息
void DeviceListWidget::SlotUpdataDevice(DeviceInfo device)
{
    updataDevice(device);
}

void DeviceListWidget::SlotAddDevice(bool ret)
{
    if (!ret)
    {
        qDebug() << "add device failed";
        return;
    }

    // 获取当前设备列表
    QList<QString> deviceIDs = DeviceList::Instance()->getDeviceIDList();
    QList<QString> installDevices = m_rowById.keys();
    QVector<QString> temp;
    for (auto id : deviceIDs)
    {
        if (!installDevices.contains(id))
        {
            temp.push_back(id);
        }
    }
    
    // 添加不在设备列表中的设备
    for (auto id : temp)
    {
        DeviceInfo device = DeviceList::Instance()->getDeviceByID(id);
        upsertDevice(device);
    }
    qDebug() << "add device count:" << temp.count();
}

void DeviceListWidget::SlotRemoveDevice(bool ret)
{
    if (!ret)
    {
        return;
    }

    // 获取当前设备列表
    QList<QString> deviceIDs = DeviceList::Instance()->getDeviceIDList();
    if (deviceIDs.empty())
    {
        removeAllDevices();
        return;
    }

    for (auto it = m_rowById.begin(); it != m_rowById.end(); ++it)
    {
        // 移除不在设备列表中的设备
        if (!deviceIDs.contains(it.key()))
        {
            removeDevice(it.key());
        }
    }
}

void DeviceListWidget::upsertDevice(const DeviceInfo& device)
{
    if (auto* row = m_rowById.value(device.id, nullptr)) 
    {
        row->setInfo(device);
    }
    else 
    {
        qDebug() << QString::fromLocal8Bit("插入头显设备: %1").arg(device.name);
        insertRow(device);
    }
}

void DeviceListWidget::removeDevice(const QString& id)
{
    if (auto* row = m_rowById.take(id)) 
    {
        m_rows->removeWidget(row);
        row->deleteLater();
        emit sigUpdataDeviceCount();
    }
}

void DeviceListWidget::removeAllDevices()
{
    for (auto* row : m_rowById) 
    {
        m_rows->removeWidget(row);
        row->deleteLater();
    }
    m_rowById.clear();
    emit sigUpdataDeviceCount();
}

void DeviceListWidget::setOnline(const QString& id, bool on)
{
    if (auto* row = m_rowById.value(id)) 
    {
        row->setOnline(on);
    }
}

void DeviceListWidget::renameDevice(const QString& id, const QString& name)
{
    if (auto* row = m_rowById.value(id)) 
    {
        auto info = row->info();
        info.name = name;
        row->setInfo(info);
    }
}

void DeviceListWidget::setSelected(const QString& id, bool sel)
{
    if (auto* row = m_rowById.value(id)) 
    {
        auto info = row->info();
        info.selected = sel;
        row->setInfo(info);
    }
}

void DeviceListWidget::updataDevice(const DeviceInfo& device)
{
    if (auto* row = m_rowById.value(device.id))
    {
        row->setInfo(device);
        JsonTool::Instance()->UpdateDevice(device.id, device.name);
    }
}

void DeviceListWidget::setDevices(const QVector<DeviceInfo>& devices) 
{
    // 清空并按新列表重建
    for (auto it = m_rowById.begin(); it != m_rowById.end(); ++it) 
    {
        m_rows->removeWidget(it.value());
        it.value()->deleteLater();
    }
    m_rowById.clear();

    for (const auto& device : devices)
        insertRow(device);
}

QVector<DeviceInfo> DeviceListWidget::currentDevices() const 
{
    QVector<DeviceInfo> out; 
    out.reserve(m_rowById.size());
    for (auto* row : m_rowById) 
        out.push_back(row->info());
    return out;
}

QVector<DeviceInfo> DeviceListWidget::selectedDevices() const 
{
    QVector<DeviceInfo> out;
    for (auto* row : m_rowById) 
    {
        auto i = row->info();
        if (i.selected) 
            out.push_back(i);
    }
    return out;
}

QVector<QString> DeviceListWidget::currentDeviceIds() const
{
    QVector<QString> out;
    out.reserve(m_rowById.size());
    for (auto* row : m_rowById) 
        out.push_back(row->info().id);
    return out;
}

QVector<DeviceInfo> DeviceListWidget::onlineDevices() const
{
    QVector<DeviceInfo> out;
    for (auto* row : m_rowById) 
    {
        auto i = row->info();
        if (i.online) 
            out.push_back(i);
    }
    return out;
}

int DeviceListWidget::DeviceCount() const
{
    qDebug() << "DeviceCount:" << m_rowById.count();
    return m_rowById.count();
}

DeviceRowWidget* DeviceListWidget::findRowById(const QString& id) const
{
    return m_rowById.value(id, nullptr);
}